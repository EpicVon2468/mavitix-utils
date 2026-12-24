#pragma once
#include <internal/__defs.h>

__EXT_CXX_BEGIN__

#include <internal/__off_t.h>
#include <internal/__size_t.h>
#include <internal/__ssize_t.h>

__MUST_USE__ __NOTHROW__ extern
ssize_t sendfile(
	int outfd __USE_HDL__(__FD_TAG__), /* outfd: i32 */
	int infd __USE_HDL__(__FD_TAG__),  /* infd: i32 */
	off_t *_Nullable off,			   /* off: *mut i64 */
	size_t len						   /* len: usize */
) __ERR_IF__("EBADF", outfd == -1 || infd == -1);

__EXT_CXX_END__
