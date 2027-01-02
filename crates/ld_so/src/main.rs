#![no_std]
#![no_main]
#![feature(breakpoint, abort_immediate)]

use core::{arch::global_asm, ffi::c_void, hint::unreachable_unchecked, mem, slice};
use libc::{
	AT_BASE,
	AT_ENTRY,
	AT_NULL,
	AT_PAGESZ,
	AT_PHDR,
	AT_PHENT,
	Elf64_Ehdr,
	Elf64_Phdr,
	Elf64_Rel,
	Elf64_Rela,
	Elf64_Relr,
	PF_R,
	PF_W,
	PF_X,
	PROT_EXEC,
	PROT_READ,
	PROT_WRITE,
	PT_DYNAMIC,
	PT_LOAD,
	PT_NOTE,
};

// https://maskray.me/blog/relative-relocations-and-relr
// https://dram.page/p/relative-relocs-explained/
// https://fasterthanli.me/series/making-our-own-executable-packer/part-4
// https://www.akkadia.org/drepper/dsohowto.pdf
// https://gist.github.com/x0nu11byt3/bcb35c3de461e5fb66173071a2379779
// https://gabi.xinuos.com/
// https://wiki.osdev.org/ELF_Tutorial
// https://wiki.osdev.org/ELF

include!("syscall.rs");

macro_rules! offset_to_align {
	($ptr:expr; $size:expr $(,)?) => {
		((!(($ptr) as isize) + 1) & (($size) as isize - 1)) as usize
	};
}

#[repr(C)]
#[derive(Copy, Clone)]
pub struct Elf64_auxv_t {
	pub a_type: u64,
	pub a_un: Elf64_a_un_t,
}

#[repr(C)]
#[derive(Copy, Clone)]
pub union Elf64_a_un_t {
	pub a_val: u64,
	pub a_ptr: *mut c_void,
	pub a_fnc: *mut unsafe extern "C" fn(),
}

#[repr(C)]
#[derive(Copy, Clone)]
pub struct Elf64_Dyn {
	pub d_tag: i64,
	pub d_un: Elf64_d_un,
}

#[repr(C)]
#[derive(Copy, Clone)]
pub union Elf64_d_un {
	pub d_val: u64,
	pub d_ptr: u64,
}

#[repr(C)]
#[derive(Copy, Clone)]
pub struct Elf64_Nhdr {
	pub n_namesz: u32,
	pub n_descsz: u32,
	pub n_type: u32,
}

#[derive(Debug, Clone)]
struct Relocations<'a> {
	rela: &'a [Elf64_Rela],
	rel: &'a [Elf64_Rel],
	relr: &'a [Elf64_Relr],
}

#[derive(Debug, Clone)]
pub struct ElfObj<'obj> {
	base: *const Elf64_Ehdr,
	dynamic_section: *const Elf64_Dyn,
	phdrs: &'obj [Elf64_Phdr],
	prefer_memory_seal: Option<bool>,
	relocations: Option<Relocations<'obj>>,
}

