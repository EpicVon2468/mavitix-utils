#![no_std]
#![crate_name = "pathconf"]
#![crate_type = "cdylib"]
#![feature(const_trait_impl, derive_const, const_default, ffi_const)]

include!("../rsinclude/global_asm.rs");

#[path = "../rsinclude/errno.rs"]
pub mod errno;

use core::{cmp::min, ffi::c_char};

unsafe extern "C" {

	pub fn statvfs(path: *const c_char, buf: *mut statvfs) -> i32;

	pub fn fstatvfs(fd: i32, buf: *mut statvfs) -> i32;
}

#[expect(non_camel_case_types)]
pub type fsblkcnt_t = u64;
#[expect(non_camel_case_types)]
pub type fsfilcnt_t = u64;

#[repr(C)]
#[derive_const(Default)]
pub struct statvfs {
	f_bsize: u64,
	f_frsize: u64,
	f_blocks: fsblkcnt_t,
	f_bfree: fsblkcnt_t,
	f_bavail: fsblkcnt_t,
	f_files: fsfilcnt_t,
	f_ffree: fsfilcnt_t,
	f_favail: fsfilcnt_t,
	f_fsid: u64,
	f_flag: u64,
	f_namemax: u64,
}

pub const PC_LINK_MAX: i32 = 0;
pub const PC_MAX_CANON: i32 = 1;
pub const PC_MAX_INPUT: i32 = 2;
pub const PC_NAME_MAX: i32 = 3;
pub const PC_PATH_MAX: i32 = 4;
pub const PC_PIPE_BUF: i32 = 5;
pub const PC_CHOWN_RESTRICTED: i32 = 6;
pub const PC_NO_TRUNC: i32 = 7;
pub const PC_VDISABLE: i32 = 8;
pub const PC_SYNC_IO: i32 = 9;
pub const PC_ASYNC_IO: i32 = 10;
pub const PC_PRIO_IO: i32 = 11;
pub const PC_SOCK_MAXBUF: i32 = 12;
pub const PC_FILESIZEBITS: i32 = 13;
pub const PC_REC_INCR_XFER_SIZE: i32 = 14;
pub const PC_REC_MAX_XFER_SIZE: i32 = 15;
pub const PC_REC_MIN_XFER_SIZE: i32 = 16;
pub const PC_REC_XFER_ALIGN: i32 = 17;
pub const PC_ALLOC_SIZE_MIN: i32 = 18;
pub const PC_SYMLINK_MAX: i32 = 19;
pub const PC_2_SYMLINKS: i32 = 20;

fn pathconf_common(name: i32) -> i64 {
	return match name {
		/* See: `_POSIX_MAX_CANON` */
		PC_MAX_CANON => 255,
		/* See: `_POSIX_MAX_INPUT` */
		PC_MAX_INPUT => 255,
		// https://en.wikipedia.org/wiki/Comparison_of_file_systems#Limits
		// Can't directly use `NAME_MAX` since there's no way to easily query it from the headers in Rust.
		PC_NAME_MAX => 255,
		PC_PATH_MAX => 4096,
		// From `pipe(7)`: "On Linux, `PIPE_BUF` is 4096 bytes."
		PC_PIPE_BUF => 4096,
		/* See: `_POSIX_CHOWN_RESTRICTED` */
		PC_CHOWN_RESTRICTED => 0,
		/* See: `_POSIX_NO_TRUNC` */
		PC_NO_TRUNC => 1,
		/* See: `_POSIX_VDISABLE` */
		PC_VDISABLE => 0,
		/* No restrictions */
		PC_SOCK_MAXBUF => -1,
		/* See `FILESIZEBITS` */
		PC_FILESIZEBITS => 32,
		/* No restrictions */
		PC_SYMLINK_MAX => -1,
		/* See: `_POSIX2_SYMLINKS` */
		PC_2_SYMLINKS => 1,
		_ => {
			unsafe {
				use errno::__errno_location;

				*__errno_location() = errno::EINVAL;
			};
			-1
		},
	};
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn fpathconf(fd: i32, name: i32) -> i64 {
	if fd < 0 {
		unsafe {
			use errno::__errno_location;

			*__errno_location() = errno::EBADF;
		};
		return -1;
	};
	return match name {
		PC_NAME_MAX => {
			let mut dst: statvfs = const { Default::default() };
			if unsafe { fstatvfs(fd, &raw mut dst) } == -1 {
				return -1;
			};
			// Clamp value into i64 range.
			return min(dst.f_namemax, i64::MAX as u64) as i64;
		},
		_ => pathconf_common(name),
	};
}

symbol_alias!(fpathconf, "__fpathconf");

#[unsafe(no_mangle)]
pub unsafe extern "C" fn pathconf(path: *const c_char, name: i32) -> i64 {
	if path.is_null() {
		unsafe {
			use errno::__errno_location;

			*__errno_location() = errno::EINVAL;
		};
		return -1;
	};
	// SAFETY: Callers ensure `path` is a well-formed C string.
	if unsafe { *path } == 0 {
		unsafe {
			use errno::__errno_location;

			*__errno_location() = errno::ENOENT;
		};
		return -1;
	};
	return match name {
		PC_NAME_MAX => {
			let mut dst: statvfs = const { Default::default() };
			if unsafe { statvfs(path, &raw mut dst) } == -1 {
				return -1;
			};
			// Clamp value into i64 range.
			return min(dst.f_namemax, i64::MAX as u64) as i64;
		},
		_ => pathconf_common(name),
	};
}

symbol_alias!(pathconf, "__pathconf");
