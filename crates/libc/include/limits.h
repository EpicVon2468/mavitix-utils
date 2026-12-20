#pragma once
#include <internal/__defs.h>

#define __STDC_VERSION_LIMITS_H__ 202311L

#ifdef __BOOL_WIDTH__
#define BOOL_WIDTH __BOOL_WIDTH__
#else
#define BOOL_WIDTH 1
#endif /* BOOL_WIDTH */

/* C spec requires this now. */
#define CHAR_BIT 8
#define CHAR_WIDTH CHAR_BIT
#define SCHAR_WIDTH CHAR_BIT
#define UCHAR_WIDTH CHAR_BIT

#define SHRT_WIDTH 16
#define USHRT_WIDTH SHRT_WIDTH

#define INT_WIDTH 32
#define UINT_WIDTH INT_WIDTH

#ifdef __LONG_WIDTH__
#define LONG_WIDTH (__LONG_WIDTH__)
#else
#define LONG_WIDTH 64
#endif /* LONG_WIDTH */
#define ULONG_WIDTH LONG_WIDTH

#ifdef __LLONG_WIDTH__
#define LLONG_WIDTH (__LLONG_WIDTH__)
#elif defined(__LP64__)
#define LLONG_WIDTH 64
#elif defined(__LLP128__)
#define LLONG_WIDTH 128
#endif /* LLONG_WIDTH */
#define ULLONG_WIDTH LLONG_WIDTH

#if defined(__BITINT_MAXWIDTH__) && __BITINT_MAXWIDTH__ + 0 >= ULLONG_WIDTH
#define BITINT_MAXWIDTH (__BITINT_MAXWIDTH__)
#else
#define BITINT_MAXWIDTH ULLONG_WIDTH
#endif /* BITINT_MAXWIDTH */

#define UCHAR_MAX 255
#define SCHAR_MIN -128
#define SCHAR_MAX 127
#ifdef __CHAR_UNSIGNED__
#define CHAR_MIN 0
#define CHAR_MAX UCHAR_MAX
#else
#define CHAR_MIN SCHAR_MIN
#define CHAR_MAX SCHAR_MAX
#endif /* CHAR_MIN & CHAR_MAX */

#define USHRT_MAX 65535
#define SHRT_MAX 32767
#define SHRT_MIN -32768

#define UINT_MAX 4294967295U
#define INT_MAX 2147483647
#define INT_MIN -2147483648

#ifdef __LONG_MAX__
#if __has_builtin(__builtin_typeck)
#define LONG_MAX __builtin_typeck((__LONG_MAX__), signed long int)
#else
#define LONG_MAX (__LONG_MAX__)
#endif
#else
#if __has_builtin(__builtin_typeck)
#define LONG_MAX __builtin_typeck(9223372036854775807L, signed long int)
#else
#define LONG_MAX 9223372036854775807L
#endif
#endif /* LONG_MAX */
#define LONG_MIN (-LONG_MAX - 1L)

#if __LONG_LONG_MAX__
#if __has_builtin(__builtin_typeck)
#define LLONG_MAX __builtin_typeck((__LONG_LONG_MAX__), signed long long int)
#else
#define LLONG_MAX (__LONG_LONG_MAX__)
#endif
#else
#ifdef __LP64__
#if __has_builtin(__builtin_typeck)
#define LLONG_MAX __builtin_typeck(9223372036854775807LL, signed long long int)
#else
#define LLONG_MAX 9223372036854775807LL
#endif
#elif defined(__LLP128__)
#if __has_builtin(__builtin_typeck)
#define LLONG_MAX __builtin_typeck(170141183460469231731687303715884105727LL, signed long long int)
#else
#define LLONG_MAX 170141183460469231731687303715884105727LL
#endif
#endif
#endif /* LLONG_MAX */
#define LLONG_MIN (-LLONG_MAX - 1L)
#define ULLONG_MAX ((((unsigned long long) LLONG_MAX) * 2ULL) + 1ULL)

#define MB_LEN_MAX 16
