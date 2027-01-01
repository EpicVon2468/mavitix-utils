#![no_std]
#![no_main]
#![feature(breakpoint, abort_immediate)]

use core::{arch::global_asm, ffi::c_void, mem, slice};
use libc::{
	AT_BASE,
	AT_ENTRY,
	AT_NULL,
	AT_PAGESZ,
	AT_PHDR,
	Elf64_Ehdr,
	Elf64_Phdr,
	Elf64_Rel,
	Elf64_Rela,
	Elf64_Relr,
	PT_DYNAMIC,
};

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

// https://maskray.me/blog/relative-relocations-and-relr
// https://dram.page/p/relative-relocs-explained/
// https://fasterthanli.me/series/making-our-own-executable-packer/part-4
pub const DT_NULL: usize = 0;
pub const DT_RELA: usize = 7;
pub const DT_RELASZ: usize = 8;
pub const DT_REL: usize = 17;
pub const DT_RELSZ: usize = 18;
pub const DT_TEXTREL: usize = 22;
pub const DT_RELRSZ: usize = 35;
pub const DT_RELR: usize = 36;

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
	unsafe { core::hint::unreachable_unchecked() }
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
			"mov rdi, [rsp]", // argc
			"mov rsi, rsp", // ubp_av
			"add rsi, 0x8",
			"and rsp, -16", // align the stack ptr
			"call {}",
			"ud2", // trap
			".cfi_endproc",
			sym main,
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
	unsafe {
		#[cfg(target_arch = "x86_64")]
		core::arch::asm!(
			"syscall",
			in("rax") 0x1, // SYS_write
			in("rdi") 1, // STDOUT_FILENO
			in("rsi") buf,
			in("rdx") len,
			clobber_abi("C"),
			options(raw),
		);
		#[cfg(target_arch = "aarch64")]
		core::arch::asm!(
			"svc #0",
			in("x8") 0x40, // SYS_write
			in("x0") 1, // STDOUT_FILENO
			in("x1") buf,
			in("x2") len,
			clobber_abi("C"),
			options(raw),
		);
		#[cfg(target_arch = "riscv64")]
		core::arch::asm!(
			"ecall",
			in("a7") 0x40, // SYS_write
			in("a0") 1, // STDOUT_FILENO
			in("a1") buf,
			in("a2") len,
			clobber_abi("C"),
			options(raw),
		);
		#[cfg(target_arch = "loongarch64")]
		core::arch::asm!(
			"syscall 0",
			in("$a7") 0x40, // SYS_write
			in("$a0") 1, // STDOUT_FILENO
			in("$a1") buf,
			in("$a2") len,
			clobber_abi("C"),
			options(raw),
		);
		#[cfg(target_arch = "s390x")]
		core::arch::asm!(
			"svc 0",
			in("r1") 0x4, // SYS_write
			in("r2") 1, // STDOUT_FILENO
			in("r3") buf,
			in("r4") len,
			clobber_abi("C"),
			options(raw),
		);
	};
}

fn newline() {
	let msg: &[u8] = b"\n";
	unsafe { print(msg.as_ptr(), 1) };
}

