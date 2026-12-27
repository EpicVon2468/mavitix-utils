#![no_std]
#![crate_name = "prctl"]
#![crate_type = "cdylib"]
#![feature(likely_unlikely, ffi_const)]

use core::ffi::VaList;

include!("../rsinclude/syscall.rs");

#[unsafe(no_mangle)]
pub unsafe extern "C" fn prctl(op: i32, args: ...) -> i32 {
	unsafe { __mavitix_prctl(op, args) }
}

pub unsafe fn __mavitix_prctl(op: i32, mut args: VaList<'_>) -> i32 {
	let arg2: u64 = unsafe { args.next_arg() };
	let arg3: u64 = unsafe { args.next_arg() };
	let arg4: u64 = unsafe { args.next_arg() };
	let arg5: u64 = unsafe { args.next_arg() };
	drop(args);
	syscall!(
		cfg_select! {
			// https://syscall.sh/x64/prctl/
			target_arch = "x86_64" => 0x9D,
			// https://syscall.sh/arm64/prctl/
			target_arch = "aarch64" => 0xA7,
			// https://syscall.sh/riscv64/prctl/
			target_arch = "riscv64" => 0xA7,
			// https://syscall.sh/ppc64/prctl/
			target_arch = "powerpc64" => 0xAB,
			// https://syscall.sh/loongarch64/prctl/
			target_arch = "loongarch64" => 0xA7,
			// https://syscall.sh/s390x/prctl/
			target_arch = "s390x" => 0xAC,
			_ => compile_error!(),
		},
		op,
		arg2,
		arg3,
		arg4,
		arg5,
	) as i32
}
