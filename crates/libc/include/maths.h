#pragma once
#include <internal/__defs.h>

__EXT_CXX_BEGIN__

#undef __OPTIMISE_MATHS_H__
#if defined(__OPTIMISE__) && !(defined(__MAVITIX_AVOID_BUILTINS) ||            \
								 defined(__MAVITIX_AVOID_BUILTINS_MATHS_H))
#define __OPTIMISE_MATHS_H__ 1
#else
#define __OPTIMISE_MATHS_H__ 0
#endif

#define __STDC_VERSION_MATH_H__ 202311L
#define __STDC_VERSION_MATHS_H__ 202311L

#if __has_builtin(__builtin_inff) &&                                           \
	!(defined(__MAVITIX_AVOID_BUILTINS) ||                                     \
		defined(__MAVITIX_AVOID_BUILTINS_MATHS_H))
#define INFINITY __builtin_inff()
#else
#define INFINITY (1.0f / 0.0f)
#endif /* INFINITY */

#if __has_builtin(__builtin_nanf) &&                                           \
	!(defined(__MAVITIX_AVOID_BUILTINS) ||                                     \
		defined(__MAVITIX_AVOID_BUILTINS_MATHS_H))
#define NAN __builtin_nanf("")
#else
#define NAN (0.0f / 0.0f)
#endif /* NAN */

#if __has_builtin(__builtin_huge_val) &&                                       \
	!(defined(__MAVITIX_AVOID_BUILTINS) ||                                     \
		defined(__MAVITIX_AVOID_BUILTINS_MATHS_H))
#define HUGE_VAL __builtin_huge_val()
#else
#define HUGE_VAL (1.0 / 0.0)
#endif /* HUGE_VAL */

#if __has_builtin(__builtin_huge_valf) &&                                      \
	!(defined(__MAVITIX_AVOID_BUILTINS) ||                                     \
		defined(__MAVITIX_AVOID_BUILTINS_MATHS_H))
#define HUGE_VALF __builtin_huge_valf()
#else
#define HUGE_VALF INFINITY
#endif /* HUGE_VALF */

#if __has_builtin(__builtin_huge_vall) &&                                      \
	!(defined(__MAVITIX_AVOID_BUILTINS) ||                                     \
		defined(__MAVITIX_AVOID_BUILTINS_MATHS_H))
#define HUGE_VALL __builtin_huge_vall()
#else
#define HUGE_VALL (1.0L / 0.0L)
#endif /* HUGE_VALL */

#define MATH_ERRNO 1
#define MATH_ERREXCEPT 2

#if __OPTIMISE_MATHS_H__ && __has_builtin(__builtin_acos)
#define acos(value) __builtin_acos(value)
#else
__MUST_USE__ __NOTHROW__ extern
double acos(double value);
#endif /* acos */
#if __OPTIMISE_MATHS_H__ && __has_builtin(__builtin_acosf)
#define acosf(value) __builtin_acosf(value)
#else
__MUST_USE__ __NOTHROW__ extern
float acosf(float value);
#endif /* acosf */
#if __OPTIMISE_MATHS_H__ && __has_builtin(__builtin_acosl)
#define acosl(value) __builtin_acosl(value)
#else
__MUST_USE__ __NOTHROW__ extern
long double acosl(long double value);
#endif /* acosl */
#ifdef __STDC_IEC_60559_DFP__
#if __OPTIMISE_MATHS_H__ && __has_builtin(__builtin_acosd32)
#define acosd32(value) __builtin_acosd32(value)
#else
__MUST_USE__ __NOTHROW__ extern _Decimal32 acosd32(_Decimal32 value);
#endif /* acosd32 */
#if __OPTIMISE_MATHS_H__ && __has_builtin(__builtin_acosd64)
#define acosd64(value) __builtin_acosd64(value)
#else
__MUST_USE__ __NOTHROW__ extern _Decimal64 acosd64(_Decimal64 value);
#endif /* acosd64 */
#if __OPTIMISE_MATHS_H__ && __has_builtin(__builtin_acosd128)
#define acosd128(value) __builtin_acosd128(value)
#else
__MUST_USE__ __NOTHROW__ extern _Decimal128 acosd128(_Decimal128 value);
#endif /* acosd128 */
#endif /* Decimal Floating Point */

