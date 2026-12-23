#pragma once
#include <internal/__defs.h>

__EXT_CXX_BEGIN__

#define __STDC_VERSION_ASSERT_H__ 202311L

#if __C11__ && !__C23__
#define static_assert _Static_assert
#endif

/* Mock glibc for compat */
__NORETURN__ __STR__(1) __STR__(2) __STR__(4) __COLD__ __NOTHROW__ extern
void __assert_fail(
	const char *const __restrict__ _Nonnull condition __NOESC__,
	const char *const __restrict__ _Nonnull file __NOESC__,
	const unsigned int line,
	const char *const __restrict__ _Nonnull function __NOESC__
);

#ifdef NDEBUG
#define assert(__ignored) ((void) 0)
#else
#define assert(condition) do { if __unlikely(!(condition)) { __assert_fail(#condition, __FILE__, __LINE__, __func__); }; } while (0)
#endif

__EXT_CXX_END__