pub unsafe extern "C" fn main(argc: i32, ubp_av: *const *const u8) {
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
	let mut at_base: Option<*const Elf64_Ehdr> = None;
	let mut at_entry: Option<usize> = None;
	loop {
		let entry: Elf64_auxv_t = unsafe { *auxv };
		match entry.a_type {
			AT_NULL => {
				unsafe {
					let msg: &[u8] = b"at_null\n";
					print(msg.as_ptr(), 8);
				};
				// core::process::resumable_breakpoint();
				break;
			},
			AT_PHDR => {
				unsafe {
					let msg: &[u8] = b"at_phdr = ";
					print(msg.as_ptr(), 10);
				};
				print_unsigned(unsafe { entry.a_un.a_ptr } as usize);
				newline();
			},
			AT_PAGESZ => {
				unsafe {
					let msg: &[u8] = b"at_pagesz = ";
					print(msg.as_ptr(), 12);
				};
				print_unsigned(unsafe { entry.a_un.a_val } as usize);
				newline();
			},
			AT_BASE => {
				unsafe {
					let msg: &[u8] = b"at_base\n";
					print(msg.as_ptr(), 8);
				};
				at_base = Some(unsafe { entry.a_un.a_ptr } as *const Elf64_Ehdr);
			},
			AT_ENTRY => {
				unsafe {
					let msg: &[u8] = b"at_entry\n";
					print(msg.as_ptr(), 9);
				};
				at_entry = Some(unsafe { entry.a_un.a_ptr } as usize);
			},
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
	let (ld_so_ehdr, at_base): (Elf64_Ehdr, *const Elf64_Ehdr) = match at_base {
		Some(at_base) if at_base as usize == 0 => help(),
		Some(at_base) => (unsafe { *at_base }, at_base),
		None => gtfo(66), // EX_NOINPUT
	};
	let Some(at_entry): Option<usize> = at_entry else {
		gtfo(66); // EX_NOINPUT
	};

	let ld_so_phdrs: &'static [Elf64_Phdr] = unsafe {
		slice::from_raw_parts(
			at_base.byte_add(ld_so_ehdr.e_phoff as usize) as *const Elf64_Phdr,
			ld_so_ehdr.e_phnum as usize,
		)
	};
	let mut dynamic_section: Option<*const Elf64_Dyn> = None;
	for phdr in ld_so_phdrs {
		if phdr.p_type == PT_DYNAMIC {
			// https://stackoverflow.com/questions/52533193/how-to-understand-the-difference-between-offset-and-viraddr-in-program-headers-i
			dynamic_section =
				Some(unsafe { at_base.byte_add(phdr.p_vaddr as usize) } as *const Elf64_Dyn);
			break;
		};
	}
	let Some(dynamic_section): Option<*const Elf64_Dyn> = dynamic_section else {
		gtfo(65); // EX_DATAERR
	};
	let (rela, rel, relr): (
		&'static [Elf64_Rela],
		&'static [Elf64_Rel],
		&'static [Elf64_Relr],
	) = unsafe { get_relocations(dynamic_section, at_base as usize) };

	relocate(at_base as usize, rela, rel, relr);

	unsafe extern "C" {

		pub safe fn _Exit(status: i32) -> !;
	}

	_Exit(20);

	// core::process::resumable_breakpoint();
	// let Some(at_base): Option<usize> = at_base else {
	// 	gtfo(42);
	// };
	// print_unsigned(at_base);
	// TODO: Start program.
	gtfo(75);
}

fn relocate(base: usize, rela: &[Elf64_Rela], rel: &[Elf64_Rel], relr: &[Elf64_Relr]) {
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
				*dst = mem::transmute::<usize, unsafe extern "C" fn() -> usize>(base + addend)();
			},
			_ => gtfo(65), // EX_DATAERR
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

fn reloc_info(info: u64) -> (u32, u32) {
	(info as u32, (info >> 32) as u32)
}

unsafe fn get_relocations(
	mut dynamic_section: *const Elf64_Dyn,
	base: usize,
) -> (
	&'static [Elf64_Rela],
	&'static [Elf64_Rel],
	&'static [Elf64_Relr],
) {
	let mut rela: (Option<*const Elf64_Rela>, Option<usize>) = (None, None);
	#[cfg(not(target_arch = "x86_64"))]
	let mut rel: (Option<*const Elf64_Rel>, Option<usize>) = (None, None);
	let mut relr: (Option<*const Elf64_Relr>, Option<usize>) = (None, None);
	loop {
		let entry: Elf64_Dyn = unsafe { *dynamic_section };
		match entry.d_tag as usize {
			DT_NULL => break,
			DT_RELA => rela.0 = Some(unsafe { entry.d_un.d_ptr } as usize as *const Elf64_Rela),
			// FIXME:
			// Just past end of the length here is the IRELATIVE relocations.
			// They aren't being included in the length for some reason, although the program does end up running fine.
			// Investigate further.
			DT_RELASZ =>
				rela.1 = Some(unsafe { entry.d_un.d_val } as usize / size_of::<Elf64_Rela>()),
			#[cfg(not(target_arch = "x86_64"))]
			DT_REL => rel.0 = Some(unsafe { entry.d_un.d_ptr } as usize as *const Elf64_Rel),
			#[cfg(not(target_arch = "x86_64"))]
			DT_RELSZ => rel.1 = Some(unsafe { entry.d_un.d_val } as usize / size_of::<Elf64_Rel>()),
			DT_RELR => relr.0 = Some(unsafe { entry.d_un.d_ptr } as usize as *const Elf64_Relr),
			DT_RELRSZ =>
				relr.1 = Some(unsafe { entry.d_un.d_val } as usize / size_of::<Elf64_Relr>()),
			DT_TEXTREL => gtfo(70), // EX_SOFTWARE
			_ => (),
		};
		dynamic_section = unsafe { dynamic_section.add(1) };
	}
	macro_rules! to_array {
		($raw:expr $(,)?) => {{
			match $raw {
				(Some(ptr), Some(len)) => unsafe { slice::from_raw_parts(ptr.byte_add(base), len) },
				(None, None) => &[],
				_ => gtfo(65), // EX_DATAERR
			}
		}};
	}
	(
		to_array!(rela),
		// From the x86-64 System V ABI:
		// """
		// The AMD64 LP64 ABI architecture uses only `Elf64_Rela` relocation entries with
		// explicit addends. The `r_addend member` serves as the relocation addend.
		// """
		cfg_select! {
			target_arch = "x86_64" => &[],
			_ => to_array!(rel),
		},
		to_array!(relr),
	)
}

fn gtfo(num: i32) -> ! {
	unsafe {
		#[cfg(target_arch = "x86_64")]
		core::arch::asm!(
			"syscall",
			in("rax") 0x3C, // SYS_exit
			in("rdi") num,
			clobber_abi("C"),
			options(raw, noreturn),
		);
		#[cfg(target_arch = "aarch64")]
		core::arch::asm!(
			"svc #0",
			in("x8") 0x5D, // SYS_exit
			in("x0") num,
			clobber_abi("C"),
			options(raw, noreturn),
		);
		#[cfg(target_arch = "riscv64")]
		core::arch::asm!(
			"ecall",
			in("a7") 0x5D, // SYS_exit
			in("a0") num,
			clobber_abi("C"),
			options(raw, noreturn),
		);
		#[cfg(target_arch = "loongarch64")]
		core::arch::asm!(
			"syscall 0",
			in("$a7") 0x5D, // SYS_exit
			in("$a0") num,
			clobber_abi("C"),
			options(raw, noreturn),
		);
		#[cfg(target_arch = "s390x")]
		core::arch::asm!(
			"svc 0",
			in("r1") 0x1, // SYS_exit
			in("r2") num,
			clobber_abi("C"),
			options(raw, noreturn),
		);
	};
}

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
