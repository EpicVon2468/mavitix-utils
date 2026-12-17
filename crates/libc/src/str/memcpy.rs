#![no_std]
#![crate_name = "memcpy"]
#![crate_type = "cdylib"]

#[cfg(any(target_arch = "x86_64", target_arch = "x86"))]
mod x86_shared {

	#[cfg(target_arch = "x86")]
	pub use core::arch::x86::*;

	#[cfg(target_arch = "x86_64")]
	pub use core::arch::x86_64::*;
}

macro_rules! offset_to_align {
	($ptr:expr; $size:expr $(,)?) => {
		((!(($ptr) as isize) + 1) & (($size) as isize - 1)) as usize
	};
}

#[unsafe(no_mangle)]
#[expect(suspicious_runtime_symbol_definitions)]
pub unsafe extern "C" fn memcpy(dst: *mut u8, src: *const u8, len: usize) -> *mut u8 {
	cfg_select! {
		not(any(
			target_feature = "avx512f",
			target_feature = "avx2",
			target_feature = "sse2",
			target_feature = "neon",
		)) => {
			let mut len: usize = len;
			loop {
				if len < 8 {
					return unsafe { __naïve_memcpy(dst, src, len) };
				};
				len -= 8;
				cfg_select! {
					target_arch = "x86" => unsafe { __mmx_cpy(dst.add(len), src.add(len)) },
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
		_ => unsafe { __vectorised_memcpy(dst, src, len) },
	}
}

#[inline(always)]
#[cfg(any(
	target_feature = "avx512f",
	target_feature = "avx2",
	target_feature = "sse2",
	target_feature = "neon",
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
		use x86_shared::{
			__m512i as uint8x64_t,
			_mm512_loadu_si512 as vload_unaligned,
			_mm512_storeu_si512 as vstore_unaligned,
		};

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
	#[cfg(all(
		any(target_arch = "x86_64", target_arch = "x86"),
		target_feature = "avx2",
	))]
	if len >= 32 {
		use x86_shared::{
			__m256i as uint8x32_t,
			_mm256_loadu_si256 as vload_unaligned,
			_mm256_storeu_si256 as vstore_unaligned,
		};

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
	cfg_select! {
		all(
			any(target_arch = "x86_64", target_arch = "x86"),
			target_feature = "sse2",
		) => {
			use x86_shared::{
				__m128i as uint8x16_t,
				_mm_loadu_si128 as vload_unaligned,
				_mm_storeu_si128 as vstore_unaligned,
			};
		},
		all(target_arch = "aarch64") => {
			use core::arch::aarch64::{uint8x16_t, vld1q_u8, vst1q_u8};

			#[inline(always)]
			unsafe fn vload_unaligned(input: *const uint8x16_t) -> uint8x16_t {
				unsafe { vld1q_u8(input as *const u8) }
			}

			#[inline(always)]
			unsafe fn vstore_unaligned(dst: *mut uint8x16_t, value: uint8x16_t) {
				unsafe { vst1q_u8(dst as *mut u8, value) }
			}
		},
	};
	let align_dist: usize = core::cmp::max(offset_to_align!(src; 16), offset_to_align!(dst; 16));
	unsafe {
		vstore_unaligned(
			dst.add(len - 16) as *mut uint8x16_t,
			vload_unaligned(src.add(len - 16) as *const uint8x16_t),
		);
		return __aligned_memcpy(dst, src, len - align_dist);
	}
}

#[inline(never)]
unsafe fn __aligned_memcpy(dst: *mut u8, src: *const u8, mut len: usize) -> *mut u8 {
	loop {
		if len < 8 {
			return unsafe { __naïve_memcpy(dst, src, len) };
		};
		#[cfg(all(
			any(target_arch = "x86_64", target_arch = "x86"),
			target_feature = "avx512f",
		))]
		if len >= 64 {
			use x86_shared::{
				__m512i as uint8x64_t,
				_mm512_load_si512 as vload_aligned,
				_mm512_store_si512 as vstore_aligned,
			};

			len -= 64;
			unsafe {
				vstore_aligned(
					dst.add(len) as *mut uint8x64_t,
					vload_aligned(src.add(len) as *const uint8x64_t),
				);
			};
			continue;
		};
		#[cfg(all(
			any(target_arch = "x86_64", target_arch = "x86"),
			target_feature = "avx2",
		))]
		if len >= 32 {
			use x86_shared::{
				__m256i as uint8x32_t,
				_mm256_load_si256 as vload_aligned,
				_mm256_store_si256 as vstore_aligned,
			};

			len -= 32;
			unsafe {
				vstore_aligned(
					dst.add(len) as *mut uint8x32_t,
					vload_aligned(src.add(len) as *const uint8x32_t),
				);
			};
			continue;
		};
		#[cfg(any(
			all(
				any(target_arch = "x86_64", target_arch = "x86"),
				target_feature = "sse2",
			),
			target_arch = "aarch64",
		))]
		if len >= 16 {
			cfg_select! {
				all(
					any(target_arch = "x86_64", target_arch = "x86"),
					target_feature = "sse2",
				) => {
					use x86_shared::{
						__m128i as uint8x16_t,
						_mm_load_si128 as vload_aligned,
						_mm_store_si128 as vstore_aligned,
					};
				},
				all(target_arch = "aarch64") => {
					use core::arch::aarch64::{uint8x16_t, vld1q_u8, vst1q_u8};

					#[inline(always)]
					unsafe fn vload_aligned(input: *const uint8x16_t) -> uint8x16_t {
						unsafe { vld1q_u8(input as *const u8) }
					}

					#[inline(always)]
					unsafe fn vstore_aligned(dst: *mut uint8x16_t, value: uint8x16_t) {
						unsafe { vst1q_u8(dst as *mut u8, value) }
					}
				},
			};

			len -= 16;
			unsafe {
				vstore_aligned(
					dst.add(len) as *mut uint8x16_t,
					vload_aligned(src.add(len) as *const uint8x16_t),
				);
			};
			continue;
		};
		// Fallback: Copy 8 bytes via `u64` chunks on 64-bit architectures, or MMX SIMD on i386.
		len -= 8;
		cfg_select! {
			target_arch = "x86" => unsafe { __mmx_cpy(dst.add(len), src.add(len)) },
			// As a fallback, if there's no SIMD, just copy via `u64` chunks.
			// SAFETY: This function is always called with the pointers on an aligned boundary.
			_ => unsafe {
				*(dst.add(len) as *mut u64) = cfg_select! {
					// This is actively broken only when running under Miri.
					miri => core::ptr::read_unaligned(src.add(len) as *const u64),
					not(miri) => *(src.add(len) as *const u64),
				};
			},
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

#[cfg(target_arch = "x86")]
unsafe fn __mmx_cpy(dst: *mut u8, src: *const u8) {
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
}