impl<'obj> ElfObj<'obj> {
	pub unsafe fn new(
		mut base: *const Elf64_Ehdr,
		mut dynamic_section: Option<*const Elf64_Dyn>,
		mut phdrs: Option<&'obj [Elf64_Phdr]>,
		mut prefer_memory_seal: Option<bool>,
	) -> Option<Self> {
		if base.is_null() {
			return None;
		};
		if let None = phdrs {
			phdrs = Some(unsafe {
				slice::from_raw_parts(
					base.byte_add((*base).e_phoff as usize) as *const Elf64_Phdr,
					(*base).e_phnum as usize,
				)
			});
		};
		let Some(phdrs): Option<&'obj [Elf64_Phdr]> = phdrs else {
			unsafe { unreachable_unchecked() };
		};
		for phdr in phdrs {
			match phdr.p_type {
				PT_DYNAMIC if let None = dynamic_section => {
					// https://stackoverflow.com/questions/52533193/how-to-understand-the-difference-between-offset-and-viraddr-in-program-headers-i
					dynamic_section =
						Some(unsafe { base.byte_add(phdr.p_vaddr as usize) } as *const Elf64_Dyn);
				},
				PT_NOTE if let None = prefer_memory_seal => {
					let ptr: *const Elf64_Nhdr =
						unsafe { base.byte_add(phdr.p_vaddr as usize) } as *const Elf64_Nhdr;
					let nhdr: Elf64_Nhdr = unsafe { *ptr };
					if nhdr.n_type != NT_GNU_PROPERTY_TYPE_0 {
						continue;
					};
					let name: &[u8] = unsafe {
						slice::from_raw_parts(
							(ptr as *const u8).add(size_of::<Elf64_Nhdr>()),
							nhdr.n_namesz as usize - 1,
						)
					};
					// TODO: How the fuck do you read this data?
					let desc: &[u8] = unsafe {
						slice::from_raw_parts(
							(ptr as *const u8).add(size_of::<Elf64_Nhdr>() + 4),
							nhdr.n_descsz as usize,
						)
					};
					unsafe {
						print(name.as_ptr(), name.len());
					};
					newline();
					for tag in desc {
						print_unsigned(*tag as usize);
						newline();
					}
				},
				_ => (),
			};
		}
		let Some(dynamic_section): Option<*const Elf64_Dyn> = dynamic_section else {
			return None;
		};
		Some(Self {
			base,
			dynamic_section,
			phdrs,
			prefer_memory_seal,
			relocations: None,
		})
	}

	pub fn get_relocations<'a>(
		&'a mut self,
	) -> (&'a [Elf64_Rela], &'a [Elf64_Rel], &'a [Elf64_Relr]) {
		if let None = self.relocations {
			let mut dynamic_section: *const Elf64_Dyn = self.dynamic_section;
			let mut rela: (Option<*const Elf64_Rela>, Option<usize>) = (None, None);
			let mut rel: (Option<*const Elf64_Rel>, Option<usize>) = (None, None);
			let mut relr: (Option<*const Elf64_Relr>, Option<usize>) = (None, None);
			loop {
				let entry: Elf64_Dyn = unsafe { *dynamic_section };
				match entry.d_tag as usize {
					DT_NULL => break,
					DT_RELA =>
						rela.0 = Some(unsafe { entry.d_un.d_ptr } as usize as *const Elf64_Rela),
					// FIXME:
					// Just past end of the length here is the IRELATIVE relocations.
					// They aren't being included in the length for some reason, although the program does end up running fine.
					// Investigate further.
					DT_RELASZ =>
						rela.1 =
							Some(unsafe { entry.d_un.d_val } as usize / size_of::<Elf64_Rela>()),
					DT_REL =>
						rel.0 = Some(unsafe { entry.d_un.d_ptr } as usize as *const Elf64_Rel),
					DT_RELSZ =>
						rel.1 = Some(unsafe { entry.d_un.d_val } as usize / size_of::<Elf64_Rel>()),
					DT_RELR =>
						relr.0 = Some(unsafe { entry.d_un.d_ptr } as usize as *const Elf64_Relr),
					DT_RELRSZ =>
						relr.1 =
							Some(unsafe { entry.d_un.d_val } as usize / size_of::<Elf64_Relr>()),
					DT_TEXTREL => gtfo(70), // EX_SOFTWARE
					_ => (),
				};
				dynamic_section = unsafe { dynamic_section.add(1) };
			}
			macro_rules! to_array {
				($raw:expr $(,)?) => {{
					match $raw {
						(Some(ptr), Some(len)) => unsafe {
							slice::from_raw_parts::<'obj, _>(ptr.byte_add(self.base as usize), len)
						},
						(None, None) => &[],
						_ => gtfo(65), // EX_DATAERR
					}
				}};
			}
			self.relocations = Some(Relocations {
				rela: to_array!(rela),
				rel: to_array!(rel),
				relr: to_array!(relr),
			});
		};
		let Some(Relocations { rela, rel, relr }): Option<Relocations<'obj>> = self.relocations
		else {
			unsafe { unreachable_unchecked() };
		};
		return (rela, rel, relr);
	}

	pub fn relocate<'a>(&'a mut self) {
		let base: usize = self.base as usize;
		let (rela, rel, relr): (&'a [Elf64_Rela], &'a [Elf64_Rel], &'a [Elf64_Relr]) =
			self.get_relocations();

		fn reloc_info(info: u64) -> (u32, u32) {
			(info as u32, (info >> 32) as u32)
		}

		for reloc in rela {
			let (ty, idx): (u32, u32) = reloc_info(reloc.r_info);
			let dst: *mut usize = (base + reloc.r_offset as usize) as *mut usize;
			let addend: usize = reloc.r_addend as usize;
			match ty {
				RELOC_NONE => (),
				RELOC_RELATIVE => unsafe {
					*dst = base + addend;
				},
				RELOC_IRELATIVE => unsafe {
					*dst =
						mem::transmute::<usize, unsafe extern "C" fn() -> usize>(base + addend)();
				},
				_ => {
					unsafe {
						let msg: &[u8] = b"reloc = ";
						print(msg.as_ptr(), 8);
					};
					print_unsigned(ty as usize);
					newline();
					// gtfo(65); // EX_DATAERR
				},
			};
		}
		for reloc in rel {
			let (ty, idx): (u32, u32) = reloc_info(reloc.r_info);
			let dst: *mut usize = (base + reloc.r_offset as usize) as *mut usize;
			match ty {
				RELOC_NONE => (),
				RELOC_RELATIVE => unsafe {
					*dst += base;
				},
				RELOC_IRELATIVE => unsafe {
					*dst = mem::transmute::<usize, unsafe extern "C" fn() -> usize>(base + *dst)();
				},
				_ => gtfo(65), // EX_DATAERR
			};
		}
		let mut next: usize = 0;
		for reloc in relr {
			// SANITY(unusual): `reloc` is `&u64`, was annoying to deref and cast.
			let reloc: usize = *reloc as usize;
			if (reloc & 1) == 0 {
				unsafe { *((base + reloc) as *mut usize) += base };
				next = base + reloc + size_of::<usize>();
			} else {
				for i in 0..(size_of::<usize>() * 8 - 1) {
					if (reloc >> (i + 1) & 1) != 0 {
						unsafe {
							*((next + size_of::<usize>() * i) as *mut usize) += base;
						};
					}
				}
				next = size_of::<usize>() * (8 * size_of::<usize>() - 1);
			};
		}
	}

	pub fn memory_seal(&self, page_size: usize) {
		// TODO: if let None = self.prefer_memory_seal { /* read .note.gnu.property */ };
		seal_phdrs(
			self.phdrs,
			self.base as usize,
			page_size,
			self.prefer_memory_seal,
		);
	}
}

