#pragma once
#include <internal/__defs.h>

__EXT_CXX_BEGIN__

#define __STDC_VERSION_STDARG_H__ 202311L

#include <internal/__va_list.h>

#if __C23__
#if __has_builtin(__builtin_c23_va_start)
#define va_start(ap, ...) __builtin_c23_va_start(ap, __VA_ARGS__)
#else
/* #define va_start(ap, ...) */
#endif
#else
#if __has_builtin(__builtin_va_start)
#define va_start(ap, param) __builtin_va_start(ap, param)
#else
/* #define va_start(ap, param) */
#endif
#endif /* va_start */

#if __has_builtin(__builtin_va_arg) &&                                         \
	!(defined(__MAVITIX_AVOID_BUILTINS) ||                                     \
		defined(__MAVITIX_AVOID_BUILTINS_STDARG_H))
#define va_arg(ap, type) __builtin_va_arg(ap, type)
#elif __libc_x86_64__ && defined(_Generic) && defined(_Alignof)
#include <internal/__x86_64_va_arg.h>
#else
/* #define va_arg(ap, type) */
#endif /* va_arg */

#if __has_builtin(__builtin_va_end) &&                                         \
	!(defined(__MAVITIX_AVOID_BUILTINS) ||                                     \
		defined(__MAVITIX_AVOID_BUILTINS_STDARG_H))
#define va_end(ap) __builtin_va_end(ap)
#else
/*
 * None of the architectures supported specify to do anything here.
 * This is the most portable version of a no-op for callers.
 */
#define va_end(__ignored) ((void) 0)
#endif /* va_end */

#if __has_builtin(__builtin_va_copy) &&                                        \
	!(defined(__MAVITIX_AVOID_BUILTINS) ||                                     \
		defined(__MAVITIX_AVOID_BUILTINS_STDARG_H))
#define va_copy(dst, src) __builtin_va_copy(dst, src)
#elif __libc_x86_64__ || __libc_s390x__
#define va_copy(dst, src) ((void) ((dst)[0] = (src)[0]))
#else
#define va_copy(dst, src) ((void) ((dst) = (src)))
#endif /* va_copy */

__EXT_CXX_END__
