#pragma once
#include <internal/__defs.h>

__EXT_CXX_BEGIN__

#define __STDC_VERSION_STDIO_H__ 202311L

#define STDIN_FILENO 0
#define STDOUT_FILENO 1
#define STDERR_FILENO 2

#include <internal/__eof.h>
#include <internal/__file.h>
#include <internal/__null.h>
#include <internal/__va_list.h>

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
__NULL_IS_UB__(1) __RD__(1) __MUST_USE__ __NOTHROW__ extern
int fileno(FILE *_Nonnull stream);

#if __has_warning("-Wincompatible-library-redeclaration") &&                   \
	(__has_builtin(vprintf) || __has_builtin(vfprintf) ||                      \
		__has_builtin(vdprintf))
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wincompatible-library-redeclaration"
#endif

__NULL_IS_UB__(1) __STR__(1) __RD__(1) __NOTHROW__ extern
int printf(const char *__restrict__ _Nonnull fmt __NOESC__, ...);
__NULL_IS_UB__(1) __STR__(1) __RD__(1) __NOTHROW__ extern
int vprintf(const char *__restrict__ _Nonnull fmt __NOESC__, va_list ap);

__NULL_IS_UB__(1, 2) __STR__(2) __RD__(2) __RD_WR__(1) __NOTHROW__ extern
int fprintf(
	FILE *__restrict__ _Nonnull stream,
	const char *__restrict__ _Nonnull fmt __NOESC__,
	...
);
__NULL_IS_UB__(1, 2) __STR__(2) __RD__(2) __RD_WR__(1) __NOTHROW__ extern
int vfprintf(
	FILE *__restrict__ _Nonnull stream,
	const char *__restrict__ _Nonnull fmt __NOESC__,
	va_list ap
);

__NULL_IS_UB__(2) __STR__(2) __RD__(2) __NOTHROW__ extern
int dprintf(
	int fd __USE_HDL__(__FD_TAG__),
	const char *__restrict__ _Nonnull fmt __NOESC__,
	...
);
__NULL_IS_UB__(2) __STR__(2) __RD__(2) __NOTHROW__ extern
int vdprintf(
	int fd __USE_HDL__(__FD_TAG__),
	const char *__restrict__ _Nonnull fmt __NOESC__,
	va_list ap
);

#if __has_warning("-Wincompatible-library-redeclaration") &&                   \
	(__has_builtin(vprintf) || __has_builtin(vfprintf) ||                      \
		__has_builtin(vdprintf))
#pragma GCC diagnostic pop
#endif

__NULL_IS_UB__(1) __NOTHROW__ extern
int fclose(FILE *_Nonnull stream);

__NOTHROW__ extern
int fflush(FILE *_Nullable stream);

__NULL_IS_UB__(1, 2) __MUST_USE__ __STR__(1) __STR__(2) __RD__(1) __RD__(2)
__NOTHROW__ extern
FILE *fopen(
	const char *__restrict__ _Nonnull filename,
	const char *__restrict__ _Nonnull mode
);

__NULL_IS_UB__(2) __MUST_USE__ __STR__(2) __RD__(2) __NOTHROW__ extern
FILE *fdopen(
	/* "Release" in the sense that the returned stream manages the lifetime. */
	int fd __RLS_HDL__(__FD_TAG__), /* fd: i32 */
	const char *_Nonnull mode		/* mode: *const c_char */
) __ERR_IF__("EBADF", fd == -1);

#if !__C11__
__UNSAFE_BUF_USE__ __UNAVAILABLE__("Use of `gets` is strictly prohibited")
__DEPRECATED__("Use of `gets` is highly discouraged") __NULL_IS_UB__(1)
__MUST_USE__ __WR__(1) __NOTHROW__ extern
char *gets(char *_Nonnull __NOESC__);
#endif

__NOTHROW__ extern
int putc(int value, FILE *_Nonnull stream);

__EXT_CXX_END__