pub const DT_NULL: usize = 0;
pub const DT_RELA: usize = 7;
pub const DT_RELASZ: usize = 8;
pub const DT_REL: usize = 17;
pub const DT_RELSZ: usize = 18;
pub const DT_TEXTREL: usize = 22;
pub const DT_RELRSZ: usize = 35;
pub const DT_RELR: usize = 36;

pub const NT_GNU_PROPERTY_TYPE_0: u32 = 5;

pub const GNU_PROPERTY_MEMORY_SEAL: u8 = 3;

pub const R_X86_64_NONE: u32 = 0;
pub const R_X86_64_RELATIVE: u32 = 8;
pub const R_X86_64_IRELATIVE: u32 = 37;

pub const R_AARCH64_NONE: u32 = 0;
pub const R_AARCH64_RELATIVE: u32 = 1027;
pub const R_AARCH64_IRELATIVE: u32 = 1032;

pub const R_RISCV_NONE: u32 = 0;
pub const R_RISCV_RELATIVE: u32 = 3;
pub const R_RISCV_IRELATIVE: u32 = 58;

pub const R_PPC64_NONE: u32 = 0;
pub const R_PPC64_RELATIVE: u32 = 22;
pub const R_PPC64_IRELATIVE: u32 = 248;

pub const R_LARCH_NONE: u32 = 0;
pub const R_LARCH_RELATIVE: u32 = 3;
pub const R_LARCH_IRELATIVE: u32 = 12;

