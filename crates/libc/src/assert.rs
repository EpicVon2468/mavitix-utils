#![no_std]
#![crate_name = "assert"]
#![crate_type = "cdylib"]
#![feature(extern_types)]

use core::ffi::c_char;

unsafe extern "C" {

	pub type FILE;

	pub static stderr: *mut FILE;

	pub fn fprintf(stream: *mut FILE, fmt: *const c_char, ...) -> i32;

	pub safe fn abort() -> !;
}

// Pretend to be glibc with the function prototype.
#[cold]
#[unsafe(no_mangle)]
pub unsafe extern "C" fn __assert_fail(
	condition: *const c_char,
	file: *const c_char,
	line: u32,
	function: *const c_char,
) -> ! {
	unsafe {
		fprintf(
			stderr,
			c"Assertion failed: '%s', function '%s', file '%s', line '%u'\n".as_ptr(),
			condition,
			function,
			file,
			line,
		);
	};
	abort();
}
