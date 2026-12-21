#![no_std]
#![crate_name = "memcpy"]
#![crate_type = "cdylib"]
#![cfg_attr(
	all(target_arch = "aarch64", target_feature = "sve"),
	feature(stdarch_aarch64_sve)
)]

#[cfg(any(
	all(
		any(target_arch = "x86_64", target_arch = "x86"),
		target_feature = "sse2",
	),
	all(
		target_arch = "aarch64",
		target_feature = "neon",
		not(target_feature = "sve"),
	),
	all(target_arch = "loongarch64", target_feature = "lsx"),
))]
pub mod simd128 {
	cfg_select! {
		all(
			any(target_arch = "x86_64", target_arch = "x86"),
			target_feature = "sse2",
		) => cfg_select! {
			target_arch = "x86_64" => {
				pub use core::arch::x86_64::{
					__m128i as uint8x16_t,
					_mm_load_si128 as vload_aligned,
					_mm_loadu_si128 as vload_unaligned,
					_mm_store_si128 as vstore_aligned,
					_mm_storeu_si128 as vstore_unaligned,
				};
			},
			target_arch = "x86" => {
				pub use core::arch::x86::{
					__m128i as uint8x16_t,
					_mm_load_si128 as vload_aligned,
					_mm_loadu_si128 as vload_unaligned,
					_mm_store_si128 as vstore_aligned,
					_mm_storeu_si128 as vstore_unaligned,
				};
			},
		},
		all(target_arch = "aarch64") => {
			pub use core::arch::aarch64::uint8x16_t;
			use core::arch::aarch64::{vld1q_u8, vst1q_u8};

			#[inline(always)]
			pub unsafe fn vload_aligned(src: *const uint8x16_t) -> uint8x16_t {
				unsafe { vld1q_u8(src as *const u8) }
			}

			#[inline(always)]
			pub unsafe fn vload_unaligned(src: *const uint8x16_t) -> uint8x16_t {
				unsafe { vload_aligned(src) }
			}

			#[inline(always)]
			pub unsafe fn vstore_aligned(dst: *mut uint8x16_t, value: uint8x16_t) {
				unsafe { vst1q_u8(dst as *mut u8, value) };
			}

			#[inline(always)]
			pub unsafe fn vstore_unaligned(dst: *mut uint8x16_t, value: uint8x16_t) {
				unsafe { vstore_aligned(dst, value) };
			}
		},
		all(target_arch = "loongarch64", target_feature = "lsx") => {
			pub use core::arch::loongarch64::m128i as uint8x16_t;
			use core::arch::loongarch64::{lsx_vld, lsx_vst};

			#[inline(always)]
			pub unsafe fn vload_aligned(src: *const uint8x16_t) -> uint8x16_t {
				unsafe { lsx_vld::<0>(src as *const i8) }
			}

			#[inline(always)]
			pub unsafe fn vload_unaligned(src: *const uint8x16_t) -> uint8x16_t {
				unsafe { vload_aligned(src) }
			}

			#[inline(always)]
			pub unsafe fn vstore_aligned(dst: *mut uint8x16_t, value: uint8x16_t) {
				unsafe { lsx_vst::<0>(value, dst as *mut i8) };
			}

			#[inline(always)]
			pub unsafe fn vstore_unaligned(dst: *mut uint8x16_t, value: uint8x16_t) {
				unsafe { vstore_aligned(dst, value) };
			}
		},
	}
}