pub const R_390_NONE: u32 = 0;
pub const R_390_RELATIVE: u32 = 12;
pub const R_390_IRELATIVE: u32 = 61;

pub const RELOC_NONE: u32 = cfg_select! {
	target_arch = "x86_64" => R_X86_64_NONE,
	target_arch = "aarch64" => R_AARCH64_NONE,
	target_arch = "riscv64" => R_RISCV_NONE,
	target_arch = "powerpc64" => R_PPC64_NONE,
	target_arch = "loongarch64" => R_LARCH_NONE,
	target_arch = "s390x" => R_390_NONE,
	_ => compile_error!(),
};

pub const RELOC_RELATIVE: u32 = cfg_select! {
	target_arch = "x86_64" => R_X86_64_RELATIVE,
	target_arch = "aarch64" => R_AARCH64_RELATIVE,
	target_arch = "riscv64" => R_RISCV_RELATIVE,
	target_arch = "powerpc64" => R_PPC64_RELATIVE,
	target_arch = "loongarch64" => R_LARCH_RELATIVE,
	target_arch = "s390x" => R_390_RELATIVE,
	_ => compile_error!(),
};

pub const RELOC_IRELATIVE: u32 = cfg_select! {
	target_arch = "x86_64" => R_X86_64_IRELATIVE,
	target_arch = "aarch64" => R_AARCH64_IRELATIVE,
	target_arch = "riscv64" => R_RISCV_IRELATIVE,
	target_arch = "powerpc64" => R_PPC64_IRELATIVE,
	target_arch = "loongarch64" => R_LARCH_IRELATIVE,
	target_arch = "s390x" => R_390_IRELATIVE,
	_ => compile_error!(),
};

#[panic_handler]
fn go_fuck_yourself_rustc(_: &core::panic::PanicInfo) -> ! {
	// gtfo(70); // EX_SOFTWARE
	unsafe { unreachable_unchecked() }
}

cfg_select! {
	target_arch = "x86_64" => {
		global_asm! {
			".global _start",
			".type _start, @function",
			"_start:",
			".cfi_startproc",
			".cfi_undefined rip",
			"endbr64",
			"xor rbp, rbp", // zero the frame ptr
			"mov rbp, rsp",
			"mov rdi, [rsp]", // argc
			"mov rsi, rsp", // ubp_av
			"add rsi, 0x8",
			"and rsp, -16", // align the stack ptr
			"call {}",
			"mov rsp, rbp",
			"lea rdx, [rip + {}]",
			"jmp rax", // goto target `_start`
			"ud2", // trap
			".cfi_endproc",
			sym main,
			sym rtld_fini,
		}
	},
	target_arch = "aarch64" => {
		global_asm! {
			".global _start",
			".type _start, @function",
			"_start:",
			".cfi_startproc",
			".cfi_undefined x30",
			"mov x29, xzr", // zero the frame ptr
			"mov x30, xzr", // zero return address
			"ldr x0, [sp]", // argc
			"add x1, sp, #0x8", // ubp_av
			"b {}",
			"udf #0", // trap
			".cfi_endproc",
			sym main,
		}
	},
	target_arch = "riscv64" => {
		global_asm! {
			".global _start",
			".type _start, @function",
			"_start:",
			".cfi_startproc",
			".cfi_undefined ra",
			".option push",
			".option norelax",
			"lla gp, __global_pointer$",
			".option pop",
			"mv fp, zero", // zero the frame ptr
			"lw a0, (sp)", // argc
			"addi a1, sp, 0x8", // ubp_av
			"andi sp, sp, -16", // align the stack ptr
			"call {}",
			"unimp", // trap
			".cfi_endproc",
			sym main,
		}
	},
	target_arch = "loongarch64" => {
		global_asm! {
			".global _start",
			".type _start, @function",
			"_start:",
			".cfi_startproc",
			".cfi_undefined $ra",
			"ld.w $a0, $sp, 0", // argc
			"addi.d $a1, $sp, 0x8", // ubp_av
			// TODO: Align stack pointer; having difficulty with zero-extend unsigned immediates instead of sign-extend signed immediates
			"b {}",
			"ud 0", // trap
			".cfi_endproc",
			sym main,
		}
	},
	target_arch = "s390x" => {
		global_asm! {
			".global _start",
			".type _start, @function",
			"_start:",
			".cfi_startproc",
			".cfi_undefined %r14",
			"lg %r2, 0(%r15)", // argc
			"la %r3, 0x8(%r15)", // ubp_av
			// prologue start
			"lgr %r1, %r15", // load stack ptr into r1
			"aghi %r15, -160", // alloc stack frame
			"stg %r1, 0(%r15)", // store back chain
			// prologue end
			"brasl %r14, {}",
			".cfi_endproc",
			sym main,
		}
	},
	_ => compile_error! {},
}

