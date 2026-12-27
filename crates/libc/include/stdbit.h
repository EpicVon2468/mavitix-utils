#pragma once
#include <internal/__defs.h>

__EXT_CXX_BEGIN__

#undef __libc_extern__

#undef __OPTIMISE_STDBIT_H__
#if defined(__OPTIMISE__) && !(defined(__MAVITIX_AVOID_BUILTINS) ||            \
								 defined(__MAVITIX_AVOID_BUILTINS_STDBIT_H))
#define __OPTIMISE_STDBIT_H__ 1
#else
#define __OPTIMISE_STDBIT_H__ 0
#endif

#define __STDC_VERSION_STDBIT_H__ 202311L

#define __STDC_ENDIAN_LITTLE__ 1234
#define __STDC_ENDIAN_BIG__ 4321
#if __libc_x86_64__ || __libc_riscv64__ || __libc_powerpc64__ ||               \
	__libc_loongarch64__
#define __STDC_ENDIAN_NATIVE__ __STDC_ENDIAN_LITTLE__
#elif __libc_s390x__
#define __STDC_ENDIAN_NATIVE__ __STDC_ENDIAN_BIG__
#elif __libc_aarch64__
/*
 * AArch64 is bi-endian, so if the compiler doesn't provide endian information,
 * the only safe solution is to error out.
 */
#if defined(__LITTLE_ENDIAN__) ||                                              \
	(defined(__BYTE_ORDER__) && __BYTE_ORDER__ + 0 == __STDC_ENDIAN_LITTLE__)
#define __STDC_ENDIAN_NATIVE__ __STDC_ENDIAN_LITTLE__
#elif defined(__BIG_ENDIAN__) ||                                               \
	(defined(__BYTE_ORDER__) && __BYTE_ORDER__ + 0 == __STDC_ENDIAN_BIG__)
#define __STDC_ENDIAN_NATIVE __STDC_ENDIAN_BIG__
#else
#error "Cannot determine endianness!"
#endif
#endif

#include <stdbool.h>
#include <stdint.h>

/*
 * This is my frustration comment.
 * It is where I express my frustration
 * that these functions are spelt `zeros`
 * instead of `zeroes`.
 * AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA
 */

#if __OPTIMISE_STDBIT_H__ && __has_builtin(__builtin_stdc_leading_zeros)
#define __libc_extern__ __BUILTIN_EXT__
#else
#define __libc_extern__ extern
#endif
__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
unsigned int stdc_leading_zeros_uc(unsigned char value)
#if __OPTIMISE_STDBIT_H__ && __has_builtin(__builtin_stdc_leading_zeros)
{
	return value == 0 ? 8 : __builtin_stdc_leading_zeros(value);
}
#endif
;
#undef __libc_extern__

#if __OPTIMISE_STDBIT_H__ && __has_builtin(__builtin_stdc_leading_zeros)
#define __libc_extern__ __BUILTIN_EXT__
#else
#define __libc_extern__ extern
#endif
__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ __libc_extern__
unsigned int stdc_leading_zeros_us(unsigned short int value)
#if __OPTIMISE_STDBIT_H__ && __has_builtin(__builtin_stdc_leading_zeros)
{
	return value == 0 ? (unsigned int) (sizeof(unsigned short int) * 8)
					  : __builtin_stdc_leading_zeros(value);
}
#endif
;
#undef __libc_extern__

#if __OPTIMISE_STDBIT_H__ && (__has_builtin(__builtin_clz) ||                  \
								 __has_builtin(__builtin_stdc_leading_zeros))
#define __libc_extern__ __BUILTIN_EXT__
#else
#define __libc_extern__ extern
#endif
__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ __libc_extern__
unsigned int stdc_leading_zeros_ui(unsigned int value)
#if __OPTIMISE_STDBIT_H__ && (__has_builtin(__builtin_clz) ||                  \
								 __has_builtin(__builtin_stdc_leading_zeros))
{
	return value == 0 ? (unsigned int) (sizeof(unsigned int) * 8) :
#if __has_builtin(__builtin_clz)
					  __builtin_clz(value);
#elif __has_builtin(__builtin_stdc_leading_zeros)
					  __builtin_stdc_leading_zeros(value);
#endif
}
#endif
;
#undef __libc_extern__

#if __OPTIMISE_STDBIT_H__ && (__has_builtin(__builtin_clzl) ||                 \
								 __has_builtin(__builtin_stdc_leading_zeros))
