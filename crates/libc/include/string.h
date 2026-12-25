#pragma once
#include <internal/__defs.h>

__EXT_CXX_BEGIN__

#undef __libc_extern__

#undef __BUILTIN_FORTIFY_STRING_H__
#if defined(_FORTIFY_SOURCE) &&                                                \
	!(defined(__MAVITIX_AVOID_BUILTINS) ||                                     \
		defined(__MAVITIX_AVOID_BUILTINS_STRING_H)) &&                         \
	!defined(__MAVITIX_NO_FORTIFY_STRING_H) &&                                 \
	__has_builtin(__builtin_object_size)
#define __BUILTIN_FORTIFY_STRING_H__ 1
#else
#define __BUILTIN_FORTIFY_STRING_H__ 0
#endif

#undef __OPTIMISE_STRING_H__
#if defined(__OPTIMISE__) && !(defined(__MAVITIX_AVOID_BUILTINS) ||            \
								 defined(__MAVITIX_AVOID_BUILTINS_STRING_H))
#define __OPTIMISE_STRING_H__ 1
#else
#define __OPTIMISE_STRING_H__ 0
#endif

#define __STDC_VERSION_STRING_H__ 202311L

#include <internal/__locale_t.h>
#include <internal/__size_t.h>

#if (__BUILTIN_FORTIFY_STRING_H__ && __has_builtin(__builtin___memcpy_chk)) || \
	(__OPTIMISE_STRING_H__ && __has_builtin(__builtin_memcpy))
#define __libc_extern__ __BUILTIN_EXT__
#else
#define __libc_extern__ extern
#endif
__PRE_N3322_RET_NONNULL__ __N3322_UB__ __PRE_N3322_NULL_IS_UB__(1, 2)
__RD__(2, 3) __WR__(1, 3) __REPRODUCIBLE__ __NOTHROW__ __libc_extern__
void *memcpy(
	void *__restrict__ _PreN3322Nonnull dst __BORROW__,
	const void *__restrict__ _PreN3322Nonnull src __NOESC__,
	size_t len
) __UB_IF__(len > 0 && (dst == __NULL__ || src == __NULL__))
__UB_IF__(dst == src) __RDT_IF__(len == 0)
#if __BUILTIN_FORTIFY_STRING_H__ && __has_attribute(__builtin___memcpy_chk)
{
#if __has_builtin(__builtin_assume_dereferenceable)
	__builtin_assume_dereferenceable(src, len);
#endif
#if __has_builtin(__builtin_assume_separate_storage)
	__builtin_assume_separate_storage(dst, src);
#endif
	return __builtin___memcpy_chk(dst, src, len, __builtin_object_size(dst, 0));
}
#elif __OPTIMISE_STRING_H__ && __has_builtin(__builtin_memcpy)
{
#if __has_builtin(__builtin_assume_dereferenceable)
	__builtin_assume_dereferenceable(dst, len);
	__builtin_assume_dereferenceable(src, len);
#endif
#if __has_builtin(__builtin_assume_separate_storage)
	__builtin_assume_separate_storage(dst, src);
#endif
	return __builtin_memcpy(dst, src, len);
}
#endif
;
#undef __libc_extern__

#if (                                                                          \
	__BUILTIN_FORTIFY_STRING_H__ && __has_builtin(__builtin___memmove_chk)     \
) || (__OPTIMISE_STRING_H__ && __has_builtin(__builtin_memmove))
#define __libc_extern__ __BUILTIN_EXT__
#else
#define __libc_extern__ extern
#endif
__PRE_N3322_RET_NONNULL__ __N3322_UB__ __PRE_N3322_NULL_IS_UB__(1, 2) __RD__(2)
__RD_WR__(1) __NOTHROW__ __libc_extern__
void *memmove(
	void *_PreN3322Nonnull dst __BORROW__,
	const void *_PreN3322Nonnull src __NOESC__,
	size_t len
) __UB_IF__(len > 0 && (dst == __NULL__ || src == __NULL__))
__RDT_IF__(dst == src) __RDT_IF__(len == 0)
#if __BUILTIN_FORTIFY_STRING_H__ && __has_builtin(__builtin___memmove_chk)
{
#if __has_builtin(__builtin_assume_dereferenceable)
	__builtin_assume_dereferenceable(src, len);
#endif
	return __builtin___memmove_chk(
		dst,
		src,
		len,
		__builtin_object_size(dst, 0)
	);
}
#elif __OPTIMISE_STRING_H__ && __has_builtin(__builtin_memmove)
{
#if __has_builtin(__builtin_assume_dereferenceable)
	__builtin_assume_dereferenceable(dst, len);
	__builtin_assume_dereferenceable(src, len);
#endif
	return __builtin_memmove(dst, src, len);
}
#endif
;
#undef __libc_extern__

