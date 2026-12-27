#![no_std]
#![crate_name = "rmdir"]
#![crate_type = "cdylib"]
#![cfg_attr(target_arch = "x86_64", feature(likely_unlikely, ffi_const))]

use core::ffi::c_char;

#[cfg(any(target_arch = "x86_64", target_arch = "powerpc64"))]
include!("../rsinclude/syscall.rs");

unsafe extern "C" {

	pub fn unlinkat(dirfd: i32, path: *const c_char, flag: i32) -> i32;
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn rmdir(path: *const c_char) -> i32 {
	cfg_select! {
		// https://syscall.sh/x64/rmdir/
		target_arch = "x86_64" => syscall!(0x54, path) as i32,
		// https://syscall.sh/ppc64/rmdir/
		target_arch = "powerpc64" => syscall!(0x28, path) as i32,
		// https://syscall.sh/s390x/rmdir/
		target_arch = "s390x" => syscall!(0x28, path) as i32,
		_ => unsafe {
			const AT_FDCWD: i32 = -100;
			const AT_REMOVEDIR: i32 = 0x200;

			unlinkat(AT_FDCWD, path, AT_REMOVEDIR)
		},
	}
}
