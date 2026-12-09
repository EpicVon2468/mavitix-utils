#pragma once
#include <internal/__defs.h>

__EXT_CXX_BEGIN__

#define __STDC_VERSION_STDIO_H__ 202311L

#define STDIN_FILENO 0
#define STDOUT_FILENO 1
#define STDERR_FILENO 2

#include <internal/__file.h>

#define EOF -1
#define NULL ((void *) 0)

extern FILE *stdin;
extern FILE *stdout;
extern FILE *stderr;

/*
 * # Overview
 * Returns the file descriptor associated with `stream`.
 *
 * # Standards
 * - IEEE Std 1003.1 [POSIX.1]
 *
 * # Description
 * Returns the file descriptor associated with `stream`.
 *
 * # Undefined Behaviour
 * None.
 *
 * # Errors
 * - EBADF; if `stream` is not associated with a file.
 * - EBADF; if the file descriptor is invalid.
 *
 * # Notes
 * This function mostly exists as `FILE` is an opaque struct; its layout cannot
 * be relied upon by portable applications, therefore an API is required to
 * expose internals such as the file descriptor.
 */
__NULL_IS_UB__(1) __MUST_USE__ __NO_ALLOC__ __NOTHROW__ extern
int fileno(FILE *_Nonnull stream);

__NULL_IS_UB__(1) __NOTHROW__ extern
int printf(const char *__restrict__ _Nonnull fmt, ...);

__NULL_IS_UB__(1, 2) __NOTHROW__ extern
int fprintf(
	FILE *__restrict__ _Nonnull stream,
	const char *__restrict__ _Nonnull fmt,
	...
);

__NULL_IS_UB__(2) __NOTHROW__ extern
int dprintf(int fd, const char *__restrict__ _Nonnull fmt, ...);

__NULL_IS_UB__(1) __NOTHROW__ extern
int fclose(FILE *_Nonnull stream);

__NOTHROW__ extern
int fflush(FILE *_Nullable stream);

__NULL_IS_UB__(1, 2) __MUST_USE__ __MAY_ALLOC__ __NOTHROW__ extern
FILE *fopen(
	const char *__restrict__ _Nonnull filename,
	const char *__restrict__ _Nonnull mode
);

__NULL_IS_UB__(2) __MUST_USE__ __MAY_ALLOC__ __NOTHROW__ extern
FILE *fdopen(int fd, const char *_Nonnull mode);

#if !__C11__
__UNAVAILABLE__("Use of `gets` is strictly prohibited")
__DEPRECATED__("Use of `gets` is highly discouraged") __NULL_IS_UB__(1)
__MUST_USE__ __NO_ALLOC__ __CONST__ __INLINE__ __NOTHROW__ static
char *gets(char *const _Nonnull) {
	return __nullptr__;
}
#endif

__EXT_CXX_END__