#if (__BUILTIN_FORTIFY_STRING_H__ && __has_builtin(__builtin___memset_chk)) || \
	(__OPTIMISE_STRING_H__ && __has_builtin(__builtin_memset))
#define __libc_extern__ __BUILTIN_EXT__
#else
#define __libc_extern__ extern
#endif
__PRE_N3322_RET_NONNULL__ __NULL_NONZERO_IS_UB__(1, 3)
__PRE_N3322_NULL_IS_UB__(1) __WR__(1, 3) __NOTHROW__ __libc_extern__
void *memset(
	void *_PreN3322Nonnull dst __BORROW__, /* dst: *mut u8 */
	int value,							   /* value: i32 */
	size_t len							   /* len: usize */
) __UB_IF__(len > 0 && dst == __NULL__) __RDT_IF__(len == 0)
#if __BUILTIN_FORTIFY_STRING_H__ && __has_builtin(__builtin___memset_chk)
{
	return __builtin___memset_chk(
		dst,
		value,
		len,
		__builtin_object_size(dst, 0)
	);
}
#elif __OPTIMISE_STRING_H__ && __has_builtin(__builtin_memset)
{
#if __has_builtin(__builtin_assume_dereferenceable)
	__builtin_assume_dereferenceable(dst, len);
#endif
	return __builtin_memset(dst, value, len);
}
#endif
;
#undef __libc_extern__

__PRE_N3322_RET_NONNULL__ __NULL_NONZERO_IS_UB__(1, 3)
__PRE_N3322_NULL_IS_UB__(1) __WR__(1, 3) __NOINLINE__ __NOTHROW__ extern
void *memset_explicit(
	void *_PreN3322Nonnull dst __BORROW__, /* dst: *mut u8 */
	int value,							   /* value: i32 */
	size_t len							   /* len: usize */
) __UB_IF__(len > 0 && dst == __NULL__) __RDT_IF__(len == 0);

#if __OPTIMISE_STRING_H__ && __has_builtin(__builtin_memcmp)
#define __libc_extern__ __BUILTIN_EXT__
#else
#define __libc_extern__ extern
#endif
__N3322_UB__ __PRE_N3322_NULL_IS_UB__(1, 2) __MUST_USE__ __RD__(1, 3)
__RD__(2, 3) __UNSEQUENCED__ __PURE__ __NOTHROW__ __libc_extern__
int memcmp(
	const void *_PreN3322Nonnull first __NOESC__,
	const void *_PreN3322Nonnull second __NOESC__,
	size_t len
) __UB_IF__(len > 0 && (first == __NULL__ || second == __NULL__))
__RDT_IF__(first == second) __RDT_IF__(len == 0)
#if __OPTIMISE_STRING_H__ && __has_builtin(__builtin_memcmp)
{
#if __has_builtin(__builtin_assume_dereferenceable)
	__builtin_assume_dereferenceable(first, len);
	__builtin_assume_dereferenceable(second, len);
#endif
	return __builtin_memcmp(first, second, len);
}
#endif
;
#undef __libc_extern__

