#pragma once
#include <internal/__defs.h>

__EXT_CXX_BEGIN__

/*
 * https://pubs.opengroup.org/onlinepubs/9799919799/basedefs/sys_resource.h.html
 */

#include <internal/__id_t.h>

typedef unsigned long int rlim_t;
typedef rlim_t rlim64_t;

struct rlimit {
	/* The current (soft) limit. */
	rlim_t rlim_cur;
	/* The hard limit. */
	rlim_t rlim_max;
};

struct rlimit64 {
	/* The current (soft) limit. */
	rlim64_t rlim_cur;
	/* The hard limit. */
	rlim64_t rlim_max;
};

__NULL_IS_UB__(2) __MUST_USE__ __NOTHROW__ extern
int getrlimit(
	int resource,				/* resource: i32 */
	struct rlimit *_Nonnull rlp /* rlp: *mut rlimit */
) __UB_IF__(rlp == __NULL__);
__NULL_IS_UB__(2) __MUST_USE__ __NOTHROW__ extern
int getrlimit64(
	int resource,				  /* resource: i32 */
	struct rlimit64 *_Nonnull rlp /* rlp: *mut rlimit */
) __UB_IF__(rlp == __NULL__);

__NULL_IS_UB__(2) __MUST_USE__ __NOTHROW__ extern
int setrlimit(
	int resource,			 /* resource: i32 */
	const struct rlimit *rlp /* rlp: *const rlimit */
) __UB_IF__(rlp == __NULL__);
__NULL_IS_UB__(2) __MUST_USE__ __NOTHROW__ extern
int setrlimit64(
	int resource,			   /* resource: i32 */
	const struct rlimit64 *rlp /* rlp: *const rlimit */
) __UB_IF__(rlp == __NULL__);

__EXT_CXX_END__
