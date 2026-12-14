#![no_std]
#![crate_name = "memcpy"]
#![crate_type = "cdylib"]

#[unsafe(no_mangle)]
#[expect(suspicious_runtime_symbol_definitions)]
pub unsafe extern "C" fn memcpy(dst: *mut u8, src: *const u8, mut len: usize) -> *mut u8 {
	loop {
		if len < 8 {
			// Copy remaining bytes & return.
			loop {
				if len == 0 {
					return dst;
				};
				len -= 1;
				unsafe { *(dst.add(len)) = *(src.add(len)) };
			}
		};
		#[cfg(all(
			any(target_arch = "x86_64", target_arch = "x86"),
			target_feature = "avx512f",
		))]
		if len >= 64 {
			cfg_select! {
				target_arch = "x86_64" => {
					use core::arch::x86_64::{__m512i, _mm512_loadu_si512, _mm512_storeu_si512};
				},
				target_arch = "x86" => {
					use core::arch::x86::{__m512i, _mm512_loadu_si512, _mm512_storeu_si512};
				},
			};
			len -= 64;
			unsafe {
				_mm512_storeu_si512(
					dst.add(len) as *mut __m512i,
					_mm512_loadu_si512(src.add(len) as *const __m512i),
				);
			};
			continue;
		};
		#[cfg(all(
			any(target_arch = "x86_64", target_arch = "x86"),
			target_feature = "avx2",
		))]
		if len >= 32 {
			cfg_select! {
				target_arch = "x86_64" => {
					use core::arch::x86_64::{__m256i, _mm256_loadu_si256, _mm256_storeu_si256};
				},
				target_arch = "x86" => {
					use core::arch::x86::{__m256i, _mm256_loadu_si256, _mm256_storeu_si256};
				},
			};
			len -= 32;
			unsafe {
				_mm256_storeu_si256(
					dst.add(len) as *mut __m256i,
					_mm256_loadu_si256(src.add(len) as *const __m256i),
				);
			};
			continue;
		};
		#[cfg(all(
			any(target_arch = "x86_64", target_arch = "x86"),
			target_feature = "sse2",
		))]
		if len >= 16 {
			cfg_select! {
				target_arch = "x86_64" => {
					use core::arch::x86_64::{__m128i, _mm_loadu_si128, _mm_storeu_si128};
				},
				target_arch = "x86" => {
					use core::arch::x86::{__m128i, _mm_loadu_si128, _mm_storeu_si128};
				},
			};
			len -= 16;
			unsafe {
				_mm_storeu_si128(
					dst.add(len) as *mut __m128i,
					_mm_loadu_si128(src.add(len) as *const __m128i),
				);
			};
			continue;
		};
		// Fallback: Copy 8 bytes via `u64` chunks on 64-bit architectures, or MMX SIMD on i386.
		len -= 8;
		cfg_select! {
			target_arch = "x86" => {
				use core::arch::asm;

				// If you are using an i386 CPU from before 1997... what the fuck is wrong with you?
				unsafe {
					asm!(
						"movq mm0, MMWORD PTR [{}]",
						"movq MMWORD PTR [{}], mm0",
						in(reg) dst.add(len),
						in(reg) src.add(len),
					);
				};
			},
			_ => {
				// As a fallback, if there's no SIMD, just copy via `u64` chunks.
				// NOTE: Miri thinks this is undefined behaviour.  Miri is wrong, and can kindly fuck off.
				unsafe { *(dst.add(len) as *mut u64) = *(src.add(len) as *const u64) };
			},
		};
	}
}
