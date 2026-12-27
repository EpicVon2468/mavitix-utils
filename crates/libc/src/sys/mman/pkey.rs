#![no_std]
#![crate_name = "pkey"]
#![crate_type = "cdylib"]
#![feature(likely_unlikely, ffi_const)]

include!("../../rsinclude/syscall.rs");

#[unsafe(no_mangle)]
pub extern "C" fn pkey_alloc(flags: u32, access_rights: u32) -> i32 {
	syscall!(
		cfg_select! {
			// https://syscall.sh/x64/pkey_alloc/
			target_arch = "x86_64" => 0x14A,
			// https://syscall.sh/arm64/pkey_alloc/
			target_arch = "aarch64" => 0x121,
			// https://syscall.sh/riscv64/pkey_alloc/
			target_arch = "riscv64" => 0x121,
			// https://syscall.sh/ppc64/pkey_alloc/
			target_arch = "powerpc64" => 0x180,
			// https://syscall.sh/loongarch64/pkey_alloc/
			target_arch = "loongarch64" => 0x121,
			// https://syscall.sh/s390x/pkey_alloc/
			target_arch = "s390x" => 0x181,
			_ => compile_error!(),
		},
		flags as u64,
		access_rights as u64,
	) as i32
}

#[unsafe(no_mangle)]
pub extern "C" fn pkey_free(pkey: i32) -> i32 {
	syscall!(
		cfg_select! {
			// https://syscall.sh/x64/pkey_free/
			target_arch = "x86_64" => 0x14B,
			// https://syscall.sh/arm64/pkey_free/
			target_arch = "aarch64" => 0x122,
			// https://syscall.sh/riscv64/pkey_free/
			target_arch = "riscv64" => 0x122,
			// https://syscall.sh/ppc64/pkey_free/
			target_arch = "powerpc64" => 0x181,
			// https://syscall.sh/loongarch64/pkey_free/
			target_arch = "loongarch64" => 0x122,
			// https://syscall.sh/s390x/pkey_free/
			target_arch = "s390x" => 0x182,
			_ => compile_error!(),
		},
		pkey,
	) as i32
}
