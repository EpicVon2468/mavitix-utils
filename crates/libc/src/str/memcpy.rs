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
			use x86_shared::{
				__m512i as uint8x64_t,
				_mm512_loadu_si512 as vload_unaligned,
				_mm512_storeu_si512 as vstore_unaligned,
			};

			len -= 64;
			unsafe {
				vstore_unaligned(
					dst.add(len) as *mut uint8x64_t,
					vload_unaligned(src.add(len) as *const uint8x64_t),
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
				_mm256_loadu_si256 as vload_unaligned,
				_mm256_storeu_si256 as vstore_unaligned,
			};

			len -= 32;
			unsafe {
				vstore_unaligned(
					dst.add(len) as *mut uint8x32_t,
					vload_unaligned(src.add(len) as *const uint8x32_t),
				);
			};
			continue;
		};
		#[cfg(all(
			any(target_arch = "x86_64", target_arch = "x86"),
			target_feature = "sse2",
		))]
		if len >= 16 {
			use x86_shared::{
				__m128i as uint8x16_t,
				_mm_loadu_si128 as vload_unaligned,
				_mm_storeu_si128 as vstore_unaligned,
			};

			len -= 16;
			unsafe {
				vstore_unaligned(
					dst.add(len) as *mut uint8x16_t,
					vload_unaligned(src.add(len) as *const uint8x16_t),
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
						"movq mm0, MMWORD PTR [{src}]",
						"movq MMWORD PTR [{dst}], mm0",
						src = in(reg) src.add(len),
						dst = in(reg) dst.add(len),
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
}
