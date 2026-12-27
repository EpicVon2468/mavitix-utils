#![no_std]
#![crate_name = "flock"]
#![crate_type = "cdylib"]
#![feature(likely_unlikely, ffi_const)]

include!("../rsinclude/syscall.rs");

#[unsafe(no_mangle)]
pub unsafe extern "C" fn flock(fd: i32, operation: i32) -> i32 {
	syscall!(
		cfg_select! {
			// https://syscall.sh/x64/flock/
			target_arch = "x86_64" => 0x49,
			// https://syscall.sh/arm64/flock/
			target_arch = "aarch64" => 0x20,
			// https://syscall.sh/riscv64/flock/
			target_arch = "riscv64" => 0x20,
			// https://syscall.sh/ppc64/flock/
			target_arch = "powerpc64" => 0x8F,
			// https://syscall.sh/loongarch64/flock/
			target_arch = "loongarch64" => 0x20,
			// https://syscall.sh/s390x/flock/
			target_arch = "s390x" => 0x8F,
			_ => compile_error!(),
		},
		fd,
		operation,
	) as i32
}
