#![no_std]
#![crate_name = "sched_param"]
#![crate_type = "cdylib"]
#![feature(likely_unlikely, ffi_const)]

include!("../rsinclude/syscall.rs");

#[repr(C)]
#[derive(Copy, Clone)]
pub struct sched_param {
	pub sched_priority: i32,
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn sched_getparam(pid: i32, param: *mut sched_param) -> i32 {
	syscall!(
		cfg_select! {
			// https://syscall.sh/x64/sched_getparam/
			target_arch = "x86_64" => 0x8F,
			// https://syscall.sh/arm64/sched_getparam/
			target_arch = "aarch64" => 0x79,
			// https://syscall.sh/riscv64/sched_getparam/
			target_arch = "riscv64" => 0x79,
			// https://syscall.sh/ppc64/sched_getparam/
			target_arch = "powerpc64" => 0x9B,
			// https://syscall.sh/loongarch64/sched_getparam/
			target_arch = "loongarch64" => 0x79,
			// https://syscall.sh/s390x/sched_getparam/
			target_arch = "s390x" => 0x9B,
			_ => compile_error!(),
		},
		pid,
		param,
	) as i32
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn sched_setparam(pid: i32, param: *const sched_param) -> i32 {
	syscall!(
		cfg_select! {
			// https://syscall.sh/x64/sched_setparam/
			target_arch = "x86_64" => 0x8E,
			// https://syscall.sh/arm64/sched_setparam/
			target_arch = "aarch64" => 0x76,
			// https://syscall.sh/riscv64/sched_setparam/
			target_arch = "riscv64" => 0x76,
			// https://syscall.sh/ppc64/sched_setparam/
			target_arch = "powerpc64" => 0x9A,
			// https://syscall.sh/loongarch64/sched_setparam/
			target_arch = "loongarch64" => 0x76,
			// https://syscall.sh/s390x/sched_setparam/
			target_arch = "s390x" => 0x9A,
			_ => compile_error!(),
		},
		pid,
		param,
	) as i32
}
