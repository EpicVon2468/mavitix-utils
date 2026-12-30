#![no_std]
#![no_main]
#![feature(breakpoint, abort_immediate)]

use core::{arch::global_asm, ffi::c_void};
use libc::{AT_BASE, AT_NULL, AT_PAGESZ};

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

#[panic_handler]
fn go_fuck_yourself_rustc(_: &core::panic::PanicInfo) -> ! {
	gtfo(5);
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
	let mut at_base: Option<usize> = None;
	loop {
		print_unsigned(auxv as usize);
		newline();
		let entry: Elf64_auxv_t = unsafe { *auxv };
		match entry.a_type {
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
				at_base = Some(unsafe { entry.a_un.a_val as usize })
			},
			AT_NULL => {
				unsafe {
					let msg: &[u8] = b"at_null\n";
					print(msg.as_ptr(), 8);
				};
				// core::process::resumable_breakpoint();
				break;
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
	// core::process::resumable_breakpoint();
	// let Some(at_base): Option<usize> = at_base else {
	// 	gtfo(42);
	// };
	// print_unsigned(at_base);
	gtfo(0);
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

// pub fn help() -> ! {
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
// exit(0);
// }
