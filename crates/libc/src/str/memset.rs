#![no_std]
#![crate_name = "memset"]
#![crate_type = "cdylib"]
#![allow(non_camel_case_types)]

use core::arch::asm;

macro_rules! offset_to_align {
	($ptr:expr; $size:expr $(,)?) => {
		((!(($ptr) as isize) + 1) & (($size) as isize - 1)) as usize
	};
}

cfg_select! {
	target_arch = "x86_64" => cfg_select! {
		target_feature = "avx512f" => {
			type largest_simd_vector = core::arch::x86_64::__m512i;

			#[inline(always)]
			fn splat_largest(value: u8) -> largest_simd_vector {
				unsafe { core::arch::x86_64::_mm512_set1_epi8(value as i8) }
			}

			#[inline(always)]
			fn read_simd(vector: largest_simd_vector) -> u8 {
				(unsafe { core::arch::x86_64::_mm512_cvtsi512_si32(vector) }) as u8
			}
		},
		target_feature = "avx2" => {
			type largest_simd_vector = core::arch::x86_64::__m256i;

			#[inline(always)]
			fn splat_largest(value: u8) -> largest_simd_vector {
				unsafe { core::arch::x86_64::_mm256_set1_epi8(value as i8) }
			}

			#[inline(always)]
			fn read_simd(vector: largest_simd_vector) -> u8 {
				(unsafe { core::arch::x86_64::_mm256_cvtsi256_si32(vector) }) as u8
			}
		},
		target_feature = "sse2" => {
			type largest_simd_vector = core::arch::x86_64::__m128i;

			#[inline(always)]
			fn splat_largest(value: u8) -> largest_simd_vector {
				unsafe { core::arch::x86_64::_mm_set1_epi8(value as i8) }
			}

			#[inline(always)]
			fn read_simd(vector: largest_simd_vector) -> u8 {
				(unsafe { core::arch::x86_64::_mm_cvtsi128_si32(vector) }) as u8
			}
		},
	}, // FIXME: Add AArch64 support properly
	   // target_arch = "aarch64" => {
	   // 	type largest_simd_vector = arm_shared::uint8x16_t;

	   // 	#[inline(always)]
	   // 	fn splat_largest(value: u8) -> largest_simd_vector {
	   // 		arm_shared::vdupq_n_u8(value)
	   // 	}
	   // },
}

#[inline(always)]
#[cfg(target_feature = "avx512f")]
fn truncate_avx512(value: largest_simd_vector) -> core::arch::x86_64::__m512i {
	return cfg_select! {
		target_feature = "avx512f" => value,
	};
}

#[inline(always)]
#[cfg(target_feature = "avx2")]
fn truncate_avx2(value: largest_simd_vector) -> core::arch::x86_64::__m256i {
	return cfg_select! {
		target_feature = "avx512f" => {{
			let tmp: core::arch::x86_64::__m256i;
			unsafe {
				asm!(
					"nop",
					in("zmm0") value,
					lateout("ymm0") tmp,
				);
			};
			tmp
		}},
		target_feature = "avx2" => value,
	};
}

#[inline(always)]
#[cfg(target_feature = "sse2")]
fn truncate_sse2(value: largest_simd_vector) -> core::arch::x86_64::__m128i {
	return cfg_select! {
		target_feature = "avx512f" => {{
			let tmp: core::arch::x86_64::__m128i;
			unsafe {
				asm!(
					"nop",
					in("zmm0") value,
					lateout("xmm0") tmp,
				);
			};
			tmp
		}},
		target_feature = "avx2" => {{
			let tmp: core::arch::x86_64::__m128i;
			unsafe {
				asm!(
					"nop",
					in("ymm0") value,
					lateout("xmm0") tmp,
				);
			};
			tmp
		}},
		target_feature = "sse2" => value,
	};
}

#[unsafe(no_mangle)]
#[expect(suspicious_runtime_symbol_definitions)]
pub unsafe extern "C" fn memset(dst: *mut u8, value: i32, len: usize) -> *mut u8 {
	if len < 16 {
		return unsafe { __naïve_memset(dst, value as u8, len) };
	};
	let value: largest_simd_vector = splat_largest(value as u8);

	#[cfg(all(target_arch = "x86_64", target_feature = "avx512f"))]
	if len >= 64 {
		use core::arch::x86_64::{__m512i as uint8x64_t, _mm512_storeu_si512 as vstore_unaligned};

		let align_dist: usize = offset_to_align!(dst; 64);
		unsafe {
			vstore_unaligned(dst.add(len - 64) as *mut uint8x64_t, truncate_avx512(value));
			return __aligned_memset(dst, value, len - align_dist);
		};
	};
	#[cfg(all(target_arch = "x86_64", target_feature = "avx2"))]
	if len >= 32 {
		use core::arch::x86_64::{__m256i as uint8x32_t, _mm256_storeu_si256 as vstore_unaligned};

		let align_dist: usize = offset_to_align!(dst; 32);
		unsafe {
			vstore_unaligned(dst.add(len - 32) as *mut uint8x32_t, truncate_avx2(value));
			return __aligned_memset(dst, value, len - align_dist);
		};
	};
	cfg_select! {
		target_arch = "x86_64" => {
			use core::arch::x86_64::{__m128i as uint8x16_t, _mm_storeu_si128 as vstore_unaligned};
		},
	};
	let align_dist: usize = offset_to_align!(dst; 16);
	unsafe {
		vstore_unaligned(dst.add(len - 16) as *mut uint8x16_t, truncate_sse2(value));
		return __aligned_memset(dst, value, len - align_dist);
	}
}

#[inline(never)]
#[unsafe(no_mangle)]
pub unsafe extern "C" fn memset_explicit(dst: *mut u8, value: i32, len: usize) -> *mut u8 {
	return unsafe { memset(dst, value, len) };
}

#[inline(never)]
unsafe fn __aligned_memset(dst: *mut u8, value: largest_simd_vector, mut len: usize) -> *mut u8 {
	loop {
		if len < 16 {
			return unsafe { __naïve_memset(dst, read_simd(value), len) };
		};

		#[cfg(all(target_arch = "x86_64", target_feature = "avx512f"))]
		if len >= 64 {
			use core::arch::x86_64::{__m512i as uint8x64_t, _mm512_store_si512 as vstore_aligned};

			len -= 64;
			unsafe {
				vstore_aligned(dst.add(len) as *mut uint8x64_t, truncate_avx512(value));
			};
			continue;
		};
		#[cfg(all(target_arch = "x86_64", target_feature = "avx2"))]
		if len >= 32 {
			use core::arch::x86_64::{__m256i as uint8x32_t, _mm256_store_si256 as vstore_aligned};

			len -= 32;
			unsafe {
				vstore_aligned(dst.add(len) as *mut uint8x32_t, truncate_avx2(value));
			};
			continue;
		};
		cfg_select! {
			target_arch = "x86_64" => {
				use core::arch::x86_64::{
					__m128i as uint8x16_t,
					_mm_store_si128 as vstore_aligned,
				};
			},
		};
		len -= 16;
		unsafe {
			vstore_aligned(dst.add(len) as *mut uint8x16_t, truncate_sse2(value));
		};
	}
}

unsafe fn __naïve_memset(dst: *mut u8, value: u8, mut len: usize) -> *mut u8 {
	loop {
		if len == 0 {
			return dst;
		};
		len -= 1;
		unsafe { *(dst.add(len)) = value };
	}
}
