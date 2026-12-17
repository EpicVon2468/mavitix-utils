#pragma once
#include <internal/__defs.h>

#include <internal/__size_t.h>

__NULL_IS_UB__(1, 2)
__DEPRECATED__("Use of `bcopy` is highly discouraged; use `memmove` instead")
__RD__(2, 3) __WR__(1, 3) __NOTHROW__ extern
void bcopy(
	const void *_Nonnull src, /* src: *const u8 */
	void *_Nonnull dst,		  /* dst: *mut u8 */
	size_t len				  /* len: usize */
) __UB_IF__(src == __NULL__ || dst == __NULL__) __RDT_IF__(len == 0);

__NULL_IS_UB__(1, 2)
__DEPRECATED__("Use of `bcmp` is highly discouraged; use `memcmp` instead")
__RD__(1, 3) __RD__(2, 3) __PURE__ __NOTHROW__ extern
int bcmp(
	const void *_Nonnull first,	 /* first: *const u8 */
	const void *_Nonnull second, /* second: *const u8 */
	size_t len					 /* len: usize */
) __UB_IF__(first == __NULL__ || second == __NULL__) __RDT_IF__(len == 0);
