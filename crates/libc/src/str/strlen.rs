#![no_std]
#![crate_name = "strlen"]
#![crate_type = "cdylib"]
#![allow(non_camel_case_types)]
#![cfg_attr(
	all(
		target_arch = "arm",
		all(target_feature = "v7", target_feature = "neon"),
	),
	feature(stdarch_arm_neon_intrinsics)
)]

// The x86-64 implementation of `strlen` in this file is based upon cosmopolitan-libc's implementation(s).
// The aarch64, arm, and x86 implementations of `strlen` are derived from the x86-64 implementation, with some needed tweaks.
// You can view cosmopolitan-libc's licence at https://github.com/jart/cosmopolitan/blob/master/LICENSE.
// At the time of writing, the notice was:
// -----------------------------------------------------------------------
// ISC License
//
// Copyright 2020 Justine Alexandra Roberts Tunney
//
// Permission to use, copy, modify, and/or distribute this software for
// any purpose with or without fee is hereby granted, provided that the
// above copyright notice and this permission notice appear in all copies.
//
// THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL
// WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED
// WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE
// AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL
// DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR
// PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER
// TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR
// PERFORMANCE OF THIS SOFTWARE.
// -----------------------------------------------------------------------

use core::ffi::c_char;

cfg_select! {
	any(
		target_arch = "x86_64",
		target_arch = "aarch64",
		all(
			target_arch = "x86",
			any(
				target_feature = "sse2",
				target_feature = "avx2",
				all(target_feature = "avx512f", target_feature = "avx512bw"),
			),
		),
		all(
			target_arch = "arm",
			all(target_feature = "v7", target_feature = "neon"),
		),
	) => {
		#[unsafe(no_mangle)]
		pub unsafe extern "C" fn strlen(r#str: *const c_char) -> usize {
			cfg_select! {
				any(target_arch = "x86_64", target_arch = "x86") => cfg_select! {
					all(target_feature = "avx512f", target_feature = "avx512bw") => {
						cfg_select! {
							target_arch = "x86_64" => {
								use core::arch::x86_64::{
									__m512i as __simd_ivec,
									__mmask64,
									_mm512_cmpeq_epi8_mask as __cmpeq_epi8,
									_mm512_loadu_si512 as __loadu_si,
									_mm512_setzero_si512 as __setzero_si,
								};
							},
							target_arch = "x86" => {
								use core::arch::x86::{
									__m512i as __simd_ivec,
									__mmask64,
									_mm512_cmpeq_epi8_mask as __cmpeq_epi8,
									_mm512_loadu_si512 as __loadu_si,
									_mm512_setzero_si512 as __setzero_si,
								};
							},
						};

						type __mask = u64;

						#[inline(always)]
						fn __movemask_epi8(mask: __mmask64) -> __mask {
							return mask as __mask;
						}

						const NEG_BITS: isize = -64;
						const POS_BITS: isize = 63;
						const BIT_OFF: isize = 0;
					},
					target_feature = "avx2" => {
						cfg_select! {
							target_arch = "x86_64" => {
								use core::arch::x86_64::{
									__m256i as __simd_ivec,
									_mm256_cmpeq_epi8 as __cmpeq_epi8,
									_mm256_loadu_si256 as __loadu_si,
									_mm256_movemask_epi8 as __movemask_epi8,
									_mm256_setzero_si256 as __setzero_si,
								};
							},
							target_arch = "x86" => {
								use core::arch::x86::{
									__m256i as __simd_ivec,
									_mm256_cmpeq_epi8 as __cmpeq_epi8,
									_mm256_loadu_si256 as __loadu_si,
									_mm256_movemask_epi8 as __movemask_epi8,
									_mm256_setzero_si256 as __setzero_si,
								};
							},
						};

						type __mask = u32;

						const NEG_BITS: isize = -32;
						const POS_BITS: isize = 31;
						const BIT_OFF: isize = 0;
					},
					// sse2 is x86-64-v1, and optionally supported on i386.
					target_feature = "sse2" => {
						cfg_select! {
							target_arch = "x86_64" => {
								use core::arch::x86_64::{
									__m128i as __simd_ivec,
									_mm_cmpeq_epi8 as __cmpeq_epi8,
									_mm_loadu_si128 as __loadu_si,
									_mm_movemask_epi8 as __movemask_epi8,
									_mm_setzero_si128 as __setzero_si,
								};
							},
							target_arch = "x86" => {
								use core::arch::x86::{
									__m128i as __simd_ivec,
									_mm_cmpeq_epi8 as __cmpeq_epi8,
									_mm_loadu_si128 as __loadu_si,
									_mm_movemask_epi8 as __movemask_epi8,
									_mm_setzero_si128 as __setzero_si,
								};
							},
						};

						type __mask = u32;

						const NEG_BITS: isize = -16;
						const POS_BITS: isize = 15;
						const BIT_OFF: isize = 0;
					},
				},
				any(target_arch = "aarch64", target_arch = "arm") => cfg_select! {
					// neon is baseline aarch64, and optionally supported on arm-v7.
					any(target_feature = "neon", target_feature = "v7") => {
						cfg_select! {
							target_arch = "aarch64" => {
								use core::arch::aarch64::{
									uint8x16_t as __simd_ivec,
									vceqq_u8 as __cmpeq_epi8,
									vdupq_n_u8,
									vget_lane_u64,
									vld1q_u8,
									vreinterpret_u64_u8,
									vreinterpretq_u16_u8,
									vshrn_n_u16,
								};
							},
							target_arch = "arm" => {
								use core::arch::arm::{
									uint8x16_t as __simd_ivec,
									vceqq_u8 as __cmpeq_epi8,
									vdupq_n_u8,
									vget_lane_u64,
									vld1q_u8,
									vreinterpret_u64_u8,
									vreinterpretq_u16_u8,
									vshrn_n_u16,
								};
							},
						};

						type __mask = u64;

						#[inline(always)]
						unsafe fn __setzero_si() -> __simd_ivec {
							unsafe { vdupq_n_u8(0) }
						}

						#[inline(always)]
						unsafe fn __loadu_si(input: *mut __simd_ivec) -> __simd_ivec {
							unsafe { vld1q_u8(input as *mut u8) }
						}

						// https://learn.arm.com/learning-paths/cross-platform/vectorization-comparison/
						// https://learn.arm.com/learning-paths/cross-platform/simd-on-rust/simd-on-rust-part1/
						// https://stackoverflow.com/questions/11870910/sse-mm-movemask-epi8-equivalent-method-for-arm-neon
						// https://stackoverflow.com/questions/74722950/convert-vector-compare-mask-into-bit-mask-in-aarch64-simd-or-arm-neon
						// https://developer.arm.com/community/arm-community-blogs/b/servers-and-cloud-computing-blog/posts/porting-x86-vector-bitmask-optimizations-to-arm-neon
						#[inline(always)]
						unsafe fn __movemask_epi8(mask: __simd_ivec) -> __mask {
							unsafe {
								vget_lane_u64::<0>(vreinterpret_u64_u8(vshrn_n_u16::<4>(
									vreinterpretq_u16_u8(mask),
								))) as __mask
							}
						}

						const NEG_BITS: isize = -16;
						const POS_BITS: isize = 15;
						const BIT_OFF: isize = 2;
					},
				},
			};

			let zeroed_vector: __simd_ivec = unsafe { __setzero_si() };
			let mut vector: *mut __simd_ivec = (r#str as isize & NEG_BITS) as *mut __simd_ivec;
			let skew: isize = (r#str as isize & POS_BITS) << BIT_OFF;
			let mut mask: __mask =
				unsafe { __movemask_epi8(__cmpeq_epi8(__loadu_si(vector), zeroed_vector)) }
					as __mask;
			mask >>= skew;
			mask <<= skew;
			while mask == 0 {
				mask = unsafe {
					__movemask_epi8(__cmpeq_epi8(
						__loadu_si({
							vector = vector.add(1);
							vector
						}),
						zeroed_vector,
					))
				} as __mask;
			}
			unsafe {
				(vector as *const c_char)
					.add(mask.trailing_zeros() as usize >> BIT_OFF)
					.offset_from_unsigned(r#str)
			}
		}
	},
	_ => {
		#[unsafe(no_mangle)]
		pub const unsafe extern "C" fn strlen(mut r#str: *const c_char) -> usize {
			let start: *const c_char = r#str;
			loop {
				// SAFETY: Callers ensure input is well-formed.
				if unsafe { *r#str } == 0 {
					// SAFETY:
					return unsafe { r#str.offset_from_unsigned(start) };
				};
				// SAFETY: Callers ensure input is well-formed.
				r#str = unsafe { r#str.add(1) };
			}
		}
	},
}
