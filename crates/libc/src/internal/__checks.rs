#![no_std]
#![crate_name = "__checks"]
#![crate_type = "cdylib"]

const _: () = cfg_select! {
	target_os = "linux" => (),
	target_os = "android" => (),
	_ => compile_error!("Unsupported operating system!"),
};

const _: () = cfg_select! {
	target_pointer_width = "64" => (),
	_ => compile_error!("Unsupported target pointer width!"),
};

const _: () = cfg_select! {
	target_arch = "x86_64" => (),
	target_arch = "aarch64" => (),
	target_arch = "riscv64" => (),
	target_arch = "powerpc64" => cfg_select! {
		target_abi = "elfv2" => cfg_select! {
			target_endian = "little" => (),
			_ => compile_error!("Unsupported PowerPC endianness!"),
		},
		_ => compile_error!("Unsupported PowerPC ELF ABI version!"),
	},
	target_arch = "loongarch64" => (),
	target_arch = "s390x" => (),
	_ => compile_error!("Unsupported target architecture!"),
};
