#![no_std]
#![crate_name = "sched_get_priority"]
#![crate_type = "cdylib"]
#![feature(likely_unlikely, ffi_const)]

include!("../rsinclude/syscall.rs");

#[unsafe(no_mangle)]
pub extern "C" fn sched_get_priority_max(policy: i32) -> i32 {
	syscall!(
		cfg_select! {
			// https://syscall.sh/x64/sched_get_priority_max/
			target_arch = "x86_64" => 0x92,
			// https://syscall.sh/arm64/sched_get_priority_max/
			target_arch = "aarch64" => 0x7D,
			// https://syscall.sh/riscv64/sched_get_priority_max/
			target_arch = "riscv64" => 0x7D,
			// https://syscall.sh/ppc64/sched_get_priority_max/
			target_arch = "powerpc64" => 0x9F,
			// https://syscall.sh/loongarch64/sched_get_priority_max/
			target_arch = "loongarch64" => 0x7D,
			// https://syscall.sh/s390x/sched_get_priority_max/
			target_arch = "s390x" => 0x9F,
			_ => compile_error!(),
		},
		policy,
	) as i32
}

#[unsafe(no_mangle)]
pub extern "C" fn sched_get_priority_min(policy: i32) -> i32 {
	syscall!(
		cfg_select! {
			// https://syscall.sh/x64/sched_get_priority_min/
			target_arch = "x86_64" => 0x93,
			// https://syscall.sh/arm64/sched_get_priority_min/
			target_arch = "aarch64" => 0x7E,
			// https://syscall.sh/riscv64/sched_get_priority_min/
			target_arch = "riscv64" => 0x7E,
			// https://syscall.sh/ppc64/sched_get_priority_min/
			target_arch = "powerpc64" => 0xA0,
			// https://syscall.sh/loongarch64/sched_get_priority_min/
			target_arch = "loongarch64" => 0x7E,
			// https://syscall.sh/s390x/sched_get_priority_min/
			target_arch = "s390x" => 0xA0,
			_ => compile_error!(),
		},
		policy,
	) as i32
}
