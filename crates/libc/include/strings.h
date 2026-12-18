#pragma once
#include <internal/__defs.h>

__EXT_CXX_BEGIN__

#undef __libc_extern__
#undef __OPTIMISE_STRINGS_H__
#if defined(__OPTIMISE__) && !(defined(__MAVITIX_AVOID_BUILTINS) ||            \
								 defined(__MAVITIX_AVOID_BUILTINS_STRINGS_H))
#define __OPTIMISE_STRINGS_H__ 1
#else
#define __OPTIMISE_STRINGS_H__ 0
#endif

#include <internal/__size_t.h>

#if __OPTIMISE_STRINGS_H__ &&                                                  \
	(__has_builtin(__builtin_bcopy) || __has_builtin(__builtin_memmove))
#define __libc_extern__ __BUILTIN_EXT__
#else
#define __libc_extern__ extern
#endif
__NULL_IS_UB__(1, 2)
__DEPRECATED__("Use of `bcopy` is highly discouraged; use `memmove` instead")
__RD__(2, 3) __WR__(1, 3) __NOTHROW__ __libc_extern__
void bcopy(
	const void *_Nonnull src, /* src: *const u8 */
	void *_Nonnull dst,		  /* dst: *mut u8 */
	size_t len				  /* len: usize */
) __UB_IF__(src == __NULL__ || dst == __NULL__) __RDT_IF__(len == 0)
#if __OPTIMISE_STRINGS_H__ &&                                                  \
	(__has_builtin(__builtin_bcopy) || __has_builtin(__builtin_memmove))
{
#if __has_builtin(__builtin_assume_dereferenceable)
	__builtin_assume_dereferenceable(src, len);
	__builtin_assume_dereferenceable(dst, len);
#endif
#if __has_builtin(__builtin_bcopy)
	return __builtin_bcopy(src, dst, len);
#elif __has_builtin(__builtin_memmove)
	return __builtin_memmove(dst, src, len);
#endif
}
#endif
;
#undef __libc_extern__

#if __OPTIMISE_STRINGS_H__ &&                                                  \
	(__has_builtin(__builtin_bcmp) || __has_builtin(__builtin_memcmp))
#define __libc_extern__ __BUILTIN_EXT__
#else
#define __libc_extern__ extern
#endif
__NULL_IS_UB__(1, 2)
__DEPRECATED__("Use of `bcmp` is highly discouraged; use `memcmp` instead")
__RD__(1, 3) __RD__(2, 3) __PURE__ __NOTHROW__ __libc_extern__
int bcmp(
	const void *_Nonnull first,	 /* first: *const u8 */
	const void *_Nonnull second, /* second: *const u8 */
	size_t len					 /* len: usize */
) __UB_IF__(first == __NULL__ || second == __NULL__) __RDT_IF__(len == 0)
#if __OPTIMISE_STRINGS_H__ &&                                                  \
	(__has_builtin(__builtin_bcmp) || __has_builtin(__builtin_memcmp))
{
#if __has_builtin(__builtin_assume_dereferenceable)
	__builtin_assume_dereferenceable(first, len);
	__builtin_assume_dereferenceable(second, len);
#endif
#if __has_builtin(__builtin_bcmp)
	return __builtin_bcmp(first, second, len);
#elif __has_builtin(__builtin_memcmp)
	return __builtin_memcmp(first, second, len);
#endif
}
#endif
;
#undef __libc_extern__

#if __OPTIMISE_STRINGS_H__ &&                                                  \
	(__has_builtin(__builtin_bzero) || __has_builtin(__builtin_memset))
#define __libc_extern__ __BUILTIN_EXT__
#else
#define __libc_extern__ extern
#endif
__NULL_IS_UB__(1)
__DEPRECATED__("Use of `bzero` is highly discouraged; use `memset` instead")
__WR__(1, 2) __NOTHROW__ __libc_extern__
void bzero(void *_Nonnull dst, size_t len)
#if __OPTIMISE_STRINGS_H__ &&                                                  \
	(__has_builtin(__builtin_bzero) || __has_builtin(__builtin_memset))
{
#if __has_builtin(__builtin_assume_dereferenceable)
	__builtin_assume_dereferenceable(dst, len);
#endif
#if __has_builtin(__builtin_bzero)
	__builtin_bzero(dst, len);
#elif __has_builtin(__builtin_memset)
	__builtin_memset(dst, 0, len);
#endif
}
#endif
;
#undef __libc_extern__

__EXT_CXX_END__