#if __OPTIMISE_MATHS_H__ && __has_builtin(__builtin_asin)
#define asin(value) __builtin_asin(value)
#else
__MUST_USE__ __NOTHROW__ extern
double asin(double value);
#endif /* asin */
#if __OPTIMISE_MATHS_H__ && __has_builtin(__builtin_asinf)
#define asinf(value) __builtin_asinf(value)
#else
__MUST_USE__ __NOTHROW__ extern
float asinf(float value);
#endif /* asinf */
#if __OPTIMISE_MATHS_H__ && __has_builtin(__builtin_asinl)
#define asinl(value) __builtin_asinl(value)
#else
__MUST_USE__ __NOTHROW__ extern
long double asinl(long double value);
#endif /* asinl */
#ifdef __STDC_IEC_60559_DFP__
#if __OPTIMISE_MATHS_H__ && __has_builtin(__builtin_asind32)
#define asind32(value) __builtin_asind32(value)
#else
__MUST_USE__ __NOTHROW__ extern _Decimal32 asind32(_Decimal32 value);
#endif /* asind32 */
#if __OPTIMISE_MATHS_H__ && __has_builtin(__builtin_asind64)
#define asind64(value) __builtin_asind64(value)
#else
__MUST_USE__ __NOTHROW__ extern _Decimal64 asind64(_Decimal64 value);
#endif /* asind64 */
#if __OPTIMISE_MATHS_H__ && __has_builtin(__builtin_asind128)
#define asind128(value) __builtin_asind128(value)
#else
__MUST_USE__ __NOTHROW__ extern _Decimal128 asind128(_Decimal128 value);
#endif /* asind128 */
#endif /* Decimal Floating Point */

#if __OPTIMISE_MATHS_H__ && __has_builtin(__builtin_atan)
#define atan(value) __builtin_atan(value)
#else
__MUST_USE__ __NOTHROW__ extern
double atan(double value);
#endif /* atan */
#if __OPTIMISE_MATHS_H__ && __has_builtin(__builtin_atanf)
#define atanf(value) __builtin_atanf(value)
#else
__MUST_USE__ __NOTHROW__ extern
float atanf(float value);
#endif /* atanf */
#if __OPTIMISE_MATHS_H__ && __has_builtin(__builtin_atanl)
#define atanl(value) __builtin_atanl(value)
#else
__MUST_USE__ __NOTHROW__ extern
long double atanl(long double value);
#endif /* atanl */
#ifdef __STDC_IEC_60559_DFP__
#if __OPTIMISE_MATHS_H__ && __has_builtin(__builtin_atand32)
#define atand32(value) __builtin_atand32(value)
#else
__MUST_USE__ __NOTHROW__ extern _Decimal32 atand32(_Decimal32 value);
#endif /* atand32 */
#if __OPTIMISE_MATHS_H__ && __has_builtin(__builtin_atand64)
#define atand64(value) __builtin_atand64(value)
#else
__MUST_USE__ __NOTHROW__ extern _Decimal64 atand64(_Decimal64 value);
#endif /* atand64 */
#if __OPTIMISE_MATHS_H__ && __has_builtin(__builtin_atand128)
#define atand128(value) __builtin_atand128(value)
#else
__MUST_USE__ __NOTHROW__ extern _Decimal128 atand128(_Decimal128 value);
#endif /* atand128 */
#endif /* Decimal Floating Point */

#if __OPTIMISE_MATHS_H__ && __has_builtin(__builtin_atan2)
#define atan2(value) __builtin_atan2(value)
#else
__MUST_USE__ __NOTHROW__ extern
double atan2(double y, double x);
#endif /* atan2 */
#if __OPTIMISE_MATHS_H__ && __has_builtin(__builtin_atan2f)
#define atan2f(value) __builtin_atan2f(value)
#else
__MUST_USE__ __NOTHROW__ extern
float atan2f(float y, float x);
#endif /* atan2f */
#if __OPTIMISE_MATHS_H__ && __has_builtin(__builtin_atan2l)
#define atan2l(value) __builtin_atan2l(value)
#else
__MUST_USE__ __NOTHROW__ extern
long double atan2l(long double y, long double x);
#endif /* atan2l */
#ifdef __STDC_IEC_60559_DFP__
#if __OPTIMISE_MATHS_H__ && __has_builtin(__builtin_atan2d32)
#define atan2d32(value) __builtin_atan2d32(value)
#else
__MUST_USE__ __NOTHROW__ extern _Decimal32 atan2d32(_Decimal32 value);
#endif /* atan2d32 */
#if __OPTIMISE_MATHS_H__ && __has_builtin(__builtin_atan2d64)
#define atan2d64(value) __builtin_atan2d64(value)
#else
__MUST_USE__ __NOTHROW__ extern _Decimal64 atan2d64(_Decimal64 value);
#endif /* atan2d64 */
#if __OPTIMISE_MATHS_H__ && __has_builtin(__builtin_atan2d128)
#define atan2d128(value) __builtin_atan2d128(value)
#else
__MUST_USE__ __NOTHROW__ extern _Decimal128 atan2d128(_Decimal128 value);
#endif /* atan2d128 */
#endif /* Decimal Floating Point */

