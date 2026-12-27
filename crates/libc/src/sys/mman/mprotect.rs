#![no_std]
#![crate_name = "mprotect"]
#![crate_type = "cdylib"]
#![feature(likely_unlikely, ffi_const)]

use core::ffi::c_void;

include!("../../rsinclude/syscall.rs");

#[unsafe(no_mangle)]
pub unsafe extern "C" fn mprotect(addr: *mut c_void, len: usize, prot: i32) -> i32 {
	syscall!(
		cfg_select! {
			// https://syscall.sh/x64/mprotect/
			target_arch = "x86_64" => 0xA,
			// https://syscall.sh/arm64/mprotect/
			target_arch = "aarch64" => 0xE2,
			// https://syscall.sh/riscv64/mprotect/
			target_arch = "riscv64" => 0xE2,
			// https://syscall.sh/ppc64/mprotect/
			target_arch = "powerpc64" => 0x7D,
			// https://syscall.sh/loongarch64/mprotect/
			target_arch = "loongarch64" => 0xE2,
			// https://syscall.sh/s390x/mprotect/
			target_arch = "s390x" => 0x7D,
			_ => compile_error!(),
		},
		addr,
		len,
		prot as u64,
	) as i32
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn pkey_mprotect(addr: *mut c_void, len: usize, prot: i32, pkey: i32) -> i32 {
	if pkey == -1 {
		return unsafe { mprotect(addr, len, prot) };
	};
	syscall!(
		cfg_select! {
			// https://syscall.sh/x64/pkey_mprotect/
			target_arch = "x86_64" => 0x149,
			// https://syscall.sh/arm64/pkey_mprotect/
			target_arch = "aarch64" => 0x120,
			// https://syscall.sh/riscv64/pkey_mprotect/
			target_arch = "riscv64" => 0x120,
			// https://syscall.sh/ppc64/pkey_mprotect/
			target_arch = "powerpc64" => 0x182,
			// https://syscall.sh/loongarch64/pkey_mprotect/
			target_arch = "loongarch64" => 0x120,
			// https://syscall.sh/s390x/pkey_mprotect/
			target_arch = "s390x" => 0x180,
			_ => compile_error!(),
		},
		addr,
		len,
		prot as u64,
		pkey,
	) as i32
}