fn print_unsigned(mut num: usize) {
	// core::process::resumable_breakpoint();
	let mut buf: [u8; 40] = [0; _];
	let mut off: usize = 40;
	loop {
		off -= 1;
		buf[off] = (num % 10) as u8 + b'0';
		num /= 10;
		if num == 0 {
			break;
		};
	}
	unsafe { print(buf.as_ptr().add(off), 40 - off) };
}

unsafe fn print(buf: *const u8, len: usize) {
	let _ = syscall_nofail!(
		cfg_select! {
			// https://syscall.sh/x64/write/
			target_arch = "x86_64" => 0x1,
			// https://syscall.sh/arm64/write/
			target_arch = "aarch64" => 0x40,
			// https://syscall.sh/riscv64/write/
			target_arch = "riscv64" => 0x40,
			// https://syscall.sh/ppc64/write/
			target_arch = "powerpc64" => 0x4,
			// https://syscall.sh/loongarch64/write/
			target_arch = "loongarch64" => 0x40,
			// https://syscall.sh/s390x/write/
			target_arch = "s390x" => 0x4,
			_ => compile_error!(),
		},
		1, // STDOUT_FILENO
		buf,
		len,
	);
}

fn newline() {
	let msg: &[u8] = b"\n";
	unsafe { print(msg.as_ptr(), 1) };
}

