#pragma once
#include <internal/__defs.h>

__EXT_CXX_BEGIN__

#define __STDC_VERSION_STRING_H__ 202311L

#include <internal/__locale_t.h>
#include <internal/__size_t.h>

__PRE_N3322_RETURNS_NONNULL__ __NO_ALLOC__ __NOTHROW__ extern
void *memcpy(
	void *__restrict__ _Nonnull dst,
	const void *__restrict__ _Nonnull src,
	size_t len
);

__PRE_N3322_RETURNS_NONNULL__ __PRE_N3322_NULL_IS_UB__(1, 2) __NO_ALLOC__
__NOTHROW__ extern
void *memmove(void *_Nonnull dst, const void *_Nonnull src, size_t len);

__PRE_N3322_RETURNS_NONNULL__ __PRE_N3322_NULL_IS_UB__(1) __NO_ALLOC__
__NOTHROW__ extern
void *memset(void *_Nonnull dst, int value, size_t len);

__NULL_IS_UB__(1) __MUST_USE__ __MAY_ALLOC__ __NOTHROW__ extern
char *strdup(const char *_Nonnull str);

/*
 * # Description
 * Returns the length of `str`.
 *
 * Returns the number of characters before the terminating NUL byte.
 *
 * # Standards
 * - ISO/IEC 9899 [C]
 * - IEEE Std 1003.1 [POSIX.1]
 *
 * # Undefined Behaviour
 * - `str == nullptr`.
 *
 * # Errors
 * None.
 *
 * # Notes
 * Most libc implementations use SIMD vectorisation (via raw assembly code, or
 * `<immintrin.h>` in C, or `core::arch` in Rust) to avoid naïve byte-by-byte
 * comparison for performance reasons.
 * Even incredibly aggressive optimisation passes are unlikely to be able to
 * convert a naïve byte-by-byte `strlen` implementation into vectorised
 * instructions.
 */
__NULL_IS_UB__(1) __MUST_USE__ __NO_ALLOC__ __PURE__ __NOTHROW__ extern
size_t strlen(const char *_Nonnull str);

__MUST_USE__ __NO_ALLOC__ __PURE__ __NOTHROW__ extern
int strcmp(const char *_Nonnull first, const char *_Nonnull second);

__PRE_N3322_NULL_IS_UB__(1, 2) __MUST_USE__ __NO_ALLOC__ __PURE__
__NOTHROW__ extern
int strncmp(
	const char *_Nonnull first,
	const char *_Nonnull second,
	size_t len
);

#if __has_warning("-Wincompatible-library-redeclaration") &&                   \
	__has_builtin(strerror)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wincompatible-library-redeclaration"
#endif

/* "The array pointed to shall not be modified by the program." */
__RETURNS_NONNULL__ __MUST_USE__ __MAY_ALLOC__ __NOTHROW__ extern
const char *strerror(int errnum);
__RETURNS_NONNULL__ __MUST_USE__ __MAY_ALLOC__ __NOTHROW__ extern
const char *strerror_l(int errnum, locale_t locale);
__RETURNS_NONNULL__ __MUST_USE__ __MAY_ALLOC__ __NOTHROW__ extern
const char *__strerror_l(int errnum, locale_t locale);

#if __has_warning("-Wincompatible-library-redeclaration") &&                   \
	__has_builtin(strerror)
#pragma GCC diagnostic pop
#endif

__MUST_USE__ __MAY_ALLOC__ __NOTHROW__ extern
const char *strerrorname_np(int errnum);
__MUST_USE__ __MAY_ALLOC__ __NOTHROW__ extern
const char *strerrordesc_np(int errnum);

__EXT_CXX_END__
