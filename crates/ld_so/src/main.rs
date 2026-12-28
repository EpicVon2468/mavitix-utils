#![no_std]
#![no_main]

use core::{arch::global_asm, ffi::c_void};
use libc::{AT_BASE, AT_NULL};

#[repr(C)]
#[derive(Copy, Clone)]
pub struct auxv_t {
	pub a_type: u64,
	pub a_un: a_un_t,
}

#[repr(C)]
#[derive(Copy, Clone)]
pub union a_un_t {
	pub a_val: u64,
	pub a_ptr: *mut c_void,
	pub a_fnc: *mut unsafe extern "C" fn(),
}

#[panic_handler]
fn go_fuck_yourself_rustc(_: &core::panic::PanicInfo) -> ! {
	unsafe { core::hint::unreachable_unchecked() };
}

cfg_select! {
	target_arch = "x86_64" => {
		global_asm! {
			".global _start",
			".type _start, @function",
			"_start:",
			".cfi_startproc",
			"endbr64",
			"xor rbp, rbp",
			"mov rdi, [rsp]",
			"mov rsi, rsp",
			"add rsi, 0x8",
			"and rsp, -16",
			"call {}",
			"ud2",
			".cfi_endproc",
			sym main,
		}
	},
	_ => compile_error! {},
}

pub unsafe extern "C" fn main(argc: i32, ubp_av: *const *const u8) {
	let mut arg: *const u8 = unsafe { *ubp_av };
	while unsafe { *arg } != 0 {
		unsafe {
			core::arch::asm!(
				"syscall",
				in("rax") 0x1, // SYS_write
				in("rdi") 2, // STDERR_FILENO
				in("rsi") arg,
				in("rdx") 1,
				options(raw),
			);
		};
		arg = unsafe { arg.add(1) };
	}
	unsafe {
		core::arch::asm!(
			"syscall",
			in("rax") 0x1, // SYS_write
			in("rdi") 2, // STDERR_FILENO
			in("rsi") c"\n".as_ptr(),
			in("rdx") 1,
			options(raw),
		);
	};
	let envp: *const *const u8 = unsafe { ubp_av.add(argc as usize + 1) };
	let mut size: usize = 0;
	while !unsafe { *envp.add(size) }.is_null() {
		size += 1;
	}
	let auxv: *const auxv_t = unsafe { envp.add(size + 1) } as *const auxv_t;
	size = 0;
	let mut at_base: Option<usize> = None;
	loop {
		let entry: auxv_t = unsafe { *auxv.add(size) };
		match entry.a_type {
			AT_BASE => at_base = Some(unsafe { entry.a_un.a_val as usize }),
			AT_NULL => break,
			_ => (),
		};
		size += 1;
	}
	let Some(at_base): Option<usize> = at_base else {
		unsafe {
			core::arch::asm!(
				"syscall",
				in("rax") 0x3C,
				in("rdi") 42,
				options(raw, noreturn),
			);
		};
	};
	unsafe {
		core::arch::asm!(
			"syscall",
			in("rax") 0x3C,
			in("rdi") at_base,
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
