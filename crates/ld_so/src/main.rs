#![feature(error_reporter)]

use libc::{
	EI_CLASS,
	EI_DATA,
	EI_MAG0,
	EI_MAG3,
	EI_VERSION,
	ELFCLASS64,
	ELFDATA2LSB,
	ELFDATA2MSB,
	Elf64_Ehdr,
};
use std::{
	env::{Args, args},
	error::Report,
	fs::File,
	io::Read as _,
	process::exit,
};

use errors::{ELFError, MainError};

pub mod errors;

macro_rules! err {
	($error:expr $(,)?) => {
		return Err($error)?
	};
}

macro_rules! read_n {
	($file:expr, $is_le:expr, $int:ty $(,)?) => {{
		let mut buf: [u8; size_of::<$int>()] = [0; _];
		$file.read_exact(&mut buf)?;
		if $is_le {
			<$int>::from_le_bytes(buf)
		} else {
			<$int>::from_be_bytes(buf)
		}
	}};
}

macro_rules! read_u16 {
	($file:expr, $is_le:expr $(,)?) => {
		read_n!($file, $is_le, u16)
	};
}

macro_rules! read_u32 {
	($file:expr, $is_le:expr $(,)?) => {
		read_n!($file, $is_le, u32)
	};
}

macro_rules! read_u64 {
	($file:expr, $is_le:expr $(,)?) => {
		read_n!($file, $is_le, u64)
	};
}

// FIXME: Can't actually use normal std or libc stuff; have to write `_start` code to avoid violating the codegen unit seperation rules
pub fn main() {
	let mut args: Args = args();
	let self_program_name: String = match args.next() {
		Some(value) => value,
		None => "ld-linux.so".to_owned(),
	};
	if let Err(error) = main_impl(args) {
		let report: Report<MainError> = Report::from(error).pretty(true);
		eprintln!("{self_program_name}: {report}");
		exit(1);
	};
}

pub fn main_impl(mut args: Args) -> Result<(), MainError> {
	let Some(program_name): Option<String> = args.next() else {
		help();
	};
	let mut file: File = File::options().read(true).open(program_name)?;
	let (executable_header, is_le): (Elf64_Ehdr, bool) = parse_exe_header(&mut file)?;
	dbg!(executable_header);
	Ok(())
}

pub fn parse_exe_header(file: &mut File) -> Result<(Elf64_Ehdr, bool), MainError> {
	let mut e_ident: [u8; 0x10] = [0; _];
	file.read_exact(&mut e_ident)?;
	let [0x7F, b'E', b'L', b'F']: &[u8] = &e_ident[EI_MAG0..=EI_MAG3] else {
		err!(ELFError::NotELF);
	};
	match e_ident[EI_CLASS] {
		ELFCLASS64 => (),
		_ => err!(ELFError::InvalidClass),
	};
	let is_le: bool = match e_ident[EI_DATA] {
		ELFDATA2LSB => true,
		ELFDATA2MSB => false,
		_ => err!(ELFError::InvalidEndian),
	};
	let 1: u8 = e_ident[EI_VERSION] else {
		err!(ELFError::InvalidVersion);
	};
	let e_type: u16 = read_u16!(file, is_le);
	let e_machine: u16 = read_u16!(file, is_le);
	let e_version @ 1: u32 = read_u32!(file, is_le) else {
		err!(ELFError::InvalidVersion);
	};
	let e_entry: u64 = read_u64!(file, is_le);
	let e_phoff: u64 = read_u64!(file, is_le);
	let e_shoff: u64 = read_u64!(file, is_le);
	let e_flags: u32 = read_u32!(file, is_le);
	let e_ehsize: u16 = read_u16!(file, is_le);
	let e_phentsize: u16 = read_u16!(file, is_le);
	let e_phnum: u16 = read_u16!(file, is_le);
	let e_shentsize: u16 = read_u16!(file, is_le);
	let e_shnum: u16 = read_u16!(file, is_le);
	let e_shstrndx: u16 = read_u16!(file, is_le);
	Ok((
		Elf64_Ehdr {
			e_ident,
			e_type,
			e_machine,
			e_version,
			e_entry,
			e_phoff,
			e_shoff,
			e_flags,
			e_ehsize,
			e_phentsize,
			e_phnum,
			e_shentsize,
			e_shnum,
			e_shstrndx,
		},
		is_le,
	))
}

pub fn help() -> ! {
	// FIXME: Rust nightly broke target feature stuff apparently.  Need to wait for a fix.
	// println!("Extensions / Subarchitectures:");
	// macro_rules! feature {
	// 	($display:literal; $($rq_feats:literal),* $(,)?) => {
	// 		cfg_select! {
	// 			target_arch = "x86_64" => println!(
	// 				concat!("[{}] ", $display),
	// 				if $(is_x86_feature_detected!($rq_feats))&&* { '*' } else { ' ' },
	// 			),
	// 			_ => compile_error!(),
	// 		};
	// 	};
	// }
	// #[cfg(target_arch = "x86_64")]
	// {
	// 	feature!("x86-64-v4"; "avx512f", "avx512bw", "avx512cd", "avx512dq", "avx512vl");
	// 	feature!("x86-64-v3"; "avx", "avx2", "bmi1", "bmi2", "f16c", "fma", "lzcnt", "movbe", "xsave");
	// 	feature!("x86-64-v2"; "cmpxchg16b", "lahfsahf", "popcnt", "sse3", "sse4.1", "sse4.2", "ssse3");
	// 	println!("[*] x86-64-v1");
	// };
	exit(0);
}