#define __libc_extern__ __BUILTIN_EXT__
#else
#define __libc_extern__ extern
#endif
__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ __libc_extern__
unsigned int stdc_leading_zeros_ul(unsigned long int value)
#if __OPTIMISE_STDBIT_H__ && (__has_builtin(__builtin_clzl) ||                 \
								 __has_builtin(__builtin_stdc_leading_zeros))
{
	return value == 0 ? (unsigned int) (sizeof(unsigned long int) * 8) :
#if __has_builtin(__builtin_ctzl)
					  __builtin_clzl(value);
#elif __has_builtin(__builtin_stdc_leading_zeros)
					  __builtin_stdc_leading_zeros(value);
#endif
}
#endif
;
#undef __libc_extern__

#if __OPTIMISE_STDBIT_H__ && (__has_builtin(__builtin_clzll) ||                \
								 __has_builtin(__builtin_stdc_leading_zeros))
#define __libc_extern__ __BUILTIN_EXT__
#else
#define __libc_extern__ extern
#endif
__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ __libc_extern__
unsigned int stdc_leading_zeros_ull(unsigned long long int value)
#if __OPTIMISE_STDBIT_H__ && (__has_builtin(__builtin_clzll) ||                \
								 __has_builtin(__builtin_stdc_leading_zeros))
{
	return value == 0 ? (unsigned int) (sizeof(unsigned long long int) * 8) :
#if __has_builtin(__builtin_ctzll)
					  __builtin_clzll(value);
#elif __has_builtin(__builtin_stdc_leading_zeros)
					  __builtin_stdc_leading_zeros(value);
#endif
}
#endif
;
#undef __libc_extern__

#if __OPTIMISE_STDBIT_H__ && __has_builtin(__builtin_stdc_leading_zeros)
#define stdc_leading_zeros(value) __builtin_stdc_leading_zeros((value))
#else
#define stdc_leading_zeros(value) (_Generic( \
	value, \
	unsigned char: stdc_leading_zeros_uc, \
	signed char: stdc_leading_zeros_uc, \
	unsigned short int: stdc_leading_zeros_us, \
	signed short int: stdc_leading_zeros_us, \
	unsigned int: stdc_leading_zeros_ui, \
	signed int: stdc_leading_zeros_ui, \
	unsigned long int: stdc_leading_zeros_ul, \
	signed long int: stdc_leading_zeros_ul, \
	unsigned long long int: stdc_leading_zeros_ull, \
	signed long long int: stdc_leading_zeros_ull, \
)(value))
#endif

#if __OPTIMISE_STDBIT_H__
#define __libc_extern__ __BUILTIN_EXT__
#else
#define __libc_extern__ extern
#endif
__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ __libc_extern__
unsigned int stdc_leading_ones_uc(unsigned char value)
#if __OPTIMISE_STDBIT_H__
{
	return stdc_leading_zeros_uc(~value);
}
#endif
;
#undef __libc_extern__

#if __OPTIMISE_STDBIT_H__
#define __libc_extern__ __BUILTIN_EXT__
#else
#define __libc_extern__ extern
#endif
__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ __libc_extern__
unsigned int stdc_leading_ones_us(unsigned short int value)
#if __OPTIMISE_STDBIT_H__
{
	return stdc_leading_zeros_us(~value);
}
#endif
;
#undef __libc_extern__

#if __OPTIMISE_STDBIT_H__
#define __libc_extern__ __BUILTIN_EXT__
#else
#define __libc_extern__ extern
#endif
__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ __libc_extern__
unsigned int stdc_leading_ones_ui(unsigned int value)
#if __OPTIMISE_STDBIT_H__
{
	return stdc_leading_zeros_ui(~value);
}
#endif
;
#undef __libc_extern__

#if __OPTIMISE_STDBIT_H__
#define __libc_extern__ __BUILTIN_EXT__
#else
#define __libc_extern__ extern
#endif
__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ __libc_extern__
unsigned int stdc_leading_ones_ul(unsigned long int value)
#if __OPTIMISE_STDBIT_H__
{
	return stdc_leading_zeros_ul(~value);
}
#endif
;
#undef __libc_extern__

#if __OPTIMISE_STDBIT_H__
#define __libc_extern__ __BUILTIN_EXT__
#else
#define __libc_extern__ extern
#endif
__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ __libc_extern__
unsigned int stdc_leading_ones_ull(unsigned long long int value)
#if __OPTIMISE_STDBIT_H__
{
	return stdc_leading_zeros_ull(~value);
}
#endif
;
#undef __libc_extern__

