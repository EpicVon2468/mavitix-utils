#pragma once
#include <internal/__defs.h>

__EXT_CXX_BEGIN__

#define __STDC_VERSION_STDCKDINT_H__ 202311L

#if __has_builtin(__builtin_add_overflow)
#define ckd_add(result, a, b) __builtin_add_overflow(result, a, b)
#else
/* #define ckd_add(result, a, b) */
#endif /* ckd_add */

#if __has_builtin(__builtin_sub_overflow)
#define ckd_sub(result, a, b) __builtin_sub_overflow(result, a, b)
#else
/* #define ckd_sub(result, a, b) */
#endif /* ckd_sub */

#if __has_builtin(__builtin_mul_overflow)
#define ckd_mul(result, a, b) __builtin_mul_overflow(result, a, b)
#else
/* #define ckd_mul(result, a, b) */
#endif /* ckd_mul */

__EXT_CXX_END__