pub unsafe extern "C" fn main(argc: i32, ubp_av: *const *const u8) -> usize {
	// core::process::resumable_breakpoint();
	let mut arg: *const u8 = unsafe { *ubp_av };
	while unsafe { *arg } != 0 {
		unsafe { print(arg, 1) };
		arg = unsafe { arg.add(1) };
	}
	newline();
	print_unsigned(argc as usize);
	newline();
	let envp: *const *const u8 = unsafe { ubp_av.add(argc as usize + 1) };
	let mut size: usize = 0;
	while !unsafe { *envp.add(size) }.is_null() {
		size += 1;
	}
	// core::process::resumable_breakpoint();
	let mut auxv: *const Elf64_auxv_t = unsafe { envp.add(size + 1) } as *const Elf64_auxv_t;
	let mut ld_so_base: Option<*const Elf64_Ehdr> = None;
	let mut target_entry: Option<usize> = None;
	let mut page_size: Option<usize> = None;
	let mut target_phdrs: (Option<*const Elf64_Phdr>, Option<usize>) = (None, None);
	loop {
		let entry: Elf64_auxv_t = unsafe { *auxv };
		match entry.a_type {
			AT_NULL => break,
			AT_PHDR => target_phdrs.0 = Some(unsafe { entry.a_un.a_ptr } as *const Elf64_Phdr),
			AT_PHENT => target_phdrs.1 = Some(unsafe { entry.a_un.a_val } as usize),
			AT_PAGESZ => page_size = Some(unsafe { entry.a_un.a_val } as usize),
			AT_BASE => ld_so_base = Some(unsafe { entry.a_un.a_ptr } as *const Elf64_Ehdr),
			AT_ENTRY => target_entry = Some(unsafe { entry.a_un.a_ptr } as usize),
			other => {
				unsafe {
					let msg: &[u8] = b"other = ";
					print(msg.as_ptr(), 8);
				};
				print_unsigned(other as usize);
				newline();
			},
		};
		auxv = unsafe { auxv.add(1) };
	}
	let ld_so_base: *const Elf64_Ehdr = match ld_so_base {
		Some(base) if base as usize == 0 => help(),
		Some(base) => base,
		None => gtfo(66), // EX_NOINPUT
	};
	let Some(target_entry): Option<usize> = target_entry else {
		gtfo(66); // EX_NOINPUT
	};
	let Some(page_size): Option<usize> = page_size else {
		gtfo(66); // EX_NOINPUT
	};
	let target_phdrs: &[Elf64_Phdr] = match target_phdrs {
		(Some(ptr), Some(len)) => unsafe { slice::from_raw_parts(ptr, len) },
		_ => gtfo(66), // EX_NOINPUT
	};

	let Some(mut ld_so_obj): Option<ElfObj<'static>> =
		(unsafe { ElfObj::new(ld_so_base, None, None, Some(true)) })
	else {
		gtfo(65); // EX_DATAERR
	};
	let Some(mut target_obj): Option<ElfObj<'static>> = (unsafe {
		ElfObj::new(
			target_phdrs.as_ptr().byte_sub(size_of::<Elf64_Ehdr>()) as *const Elf64_Ehdr,
			None,
			Some(target_phdrs),
			None,
		)
	}) else {
		gtfo(65); // EX_DATAERR
	};

	ld_so_obj.relocate();
	ld_so_obj.memory_seal(page_size);
	target_obj.relocate();
	target_obj.memory_seal(page_size);

	core::process::resumable_breakpoint();

	target_entry
}

#[repr(transparent)]
#[derive(Default, Debug, Copy, Clone)]
pub struct PhdrFlags(pub u32);

impl PhdrFlags {
	#[inline]
	pub fn readable(&self) -> bool {
		self.0 & PF_R != 0
	}

	#[inline]
	pub fn writable(&self) -> bool {
		self.0 & PF_W != 0
	}

	#[inline]
	pub fn executable(&self) -> bool {
		self.0 & PF_X != 0
	}
}

#[repr(transparent)]
#[derive(Default, Debug, Copy, Clone)]
pub struct MemProtFlags(pub u64);

impl MemProtFlags {
	#[inline]
	#[must_use]
	pub fn readable(&self) -> bool {
		self.0 & PROT_READ as u64 != 0
	}

	#[inline]
	#[must_use]
	pub fn writable(&self) -> bool {
		self.0 & PROT_WRITE as u64 != 0
	}

	#[inline]
	#[must_use]
	pub fn executable(&self) -> bool {
		self.0 & PROT_EXEC as u64 != 0
	}

	#[inline]
	pub fn set_readable(&mut self) {
		self.0 |= PROT_READ as u64;
	}

	#[inline]
	pub fn set_writable(&mut self) {
		self.0 |= PROT_WRITE as u64;
	}

	#[inline]
	pub fn set_executable(&mut self) {
		self.0 |= PROT_EXEC as u64;
	}
}