#if __OPTIMISE_STDBIT_H__ && __has_builtin(__builtin_stdc_leading_ones)
#define stdc_leading_ones(value) __builtin_stdc_leading_ones((value))
#elif __OPTIMISE_STDBIT_H__ && __has_builtin(__builtin_stdc_leading_zeros)
#define stdc_leading_ones(value) __builtin_stdc_leading_zeros(~(value))
#else
#define stdc_leading_ones(value) (_Generic( \
	value, \
	unsigned char: stdc_leading_ones_uc, \
	signed char: stdc_leading_ones_uc, \
	unsigned short int: stdc_leading_ones_us, \
	signed short int: stdc_leading_ones_us, \
	unsigned int: stdc_leading_ones_ui, \
	signed int: stdc_leading_ones_ui, \
	unsigned long int: stdc_leading_ones_ul, \
	signed long int: stdc_leading_ones_ul, \
	unsigned long long int: stdc_leading_ones_ull, \
	signed long long int: stdc_leading_ones_ull, \
)(value))
#endif

__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
unsigned int stdc_trailing_zeros_uc(unsigned char value);

__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
unsigned int stdc_trailing_zeros_us(unsigned short int value);

#if __OPTIMISE_STDBIT_H__ && __has_builtin(__builtin_ctz)
#define __libc_extern__ __BUILTIN_EXT__
#else
#define __libc_extern__ extern
#endif
__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ __libc_extern__
unsigned int stdc_trailing_zeros_ui(unsigned int value)
#if __OPTIMISE_STDBIT_H__ && __has_builtin(__builtin_ctz)
{
	return value == 0 ? (unsigned int) (sizeof(unsigned int) * 8)
					  : __builtin_ctz(value);
}
#endif
;
#undef __libc_extern__

#if __OPTIMISE_STDBIT_H__ && __has_builtin(__builtin_ctzl)
#define __libc_extern__ __BUILTIN_EXT__
#else
#define __libc_extern__ extern
#endif
__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ __libc_extern__
unsigned int stdc_trailing_zeros_ul(unsigned long int value)
#if __OPTIMISE_STDBIT_H__ && __has_builtin(__builtin_ctzl)
{
	return value == 0 ? (unsigned int) (sizeof(unsigned long int) * 8)
					  : __builtin_ctzl(value);
}
#endif
;
#undef __libc_extern__

#if __OPTIMISE_STDBIT_H__ && __has_builtin(__builtin_ctzll)
#define __libc_extern__ __BUILTIN_EXT__
#else
#define __libc_extern__ extern
#endif
__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ __libc_extern__
unsigned int stdc_trailing_zeros_ull(unsigned long long int value)
#if __OPTIMISE_STDBIT_H__ && __has_builtin(__builtin_ctzll)
{
	return value == 0 ? (unsigned int) (sizeof(unsigned long long int) * 8)
					  : __builtin_ctzll(value);
}
#endif
;
#undef __libc_extern__

#if __OPTIMISE_STDBIT_H__ && __has_builtin(__builtin_stdc_trailing_zeros)
#define stdc_trailing_zeros(value) __builtin_stdc_trailing_zeros((value))
#else
#define stdc_trailing_zeros(value) (_Generic( \
	value, \
	unsigned char: stdc_trailing_zeros_uc, \
	signed char: stdc_trailing_zeros_uc, \
	unsigned short int: stdc_trailing_zeros_us, \
	signed short int: stdc_trailing_zeros_us, \
	unsigned int: stdc_trailing_zeros_ui, \
	signed int: stdc_trailing_zeros_ui, \
	unsigned long int: stdc_trailing_zeros_ul, \
	signed long int: stdc_trailing_zeros_ul, \
	unsigned long long int: stdc_trailing_zeros_ull, \
	signed long long int: stdc_trailing_zeros_ull, \
)(value))
#endif

#if __OPTIMISE_STDBIT_H__
#define __libc_extern__ __BUILTIN_EXT__
#else
#define __libc_extern__ extern
#endif
__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ __libc_extern__
unsigned int stdc_trailing_ones_uc(unsigned char value)
#if __OPTIMISE_STDBIT_H__
{
	return stdc_trailing_zeros_uc(~value);
}
#endif
;
#undef __libc_extern__

