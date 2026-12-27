use std::{
	error::Error,
	fmt::{Display, Formatter},
};

#[must_use]
#[derive(Debug)]
pub enum MainError {
	InputOutput(std::io::Error),
	ELF(ELFError),
}

impl From<std::io::Error> for MainError {
	#[inline]
	fn from(value: std::io::Error) -> Self {
		Self::InputOutput(value)
	}
}

impl From<ELFError> for MainError {
	#[inline]
	fn from(value: ELFError) -> Self {
		Self::ELF(value)
	}
}

impl Error for MainError {
	#[inline]
	fn source(&self) -> Option<&(dyn Error + 'static)> {
		match *self {
			Self::InputOutput(ref inner) => Some(inner),
			Self::ELF(ref inner) => Some(inner),
		}
	}
}

impl Display for MainError {
	fn fmt(&self, fmt: &mut Formatter<'_>) -> std::fmt::Result {
		match *self {
			Self::InputOutput(_) => write!(fmt, "i/o failure"),
			Self::ELF(_) => write!(fmt, "malformed elf file"),
		}
	}
}

#[must_use]
#[derive(Debug)]
pub enum ELFError {
	NotELF,
	InvalidClass,
	InvalidEndian,
	InvalidVersion,
}

impl Error for ELFError {}

impl Display for ELFError {
	fn fmt(&self, fmt: &mut Formatter<'_>) -> std::fmt::Result {
		match *self {
			Self::NotELF => write!(fmt, "file was not an elf file"),
			Self::InvalidClass => write!(fmt, "invalid or unsupported elf class"),
			Self::InvalidEndian => write!(fmt, "invalid endianness"),
			Self::InvalidVersion => write!(fmt, "invalid elf version"),
		}
	}
}
