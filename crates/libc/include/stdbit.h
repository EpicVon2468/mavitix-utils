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

#include <stdint.h>

/*
 * This is my frustration comment.
 * It is where I express my frustration
 * that these functions are spelt `zeros`
 * instead of `zeroes`.
 * AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA
 */

__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
unsigned int stdc_leading_zeros_uc(unsigned char value);

__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
unsigned int stdc_leading_zeros_us(unsigned short int value);

#if __OPTIMISE_STDBIT_H__ && __has_builtin(__builtin_clz)
#define __libc_extern__ __BUILTIN_EXT__
#else
#define __libc_extern__ extern
#endif
__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ __libc_extern__
unsigned int stdc_leading_zeros_ui(unsigned int value)
#if __OPTIMISE_STDBIT_H__ && __has_builtin(__builtin_clz)
{
	return value == 0 ? (unsigned int) (sizeof(unsigned int) * 8)
					  : __builtin_clz(value);
}
#endif
;
#undef __libc_extern__

#if __OPTIMISE_STDBIT_H__ && __has_builtin(__builtin_clzl)
#define __libc_extern__ __BUILTIN_EXT__
#else
#define __libc_extern__ extern
#endif
__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ __libc_extern__
unsigned int stdc_leading_zeros_ul(unsigned long int value)
#if __OPTIMISE_STDBIT_H__ && __has_builtin(__builtin_clzl)
{
	return value == 0 ? (unsigned int) (sizeof(unsigned long int) * 8)
					  : __builtin_clzl(value);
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
unsigned int stdc_leading_zeros_ull(unsigned long long int value)
#if __OPTIMISE_STDBIT_H__ && __has_builtin(__builtin_clzll)
{
	return value == 0 ? (unsigned int) (sizeof(unsigned long long int) * 8)
					  : __builtin_clzll(value);
}
#endif
;
#undef __libc_extern__

#if __OPTIMISE_STDBIT_H__ && __has_builtin(__builtin_stdc_leading_zeros)
#define stdc_leading_zeros(value) __builtin_stdc_leading_zeros(value)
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

__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
unsigned int stdc_leading_ones_uc(unsigned char value);

__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
unsigned int stdc_leading_ones_us(unsigned short int value);

__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
unsigned int stdc_leading_ones_ui(unsigned int value);

__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
unsigned int stdc_leading_ones_ul(unsigned long int value);

__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
unsigned int stdc_leading_ones_ull(unsigned long long int value);

#if __OPTIMISE_STDBIT_H__ && __has_builtin(__builtin_stdc_leading_ones)
#define stdc_leading_ones(value) __builtin_stdc_leading_ones(value)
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
#define stdc_trailing_zeros(value) __builtin_stdc_trailing_zeros(value)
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

__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
unsigned int stdc_trailing_ones_uc(unsigned char value);

__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
unsigned int stdc_trailing_ones_us(unsigned short int value);

__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
unsigned int stdc_trailing_ones_ui(unsigned int value);

__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
unsigned int stdc_trailing_ones_ul(unsigned long int value);

__MUST_USE__ __UNSEQUENCED__ __CONST__ __NOTHROW__ extern
unsigned int stdc_trailing_ones_ull(unsigned long long int value);

#if __OPTIMISE_STDBIT_H__ && __has_builtin(__builtin_stdc_trailing_ones)
#define stdc_trailing_ones(value) __builtin_stdc_trailing_ones(value)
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
#define stdc_first_leading_zero(value) __builtin_stdc_first_leading_zero(value)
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
#define stdc_first_leading_one(value) __builtin_stdc_first_leading_one(value)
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
#define stdc_first_trailing_zero(value) __builtin_stdc_first_trailing_zero(value)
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
#define stdc_first_trailing_one(value) __builtin_stdc_first_trailing_one(value)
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

__EXT_CXX_END__