#if __OPTIMISE_STDBIT_H__
#define __libc_extern__ __BUILTIN_EXT__
#else
#define __libc_extern__ extern
#endif
__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ __libc_extern__
unsigned int stdc_trailing_ones_us(unsigned short int value)
#if __OPTIMISE_STDBIT_H__
{
	return stdc_trailing_zeros_us(~value);
}
#endif
;
#undef __libc_extern__

#if __OPTIMISE_STDBIT_H__
#define __libc_extern__ __BUILTIN_EXT__
#else
#define __libc_extern__ extern
#endif
__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ __libc_extern__
unsigned int stdc_trailing_ones_ui(unsigned int value)
#if __OPTIMISE_STDBIT_H__
{
	return stdc_trailing_zeros_ui(~value);
}
#endif
;
#undef __libc_extern__

#if __OPTIMISE_STDBIT_H__
#define __libc_extern__ __BUILTIN_EXT__
#else
#define __libc_extern__ extern
#endif
__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ __libc_extern__
unsigned int stdc_trailing_ones_ul(unsigned long int value)
#if __OPTIMISE_STDBIT_H__
{
	return stdc_trailing_zeros_ul(~value);
}
#endif
;
#undef __libc_extern__

#if __OPTIMISE_STDBIT_H__
#define __libc_extern__ __BUILTIN_EXT__
#else
#define __libc_extern__ extern
#endif
__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ __libc_extern__
unsigned int stdc_trailing_ones_ull(unsigned long long int value)
#if __OPTIMISE_STDBIT_H__
{
	return stdc_trailing_zeros_ull(~value);
}
#endif
;
#undef __libc_extern__

#if __OPTIMISE_STDBIT_H__ && __has_builtin(__builtin_stdc_trailing_ones)
#define stdc_trailing_ones(value) __builtin_stdc_trailing_ones((value))
#else
#define stdc_trailing_ones(value) (_Generic( \
	value, \
	unsigned char: stdc_trailing_ones_uc, \
	signed char: stdc_trailing_ones_uc, \
	unsigned short int: stdc_trailing_ones_us, \
	signed short int: stdc_trailing_ones_us, \
	unsigned int: stdc_trailing_ones_ui, \
	signed int: stdc_trailing_ones_ui, \
	unsigned long int: stdc_trailing_ones_ul, \
	signed long int: stdc_trailing_ones_ul, \
	unsigned long long int: stdc_trailing_ones_ull, \
	signed long long int: stdc_trailing_ones_ull, \
)(value))
#endif

__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
unsigned int stdc_first_leading_zero_uc(unsigned char value);

__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
unsigned int stdc_first_leading_zero_us(unsigned short int value);

__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
unsigned int stdc_first_leading_zero_ui(unsigned int value);

__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
unsigned int stdc_first_leading_zero_ul(unsigned long int value);

__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
unsigned int stdc_first_leading_zero_ull(unsigned long long int value);

#if __OPTIMISE_STDBIT_H__ && __has_builtin(__builtin_stdc_first_leading_zero)
#define stdc_first_leading_zero(value) __builtin_stdc_first_leading_zero((value))
#else
#define stdc_first_leading_zero(value) (_Generic( \
	value, \
	unsigned char: stdc_first_leading_zero_uc, \
	signed char: stdc_first_leading_zero_uc, \
	unsigned short int: stdc_first_leading_zero_us, \
	signed short int: stdc_first_leading_zero_us, \
	unsigned int: stdc_first_leading_zero_ui, \
	signed int: stdc_first_leading_zero_ui, \
	unsigned long int: stdc_first_leading_zero_ul, \
	signed long int: stdc_first_leading_zero_ul, \
	unsigned long long int: stdc_first_leading_zero_ull, \
	signed long long int: stdc_first_leading_zero_ull, \
)(value))
#endif

__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
unsigned int stdc_first_leading_one_uc(unsigned char value);

__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
unsigned int stdc_first_leading_one_us(unsigned short int value);

#if __OPTIMISE_STDBIT_H__ && __has_builtin(__builtin_clz)
#define __libc_extern__ __BUILTIN_EXT__
#else
#define __libc_extern__ extern
#endif
__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ __libc_extern__
unsigned int stdc_first_leading_one_ui(unsigned int value)
#if __OPTIMISE_STDBIT_H__ && __has_builtin(__builtin_clz)
{
	return value == 0 ? 0 : __builtin_clz(value) + 1;
}
#endif
;
#undef __libc_extern__

