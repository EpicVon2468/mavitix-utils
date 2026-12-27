#![no_std]
#![crate_name = "sendfile"]
#![crate_type = "cdylib"]
#![feature(likely_unlikely, ffi_const)]

include!("../rsinclude/syscall.rs");

#[unsafe(no_mangle)]
pub unsafe extern "C" fn sendfile(outfd: i32, infd: i32, off: *mut i64, len: usize) -> isize {
	syscall!(
		cfg_select! {
			// https://syscall.sh/x64/sendfile/
			target_arch = "x86_64" => 0x28,
			// https://syscall.sh/arm64/sendfile/
			target_arch = "aarch64" => 0x47,
			// https://syscall.sh/riscv64/sendfile/
			target_arch = "riscv64" => 0x47,
			// https://syscall.sh/ppc64/sendfile/
			target_arch = "powerpc64" => 0xBA,
			// https://syscall.sh/loongarch64/sendfile/
			target_arch = "loongarch64" => 0x47,
			// https://syscall.sh/s390x/sendfile/
			target_arch = "s390x" => 0xBB,
			_ => compile_error!(),
		},
		outfd,
		infd,
		off,
		len,
	) as isize
}
