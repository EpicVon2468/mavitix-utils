#pragma once
#include <internal/__defs.h>

__EXT_CXX_BEGIN__

#undef __libc_extern__

#undef __BUILTIN_FORTIFY_STRINGS_H__
#if defined(_FORTIFY_SOURCE) &&                                                \
	!(defined(__MAVITIX_AVOID_BUILTINS) ||                                     \
		defined(__MAVITIX_AVOID_BUILTINS_STRINGS_H)) &&                        \
	!defined(__MAVITIX_NO_FORTIFY_STRINGS_H) &&                                \
	__has_builtin(__builtin_object_size)
#define __BUILTIN_FORTIFY_STRINGS_H__ 1
#else
#define __BUILTIN_FORTIFY_STRINGS_H__ 0
#endif

#undef __OPTIMISE_STRINGS_H__
#if defined(__OPTIMISE__) && !(defined(__MAVITIX_AVOID_BUILTINS) ||            \
								 defined(__MAVITIX_AVOID_BUILTINS_STRINGS_H))
#define __OPTIMISE_STRINGS_H__ 1
#else
#define __OPTIMISE_STRINGS_H__ 0
#endif

#include <internal/__size_t.h>

#if (                                                                          \
	__BUILTIN_FORTIFY_STRINGS_H__ && __has_builtin(__builtin___memmove_chk)    \
) || (__OPTIMISE_STRINGS_H__ &&                                                \
		 (__has_builtin(__builtin_bcopy) || __has_builtin(__builtin_memmove)))
#define __libc_extern__ __BUILTIN_EXT__
#else
#define __libc_extern__ extern
#endif
__NULL_IS_UB__(1, 2)
__DEPRECATED__("Use of `bcopy` is highly discouraged; use `memmove` instead")
__RD__(2, 3) __WR__(1, 3) __NOTHROW__ __libc_extern__
void bcopy(
	const void *_Nonnull src __NOESC__,
	void *_Nonnull dst __NOESC__,
	size_t len
) __UB_IF__(src == __NULL__ || dst == __NULL__) __RDT_IF__(src == dst)
__RDT_IF__(len == 0)
#if __BUILTIN_FORTIFY_STRINGS_H__ && __has_builtin(__builtin___memmove_chk)
{
#if __has_builtin(__builtin_assume_dereferenceable)
	__builtin_assume_dereferenceable(src, len);
#endif
	__builtin___memmove_chk(dst, src, len, __builtin_object_size(dst, 0));
}
#elif __OPTIMISE_STRINGS_H__ &&                                                \
	(__has_builtin(__builtin_bcopy) || __has_builtin(__builtin_memmove))
{
#if __has_builtin(__builtin_assume_dereferenceable)
	__builtin_assume_dereferenceable(src, len);
	__builtin_assume_dereferenceable(dst, len);
#endif
#if __has_builtin(__builtin_bcopy)
	__builtin_bcopy(src, dst, len);
#elif __has_builtin(__builtin_memmove)
	__builtin_memmove(dst, src, len);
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
__MUST_USE__ __RD__(1, 3) __RD__(2, 3) __UNSEQUENCED__ __PURE__ __NOTHROW__
__libc_extern__
int bcmp(
	const void *_Nonnull first __NOESC__,
	const void *_Nonnull second __NOESC__,
	size_t len
) __UB_IF__(first == __NULL__ || second == __NULL__) __RDT_IF__(first == second)
__RDT_IF__(len == 0)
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

#if (                                                                          \
	__BUILTIN_FORTIFY_STRINGS_H__ &&                                           \
	(__has_builtin(__builtin___bzero_chk) ||                                   \
		__has_builtin(__builtin___memset_chk))                                 \
) || (__OPTIMISE_STRINGS_H__ &&                                                \
		 (__has_builtin(__builtin_bzero) || __has_builtin(__builtin_memset)))
#define __libc_extern__ __BUILTIN_EXT__
#else
#define __libc_extern__ extern
#endif
__NULL_IS_UB__(1)
__DEPRECATED__("Use of `bzero` is highly discouraged; use `memset` instead")
__WR__(1, 2) __NOTHROW__ __libc_extern__
void bzero(
	void *_Nonnull dst __NOESC__, /* dst: *mut u8 */
	size_t len					  /* len: usize */
) __UB_IF__(dst == __NULL__) __RDT_IF__(len == 0)
#if __BUILTIN_FORTIFY_STRINGS_H__ &&                                           \
	(__has_builtin(__builtin___bzero_chk) ||                                   \
		__has_builtin(__builtin___memset_chk))
{
#if __has_builtin(__builtin___bzero_chk)
	__builtin___bzero_chk(dst, len, __builtin_object_size(dst, 0));
#elif __has_builtin(__builtin___memset_chk)
	__builtin___memset_chk(dst, 0, len, __builtin_object_size(dst, 0));
#endif
}
#elif __OPTIMISE_STRINGS_H__ &&                                                \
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

#if __OPTIMISE_STRINGS_H__ &&                                                  \
	(__has_builtin(__builtin_index) || __has_builtin(__builtin_strchr))
#define __libc_extern__ __BUILTIN_EXT__
#else
#define __libc_extern__ extern
#endif
__NULL_IS_UB__(1)
__DEPRECATED__("Use of `index` is highly discouraged; use `strchr` instead")
__MUST_USE__ __STR__(1) __RD__(1) __PURE__ __NOTHROW__ __libc_extern__
char *index(
	const char *_Nonnull str __BORROW__, /* r#str: *const c_char */
	int value							 /* value: i32 */
) __UB_IF__(str == __NULL__)
#if __OPTIMISE_STRINGS_H__ &&                                                  \
	(__has_builtin(__builtin_index) || __has_builtin(__builtin_strchr))
{
#if __has_builtin(__builtin_index)
	return __builtin_index(str, value);
#elif __has_builtin(__builtin_strchr)
	return __builtin_strchr(str, value);
#endif
}
#endif
;
#undef __libc_extern__

#if __OPTIMISE_STRINGS_H__ &&                                                  \
	(__has_builtin(__builtin_rindex) || __has_builtin(__builtin_strrchr))
#define __libc_extern__ __BUILTIN_EXT__
#else
#define __libc_extern__ extern
#endif
__NULL_IS_UB__(1)
__DEPRECATED__("Use of `rindex` is highly discouraged; use `strrchr` instead")
__MUST_USE__ __STR__(1) __RD__(1) __PURE__ __NOTHROW__ __libc_extern__
char *rindex(
	const char *_Nonnull str __BORROW__, /* r#str: *const c_char */
	int value							 /* value: i32 */
) __UB_IF__(str == __NULL__)
#if __OPTIMISE_STRINGS_H__ &&                                                  \
	(__has_builtin(__builtin_rindex) || __has_builtin(__builtin_strrchr))
{
#if __has_builtin(__builtin_rindex)
	return __builtin_rindex(str, value);
#elif __has_builtin(__builtin_strrchr)
	return __builtin_strrchr(str, value);
#endif
}
#endif
;
#undef __libc_extern__

__EXT_CXX_END__
