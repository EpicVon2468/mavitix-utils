#![no_std]
#![crate_name = "fopen"]
#![crate_type = "cdylib"]
#![feature(ffi_const)]

use core::{
	ffi::{c_char, c_void},
	mem::size_of,
};

#[path = "../rsinclude/errno.rs"]
pub mod errno;
#[path = "../rsinclude/file.rs"]
pub mod file;

pub const O_RDONLY: i32 = 0b00;
pub const O_WRONLY: i32 = 0b01;
pub const O_RDWR: i32 = 0b10;
pub const O_CREAT: i32 = 0x40;
pub const O_TRUNC: i32 = 0x200;
pub const O_APPEND: i32 = 0x400;

pub const F_GETFL: i32 = 3;
pub const F_SETFL: i32 = 4;

unsafe extern "C" {

	pub safe fn malloc(size: usize) -> *mut c_void;

	pub fn memset(dst: *mut c_void, value: i32, len: usize) -> *mut c_void;

	pub fn open(path: *const c_char, flags: i32, ...) -> i32;

	pub fn fcntl(fd: i32, op: i32, ...) -> i32;
}

unsafe fn __mavitix_mode2flags(mut mode: *const c_char) -> Option<i32> {
	let mut flags: i32 = match unsafe { *mode } as u8 {
		b'r' => O_RDONLY,
		b'w' => O_WRONLY | O_CREAT | O_TRUNC,
		b'a' => O_WRONLY | O_CREAT | O_APPEND,
		_ => return None,
	};
	mode = unsafe { mode.add(1) };
	if unsafe { *mode } as u8 == b'b' {
		mode = unsafe { mode.add(1) };
	};
	match unsafe { *mode } as u8 {
		// Not sure whether removing `O_WRONLY` is strictly necessary, better safe than sorry.
		b'+' => flags = (flags | O_RDWR) ^ O_WRONLY,
		0 => return Some(flags),
		_ => return None,
	};
	mode = unsafe { mode.add(1) };
	if unsafe { *mode } as u8 == b'b' {
		mode = unsafe { mode.add(1) };
	};
	if unsafe { *mode } as u8 == 0 {
		return Some(flags);
	};
	return None;
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn fopen(path: *const c_char, mode: *const c_char) -> *mut file::FILE {
	let Some(flags): Option<i32> = (unsafe { __mavitix_mode2flags(mode) }) else {
		unsafe {
			use errno::__errno_location;

			*__errno_location() = errno::EINVAL;
		};
		return core::ptr::null_mut();
	};
	let fd: i32 = unsafe { open(path, flags, 0o666) };
	if fd == -1 {
		return core::ptr::null_mut();
	};
	unsafe { __mavitix_fdopen_unchecked(fd) }
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn fdopen(fd: i32, mode: *const c_char) -> *mut file::FILE {
	let Some(flags): Option<i32> = (unsafe { __mavitix_mode2flags(mode) }) else {
		unsafe {
			use errno::__errno_location;

			*__errno_location() = errno::EINVAL;
		};
		return core::ptr::null_mut();
	};
	if flags & O_APPEND != 0
		&& let oldflags = unsafe { fcntl(fd, F_GETFL) }
		&& oldflags & O_APPEND == 0
		&& unsafe { fcntl(fd, F_SETFL, oldflags | O_APPEND) } == -1
	{
		return core::ptr::null_mut();
	};
	unsafe { __mavitix_fdopen_unchecked(fd) }
}

unsafe fn __mavitix_fdopen_unchecked(fd: i32) -> *mut file::FILE {
	let dst: *mut file::FILE = malloc(size_of::<file::FILE>()) as *mut file::FILE;
	if dst.is_null() {
		// SANITY(unusual):
		// Explicitly set `ENOMEM`, in case the allocator isn't POSIX compliant.
		unsafe {
			use errno::__errno_location;

			*__errno_location() = errno::ENOMEM;
		};
		return core::ptr::null_mut();
	};
	unsafe { memset(dst as *mut c_void, 0, size_of::<file::FILE>()) };
	unsafe { (*dst).fd = fd };
	return dst;
}
