#![no_std]
#![crate_name = "sched_yield"]
#![crate_type = "cdylib"]
#![feature(likely_unlikely, ffi_const)]

include!("../rsinclude/syscall.rs");

#[unsafe(no_mangle)]
pub extern "C" fn sched_yield() -> i32 {
	syscall!(cfg_select! {
		// https://syscall.sh/x64/sched_yield/
		target_arch = "x86_64" => 0x18,
		// https://syscall.sh/arm64/sched_yield/
		target_arch = "aarch64" => 0x7C,
		// https://syscall.sh/riscv64/sched_yield/
		target_arch = "riscv64" => 0x7C,
		// https://syscall.sh/ppc64/sched_yield/
		target_arch = "powerpc64" => 0x9E,
		// https://syscall.sh/loongarch64/sched_yield/
		target_arch = "loongarch64" => 0x7C,
		// https://syscall.sh/s390x/sched_yield/
		target_arch = "s390x" => 0x9E,
		_ => compile_error!(),
	}) as i32
}
