#pragma once
#include <internal/__defs.h>

__EXT_CXX_BEGIN__

#define __STDC_VERSION_STDINT_H__ 202311L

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

#ifdef __INTPTR_TYPE__
typedef __INTPTR_TYPE__ intptr_t;
#else
typedef signed long int intptr_t;
#endif /* intptr_t */
#define INTPTR_WIDTH 64

#ifdef __UINTPTR_TYPE__
typedef __UINTPTR_TYPE__ uintptr_t;
#else
typedef unsigned long int uintptr_t;
#endif /* uintptr_t */
#define UINTPTR_WIDTH 64

#ifdef __INTMAX_TYPE__
typedef __INTMAX_TYPE__ intmax_t;
#else
typedef signed long int intmax_t;
#endif /* intmax_t */
#define INTMAX_WIDTH 64

#ifdef __UINTMAX_TYPE__
typedef __UINTMAX_TYPE__ uintmax_t;
#else
typedef unsigned long int uintmax_t;
#endif /* uintmax_t */
#define UINTMAX_WIDTH 64

#define PTRDIFF_WIDTH 64
#define SIZE_WIDTH 64

#include <internal/__wchar_t.h>
#define WCHAR_WIDTH 32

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
