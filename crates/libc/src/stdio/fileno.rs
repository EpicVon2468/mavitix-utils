#![no_std]
#![crate_name = "fileno"]
#![crate_type = "cdylib"]
#![feature(ffi_const)]

#[path = "../rsinclude/errno.rs"]
pub mod errno;
#[path = "../rsinclude/file.rs"]
pub mod file;

#[unsafe(no_mangle)]
pub unsafe extern "C" fn fileno(stream: *const file::FILE) -> i32 {
	let fd: i32 = unsafe { *stream }.fd;
	if fd == -1 {
		unsafe {
			use errno::__errno_location;

			*__errno_location() = errno::EBADF;
		};
	};
	return fd;
}
