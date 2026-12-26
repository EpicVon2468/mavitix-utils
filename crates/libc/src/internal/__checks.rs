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
	target_arch = "powerpc64" => (),
	target_arch = "loongarch64" => cfg_select! {
		target_abi = "elfv2" => (),
		_ => compile_error!("Unsupported ABI!"),
	},
	_ => compile_error!("Unsupported target architecture!"),
};
