#![no_std]
#![crate_name = "sync"]
#![crate_type = "cdylib"]
#![feature(likely_unlikely, ffi_const)]

include!("../rsinclude/syscall.rs");

#[unsafe(no_mangle)]
pub extern "C" fn sync() {
	syscall_nofail!(cfg_select! {
		// https://syscall.sh/x64/sync/
		target_arch = "x86_64" => 0xA2,
		// https://syscall.sh/arm64/sync/
		target_arch = "aarch64" => 0x51,
		// https://syscall.sh/riscv64/sync/
		target_arch = "riscv64" => 0x51,
		// https://syscall.sh/ppc64/sync/
		target_arch = "powerpc64" => 0x24,
		// https://syscall.sh/loongarch64/sync/
		target_arch = "loongarch64" => 0x51,
		// https://syscall.sh/s390x/sync/
		target_arch = "s390x" => 0x24,
		_ => compile_error!(),
	});
}

#[unsafe(no_mangle)]
pub extern "C" fn syncfs(fd: i32) -> i32 {
	syscall!(
		cfg_select! {
			// https://syscall.sh/x64/syncfs/
			target_arch = "x86_64" => 0x132,
			// https://syscall.sh/arm64/syncfs/
			target_arch = "aarch64" => 0x10B,
			// https://syscall.sh/riscv64/syncfs/
			target_arch = "riscv64" => 0x10B,
			// https://syscall.sh/ppc64/syncfs/
			target_arch = "powerpc64" => 0x15C,
			// https://syscall.sh/loongarch64/syncfs/
			target_arch = "loongarch64" => 0x10B,
			// https://syscall.sh/s390x/syncfs/
			target_arch = "s390x" => 0x152,
			_ => compile_error!(),
		},
		fd,
	) as i32
}
