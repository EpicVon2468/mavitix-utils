#pragma once
#include <internal/__defs.h>

__EXT_CXX_BEGIN__

#include <internal/__size_t.h>

#if defined(__OPTIMISE__) && __has_builtin(__builtin_bcopy) &&                 \
	!(defined(__MAVITIX_AVOID_BUILTINS) ||                                     \
		defined(__MAVITIX_AVOID_BUILTINS_STRINGS_H))
#define bcopy(src, dst, len) __builtin_bcopy(src, dst, len)
#elif defined(__OPTIMISE__) && __has_builtin(__builtin_memmove) &&             \
	!(defined(__MAVITIX_AVOID_BUILTINS) ||                                     \
		defined(__MAVITIX_AVOID_BUILTINS_STRINGS_H))
#define bcopy(src, dst, len) __builtin_memmove(dst, src, len)
#else
__NULL_IS_UB__(1, 2)
__DEPRECATED__("Use of `bcopy` is highly discouraged; use `memmove` instead")
__RD__(2, 3) __WR__(1, 3) __NOTHROW__ extern
void bcopy(
	const void *_Nonnull src, /* src: *const u8 */
	void *_Nonnull dst,		  /* dst: *mut u8 */
	size_t len				  /* len: usize */
) __UB_IF__(src == __NULL__ || dst == __NULL__) __RDT_IF__(len == 0);
#endif /* bcopy */

#if defined(__OPTIMISE__) && __has_builtin(__builtin_bcmp) &&                  \
	!(defined(__MAVITIX_AVOID_BUILTINS) ||                                     \
		defined(__MAVITIX_AVOID_BUILTINS_STRINGS_H))
#define bcmp(first, second, len) __builtin_bcmp(first, second, len)
#elif defined(__OPTIMISE__) && __has_builtin(__builtin_memcmp) &&              \
	!(defined(__MAVITIX_AVOID_BUILTINS) ||                                     \
		defined(__MAVITIX_AVOID_BUILTINS_STRINGS_H))
#define bcmp(first, second, len) __builtin_memcmp(first, second, len)
#else
__NULL_IS_UB__(1, 2)
__DEPRECATED__("Use of `bcmp` is highly discouraged; use `memcmp` instead")
__RD__(1, 3) __RD__(2, 3) __PURE__ __NOTHROW__ extern
int bcmp(
	const void *_Nonnull first,	 /* first: *const u8 */
	const void *_Nonnull second, /* second: *const u8 */
	size_t len					 /* len: usize */
) __UB_IF__(first == __NULL__ || second == __NULL__) __RDT_IF__(len == 0);
#endif /* bcmp */

__EXT_CXX_END__
