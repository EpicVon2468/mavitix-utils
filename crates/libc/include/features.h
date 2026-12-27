#pragma once
#include <internal/__checks.h>
#include <internal/__compilers.h>

#if !defined(__is_identifier)
#define __is_identifier(x) 0
#define __TMP_IS_IDENT__
#endif

#define __MAVITIX_LIBC__ 1

#define _POSIX_C_SOURCE 202405L
#define _XOPEN_SOURCE 800

/* IEEE-754 */
#define __STDC_IEC_559__ 1

#define __STDC_IEC_60559_BFP__ 202311L
#define __STDC_IEC_60559_TYPES__ 202311L
#if (__libc_x86_64__ || __libc_powerpc64__ || __libc_s390x__) &&               \
	!defined(__clang__)
/*
 * The System V x86-64 ABI doc requires the _Decimal32, _Decimal64, and
 * _Decimal128 types.  They are not optional.
 * However, Clang has not implemented these types, and its diagnostics claim
 * they are "GNU extensions", despite the fact that they are directly and
 * actively mentioned in the C Standard.
 */
#define __STDC_IEC_60559_DFP__ 202311L
#endif

#if (                                                                          \
	__is_identifier(_Float32) ||                                               \
	!(defined(__SIZEOF_FLOAT32__) || defined(__FLOAT32__))                     \
) && !__ACTUALLY_GCC__
typedef float _Float32;
#endif /* _Float32 */

#if (                                                                          \
	__is_identifier(_Float64) ||                                               \
	!(defined(__SIZEOF_FLOAT64__) || defined(__FLOAT64__))                     \
) && !__ACTUALLY_GCC__
typedef double _Float64;
#endif /* _Float64 */

#if (                                                                          \
	__is_identifier(_Float80) ||                                               \
	!(defined(__SIZEOF_FLOAT80__) || defined(__FLOAT80__))                     \
) && __libc_x86_64__ &&                                                        \
	!defined(__ANDROID__)
typedef long double _Float80;
#endif /* _Float80 */

#if __is_identifier(_Float128) && !__ACTUALLY_GCC__
#if __libc_aarch64__ || __libc_riscv64__ ||                                    \
	(__libc_x86_64__ && defined(__ANDROID__))
typedef long double _Float128;
#elif __libc_x86_64__ && (defined(__FLOAT128__) || defined(__SIZEOF_FLOAT128__))
typedef __float128 _Float128;
#endif
#endif /* _Float128 */

#if __is_identifier(_Float32x)
typedef double _Float32x;
#endif /* _Float32x */

#if __is_identifier(_Float64x)
typedef long double _Float64x;
#endif /* _Float64x */

/* Spec says _Float128x is optional */

#ifdef __TMP_IS_IDENT__
#undef __is_identifier
#endif
