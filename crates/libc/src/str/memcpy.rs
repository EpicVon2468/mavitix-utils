#![no_std]
#![crate_name = "memcpy"]
#![crate_type = "cdylib"]
#![cfg_attr(target_arch = "aarch64", feature(stdarch_aarch64_sve))]
#![cfg_attr(
	target_arch = "powerpc64",
	feature(stdarch_powerpc, powerpc_target_feature)
)]

#[path = "../rsinclude/simd.rs"]
pub mod simd;

macro_rules! offset_to_align {
	($ptr:expr; $size:expr $(,)?) => {
		((!(($ptr) as isize) + 1) & (($size) as isize - 1)) as usize
	};
}

#[unsafe(no_mangle)]
#[expect(suspicious_runtime_symbol_definitions)]
pub unsafe extern "C" fn memcpy(dst: *mut u8, src: *const u8, len: usize) -> *mut u8 {
	cfg_select! {
		any(
			all(
				any(target_arch = "x86_64", target_arch = "x86"),
				any(
					target_feature = "sse2",
					target_feature = "avx2",
					target_feature = "avx512f",
				),
			),
			all(
				target_arch = "aarch64",
				any(target_feature = "neon", target_feature = "sve"),
			),
			all(target_arch = "powerpc64", target_feature = "altivec"),
			all(
				target_arch = "loongarch64",
				any(target_feature = "lsx", target_feature = "lasx"),
			),
		) => unsafe { __vectorised_memcpy(dst, src, len) },
		_ => {
			let mut len: usize = len;
			loop {
				if len < 8 {
					return unsafe { __naïve_memcpy(dst, src, len) };
				};
				len -= 8;
				cfg_select! {
					target_arch = "x86" => {
						use core::arch::asm;

						// If you are using an i386 CPU from before 1997... what the fuck is wrong with you?
						unsafe {
							asm!(
								"movq mm0, MMWORD PTR [{src}]",
								"movq MMWORD PTR [{dst}], mm0",
								src = in(reg) src,
								dst = in(reg) dst,
							);
						};
					},
					_ => {
						use core::ptr;

						// As a fallback, if there's no SIMD, just copy via `u64` chunks.
						unsafe {
							ptr::write_unaligned(
								dst.add(len) as *mut u64,
								ptr::read_unaligned(src.add(len) as *const u64),
							);
						};
					},
				};
			}
		},
	} // NOTE: DO NOT ADD A SEMICOLON ON THIS LINE!!!
}

#[inline(always)]
#[cfg(all(target_arch = "aarch64", target_feature = "sve"))]
unsafe fn __vectorised_memcpy(dst: *mut u8, src: *const u8, len: usize) -> *mut u8 {
	use core::arch::aarch64::{svbool_t, svcntb, svld1_u8, svst1_u8, svwhilelt_b8_u64};

	// FIXME(aarch64): Determine the ideal alignment for a scalable vector.
	let mut off: usize = 0;
	while off < len {
		let pg: svbool_t = unsafe { svwhilelt_b8_u64(off as u64, len as u64) };
		unsafe { svst1_u8(pg, dst.add(off), svld1_u8(pg, src.add(off))) };
		off += unsafe { svcntb() } as usize;
	}
	return dst;
}

