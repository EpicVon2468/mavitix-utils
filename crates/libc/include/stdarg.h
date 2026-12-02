#pragma once
#include <internal/__defs.h>

__EXT_CXX_BEGIN__

#define __STDC_VERSION_STDARG_H__ 202311L

#include <internal/__va_list.h>

#if __C23__
#if __has_builtin(__builtin_c23_va_start) || defined(__builtin_c23_va_start)
#define va_start(...) __builtin_c23_va_start(__VA_ARGS__)
#else
/* #define va_start(...) */
#endif
#else
#if __has_builtin(__builtin_va_start) || defined(__builtin_va_start)
#define va_start(ap, param) __builtin_va_start(ap, param)
#else
/* #define va_start(ap, param) */
#endif
#endif /* va_start */

#if (__has_builtin(__builtin_va_arg) || defined(__builtin_va_arg)) &&          \
	!defined(__MAVITIX_AVOID_BUILTINS)
#define va_arg(ap, type) __builtin_va_arg(ap, type)
#elif __x86_64__ && defined(_Generic) && defined(_Alignof)

#include <internal/__x86_64_va_arg.h>

#else
/* #define va_arg(ap, type) */
#endif /* va_arg */

#if (__has_builtin(__builtin_va_end) || defined(__builtin_va_end)) &&          \
	!defined(__MAVITIX_AVOID_BUILTINS)
#define va_end(ap) __builtin_va_end(ap)
#else
/*
 * None of the architectures supported specify to do anything here.
 * Still leave a scope in case someone uses this after an un-bracketed `if`.
 */
#define va_end(ap) {}
#endif /* va_end */

#if (__has_builtin(__builtin_va_copy) || defined(__builtin_va_copy)) &&        \
	!defined(__MAVITIX_AVOID_BUILTINS)
#define va_copy(dst, src) __builtin_va_copy(dst, src)
#elif __x86_64__
#define va_copy(dst, src) ((dst)[0] = (src)[0])
#elif __aarch64__ || __riscv64__
#define va_copy(dst, src) ((dst) = (src))
#endif /* va_copy */

__EXT_CXX_END__
