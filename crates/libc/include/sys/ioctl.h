#pragma once
#include <internal/__defs.h>

__EXT_CXX_BEGIN__

#include <asm/ioctls.h>

__MUST_USE__ __NOTHROW__ extern
int ioctl(
	int fd __USE_HDL__(__FD_TAG__), /* fd: i32 */
	int op,							/* op: i32 */
	...								/* ... */
) __ERR_IF__("EBADF", fd == -1);

__EXT_CXX_END__
