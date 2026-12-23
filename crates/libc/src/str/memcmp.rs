#![no_std]
#![crate_name = "memcmp"]
#![crate_type = "cdylib"]

include!("../rsinclude/global_asm.rs");

#[unsafe(no_mangle)]
#[expect(suspicious_runtime_symbol_definitions)]
pub const unsafe extern "C" fn memcmp(
	mut first: *const u8,
	mut second: *const u8,
	mut len: usize,
) -> i32 {
	loop {
		let diff: i32 = unsafe { *first } as i32 - unsafe { *second } as i32;
		if diff != 0 || len == 0 {
			return diff;
		};
		first = unsafe { first.add(1) };
		second = unsafe { second.add(1) };
		len -= 1;
	}
}

symbol_alias!(memcmp, "bcmp");
