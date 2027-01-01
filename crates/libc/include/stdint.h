#pragma once
#include <internal/__defs.h>

__EXT_CXX_BEGIN__

#define __STDC_VERSION_STDINT_H__ 202311L

/*
 * FIXME: PowerPC's ABI defines specific values for `int_fastN_t` types which
 * conflicts with the architecture-agnostic implementation mavitix-libc uses.
 */

#ifdef __INT8_TYPE__
typedef __INT8_TYPE__ int8_t;
#else
typedef signed char int8_t;
#endif /* int8_t */
#define INT8_WIDTH 8

#ifdef __UINT8_TYPE__
typedef __UINT8_TYPE__ uint8_t;
#else
typedef unsigned char uint8_t;
#endif /* uint8_t */
#define UINT8_WIDTH 8

#ifdef __INT16_TYPE__
typedef __INT16_TYPE__ int16_t;
#else
typedef signed short int int16_t;
#endif /* int16_t */
#define INT16_WIDTH 16

#ifdef __UINT16_TYPE__
typedef __UINT16_TYPE__ uint16_t;
#else
typedef unsigned short int uint16_t;
#endif /* uint16_t */
#define UINT16_WIDTH 16

#ifdef __INT32_TYPE__
typedef __INT32_TYPE__ int32_t;
#else
typedef signed int int32_t;
#endif /* int32_t */
#define INT32_WIDTH 32

#ifdef __UINT32_TYPE__
typedef __UINT32_TYPE__ uint32_t;
#else
typedef unsigned int uint32_t;
#endif /* uint32_t */
#define UINT32_WIDTH 32

#ifdef __INT64_TYPE__
typedef __INT64_TYPE__ int64_t;
#else
typedef signed long int int64_t;
#endif /* int64_t */
#define INT64_WIDTH 64

#ifdef __UINT64_TYPE__
typedef __UINT64_TYPE__ uint64_t;
#else
typedef unsigned long int uint64_t;
#endif /* uint64_t */
#define UINT64_WIDTH 64

/*
 * -----------------------------
 * | Arch        | _BitInt ABI |
 * |---------------------------|
 * | x86-64      | compatible* |
 * | aarch64     | compatible  |
 * | riscv64     | compatible  |
 * | powerpc64   | unspecified |
 * | loongarch64 | unknown     |
 * | s390x       | compatible  |
 * -----------------------------
 * NOTE(x86-64): `_BitInt(128)` isn't compatible unless 16-byte aligned.
 * NOTE(loongarch64): https://github.com/loongson/la-abi-specs/issues/13
 */

#undef INT128_WIDTH
#ifdef __INT128_TYPE__
typedef __INT128_TYPE__ int128_t;
#define INT128_WIDTH 128
#elif defined(__SIZEOF_INT128__) || __has_keyword(__int128)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wpedantic"
typedef signed __int128 int128_t;
#pragma GCC diagnostic pop
#define INT128_WIDTH 128
#elif (__C23__ || __has_keyword(_BitInt)) && !__libc_powerpc64__ &&            \
	!__libc_loongarch64__
#if !__libc_x86_64__
typedef signed _BitInt(128) int128_t;
#define INT128_WIDTH 128
#elif __libc_x86_64__ && __HAS_ALIGNED_ATTR__
typedef signed _BitInt(128) int128_t __ALIGNED__(16);
#define INT128_WIDTH 128
#endif
#endif /* int128_t */

#undef UINT128_WIDTH
#ifdef __UINT128_TYPE__
typedef __UINT128_TYPE__ uint128_t;
#define UINT128_WIDTH 128
#elif defined(__SIZEOF_INT128__) || __has_keyword(__int128)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wpedantic"
typedef unsigned __int128 uint128_t;
#pragma GCC diagnostic pop
#define UINT128_WIDTH 128
#elif (__C23__ || __has_keyword(_BitInt)) && !__libc_powerpc64__ &&            \
	!__libc_loongarch64__
#if !__libc_x86_64__
typedef unsigned _BitInt(128) uint128_t;
#define UINT128_WIDTH 128
#elif __libc_x86_64__ && __HAS_ALIGNED_ATTR__
typedef unsigned _BitInt(128) uint128_t __ALIGNED__(16);
#define UINT128_WIDTH 128
#endif
#endif /* uint128_t */

typedef int8_t int_least8_t;
#define INT_LEAST8_WIDTH INT8_WIDTH
typedef uint8_t uint_least8_t;
#define UINT_LEAST8_WIDTH UINT8_WIDTH

typedef int8_t int_fast8_t;
#define INT_FAST8_WIDTH INT8_WIDTH
typedef uint8_t uint_fast8_t;
#define UINT_FAST8_WIDTH UINT8_WIDTH

typedef int16_t int_least16_t;
#define INT_LEAST16_WIDTH INT16_WIDTH
typedef uint16_t uint_least16_t;
#define UINT_LEAST16_WIDTH UINT16_WIDTH

typedef int16_t int_fast16_t;
#define INT_FAST16_WIDTH INT16_WIDTH
typedef uint16_t uint_fast16_t;
#define UINT_FAST16_WIDTH UINT16_WIDTH

typedef int32_t int_least32_t;
#define INT_LEAST32_WIDTH INT32_WIDTH
typedef uint32_t uint_least32_t;
#define UINT_LEAST32_WIDTH UINT32_WIDTH

