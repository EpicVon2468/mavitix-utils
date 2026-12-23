#pragma once
#include <internal/__defs.h>

__EXT_CXX_BEGIN__

/*
 * FIXME(portability):
 * Kernel headers are dragging in `long long int` and lots of GNU extensions
 * with very poor feature checking, and no fallbacks.
 * To avoid Linux shooting mavitix-libc's C compiler portability in the face,
 * constants should be emulated instead of including the Linux header.
 */
#include <linux/prctl.h>

__MUST_USE__ __NOTHROW__ extern
int prctl(int op, ...);

__EXT_CXX_END__
