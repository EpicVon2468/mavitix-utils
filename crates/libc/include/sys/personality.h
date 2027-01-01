#pragma once
#include <internal/__defs.h>

__EXT_CXX_BEGIN__

#define ADDR_COMPAT_LAYOUT 0x0200000
#define ADDR_NO_RANDOMIZE 0x0040000
#define ADDR_LIMIT_32BIT 0x0800000
#define ADDR_LIMIT_3GB 0x8000000
#define FDPIC_FUNCPTRS 0x0080000
#define MMAP_PAGE_ZERO 0x0100000
#define READ_IMPLIES_EXEC 0x0400000
#define SHORT_INODE 0x1000000
#define STICKY_TIMEOUTS 0x4000000
#define UNAME26 0x0020000
#define WHOLE_SECONDS 0x2000000

__NOTHROW__ extern
int personality(
	unsigned long int persona
) __ERR_IF__("EINVAL", persona != 0xFFFFFFFF && (persona & ADDR_NO_RANDOMIZE) != 0);

__EXT_CXX_END__
