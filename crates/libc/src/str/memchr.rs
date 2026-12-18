#![no_std]
#![crate_name = "memchr"]
#![crate_type = "cdylib"]

#[unsafe(no_mangle)]
pub const unsafe extern "C" fn memchr(src: *const u8, value: i32, len: usize) -> *mut u8 {
	let mut offset: usize = 0;
	while offset < len {
		if unsafe { *(src.add(offset)) } == value as u8 {
			return unsafe { src.add(offset) } as *mut u8;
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
		if unsafe { *(src.add(len)) } == value as u8 {
			return unsafe { src.add(len) } as *mut u8;
		};
	}
}
