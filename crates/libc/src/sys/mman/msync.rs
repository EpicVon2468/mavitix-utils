#![no_std]
#![crate_name = "msync"]
#![crate_type = "cdylib"]
#![feature(likely_unlikely, ffi_const)]

use core::ffi::c_void;

include!("../../rsinclude/syscall.rs");

#[unsafe(no_mangle)]
pub unsafe extern "C" fn msync(addr: *mut c_void, len: usize, flags: i32) -> i32 {
	syscall!(
		cfg_select! {
			// https://syscall.sh/x64/msync/
			target_arch = "x86_64" => 0x1A,
			// https://syscall.sh/arm64/msync/
			target_arch = "aarch64" => 0xE3,
			// https://syscall.sh/riscv64/msync/
			target_arch = "riscv64" => 0xE3,
			// https://syscall.sh/ppc64/msync/
			target_arch = "powerpc64" => 0x90,
			// https://syscall.sh/loongarch64/msync/
			target_arch = "loongarch64" => 0xE3,
			// https://syscall.sh/s390x/msync/
			target_arch = "s390x" => 0x90,
			_ => compile_error!(),
		},
		addr,
		len,
		flags,
	) as i32
}