#if __OPTIMISE_STDBIT_H__ && __has_builtin(__builtin_clzl)
#define __libc_extern __BUILTIN_EXT__
#else
#define __libc_extern__ extern
#endif
__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ __libc_extern__
unsigned int stdc_first_leading_one_ul(unsigned long int value)
#if __OPTIMISE_STDBIT_H__ && __has_builtin(__builtin_clzl)
{
	return value == 0 ? 0 : __builtin_clzl(value) + 1;
}
#endif
;
#undef __libc_extern__

#if __OPTIMISE_STDBIT_H__ && __has_builtin(__builtin_clzll)
#define __libc_extern__ __BUILTIN_EXT__
#else
#define __libc_extern__ extern
#endif
__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ __libc_extern__
unsigned int stdc_first_leading_one_ull(unsigned long long int value)
#if __OPTIMISE_STDBIT_H__ && __has_builtin(__builtin_clzll)
{
	return value == 0 ? 0 : __builtin_clzll(value) + 1;
}
#endif
;
#undef __libc_extern__

#if __OPTIMISE_STDBIT_H__ && __has_builtin(__builtin_stdc_first_leading_one)
#define stdc_first_leading_one(value) __builtin_stdc_first_leading_one((value))
#else
#define stdc_first_leading_one(value) (_Generic( \
	value, \
	unsigned char: stdc_first_leading_one_uc, \
	signed char: stdc_first_leading_one_uc, \
	unsigned short int: stdc_first_leading_one_us, \
	signed short int: stdc_first_leading_one_us, \
	unsigned int: stdc_first_leading_one_ui, \
	signed int: stdc_first_leading_one_ui, \
	unsigned long int: stdc_first_leading_one_ul, \
	signed long int: stdc_first_leading_one_ul, \
	unsigned long long int: stdc_first_leading_one_ull, \
	signed long long int: stdc_first_leading_one_ull, \
)(value))
#endif

__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
unsigned int stdc_first_trailing_zero_uc(unsigned char value);

__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
unsigned int stdc_first_trailing_zero_us(unsigned short int value);

__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
unsigned int stdc_first_trailing_zero_ui(unsigned int value);

__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
unsigned int stdc_first_trailing_zero_ul(unsigned long int value);

__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
unsigned int stdc_first_trailing_zero_ull(unsigned long long int value);

#if __OPTIMISE_STDBIT_H__ && __has_builtin(__builtin_stdc_first_trailing_zero)
#define stdc_first_trailing_zero(value) __builtin_stdc_first_trailing_zero((value))
#else
#define stdc_first_trailing_zero(value) (_Generic( \
	value, \
	unsigned char: stdc_first_trailing_zero_uc, \
	signed char: stdc_first_trailing_zero_uc, \
	unsigned short int: stdc_first_trailing_zero_us, \
	signed short int: stdc_first_trailing_zero_us, \
	unsigned int: stdc_first_trailing_zero_ui, \
	signed int: stdc_first_trailing_zero_ui, \
	unsigned long int: stdc_first_trailing_zero_ul, \
	signed long int: stdc_first_trailing_zero_ul, \
	unsigned long long int: stdc_first_trailing_zero_ull, \
	signed long long int: stdc_first_trailing_zero_ull, \
)(value))
#endif

__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
unsigned int stdc_first_trailing_one_uc(unsigned char value);

__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
unsigned int stdc_first_trailing_one_us(unsigned short int value);

#if __OPTIMISE_STDBIT_H__ && __has_builtin(__builtin_ctz)
#define __libc_extern__ __BUILTIN_EXT__
#else
#define __libc_extern__ extern
#endif
__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ __libc_extern__
unsigned int stdc_first_trailing_one_ui(unsigned int value)
#if __OPTIMISE_STDBIT_H__ && __has_builtin(__builtin_ctz)
{
	return value == 0 ? 0 : __builtin_ctz(value) + 1;
}
#endif
;
#undef __libc_extern__

#if __OPTIMISE_STDBIT_H__ && __has_builtin(__builtin_ctzl)
#define __libc_extern__ __BUILTIN_EXT__
#else
#define __libc_extern__ extern
#endif
__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ __libc_extern__
unsigned int stdc_first_trailing_one_ul(unsigned long int value)
#if __OPTIMISE_STDBIT_H__ && __has_builtin(__builtin_ctzl)
{
	return value == 0 ? 0 : __builtin_ctzl(value) + 1;
}
#endif
;
#undef __libc_extern__

