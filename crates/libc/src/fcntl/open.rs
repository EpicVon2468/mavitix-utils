#![no_std]
#![crate_name = "open"]
#![crate_type = "cdylib"]
#![feature(likely_unlikely, ffi_const)]

use core::ffi::{VaList, c_char};

include!("../rsinclude/syscall.rs");
include!("../rsinclude/global_asm.rs");

pub const O_CLOEXEC: i32 = 0o2000000;
pub const O_CREAT: i32 = 0o100;
pub const O_WRONLY: i32 = 1;
pub const O_TRUNC: i32 = 0o1000;
// SANITY(unusual): It's fine to not have to bitor this with `O_DIRECTORY` here.
pub const O_TMPFILE: i32 = 0o20000000;
pub const O_ASYNC: i32 = 0o20000;

pub const F_GETFD: i32 = 1;
pub const F_SETFD: i32 = 2;
pub const F_GETFL: i32 = 3;
pub const F_SETFL: i32 = 4;

pub const FD_CLOEXEC: i32 = 1;

#[expect(non_camel_case_types)]
pub type mode_t = u32;

unsafe extern "C" {

	pub fn fcntl(fd: i32, op: i32, ...) -> i32;
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn creat(path: *const c_char, mode: mode_t) -> i32 {
	unsafe { open(path, O_CREAT | O_WRONLY | O_TRUNC, mode) }
}

symbol_alias!(creat, "creat64");

#[unsafe(no_mangle)]
pub unsafe extern "C" fn open(path: *const c_char, flags: i32, args: ...) -> i32 {
	unsafe {
		const AT_FDCWD: i32 = -100;

		__mavitix_open(AT_FDCWD, path, flags, args)
	}
}

symbol_alias!(open, "open64");

#[unsafe(no_mangle)]
pub unsafe extern "C" fn openat(dirfd: i32, path: *const c_char, flags: i32, args: ...) -> i32 {
	unsafe { __mavitix_open(dirfd, path, flags, args) }
}

symbol_alias!(openat, "openat64");

unsafe fn __mavitix_open(dirfd: i32, path: *const c_char, flags: i32, mut args: VaList<'_>) -> i32 {
	let mode: mode_t = if flags & O_CREAT != 0 || flags & O_TMPFILE != 0 {
		unsafe { args.next_arg() }
	} else {
		0
	};
	drop(args);

	let fd: i32 = syscall!(
		cfg_select! {
			// https://syscall.sh/x64/openat/
			target_arch = "x86_64" => 0x101,
			// https://syscall.sh/arm64/openat/
			target_arch = "aarch64" => 0x38,
			// https://syscall.sh/riscv64/openat/
			target_arch = "riscv64" => 0x38,
			// https://syscall.sh/ppc64/openat/
			target_arch = "powerpc64" => 0x11E,
			// https://syscall.sh/loongarch64/openat/
			target_arch = "loongarch64" => 0x38,
			// https://syscall.sh/s390x/openat/
			target_arch = "s390x" => 0x120,
			_ => compile_error!(),
		},
		dirfd,
		path,
		flags,
		mode,
	) as i32;

	if flags & O_CLOEXEC != 0
		&& let oldflags = unsafe { fcntl(fd, F_GETFD) }
		&& oldflags & FD_CLOEXEC == 0
		&& unsafe { fcntl(fd, F_SETFD, oldflags | FD_CLOEXEC) } == -1
	{
		return -1;
	};
	if flags & O_ASYNC != 0
		&& let oldflags = unsafe { fcntl(fd, F_GETFL) }
		&& oldflags & O_ASYNC == 0
		&& unsafe { fcntl(fd, F_SETFL, oldflags | O_ASYNC) } == -1
	{
		return -1;
	};
	return fd;
}