#if __OPTIMISE_MATHS_H__ && __has_builtin(__builtin_cos)
#define cos(value) __builtin_cos(value)
#else
__MUST_USE__ __NOTHROW__ extern
double cos(double value);
#endif /* cos */
#if __OPTIMISE_MATHS_H__ && __has_builtin(__builtin_cosf)
#define cosf(value) __builtin_cosf(value)
#else
__MUST_USE__ __NOTHROW__ extern
float cosf(float value);
#endif /* cosf */
#if __OPTIMISE_MATHS_H__ && __has_builtin(__builtin_cosl)
#define cosl(value) __builtin_cosl(value)
#else
__MUST_USE__ __NOTHROW__ extern
long double cosl(long double value);
#endif /* cosl */
#ifdef __STDC_IEC_60559_DFP__
#if __OPTIMISE_MATHS_H__ && __has_builtin(__builtin_cosd32)
#define cosd32(value) __builtin_cosd32(value)
#else
__MUST_USE__ __NOTHROW__ extern _Decimal32 cosd32(_Decimal32 value);
#endif /* cosd32 */
#if __OPTIMISE_MATHS_H__ && __has_builtin(__builtin_cosd64)
#define cosd64(value) __builtin_cosd64(value)
#else
__MUST_USE__ __NOTHROW__ extern _Decimal64 cosd64(_Decimal64 value);
#endif /* cosd64 */
#if __OPTIMISE_MATHS_H__ && __has_builtin(__builtin_cosd128)
#define cosd128(value) __builtin_cosd128(value)
#else
__MUST_USE__ __NOTHROW__ extern _Decimal128 cosd128(_Decimal128 value);
#endif /* cosd128 */
#endif /* Decimal Floating Point */

#if __OPTIMISE_MATHS_H__ && __has_builtin(__builtin_sin)
#define sin(value) __builtin_sin(value)
#else
__MUST_USE__ __NOTHROW__ extern
double sin(double value);
#endif /* sin */
#if __OPTIMISE_MATHS_H__ && __has_builtin(__builtin_sinf)
#define sinf(value) __builtin_sinf(value)
#else
__MUST_USE__ __NOTHROW__ extern
float sinf(float value);
#endif /* sinf */
#if __OPTIMISE_MATHS_H__ && __has_builtin(__builtin_sinl)
#define sinl(value) __builtin_sinl(value)
#else
__MUST_USE__ __NOTHROW__ extern
long double sinl(long double value);
#endif /* sinl */
#ifdef __STDC_IEC_60559_DFP__
#if __OPTIMISE_MATHS_H__ && __has_builtin(__builtin_sind32)
#define sind32(value) __builtin_sind32(value)
#else
__MUST_USE__ __NOTHROW__ extern _Decimal32 sind32(_Decimal32 value);
#endif /* sind32 */
#if __OPTIMISE_MATHS_H__ && __has_builtin(__builtin_sind64)
#define sind64(value) __builtin_sind64(value)
#else
__MUST_USE__ __NOTHROW__ extern _Decimal64 sind64(_Decimal64 value);
#endif /* sind64 */
#if __OPTIMISE_MATHS_H__ && __has_builtin(__builtin_sind128)
#define sind128(value) __builtin_sind128(value)
#else
__MUST_USE__ __NOTHROW__ extern _Decimal128 sind128(_Decimal128 value);
#endif /* sind128 */
#endif /* Decimal Floating Point */

#if __OPTIMISE_MATHS_H__ && __has_builtin(__builtin_tan)
#define tan(value) __builtin_tan(value)
#else
__MUST_USE__ __NOTHROW__ extern
double tan(double value);
#endif /* tan */
#if __OPTIMISE_MATHS_H__ && __has_builtin(__builtn_tanf)
#define tanf(value) __builtin_tanf(value)
#else
__MUST_USE__ __NOTHROW__ extern
float tanf(float value);
#endif /* tanf */
#if __OPTIMISE_MATHS_H__ && __has_builtin(__builtin_tanl)
#define tanl(value) __builtin_tanl(value)
#else
__MUST_USE__ __NOTHROW__ extern
long double tanl(long double value);
#endif /* tanl */
#ifdef __STDC_IEC_60559_DFP__
#if __OPTIMISE_MATHS_H__ && __has_builtin(__builtin_tand32)
#define tand32(value) __builtin_tand32(value)
#else
__MUST_USE__ __NOTHROW__ extern _Decimal32 tand32(_Decimal32 value);
#endif /* tand32 */
#if __OPTIMISE_MATHS_H && __has_builtin(__builtin_tand64)
#define tand64(value) __builtin_tand64(value)
#else
__MUST_USE__ __NOTHROW__ extern _Decimal64 tand64(_Decimal64 value);
#endif /* tand64 */
#if __OPTIMISE_MATHS_H__ && __has_builtin(__builtin_tand128)
#define tand128(value) __builtin_tand128(value)
#else
__MUST_USE__ __NOTHROW__ extern _Decimal128 tand128(_Decimal128 value);
#endif /* tand128 */
#endif /* Decimal Floating Point */

__EXT_CXX_END__
