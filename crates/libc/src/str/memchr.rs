#![no_std]
#![crate_name = "memchr"]
#![crate_type = "cdylib"]

#[unsafe(no_mangle)]
pub const unsafe extern "C" fn memchr(src: *const u8, value: i32, len: usize) -> *mut u8 {
	let mut offset: usize = 0;
	while offset < len {
		let current: *const u8 = unsafe { src.add(offset) };
		if unsafe { *current } == value as u8 {
			return current as *mut u8;
		};
		offset += 1;
	}
	return core::ptr::null_mut();
}

#[unsafe(no_mangle)]
pub const unsafe extern "C" fn memrchr(src: *const u8, value: i32, mut len: usize) -> *mut u8 {
	loop {
		if len == 0 {
			return core::ptr::null_mut();
		};
		len -= 1;
		let current: *const u8 = unsafe { src.add(len) };
		if unsafe { *current } == value as u8 {
			return current as *mut u8;
		};
	}
}