#if __OPTIMISE_STRING_H__ && __has_builtin(__builtin_memchr)
#define __libc_extern__ __BUILTIN_EXT__
#else
#define __libc_extern__ extern
#endif
__NULL_NONZERO_IS_UB__(1, 3) __PRE_N3322_NULL_IS_UB__(1) __MUST_USE__
__RD__(1, 3) __NOTHROW__ __libc_extern__
void *memchr(
	const void *_PreN3322Nonnull src __BORROW__, /* src: *const u8 */
	int value,									 /* value: i32 */
	size_t len									 /* len: usize */
) __UB_IF__(len > 0 && src == __NULL__) __RDT_IF__(len == 0)
#if __OPTIMISE_STRING_H__ && __has_builtin(__builtin_memchr)
{
#if __has_builtin(__builtin_assume_dereferenceable)
	__builtin_assume_dereferenceable(src, len);
#endif
	return __builtin_memchr(src, value, len);
}
#endif
;
#undef __libc_extern__

#if __OPTIMISE_STRING_H__ && __has_builtin(__builtin_memrchr)
#define __libc_extern__ __BUILTIN_EXT__
#else
#define __libc_extern__ extern
#endif
__NULL_NONZERO_IS_UB__(1, 3) __PRE_N3322_NULL_IS_UB__(1) __MUST_USE__
__RD__(1, 3) __NOTHROW__ __libc_extern__
void *memrchr(
	const void *_PreN3322Nonnull src __BORROW__, /* src: *const u8 */
	int value,									 /* value: i32 */
	size_t len									 /* len: usize */
) __UB_IF__(len > 0 && src == __NULL__) __RDT_IF__(len == 0)
#if __OPTIMISE_STRING_H__ && __has_builtin(__builtin_memrchr)
{
#if __has_builtin(__builtin_assume_dereferenceable)
	__builtin_assume_dereferenceable(src, len);
#endif
	return __builtin_memrchr(src, value, len);
}
#endif
;
#undef __libc_extern__

__RETURNS_NONNULL__ __NULL_IS_UB__(1) __RD_WR__(1, 2) __NOTHROW__ extern
void *memfrob(
	void *_Nonnull dst __BORROW__, /* dst: *mut u8 */
	size_t len					   /* len: usize */
) __UB_IF__(dst == __NULL__) __RDT_IF__(len == 0);

#if (__BUILTIN_FORTIFY_STRING_H__ && __has_builtin(__builtin___strcpy_chk)) || \
	(__OPTIMISE_STRING_H__ && __has_builtin(__builtin_strcpy))
#define __libc_extern__ __BUILTIN_EXT__
#else
#define __libc_extern__ extern
#endif
__RETURNS_NONNULL__ __NULL_IS_UB__(1, 2) __MUST_USE__ __STR__(1) __STR__(2)
__RD__(2) __WR__(1) __NOTHROW__ __libc_extern__
char *strcpy(
	char *__restrict__ _Nonnull dst __BORROW__,
	const char *__restrict__ _Nonnull src __NOESC__
) __UB_IF__(dst == __NULL__ || src == __NULL__) __UB_IF__(dst == src)
#if __BUILTIN_FORTIFY_STRING_H__ && __has_builtin(__builtin___strcpy_chk)
{
	return __builtin___strcpy_chk(dst, src, __builtin_object_size(dst, 0));
}
#elif __OPTIMISE_STRING_H__ && __has_builtin(__builtin_strcpy)
{
	return __builtin_strcpy(dst, src);
}
#endif
;
#undef __libc_extern__

#if (                                                                          \
	__BUILTIN_FORTIFY_STRING_H__ && __has_builtin(__builtin___strncpy_chk)     \
) || (__OPTIMISE_STRING_H__ && __has_builtin(__builtin_strncpy))
#define __libc_extern__ __BUILTIN_EXT__
#else
#define __libc_extern__ extern
#endif
__PRE_N3322_RET_NONNULL__ __N3322_UB__ __PRE_N3322_NULL_IS_UB__(1, 2)
__MUST_USE__ __STR__(1) __STR__(2) __RD__(2, 3) __WR__(1, 3) __NOTHROW__
__libc_extern__
char *strncpy(
	char *__restrict__ _PreN3322Nonnull dst __BORROW__,
	const char *__restrict__ _PreN3322Nonnull src __NOESC__,
	size_t len
) __UB_IF__(len > 0 && (dst == __NULL__ || src == __NULL__))
__UB_IF__(dst == src) __RDT_IF__(len == 0)
#if __BUILTIN_FORTIFY_STRING_H__ && __has_builtin(__builtin___strncpy_chk)
{
#if __has_builtin(__builtin_assume_dereferenceable)
	__builtin_assume_dereferenceable(src, len);
#endif
#if __has_builtin(__builtin_assume_separate_storage)
	__builtin_assume_separate_storage(dst, src);
#endif
	return __builtin___strncpy_chk(
		dst,
		src,
		len,
		__builtin_object_size(dst, 0)
	);
}
#elif __OPTIMISE_STRING_H__ && __has_builtin(__builtin_strncpy)
{
#if __has_builtin(__builtin_assume_dereferenceable)
	__builtin_assume_dereferenceable(dst, len);
	__builtin_assume_dereferenceable(src, len);
#endif
#if __has_builtin(__builtin_assume_separate_storage)
	__builtin_assume_separate_storage(dst, src);
#endif
	return __builtin_strncpy(dst, src, len);
}
#endif
;
#undef __libc_extern__

