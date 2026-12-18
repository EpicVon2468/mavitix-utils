#![no_std]
#![crate_name = "memfrob"]
#![crate_type = "cdylib"]

#[unsafe(no_mangle)]
pub const unsafe extern "C" fn memfrob(dst: *mut u8, mut len: usize) -> *mut u8 {
	loop {
		if len == 0 {
			return dst;
		};
		len -= 1;
		unsafe { *(dst.add(len)) ^= 42 };
	}
}
