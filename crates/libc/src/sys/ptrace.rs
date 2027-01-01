#![no_std]
#![crate_name = "ptrace"]
#![crate_type = "cdylib"]
#![feature(likely_unlikely, ffi_const)]

use core::ffi::c_void;

include!("../rsinclude/syscall.rs");

#[unsafe(no_mangle)]
pub unsafe extern "C" fn ptrace(op: i32, pid: i32, addr: *mut c_void, data: *mut c_void) -> i64 {
	syscall!(
		cfg_select! {
			// https://syscall.sh/x64/ptrace/
			target_arch = "x86_64" => 0x65,
			// https://syscall.sh/arm64/ptrace/
			target_arch = "aarch64" => 0x75,
			// https://syscall.sh/riscv64/ptrace/
			target_arch = "riscv64" => 0x75,
			// https://syscall.sh/ppc64/ptrace/
			target_arch = "powerpc64" => 0x1A,
			// https://syscall.sh/loongarch64/ptrace/
			target_arch = "loongarch64" => 0x75,
			// https://syscall.sh/s390x/ptrace/
			target_arch = "s390x" => 0x1A,
			_ => compile_error!(),
		},
		op as i64,
		pid as i64,
		addr,
		data,
	)
}
