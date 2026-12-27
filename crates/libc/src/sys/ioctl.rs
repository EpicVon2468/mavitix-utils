#![no_std]
#![crate_name = "ioctl"]
#![crate_type = "cdylib"]
#![feature(likely_unlikely, ffi_const)]

use core::ffi::{VaList, c_void};

include!("../rsinclude/syscall.rs");

#[unsafe(no_mangle)]
pub unsafe extern "C" fn ioctl(fd: i32, op: i32, args: ...) -> i32 {
	unsafe { __mavitix_ioctl(fd, op, args) }
}

pub unsafe fn __mavitix_ioctl(fd: i32, op: i32, mut args: VaList<'_>) -> i32 {
	let ptr: *mut c_void = unsafe { args.next_arg() };
	drop(args);
	syscall!(
		cfg_select! {
			// https://syscall.sh/x64/ioctl/
			target_arch = "x86_64" => 0x10,
			// https://syscall.sh/arm64/ioctl/
			target_arch = "aarch64" => 0x1D,
			// https://syscall.sh/riscv64/ioctl/
			target_arch = "riscv64" => 0x1D,
			// https://syscall.sh/ppc64/ioctl/
			target_arch = "powerpc64" => 0x36,
			// https://syscall.sh/loongarch64/ioctl/
			target_arch = "loongarch64" => 0x1D,
			// https://syscall.sh/s390x/ioctl/
			target_arch = "s390x" => 0x36,
			_ => compile_error!(),
		},
		fd,
		op,
		ptr,
	) as i32
}
