#![no_std]
#![crate_name = "truncate"]
#![crate_type = "cdylib"]
#![feature(likely_unlikely, ffi_const)]

use core::ffi::c_char;

include!("../rsinclude/syscall.rs");

#[unsafe(no_mangle)]
pub unsafe extern "C" fn truncate(path: *const c_char, length: i64) -> i32 {
	syscall!(
		cfg_select! {
			// https://syscall.sh/x64/truncate/
			target_arch = "x86_64" => 0x4C,
			// https://syscall.sh/arm64/truncate/
			target_arch = "aarch64" => 0x2D,
			// https://syscall.sh/riscv64/truncate/
			target_arch = "riscv64" => 0x2D,
			// https://syscall.sh/ppc64/truncate/
			target_arch = "powerpc64" => 0x5C,
			// https://syscall.sh/loongarch64/truncate/
			target_arch = "loongarch64" => 0x2D,
			// https://syscall.sh/s390x/truncate/
			target_arch = "s390x" => 0x5C,
			_ => compile_error!(),
		},
		path,
		length,
	) as i32
}

#[unsafe(no_mangle)]
pub extern "C" fn ftruncate(fd: i32, length: i64) -> i32 {
	syscall!(
		cfg_select! {
			// https://syscall.sh/x64/ftruncate/
			target_arch = "x86_64" => 0x4D,
			// https://syscall.sh/arm64/ftruncate/
			target_arch = "aarch64" => 0x2E,
			// https://syscall.sh/riscv64/ftruncate/
			target_arch = "riscv64" => 0x2E,
			// https://syscall.sh/ppc64/ftruncate/
			target_arch = "powerpc64" => 0x5D,
			// https://syscall.sh/loongarch64/ftruncate/
			target_arch = "loongarch64" => 0x2E,
			// https://syscall.sh/s390x/ftruncate/
			target_arch = "s390x" => 0x5D,
			_ => compile_error!(),
		},
		fd,
		length,
	) as i32
}