__NULL_IS_UB__(1) __MUST_USE__ __STR__(1) __RD__(1) __NOTHROW__ extern
char *strdup(const char *_Nonnull str __NOESC__) __UB_IF__(str == __NULL__);

__NULL_NONZERO_IS_UB__(1, 2) __PRE_N3322_NULL_IS_UB__(1) __MUST_USE__ __STR__(1)
__RD__(1, 2) __NOTHROW__ extern
char *strndup(
	const char *_PreN3322Nonnull str __NOESC__, /* r#str: *const c_char */
	size_t len									/* len: usize */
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
	const size_t __len__ = (len); \
	char *const __dst__ = alloca(__len__ + 1); \
	__dst__[__len__] = 0; \
	strncpy(__dst__, (str), __len__); \
}))
#else
__RETURNS_NONNULL__ __NULL_IS_UB__(1) __MUST_USE__ __INLINE__ static
char *__strndupa_setzero(
	char *const _Nonnull str __BORROW__, /* r#str: *mut c_char */
	const size_t len					 /* len: usize */
) {
	str[len] = 0;
	return str;
};

#define strndupa(str, len) strncpy(__strndupa_setzero(alloca(len + 1)), str, len)
#endif /* strndupa */

#if __OPTIMISE_STRING_H__ && __has_builtin(__builtin_strlen)
#define __libc_extern__ __BUILTIN_EXT__
#else
#define __libc_extern__ extern
#endif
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
__NULL_IS_UB__(1) __MUST_USE__ __STR__(1) __RD__(1) __UNSEQUENCED__ __PURE__
__NOTHROW__ __libc_extern__
size_t strlen(const char *_Nonnull str __NOESC__) __UB_IF__(str == __NULL__)
#if __OPTIMISE_STRING_H__ && __has_builtin(__builtin_strlen)
{
	return __builtin_strlen(str);
}
#endif
;
#undef __libc_extern__

#if __OPTIMISE_STRING_H__ && __has_builtin(__builtin_strnlen)
#define __libc_extern__ __BUILTIN_EXT__
#else
#define __libc_extern__ extern
#endif
__NULL_IS_UB__(1) __MUST_USE__ __STR__(1) __RD__(1, 2) __UNSEQUENCED__ __PURE__
__NOTHROW__ __libc_extern__
size_t strnlen(
	const char *_Nonnull str __NOESC__, /* str: *const c_char */
	size_t maxlen						/* maxlen: usize */
) __UB_IF__(str == __NULL__)
#if __OPTIMISE_STRING_H__ && __has_builtin(__builtin_strnlen)
{
	return __builtin_strnlen(str, maxlen);
}
#endif
;
#undef __libc_extern__

__MUST_USE__ __UNSEQUENCED__ __PURE__ __NOTHROW__ __INLINE__ static
size_t strnlen_s(
	const char *const _Nullable str __NOESC__, /* str: *const c_char */
	const size_t maxlen						   /* maxlen: usize */
) {
	return str == __NULL__ ? 0 : strnlen(str, maxlen);
}

