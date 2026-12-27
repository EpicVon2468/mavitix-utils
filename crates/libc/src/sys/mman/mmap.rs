#![no_std]
#![crate_name = "mmap"]
#![crate_type = "cdylib"]
#![feature(likely_unlikely, ffi_const)]

use core::ffi::c_void;

include!("../../rsinclude/syscall.rs");
include!("../../rsinclude/global_asm.rs");

#[unsafe(no_mangle)]
pub unsafe extern "C" fn mmap(
	addr: *mut c_void,
	len: usize,
	prot: i32,
	flags: i32,
	fd: i32,
	off: i64,
) -> *mut c_void {
	syscall!(
		cfg_select! {
			// https://syscall.sh/x64/mmap/
			target_arch = "x86_64" => 0x9,
			// https://syscall.sh/arm64/mmap/
			target_arch = "aarch64" => 0xDE,
			// https://syscall.sh/riscv64/mmap/
			target_arch = "riscv64" => 0xDE,
			// https://syscall.sh/ppc64/mmap/
			target_arch = "powerpc64" => 0x5A,
			// https://syscall.sh/loongarch64/mmap/
			target_arch = "loongarch64" => 0xDE,
			// https://syscall.sh/s390x/mmap/
			target_arch = "s390x" => 0x5A,
			_ => compile_error!(),
		},
		addr,
		len as u64,
		prot as u64,
		flags as u64,
		fd as u64,
		off as u64,
	) as isize as *mut c_void
}

symbol_alias!(mmap, "__mmap");
symbol_alias!(mmap, "__mmap64");
symbol_alias!(mmap, "mmap64");

#[unsafe(no_mangle)]
pub unsafe extern "C" fn munmap(addr: *mut c_void, len: usize) -> i32 {
	syscall!(
		cfg_select! {
			// https://syscall.sh/x64/munmap/
			target_arch = "x86_64" => 0xB,
			// https://syscall.sh/arm64/munmap/
			target_arch = "aarch64" => 0xD7,
			// https://syscall.sh/riscv64/munmap/
			target_arch = "riscv64" => 0xD7,
			// https://syscall.sh/ppc64/munmap/
			target_arch = "powerpc64" => 0x5B,
			// https://syscall.sh/loongarch64/munmap/
			target_arch = "loongarch64" => 0xD7,
			// https://syscall.sh/s390x/munmap/
			target_arch = "s390x" => 0x5B,
			_ => compile_error!(),
		},
		addr,
		len,
	) as i32
}

symbol_alias!(munmap, "__munmap");