#[cfg(any(
	all(
		any(target_arch = "x86_64", target_arch = "x86"),
		target_feature = "avx2",
	),
	all(target_arch = "loongarch64", target_feature = "lasx"),
))]
pub mod simd256 {
	cfg_select! {
		all(
			any(target_arch = "x86_64", target_arch = "x86"),
			target_feature = "avx2"
		) => cfg_select! {
			target_arch = "x86_64" => {
				pub use core::arch::x86_64::{
					__m256i as uint8x32_t,
					_mm256_load_si256 as vload_aligned,
					_mm256_loadu_si256 as vload_unaligned,
					_mm256_store_si256 as vstore_aligned,
					_mm256_storeu_si256 as vstore_unaligned,
				};
			},
			target_arch = "x86" => {
				pub use core::arch::x86::{
					__m256i as uint8x32_t,
					_mm256_load_si256 as vload_aligned,
					_mm256_loadu_si256 as vload_unaligned,
					_mm256_store_si256 as vstore_aligned,
					_mm256_storeu_si256 as vstore_unaligned,
				};
			},
		},
		all(target_arch = "loongarch64", target_feature = "lasx") => {
			pub use core::arch::loongarch64::m256i as uint8x32_t;
			use core::arch::loongarch64::{lasx_xvld, lasx_xvst};

			#[inline(always)]
			pub unsafe fn vload_aligned(src: *const uint8x32_t) -> uint8x32_t {
				unsafe { lasx_xvld(src as *const i8) }
			}

			#[inline(always)]
			pub unsafe fn vload_unaligned(src: *const uint8x32_t) -> uint8x32_t {
				unsafe { vload_aligned(src) }
			}

			#[inline(always)]
			pub unsafe fn vstore_aligned(dst: *mut uint8x32_t, value: uint8x32_t) {
				unsafe { lasx_xvst(value, dst as *mut i8) };
			}

			#[inline(always)]
			pub unsafe fn vstore_unaligned(dst: *mut uint8x32_t, value: uint8x32_t) {
				unsafe { vstore_aligned(dst, value) };
			}
		},
	}
}

#[cfg(all(
	any(target_arch = "x86_64", target_arch = "x86"),
	target_feature = "avx512f",
))]
pub mod simd512 {
	cfg_select! {
		all(
			any(target_arch = "x86_64", target_arch = "x86"),
			target_feature = "avx512f",
		) => cfg_select! {
			target_arch = "x86_64" => {
				pub use core::arch::x86_64::{
					__m512i as uint8x64_t,
					_mm512_load_si512 as vload_aligned,
					_mm512_loadu_si512 as vload_unaligned,
					_mm512_store_si512 as vstore_aligned,
					_mm512_storeu_si512 as vstore_unaligned,
				};
			},
			target_arch = "x86" => {
				pub use core::arch::x86::{
					__m512i as uint8x64_t,
					_mm512_load_si512 as vload_aligned,
					_mm512_loadu_si512 as vload_unaligned,
					_mm512_store_si512 as vstore_aligned,
					_mm512_storeu_si512 as vstore_unaligned,
				};
			},
		},
	}
}

macro_rules! offset_to_align {
	($ptr:expr; $size:expr $(,)?) => {
		((!(($ptr) as isize) + 1) & (($size) as isize - 1)) as usize
	};
}

// TODO(AArch64):
// Can `uint8x16x4_t` be used for 512-bit copies?
// - https://doc.rust-lang.org/nightly/core/arch/aarch64/struct.uint8x16x4_t.html
// - https://doc.rust-lang.org/nightly/core/arch/aarch64/fn.vld4q_u8.html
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
	all(
		target_arch = "loongarch64",
		any(target_feature = "lsx", target_feature = "lasx"),
	),
))]
unsafe fn __vectorised_memcpy(dst: *mut u8, src: *const u8, len: usize) -> *mut u8 {
	if len < 16 {
		return unsafe { __naïve_memcpy(dst, src, len) };
	};

	#[cfg(all(
		any(target_arch = "x86_64", target_arch = "x86"),
		target_feature = "avx512f",
	))]
	if len >= 64 {
		use simd512::{uint8x64_t, vload_unaligned, vstore_unaligned};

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
		all(target_arch = "loongarch64", target_feature = "lasx"),
	))]
	if len >= 32 {
		use simd256::{uint8x32_t, vload_unaligned, vstore_unaligned};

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
		use simd128::{uint8x16_t, vload_unaligned, vstore_unaligned};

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
unsafe fn __aligned_memcpy(dst: *mut u8, src: *const u8, mut len: usize) -> *mut u8 {
	loop {
		if len < 16 {
			return unsafe { __naïve_memcpy(dst, src, len) };
		};
		#[cfg(all(
			any(target_arch = "x86_64", target_arch = "x86"),
			target_feature = "avx512f",
		))]
		if len >= 64 {
			use simd512::{uint8x64_t, vload_aligned, vstore_aligned};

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
			all(target_arch = "loongarch64", target_feature = "lasx"),
		))]
		if len >= 32 {
			use simd256::{uint8x32_t, vload_aligned, vstore_aligned};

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
			use simd128::{uint8x16_t, vload_aligned, vstore_aligned};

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