#if __OPTIMISE_STDBIT_H__ && __has_builtin(__builtin_ctzll)
#define __libc_extern__ __BUILTIN_EXT__
#else
#define __libc_extern__ extern
#endif
__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ __libc_extern__
unsigned int stdc_first_trailing_one_ull(unsigned long long int value)
#if __OPTIMISE_STDBIT_H__ && __has_builtin(__builtin_ctzll)
{
	return value == 0 ? 0 : __builtin_ctzll(value) + 1;
}
#endif
;
#undef __libc_extern__

#if __OPTIMISE_STDBIT_H__ && __has_builtin(__builtin_stdc_first_trailing_one)
#define stdc_first_trailing_one(value) __builtin_stdc_first_trailing_one((value))
#else
#define stdc_first_trailing_one(value) (_Generic( \
	value, \
	unsigned char: stdc_first_trailing_one_uc, \
	signed char: stdc_first_trailing_one_uc, \
	unsigned short int: stdc_first_trailing_one_us, \
	signed short int: stdc_first_trailing_one_us, \
	unsigned int: stdc_first_trailing_one_ui, \
	signed int: stdc_first_trailing_one_ui, \
	unsigned long int: stdc_first_trailing_one_ul, \
	signed long int: stdc_first_trailing_one_ul, \
	unsigned long long int: stdc_first_trailing_one_ull, \
	signed long long int: stdc_first_trailing_one_ull, \
)(value))
#endif

__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
unsigned int stdc_count_zeros_uc(unsigned char value);

__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
unsigned int stdc_count_zeros_us(unsigned short int value);

__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
unsigned int stdc_count_zeros_ui(unsigned int value);

__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
unsigned int stdc_count_zeros_ul(unsigned long int value);

__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
unsigned int stdc_count_zeros_ull(unsigned long long int value);

#if __OPTIMISE_STDBIT_H__ && __has_builtin(__builtin_stdc_count_zeros)
#define stdc_count_zeros(value) __builtin_stdc_count_zeros((value))
#else
#define stdc_count_zeros(value) (_Generic( \
	value, \
	unsigned char: stdc_count_zeros_uc, \
	signed char: stdc_count_zeros_uc, \
	unsigned short int: stdc_count_zeros_us, \
	signed short int: stdc_count_zeros_us, \
	unsigned int: stdc_count_zeros_ui, \
	signed int: stdc_count_zeros_ui, \
	unsigned long int: stdc_count_zeros_ul, \
	signed long int: stdc_count_zeros_ul, \
	unsigned long long int: stdc_count_zeros_ull, \
	signed long long int: stdc_count_zeros_ull, \
)(value))
#endif

__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
unsigned int stdc_count_ones_uc(unsigned char value);

__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
unsigned int stdc_count_ones_us(unsigned short int value);

__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
unsigned int stdc_count_ones_ui(unsigned int value);

__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
unsigned int stdc_count_ones_ul(unsigned long int value);

__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
unsigned int stdc_count_ones_ull(unsigned long long int value);

#if __OPTIMISE_STDBIT_H__ && __has_builtin(__builtin_stdc_count_ones)
#define stdc_count_ones(value) __builtin_stdc_count_ones((value))
#else
#define stdc_count_ones(value) (_Generic( \
	value, \
	unsigned char: stdc_count_ones_uc, \
	signed char: stdc_count_ones_uc, \
	unsigned short int: stdc_count_ones_us, \
	signed short int: stdc_count_ones_us, \
	unsigned int: stdc_count_ones_ui, \
	signed int: stdc_count_ones_ui, \
	unsigned long int: stdc_count_ones_ul, \
	signed long int: stdc_count_ones_ul, \
	unsigned long long int: stdc_count_ones_ull, \
	signed long long int: stdc_count_ones_ull, \
)(value))
#endif

__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
bool stdc_has_single_bit_uc(unsigned char value);

__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
bool stdc_has_single_bit_us(unsigned short int value);

__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
bool stdc_has_single_bit_ui(unsigned int value);

__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
bool stdc_has_single_bit_ul(unsigned long int value);

__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
bool stdc_has_single_bit_ull(unsigned long long int value);