#if __OPTIMISE_STRING_H__ && __has_builtin(__builtin_strcmp)
#define __libc_extern__ __BUILTIN_EXT__
#else
#define __libc_extern__ extern
#endif
__NULL_IS_UB__(1, 2) __MUST_USE__ __STR__(1) __STR__(2) __RD__(1) __RD__(2)
__PURE__ __NOTHROW__ __libc_extern__
int strcmp(
	const char *_Nonnull first __NOESC__,
	const char *_Nonnull second __NOESC__
) __UB_IF__(first == __NULL__ || second == __NULL__)
#if __OPTIMISE_STRING_H__ && __has_builtin(__builtin_strcmp)
{
	return __builtin_strcmp(first, second);
}
#endif
;
#undef __libc_extern__

#if __OPTIMISE_STRING_H__ && __has_builtin(__builtin_strncmp)
#define __libc_extern__ __BUILTIN_EXT__
#else
#define __libc_extern__ extern
#endif
__N3322_UB__ __PRE_N3322_NULL_IS_UB__(1, 2) __MUST_USE__ __STR__(1) __STR__(2)
__RD__(1, 3) __RD__(2, 3) __MUST_USE__ __PURE__ __NOTHROW__ __libc_extern__
int strncmp(
	const char *_PreN3322Nonnull first __NOESC__,
	const char *_PreN3322Nonnull second __NOESC__,
	size_t len
) __UB_IF__(len > 0 && (first == __NULL__ || second == __NULL__))
__RDT_IF__(len == 0)
#if __OPTIMISE_STRING_H__ && __has_builtin(__builtin_strncmp)
{
	return __builtin_strncmp(first, second, len);
}
#endif
;
#undef __libc_extern__

#if __OPTIMISE_STRING_H__ && __has_builtin(__builtin_strchr)
#define __libc_extern__ __BUILTIN_EXT__
#else
#define __libc_extern__ extern
#endif
__NULL_IS_UB__(1) __MUST_USE__ __STR__(1) __RD__(1) __PURE__ __NOTHROW__
__libc_extern__
char *strchr(
	const char *_Nonnull str __BORROW__, /* r#str: *const c_char */
	int value							 /* value: i32 */
) __UB_IF__(str == __NULL__)
#if __OPTIMISE_STRING_H__ && __has_builtin(__builtin_strchr)
{
	return __builtin_strchr(str, value);
}
#endif
;
#undef __libc_extern__

#if __OPTIMISE_STRING_H__ && __has_builtin(__builtin_strrchr)
#define __libc_extern__ __BUILTIN_EXT__
#else
#define __libc_extern__ extern
#endif
__NULL_IS_UB__(1) __MUST_USE__ __STR__(1) __RD__(1) __PURE__ __NOTHROW__
__libc_extern__
char *strrchr(
	const char *_Nonnull str __BORROW__, /* r#str: *const c_char */
	int value							 /* value: i32 */
) __UB_IF__(str == __NULL__)
#if __OPTIMISE_STRING_H__ && __has_builtin(__builtin_strrchr)
{
	return __builtin_strrchr(str, value);
}
#endif
;
#undef __libc_extern__

#if __has_warning("-Wincompatible-library-redeclaration") &&                   \
	__has_builtin(strerror)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wincompatible-library-redeclaration"
#endif

#ifdef __MAVITIX_SOURCE
#define __RET_TYPE__ const char *
#else
#define __RET_TYPE__ char *
#endif
__RETURNS_NONNULL__ __MUST_USE__ __NOTHROW__ extern
__RET_TYPE__ strerror(int errnum);
__RETURNS_NONNULL__ __MUST_USE__ __NOTHROW__ extern
__RET_TYPE__ strerror_l(int errnum, locale_t locale);
__RETURNS_NONNULL__ __MUST_USE__ __NOTHROW__ extern
__RET_TYPE__ __strerror_l(int errnum, locale_t locale);
#undef __RET_TYPE__

#if __has_warning("-Wincompatible-library-redeclaration") &&                   \
	__has_builtin(strerror)
#pragma GCC diagnostic pop
#endif

__MUST_USE__ __NOTHROW__ extern
const char *strerrorname_np(int errnum);
__MUST_USE__ __NOTHROW__ extern
const char *strerrordesc_np(int errnum);

__EXT_CXX_END__
