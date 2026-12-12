#![no_std]
#![crate_name = "errno"]
#![crate_type = "cdylib"]
#![feature(thread_local)]

include!("rsinclude/global_asm.rs");

#[thread_local]
static mut MAVITIX_ERRNO: i32 = 0;

#[unsafe(no_mangle)]
pub extern "C" fn __errno_location() -> *mut i32 {
	return &raw mut MAVITIX_ERRNO;
}

symbol_alias!(__errno_location, "__llvm_libc_errno");
symbol_alias!(__errno_location, "__errno");
symbol_alias!(__errno_location, "__error");
