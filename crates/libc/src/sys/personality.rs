#![no_std]
#![crate_name = "personality"]
#![crate_type = "cdylib"]
#![feature(likely_unlikely, ffi_const)]

include!("../rsinclude/syscall.rs");

#[path = "../rsinclude/errno.rs"]
pub mod errno;

pub const ADDR_NO_RANDOMISE: u64 = 0x0040000;

#[unsafe(no_mangle)]
pub extern "C" fn personality(persona: u64) -> i32 {
	if persona != 0xFFFFFFFF && (persona & ADDR_NO_RANDOMISE) == ADDR_NO_RANDOMISE {
		unsafe {
			use errno::__errno_location;

			*__errno_location() = errno::EINVAL;
		};
		return -1;
	};
	syscall!(
		cfg_select! {
			// https://syscall.sh/x64/personality/
			target_arch = "x86_64" => 0x87,
			// https://syscall.sh/arm64/personality/
			target_arch = "aarch64" => 0x5C,
			// https://syscall.sh/riscv64/personality/
			target_arch = "riscv64" => 0x5C,
			// https://syscall.sh/ppc64/personality/
			target_arch = "powerpc64" => 0x88,
			// https://syscall.sh/loongarch64/personality/
			target_arch = "loongarch64" => 0x5C,
			// https://syscall.sh/s390x/personality/
			target_arch = "s390x" => 0x88,
			_ => compile_error!(),
		},
		persona,
	) as i32
}
