#pragma once
#include <internal/__defs.h>

__EXT_CXX_BEGIN__

#define __STDC_VERSION_STRING_H__ 202311L

#include <internal/__locale_t.h>
#include <internal/__size_t.h>

__PRE_N3322_RET_NONNULL__ __N3322_UB__ __PRE_N3322_NULL_IS_UB__(1, 2)
__RD__(2, 3) __WR__(1, 3) __NOTHROW__ extern
void *memcpy(
	void *__restrict__ _PreN3322Nonnull dst,	   /* dst: *mut u8 */
	const void *__restrict__ _PreN3322Nonnull src, /* src: *const u8 */
	size_t len									   /* len: usize */
) __UB_IF__(len > 0 && (dst == __NULL__ || src == __NULL__))
__RDT_IF__(len == 0);

__PRE_N3322_RET_NONNULL__ __N3322_UB__ __PRE_N3322_NULL_IS_UB__(1, 2) __RD__(2)
__RD_WR__(1) __NOTHROW__ extern
void *memmove(
	void *_PreN3322Nonnull dst,		  /* dst: *mut u8 */
	const void *_PreN3322Nonnull src, /* src: *const u8 */
	size_t len						  /* len: usize */
) __UB_IF__(len > 0 && (dst == __NULL__ || src == __NULL__))
__RDT_IF__(len == 0);

__PRE_N3322_RET_NONNULL__ __NULL_NONZERO_IS_UB__(1, 3)
__PRE_N3322_NULL_IS_UB__(1) __WR__(1, 3) __NOTHROW__ extern
void *memset(
	void *_PreN3322Nonnull dst, /* dst: *mut u8 */
	int value,					/* value: i32 */
	size_t len					/* len: usize */
) __UB_IF__(len > 0 && dst == __NULL__) __RDT_IF__(len == 0);

__PRE_N3322_RET_NONNULL__ __NULL_NONZERO_IS_UB__(1, 3)
__PRE_N3322_NULL_IS_UB__(1) __WR__(1, 3) __NOINLINE__ __NOTHROW__ extern
void *memset_explicit(
	void *_PreN3322Nonnull dst, /* dst: *mut u8 */
	int value,					/* value: i32 */
	size_t len					/* len: usize */
) __UB_IF__(len > 0 && dst == __NULL__) __RDT_IF__(len == 0);

__N3322_UB__ __PRE_N3322_NULL_IS_UB__(1, 2) __MUST_USE__ __RD__(1, 3)
__RD__(2, 3) __PURE__ __NOTHROW__ extern
int memcmp(
	const void *_PreN3322Nonnull first,
	const void *_PreN3322Nonnull second,
	size_t len
) __UB_IF__(len > 0 && (first == __NULL__ || second == __NULL__))
__RDT_IF__(len == 0);

__RETURNS_NONNULL__ __NULL_IS_UB__(1) __RD_WR__(1, 2) __NOTHROW__ extern
void *memfrob(
	void *_Nonnull dst, /* dst: *mut u8 */
	size_t len			/* len: usize */
) __UB_IF__(dst == __NULL__) __RDT_IF__(len == 0);

__RETURNS_NONNULL__ __NULL_IS_UB__(1, 2) __MUST_USE__ __STR__(1) __STR__(2)
__RD__(2) __WR__(1) __NOTHROW__ extern
char *strcpy(
	char *__restrict__ _Nonnull dst,	  /* dst: *mut c_char */
	const char *__restrict__ _Nonnull src /* src: *const c_char */
) __UB_IF__(dst == __NULL__ || src == __NULL__);

__PRE_N3322_RET_NONNULL__ __N3322_UB__ __PRE_N3322_NULL_IS_UB__(1, 2)
__MUST_USE__ __STR__(1) __STR__(2) __RD__(2, 3) __WR__(1, 3) __NOTHROW__ extern
char *strncpy(
	char *__restrict__ _PreN3322Nonnull dst,	   /* dst: *mut c_char */
	const char *__restrict__ _PreN3322Nonnull src, /* src: *const c_char */
	size_t len									   /* len: usize */
) __UB_IF__(len > 0 && (dst == __NULL__ || src == __NULL__))
__RDT_IF__(len == 0);

