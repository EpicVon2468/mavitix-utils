pub mod simd128 {
	cfg_select! {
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
		target_arch = "aarch64" => {
			pub use core::arch::aarch64::uint8x16_t;
			use core::arch::aarch64::{vld1q_u8, vst1q_u8};

			#[inline(always)]
			#[target_feature(enable = "neon")]
			pub unsafe fn vload_aligned(src: *const uint8x16_t) -> uint8x16_t {
				unsafe { vld1q_u8(src as *const u8) }
			}

			#[inline(always)]
			#[target_feature(enable = "neon")]
			pub unsafe fn vload_unaligned(src: *const uint8x16_t) -> uint8x16_t {
				unsafe { vload_aligned(src) }
			}

			#[inline(always)]
			#[target_feature(enable = "neon")]
			pub unsafe fn vstore_aligned(dst: *mut uint8x16_t, value: uint8x16_t) {
				unsafe { vst1q_u8(dst as *mut u8, value) };
			}

			#[inline(always)]
			#[target_feature(enable = "neon")]
			pub unsafe fn vstore_unaligned(dst: *mut uint8x16_t, value: uint8x16_t) {
				unsafe { vstore_aligned(dst, value) };
			}
		},
		target_arch = "powerpc64" => {
			pub use core::arch::powerpc64::vector_unsigned_char as uint8x16_t;
			use core::arch::powerpc64::{vec_xl, vec_xst};

			#[inline(always)]
			#[target_feature(enable = "altivec")]
			pub unsafe fn vload_aligned(src: *const uint8x16_t) -> uint8x16_t {
				unsafe { vec_xl(0, src as *const u8) }
			}

			#[inline(always)]
			#[target_feature(enable = "altivec")]
			pub unsafe fn vload_unaligned(src: *const uint8x16_t) -> uint8x16_t {
				unsafe { vload_aligned(src) }
			}

			#[inline(always)]
			#[target_feature(enable = "altivec")]
			pub unsafe fn vstore_aligned(dst: *mut uint8x16_t, value: uint8x16_t) {
				unsafe { vec_xst(value, 0, dst as *mut u8) };
			}

			#[inline(always)]
			#[target_feature(enable = "altivec")]
			pub unsafe fn vstore_unaligned(dst: *mut uint8x16_t, value: uint8x16_t) {
				unsafe { vstore_aligned(dst, value) };
			}
		},
		target_arch = "loongarch64" => {
			pub use core::arch::loongarch64::m128i as uint8x16_t;
			use core::arch::loongarch64::{lsx_vld, lsx_vst};

			#[inline(always)]
			#[target_feature(enable = "lsx")]
			pub unsafe fn vload_aligned(src: *const uint8x16_t) -> uint8x16_t {
				unsafe { lsx_vld::<0>(src as *const i8) }
			}

			#[inline(always)]
			#[target_feature(enable = "lsx")]
			pub unsafe fn vload_unaligned(src: *const uint8x16_t) -> uint8x16_t {
				unsafe { vload_aligned(src) }
			}

			#[inline(always)]
			#[target_feature(enable = "lsx")]
			pub unsafe fn vstore_aligned(dst: *mut uint8x16_t, value: uint8x16_t) {
				unsafe { lsx_vst::<0>(value, dst as *mut i8) };
			}

			#[inline(always)]
			#[target_feature(enable = "lsx")]
			pub unsafe fn vstore_unaligned(dst: *mut uint8x16_t, value: uint8x16_t) {
				unsafe { vstore_aligned(dst, value) };
			}
		},
		_ => {},
	}
}

pub mod simd256 {
	cfg_select! {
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
		target_arch = "aarch64" => {
			pub use core::arch::aarch64::uint8x16x2_t as uint8x32_t;
			use core::arch::aarch64::{vld2q_u8, vst2q_u8};

			#[inline(always)]
			#[target_feature(enable = "neon")]
			pub unsafe fn vload_aligned(src: *const uint8x32_t) -> uint8x32_t {
				unsafe { vld2q_u8(src as *const u8) }
			}

			#[inline(always)]
			#[target_feature(enable = "neon")]
			pub unsafe fn vload_unaligned(src: *const uint8x32_t) -> uint8x32_t {
				unsafe { vload_aligned(src) }
			}

			#[inline(always)]
			#[target_feature(enable = "neon")]
			pub unsafe fn vstore_aligned(dst: *mut uint8x32_t, value: uint8x32_t) {
				unsafe { vst2q_u8(dst as *mut u8, value) };
			}

			#[inline(always)]
			#[target_feature(enable = "neon")]
			pub unsafe fn vstore_unaligned(dst: *mut uint8x32_t, value: uint8x32_t) {
				unsafe { vstore_aligned(dst, value) };
			}
		},
		target_arch = "loongarch64" => {
			pub use core::arch::loongarch64::m256i as uint8x32_t;
			use core::arch::loongarch64::{lasx_xvld, lasx_xvst};

			#[inline(always)]
			#[target_feature(enable = "lasx")]
			pub unsafe fn vload_aligned(src: *const uint8x32_t) -> uint8x32_t {
				unsafe { lasx_xvld(src as *const i8) }
			}

			#[inline(always)]
			#[target_feature(enable = "lasx")]
			pub unsafe fn vload_unaligned(src: *const uint8x32_t) -> uint8x32_t {
				unsafe { vload_aligned(src) }
			}

			#[inline(always)]
			#[target_feature(enable = "lasx")]
			pub unsafe fn vstore_aligned(dst: *mut uint8x32_t, value: uint8x32_t) {
				unsafe { lasx_xvst(value, dst as *mut i8) };
			}

			#[inline(always)]
			#[target_feature(enable = "lasx")]
			pub unsafe fn vstore_unaligned(dst: *mut uint8x32_t, value: uint8x32_t) {
				unsafe { vstore_aligned(dst, value) };
			}
		},
		_ => {},
	}
}

pub mod simd512 {
	cfg_select! {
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
		target_arch = "aarch64" => {
			pub use core::arch::aarch64::uint8x16x4_t as uint8x64_t;
			use core::arch::aarch64::{vld4q_u8, vst4q_u8};

			#[inline(always)]
			#[target_feature(enable = "neon")]
			pub unsafe fn vload_aligned(src: *const uint8x64_t) -> uint8x64_t {
				unsafe { vld4q_u8(src as *const u8) }
			}

			#[inline(always)]
			#[target_feature(enable = "neon")]
			pub unsafe fn vload_unaligned(src: *const uint8x64_t) -> uint8x64_t {
				unsafe { vload_aligned(src) }
			}

			#[inline(always)]
			#[target_feature(enable = "neon")]
			pub unsafe fn vstore_aligned(dst: *mut uint8x64_t, value: uint8x64_t) {
				unsafe { vst4q_u8(dst as *mut u8, value) };
			}

			#[inline(always)]
			#[target_feature(enable = "neon")]
			pub unsafe fn vstore_unaligned(dst: *mut uint8x64_t, value: uint8x64_t) {
				unsafe { vstore_aligned(dst, value) };
			}
		},
		_ => {},
	}
}
