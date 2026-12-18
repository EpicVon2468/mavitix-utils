#![no_std]
#![crate_name = "memmove"]
#![crate_type = "cdylib"]
#![expect(suspicious_runtime_symbol_definitions)]

unsafe extern "C" {

	pub fn memcpy(dst: *mut u8, src: *const u8, len: usize) -> *mut u8;
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn memmove(dst: *mut u8, src: *const u8, len: usize) -> *mut u8 {
	if src as usize <= dst as usize {
		return unsafe { memcpy(dst, src, len) };
	};
	let mut offset: usize = 0;
	while offset < len {
		unsafe { *(dst.add(offset)) = *(src.add(offset)) };
		offset += 1;
	}
	dst
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn bcopy(src: *const u8, dst: *mut u8, len: usize) {
	unsafe { memmove(dst, src, len) };
}
