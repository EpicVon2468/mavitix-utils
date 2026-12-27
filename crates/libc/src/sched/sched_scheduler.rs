#![no_std]
#![crate_name = "sched_scheduler"]
#![crate_type = "cdylib"]
#![feature(likely_unlikely, ffi_const)]

include!("../rsinclude/syscall.rs");

#[repr(C)]
#[derive(Copy, Clone)]
pub struct sched_param {
	pub sched_priority: i32,
}

#[unsafe(no_mangle)]
pub extern "C" fn sched_getscheduler(pid: i32) -> i32 {
	syscall!(
		cfg_select! {
			// https://syscall.sh/x64/sched_getscheduler/
			target_arch = "x86_64" => 0x91,
			// https://syscall.sh/arm64/sched_getscheduler/
			target_arch = "aarch64" => 0x78,
			// https://syscall.sh/riscv64/sched_getscheduler/
			target_arch = "riscv64" => 0x78,
			// https://syscall.sh/ppc64/sched_getscheduler/
			target_arch = "powerpc64" => 0x9D,
			// https://syscall.sh/loongarch64/sched_getscheduler/
			target_arch = "loongarch64" => 0x78,
			// https://syscall.sh/s390x/sched_getscheduler/
			target_arch = "s390x" => 0x9D,
			_ => compile_error!(),
		},
		pid,
	) as i32
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn sched_setscheduler(
	pid: i32,
	policy: i32,
	param: *const sched_param,
) -> i32 {
	syscall!(
		cfg_select! {
			// https://syscall.sh/x64/sched_setscheduler/
			target_arch = "x86_64" => 0x90,
			// https://syscall.sh/arm64/sched_setscheduler/
			target_arch = "aarch64" => 0x77,
			// https://syscall.sh/riscv64/sched_setscheduler/
			target_arch = "riscv64" => 0x77,
			// https://syscall.sh/ppc64/sched_setscheduler/
			target_arch = "powerpc64" => 0x9C,
			// https://syscall.sh/loongarch64/sched_setscheduler/
			target_arch = "loongarch64" => 0x77,
			// https://syscall.sh/s390x/sched_setscheduler/
			target_arch = "s390x" => 0x9C,
			_ => compile_error!(),
		},
		pid,
		policy,
		param,
	) as i32
}