__NULL_IS_UB__(1) __MUST_USE__ __STR__(1) __RD__(1) __NOTHROW__ extern
char *strdup(const char *_Nonnull str) __UB_IF__(str == __NULL__);

__NULL_NONZERO_IS_UB__(1, 2) __PRE_N3322_NULL_IS_UB__(1) __MUST_USE__ __STR__(1)
__RD__(1, 2) __NOTHROW__ extern
char *strndup(
	const char *_PreN3322Nonnull str, /* r#str: *const c_char */
	size_t len						  /* len: usize */
) __UB_IF__(len > 0 && str == __NULL__) __RDT_IF__(len == 0);

#include <alloca.h>

#if __CLANG_LIKE__
#define strdupa(str) (__extension__ ({ \
	const char *const __src__ = (str); \
	strcpy(alloca(strlen(__src__) + 1), __src__); \
}))
#else
/*
 * This evaluates `str` twice, which could cause issues for effectful
 * expressions.  Unfortunately, it's also the only way to implement this without
 * GNU statement expressions.
 */
#define strdupa(str) (strcpy(alloca(strlen(str) + 1), str))
#endif /* strdupa */

/*
 * # Description
 * TODO
 *
 * # Standards
 * - GNU [gnu-libc]
 *
 * # Undefined Behaviour
 * TODO
 *
 * # Errors
 * None.
 *
 * # Notes
 * This is non-portable, and relies on the hard-to-detect GNU statement
 * expression extension.  This macro does not seem possible to implement without
 * GNU statement expressions.
 */
#if __CLANG_LIKE__
#define strndupa(str, len) (__extension__ ({ \
	const char *const __src__ = (str); \
	const size_t __len__ = (len); \
	char *const __dst__ = alloca(__len__ + 1); \
	__dst__[__len__] = 0; \
	strncpy(__dst__, __src__, __len__); \
}))
#endif /* strndupa */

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
__NULL_IS_UB__(1) __MUST_USE__ __STR__(1) __RD__(1) __PURE__ __NOTHROW__ extern
size_t strlen(const char *_Nonnull str) __UB_IF__(str == __NULL__);

__NULL_IS_UB__(1, 2) __MUST_USE__ __STR__(1) __STR__(2) __RD__(1) __RD__(2)
__PURE__ __NOTHROW__ extern
int strcmp(
	const char *_Nonnull first, /* first: *const c_char */
	const char *_Nonnull second /* second: *const c_char */
) __UB_IF__(first == __NULL__ || second == __NULL__);

__N3322_UB__ __PRE_N3322_NULL_IS_UB__(1, 2) __MUST_USE__ __STR__(1) __STR__(2)
__RD__(1, 3) __RD__(2, 3) __MUST_USE__ __PURE__ __NOTHROW__ extern
int strncmp(
	const char *_PreN3322Nonnull first,	 /* first: *const c_char */
	const char *_PreN3322Nonnull second, /* second: *const c_char */
	size_t len							 /* len: usize */
) __UB_IF__(len > 0 && (first == __NULL__ || second == __NULL__))
__RDT_IF__(len == 0);

#if __has_warning("-Wincompatible-library-redeclaration") &&                   \
	__has_builtin(strerror)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wincompatible-library-redeclaration"
#endif

/* "The array pointed to shall not be modified by the program." */
__RETURNS_NONNULL__ __MUST_USE__ __NOTHROW__ extern
const char *strerror(int errnum);
__RETURNS_NONNULL__ __MUST_USE__ __NOTHROW__ extern
const char *strerror_l(int errnum, locale_t locale);
__RETURNS_NONNULL__ __MUST_USE__ __NOTHROW__ extern
const char *__strerror_l(int errnum, locale_t locale);

#if __has_warning("-Wincompatible-library-redeclaration") &&                   \
	__has_builtin(strerror)
#pragma GCC diagnostic pop
#endif

__MUST_USE__ __NOTHROW__ extern
const char *strerrorname_np(int errnum);
__MUST_USE__ __NOTHROW__ extern
const char *strerrordesc_np(int errnum);

__EXT_CXX_END__
