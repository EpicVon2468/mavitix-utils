#![no_std]
#![crate_name = "strcmp"]
#![crate_type = "cdylib"]

use core::ffi::c_char;

#[unsafe(no_mangle)]
pub const unsafe extern "C" fn strcmp(mut first: *const c_char, mut second: *const c_char) -> i32 {
	loop {
		let diff: i32 = unsafe { *first } as i32 - unsafe { *second } as i32;
		if diff != 0 || unsafe { *first } == 0 {
			return diff;
		};
		first = unsafe { first.add(1) };
		second = unsafe { second.add(1) };
	}
}

#[unsafe(no_mangle)]
pub const unsafe extern "C" fn strncmp(
	mut first: *const c_char,
	mut second: *const c_char,
	mut len: usize,
) -> i32 {
	loop {
		let diff: i32 = unsafe { *first } as i32 - unsafe { *second } as i32;
		if diff != 0 || len == 0 || unsafe { *first } == 0 {
			return diff;
		};
		first = unsafe { first.add(1) };
		second = unsafe { second.add(1) };
		len -= 1;
	}
}
