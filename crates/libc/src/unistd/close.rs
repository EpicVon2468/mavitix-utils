#![no_std]
#![crate_name = "close"]
#![crate_type = "cdylib"]
#![feature(likely_unlikely, ffi_const)]

include!("../rsinclude/syscall.rs");

#[unsafe(no_mangle)]
pub extern "C" fn close(fd: i32) -> i32 {
	syscall!(
		cfg_select! {
			// https://syscall.sh/x64/close/
			target_arch = "x86_64" => 0x3,
			// https://syscall.sh/arm64/close/
			target_arch = "aarch64" => 0x39,
			// https://syscall.sh/riscv64/close/
			target_arch = "riscv64" => 0x39,
			// https://syscall.sh/ppc64/close/
			target_arch = "powerpc64" => 0x6,
			// https://syscall.sh/loongarch64/close/
			target_arch = "loongarch64" => 0x39,
			// https://syscall.sh/s390x/close/
			target_arch = "s390x" => 0x6,
			_ => compile_error!(),
		},
		fd,
	) as i32
}