fn seal_phdrs(phdrs: &[Elf64_Phdr], base: usize, page_size: usize, prefers_seal: Option<bool>) {
	let seal: bool = cfg_select! {
		all(feature = "default-memory-seal", feature = "force-memory-seal") => {
			compile_error!("Invalid memory-seal feature configuration")
		},
		feature = "default-memory-seal" => match prefers_seal {
			Some(false) => false,
			_ => true,
		},
		feature = "force-memory-seal" => true,
		_ => match prefers_seal {
			Some(true) => true,
			_ => false,
		},
	};
	if !seal {
		return;
	};
	for phdr in phdrs {
		if phdr.p_type != PT_LOAD {
			continue;
		};
		let mut prot: MemProtFlags = Default::default();
		let flags: PhdrFlags = unsafe { mem::transmute(phdr.p_flags) };
		if flags.readable() {
			prot.set_readable();
		};
		if flags.writable() && !flags.executable() {
			prot.set_writable();
		};
		if flags.executable() {
			prot.set_executable();
		};
		let reverse_offset: usize = page_size - offset_to_align!(phdr.p_vaddr; page_size);
		let mut len: usize = phdr.p_memsz as usize + reverse_offset;
		len += offset_to_align!(len; page_size);
		let result: i64 = syscall_nofail!(
			cfg_select! {
				// https://syscall.sh/x64/mprotect/
				target_arch = "x86_64" => 0xA,
				// https://syscall.sh/arm64/mprotect/
				target_arch = "aarch64" => 0xE2,
				// https://syscall.sh/riscv64/mprotect/
				target_arch = "riscv64" => 0xE2,
				// https://syscall.sh/ppc64/mprotect/
				target_arch = "powerpc64" => 0x7D,
				// https://syscall.sh/loongarch64/mprotect/
				target_arch = "loongarch64" => 0xE2,
				// https://syscall.sh/s390x/mprotect/
				target_arch = "s390x" => 0x7D,
				_ => compile_error!(),
			},
			base + phdr.p_vaddr as usize - reverse_offset,
			len,
			mem::transmute::<MemProtFlags, u64>(prot),
		);
		if result as u64 > const { -4096i64 as u64 } {
			// gtfo(71); // EX_OSERR
		};
	}
}

fn gtfo(code: i32) -> ! {
	let _ = syscall_nofail!(
		cfg_select! {
			// https://syscall.sh/x64/exit/
			target_arch = "x86_64" => 0x3C,
			// https://syscall.sh/arm64/exit/
			target_arch = "aarch64" => 0x5D,
			// https://syscall.sh/riscv64/exit/
			target_arch = "riscv64" => 0x5D,
			// https://syscall.sh/ppc64/exit/
			target_arch = "powerpc64" => 0x1,
			// https://syscall.sh/loongarch64/exit/
			target_arch = "loongarch64" => 0x5D,
			// https://syscall.sh/s390x/exit/
			target_arch = "s390x" => 0x1,
			_ => compile_error!(),
		},
		code,
	);
	// SAFETY: The above syscall does not return.
	unsafe {
		unreachable_unchecked();
	};
}

pub unsafe extern "C" fn rtld_fini() {}

pub fn help() -> ! {
	// FIXME: Rust nightly broke target feature stuff apparently.  Need to wait for a fix.
	// println!("Extensions / Subarchitectures:");
	// macro_rules! feature {
	// 	($display:literal; $($rq_feats:literal),* $(,)?) => {
	// 		cfg_select! {
	// 			target_arch = "x86_64" => println!(
	// 				concat!("[{}] ", $display),
	// 				if $(is_x86_feature_detected!($rq_feats))&&* { '*' } else { ' ' },
	// 			),
	// 			_ => compile_error!(),
	// 		};
	// 	};
	// }
	// #[cfg(target_arch = "x86_64")]
	// {
	// 	feature!("x86-64-v4"; "avx512f", "avx512bw", "avx512cd", "avx512dq", "avx512vl");
	// 	feature!("x86-64-v3"; "avx", "avx2", "bmi1", "bmi2", "f16c", "fma", "lzcnt", "movbe", "xsave");
	// 	feature!("x86-64-v2"; "cmpxchg16b", "lahfsahf", "popcnt", "sse3", "sse4.1", "sse4.2", "ssse3");
	// 	println!("[*] x86-64-v1");
	// };
	gtfo(0);
}