#[inline(always)]
#[cfg(any(
	all(
		any(target_arch = "x86_64", target_arch = "x86"),
		any(
			target_feature = "sse2",
			target_feature = "avx2",
			target_feature = "avx512f",
		),
	),
	all(
		target_arch = "aarch64",
		target_feature = "neon",
		not(target_feature = "sve"),
	),
	all(target_arch = "powerpc64", target_feature = "altivec"),
	all(
		target_arch = "loongarch64",
		any(target_feature = "lsx", target_feature = "lasx"),
	),
))]
unsafe fn __vectorised_memcpy(dst: *mut u8, src: *const u8, len: usize) -> *mut u8 {
	if len < 16 {
		return unsafe { __naïve_memcpy(dst, src, len) };
	};

	#[cfg(any(
		all(
			any(target_arch = "x86_64", target_arch = "x86"),
			target_feature = "avx512f",
		),
		all(target_arch = "aarch64", target_feature = "neon"),
	))]
	if len >= 64 {
		use simd::simd512::{uint8x64_t, vload_unaligned, vstore_unaligned};

		let align_dist: usize =
			core::cmp::max(offset_to_align!(src; 64), offset_to_align!(dst; 64));
		if align_dist == 0 {
			return unsafe { __aligned_memcpy(dst, src, len) };
		};
		unsafe {
			vstore_unaligned(
				dst.add(len - 64) as *mut uint8x64_t,
				vload_unaligned(src.add(len - 64) as *const uint8x64_t),
			);
			return __aligned_memcpy(dst, src, len - align_dist);
		};
	};
	#[cfg(any(
		all(
			any(target_arch = "x86_64", target_arch = "x86"),
			target_feature = "avx2",
		),
		all(target_arch = "aarch64", target_feature = "neon"),
		all(target_arch = "loongarch64", target_feature = "lasx"),
	))]
	if len >= 32 {
		use simd::simd256::{uint8x32_t, vload_unaligned, vstore_unaligned};

		let align_dist: usize =
			core::cmp::max(offset_to_align!(src; 32), offset_to_align!(dst; 32));
		if align_dist == 0 {
			return unsafe { __aligned_memcpy(dst, src, len) };
		};
		unsafe {
			vstore_unaligned(
				dst.add(len - 32) as *mut uint8x32_t,
				vload_unaligned(src.add(len - 32) as *const uint8x32_t),
			);
			return __aligned_memcpy(dst, src, len - align_dist);
		};
	};
	{
		use simd::simd128::{uint8x16_t, vload_unaligned, vstore_unaligned};

		let align_dist: usize =
			core::cmp::max(offset_to_align!(src; 16), offset_to_align!(dst; 16));
		if align_dist == 0 {
			return unsafe { __aligned_memcpy(dst, src, len) };
		};
		unsafe {
			vstore_unaligned(
				dst.add(len - 16) as *mut uint8x16_t,
				vload_unaligned(src.add(len - 16) as *const uint8x16_t),
			);
			return __aligned_memcpy(dst, src, len - align_dist);
		};
	};
}

#[inline(never)]
#[cfg(any(
	all(
		any(target_arch = "x86_64", target_arch = "x86"),
		any(
			target_feature = "sse2",
			target_feature = "avx2",
			target_feature = "avx512f",
		),
	),
	all(
		target_arch = "aarch64",
		target_feature = "neon",
		not(target_feature = "sve"),
	),
	all(target_arch = "powerpc64", target_feature = "altivec"),
	all(
		target_arch = "loongarch64",
		any(target_feature = "lsx", target_feature = "lasx"),
	),
))]
unsafe fn __aligned_memcpy(dst: *mut u8, src: *const u8, mut len: usize) -> *mut u8 {
	loop {
		if len < 16 {
			return unsafe { __naïve_memcpy(dst, src, len) };
		};

		#[cfg(any(
			all(
				any(target_arch = "x86_64", target_arch = "x86"),
				target_feature = "avx512f",
			),
			all(target_arch = "aarch64", target_feature = "neon"),
		))]
		if len >= 64 {
			use simd::simd512::{uint8x64_t, vload_aligned, vstore_aligned};

			len -= 64;
			unsafe {
				vstore_aligned(
					dst.add(len) as *mut uint8x64_t,
					vload_aligned(src.add(len) as *const uint8x64_t),
				);
			};
			continue;
		};
		#[cfg(any(
			all(
				any(target_arch = "x86_64", target_arch = "x86"),
				target_feature = "avx2",
			),
			all(target_arch = "aarch64", target_feature = "neon"),
			all(target_arch = "loongarch64", target_feature = "lasx"),
		))]
		if len >= 32 {
			use simd::simd256::{uint8x32_t, vload_aligned, vstore_aligned};

			len -= 32;
			unsafe {
				vstore_aligned(
					dst.add(len) as *mut uint8x32_t,
					vload_aligned(src.add(len) as *const uint8x32_t),
				);
			};
			continue;
		};
		{
			use simd::simd128::{uint8x16_t, vload_aligned, vstore_aligned};

			len -= 16;
			unsafe {
				vstore_aligned(
					dst.add(len) as *mut uint8x16_t,
					vload_aligned(src.add(len) as *const uint8x16_t),
				);
			};
			continue;
		};
	}
}

unsafe fn __naïve_memcpy(dst: *mut u8, src: *const u8, mut len: usize) -> *mut u8 {
	loop {
		if len == 0 {
			return dst;
		};
		len -= 1;
		unsafe { *(dst.add(len)) = *(src.add(len)) };
	}
}
