#![no_std]
#![crate_name = "unlink"]
#![crate_type = "cdylib"]
#![feature(likely_unlikely, ffi_const)]

use core::ffi::c_char;

include!("../rsinclude/syscall.rs");

#[unsafe(no_mangle)]
pub unsafe extern "C" fn unlink(path: *const c_char) -> i32 {
	cfg_select! {
		// https://syscall.sh/x64/unlink/
		target_arch = "x86_64" => syscall!(0x57, path) as i32,
		// https://syscall.sh/ppc64/unlink/
		target_arch = "powerpc64" => syscall!(0xA, path) as i32,
		// https://syscall.sh/s390x/unlink/
		target_arch = "s390x" => syscall!(0xA, path) as i32,
		_ => unsafe {
			const AT_FDCWD: i32 = -100;

			unlinkat(AT_FDCWD, path, 0)
		},
	}
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn unlinkat(dirfd: i32, path: *const c_char, flags: i32) -> i32 {
	syscall!(
		cfg_select! {
			// https://syscall.sh/x64/unlinkat/
			target_arch = "x86_64" => 0x107,
			// https://syscall.sh/arm64/unlinkat/
			target_arch = "aarch64" => 0x23,
			// https://syscall.sh/riscv64/unlinkat/
			target_arch = "riscv64" => 0x23,
			// https://syscall.sh/ppc64/unlinkat/
			target_arch = "powerpc64" => 0x124,
			// https://syscall.sh/loongarch64/unlinkat/
			target_arch = "loongarch64" => 0x23,
			// https://syscall.sh/s390x/unlinkat/
			target_arch = "s390x" => 0x126,
			_ => compile_error!(),
		},
		dirfd,
		path,
		flags,
	) as i32
}
