#pragma once
#include <internal/__defs.h>

__EXT_CXX_BEGIN__

#define LOCK_SH 1 /* Place a shared lock. */
#define LOCK_EX 2 /* Place an exclusive lock. */
#define LOCK_UN 8 /* Remove an existing lock. */
#define LOCK_NB 4 /* Do not block (bitor) */

__MUST_USE__ __NOTHROW__ extern
int flock(
	int fd __USE_HDL__(__FD_TAG__), /* fd: i32 */
	int operation					/* operation: i32 */
) __ERR_IF__("EBADF", fd == -1);

__EXT_CXX_END__