#if __OPTIMISE_STDBIT_H__ && __has_builtin(__builtin_stdc_has_single_bit)
#define stdc_has_single_bit(value) __builtin_stdc_has_single_bit((value))
#else
#define stdc_has_single_bit(value) (_Generic( \
	value, \
	unsigned char: stdc_has_single_bit_uc, \
	signed char: stdc_has_single_bit_uc, \
	unsigned short int: stdc_has_single_bit_us, \
	signed short int: stdc_has_single_bit_us, \
	unsigned int: stdc_has_single_bit_ui, \
	signed int: stdc_has_single_bit_ui, \
	unsigned long int: stdc_has_single_bit_ul, \
	signed long int: stdc_has_single_bit_ul, \
	unsigned long long int: stdc_has_single_bit_ull, \
	signed long long int: stdc_has_single_bit_ull, \
)(value))
#endif

__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
unsigned int stdc_bit_width_uc(unsigned char value);

__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
unsigned int stdc_bit_width_us(unsigned short int value);

__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
unsigned int stdc_bit_width_ui(unsigned int value);

__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
unsigned int stdc_bit_width_ul(unsigned long int value);

__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
unsigned int stdc_bit_width_ull(unsigned long long int value);

#if __OPTIMISE_STDBIT_H__ && __has_builtin(__builtin_stdc_bit_width)
#define stdc_bit_width(value) __builtin_stdc_bit_width((value))
#else
#define stdc_bit_width(value) (_Generic( \
	value, \
	unsigned char: stdc_bit_width_uc, \
	signed char: stdc_bit_width_uc, \
	unsigned short int: stdc_bit_width_us, \
	signed short int: stdc_bit_width_us, \
	unsigned int: stdc_bit_width_ui, \
	signed int: stdc_bit_width_ui, \
	unsigned long int: stdc_bit_width_ul, \
	signed long int: stdc_bit_width_ul, \
	unsigned long long int: stdc_bit_width_ull, \
	signed long long int: stdc_bit_width_ull, \
)(value))
#endif

__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
unsigned char stdc_bit_floor_uc(unsigned char value);

__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
unsigned short int stdc_bit_floor_us(unsigned short int value);

__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
unsigned int stdc_bit_floor_ui(unsigned int value);

__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
unsigned long int stdc_bit_floor_ul(unsigned long int value);

__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
unsigned long long int stdc_bit_floor_ull(unsigned long long int value);

#if __OPTIMISE_STDBIT_H__ && __has_builtin(__builtin_stdc_bit_floor)
#define stdc_bit_floor(value) __builtin_stdc_bit_floor((value))
#else
#define stdc_bit_floor(value) (_Generic( \
	value, \
	unsigned char: stdc_bit_floor_uc, \
	signed char: stdc_bit_floor_uc, \
	unsigned short int: stdc_bit_floor_us, \
	signed short int: stdc_bit_floor_us, \
	unsigned int: stdc_bit_floor_ui, \
	signed int: stdc_bit_floor_ui, \
	unsigned long int: stdc_bit_floor_ul, \
	signed long int: stdc_bit_floor_ul, \
	unsigned long long int: stdc_bit_floor_ull, \
	signed long long int: stdc_bit_floor_ull, \
)(value))
#endif

__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
unsigned char stdc_bit_ceil_uc(unsigned char value);

__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
unsigned short int stdc_bit_ceil_us(unsigned short int value);

__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
unsigned int stdc_bit_ceil_ui(unsigned int value);

__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
unsigned long int stdc_bit_ceil_ul(unsigned long int value);

__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
unsigned long long int stdc_bit_ceil_ull(unsigned long long int value);

#if __OPTIMISE_STDBIT_H__ && __has_builtin(__builtin_stdc_bit_ceil)
#define stdc_bit_ceil(value) __builtin_stdc_bit_ceil((value))
#else
#define stdc_bit_ceil(value) (_Generic( \
	value, \
	unsigned char: stdc_bit_ceil_uc, \
	signed char: stdc_bit_ceil_uc, \
	unsigned short int: stdc_bit_ceil_us, \
	signed short int: stdc_bit_ceil_us, \
	unsigned int: stdc_bit_ceil_ui, \
	signed int: stdc_bit_ceil_ui, \
	unsigned long int: stdc_bit_ceil_ul, \
	signed long int: stdc_bit_ceil_ul, \
	unsigned long long int: stdc_bit_ceil_ull, \
	signed long long int: stdc_bit_ceil_ull, \
)(value))
#endif

__EXT_CXX_END__
