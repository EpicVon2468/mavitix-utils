#pragma once
#include <internal/__defs.h>

__EXT_CXX_BEGIN__

#define __STDC_VERSION_STDDEF_H__ 202311L

#include <internal/__null.h>
#include <internal/__ptrdiff_t.h>
#include <internal/__size_t.h>
#include <internal/__wchar_t.h>

#if __C99__
typedef struct {
	signed long long int __max_align_pad_0;
	long double __max_align_pad_1;
} max_align_t;
#endif /* max_align_t */

#if defined(__typeof__) && defined(__nullptr__)
typedef __typeof__(__nullptr__) nullptr_t;
#endif /* nullptr_t */

/*
 * Mavitix libc extension: `unreachable()` (or at least a stub) is provided for
 * versions as far back as possible.
 */
#if __has_builtin(__builtin_unreachable)
#define unreachable() __builtin_unreachable()
#elif __has_builtin(__builtin_trap)
#define unreachable() __builtin_trap()
#elif __has_builtin(__builtin_assume)
#define unreachable() __builtin_assume(0)
#else
__NORETURN__ extern
void __mavitix_immediate_abort(int);
/* Abort with `EX_SOFTWARE` */
#define unreachable() __mavitix_immediate_abort(70)
#endif /* unreachable */

#if __has_builtin(__builtin_offsetof) && !defined(__MAVITIX_AVOID_BUILTINS)
#define offsetof(type, member_designator) __builtin_offsetof(type, member_designator)
#else
/* SysV i386 doc says this is fine :) */
#define offsetof(type, member_designator) ((size_t) &(((type *) 0)->member_designator))
#endif /* offsetof */

__EXT_CXX_END__