typedef int32_t int_fast32_t;
#define INT_FAST32_WIDTH INT32_WIDTH
typedef uint32_t uint_fast32_t;
#define UINT_FAST32_WIDTH UINT32_WIDTH

typedef int64_t int_least64_t;
#define INT_LEAST64_WIDTH INT64_WIDTH
typedef uint64_t uint_least64_t;
#define UINT_LEAST64_WIDTH UINT64_WIDTH

typedef int64_t int_fast64_t;
#define INT_FAST64_WIDTH INT64_WIDTH
typedef uint64_t uint_fast64_t;
#define UINT_FAST64_WIDTH UINT64_WIDTH

#ifdef INT128_WIDTH
typedef int128_t int_fast128_t;
#define INT_FAST128_WIDTH INT128_WIDTH
#endif /* int_fast128_t */
#ifdef UINT128_WIDTH
typedef uint128_t uint_fast128_t;
#define UINT_FAST128_WIDTH UINT128_WIDTH
#endif /* uint_fast128_t */

#ifdef INT128_WIDTH
typedef int128_t int_least128_t;
#define INT_LEAST128_WIDTH INT128_WIDTH
#endif /* int_least128_t */
#ifdef UINT128_WIDTH
typedef uint128_t uint_least128_t;
#define UINT_LEAST128_WIDTH UINT128_WIDTH
#endif /* uint_least128_t */

#ifdef __LP64__
typedef signed long int intptr_t;
typedef unsigned long int uintptr_t;
typedef signed long int intmax_t;
typedef unsigned long int uintmax_t;
#define INTPTR_WIDTH 64
#define INTMAX_WIDTH 64
#elif defined(__LLP128__)
#if __C99__
typedef signed long long int intptr_t;
typedef unsigned long long int uintptr_t;
typedef signed long long int intmax_t;
typedef unsigned long long int uintmax_t;
#elif defined(INT128_WIDTH) && defined(UINT128_WIDTH)
typedef int128_t intptr_t;
typedef uint128_t uintptr_t;
typedef int128_t intmax_t;
typedef uint128_t uintmax_t;
#else
#error "LLP128 requires a 128-bit datatype for `{,u}intptr_t` & `{,u}intmax_t`"
#endif
#define INTPTR_WIDTH 128
#define INTMAX_WIDTH 128
#endif /* intptr_t & uintptr_t & intmax_t & uintmax_t */
#define UINTPTR_WIDTH INTPTR_WIDTH
#define UINTMAX_WIDTH INTMAX_WIDTH

#ifdef __LP64__
#define PTRDIFF_WIDTH 64
#define SIZE_WIDTH 64
#elif defined(__LLP128__)
#define PTRDIFF_WIDTH 128
#define SIZE_WIDTH 128
#endif /* PTRDIFF_WIDTH & SIZE_WIDTH */

#include <internal/__wchar_t.h>
#define WCHAR_WIDTH 32

#ifdef __INT8_MAX__
#define INT8_MAX (__INT8_MAX__)
#else
#define INT8_MAX 127
#endif
#ifdef __UINT8_MAX__
#define UINT8_MAX (__UINT8_MAX__)
#else
#define UINT8_MAX 255
#endif

#ifdef __INT16_MAX__
#define INT16_MAX (__INT16_MAX__)
#else
#define INT16_MAX 32767
#endif
#ifdef __UINT16_MAX__
#define UINT16_MAX (__UINT16_MAX__)
#else
#define UINT16_MAX 65535
#endif

#ifdef __INT32_MAX__
#define INT32_MAX (__INT32_MAX__)
#else
#define INT32_MAX 2147483647
#endif
#ifdef __UINT32_MAX__
#define UINT32_MAX (__UINT32_MAX__)
#else
#define UINT32_MAX 4294967295U
#endif

#ifdef __INT64_MAX__
#define INT64_MAX (__INT64_MAX__)
#else
#define INT64_MAX 9223372036854775807L
#endif
#ifdef __UINT64_MAX__
#define UINT64_MAX (__UINT64_MAX__)
#else
#define UINT64_MAX 18446744073709551615UL
#endif

#if __has_builtin(__builtin_typeck)

#define INT8_C(value) __builtin_typeck((value), int_least8_t)
#define UINT8_C(value) __builtin_typeck((value), uint_least8_t)

#define INT16_C(value) __builtin_typeck((value), int_least16_t)
#define UINT16_C(value) __builtin_typeck((value), uint_least16_t)

#define INT32_C(value) __builtin_typeck((value), int_least32_t)
#define UINT32_C(value) __builtin_typeck((value), uint_least32_t)

#define INT64_C(value) __builtin_typeck((value), int_least64_t)
#define UINT64_C(value) __builtin_typeck((value), uint_least64_t)

#define INTMAX_C(value) __builtin_typeck((value), intmax_t)
#define UINTMAX_C(value) __builtin_typeck((value), uintmax_t)

#else

#define INT8_C(value) (value)
#define UINT8_C(value) (value)

#define INT16_C(value) (value)
#define UINT16_C(value) (value)

#define INT32_C(value) (value)
#define UINT32_C(value) (value)

#define INT64_C(value) (value##L)
#define UINT64_C(value) (value##UL)

#define INTMAX_C(value) (value##L)
#define UINTMAX_C(value) (value##UL)

#endif

__EXT_CXX_END__
