#pragma once
#include <internal/__defs.h>

__EXT_CXX_BEGIN__

#include <linux/errno.h>

/*
 * # Description
 * Returns a pointer to the thread-local variable representing `errno`.
 *
 * # Standards
 * - Linux Standard Base [ABANDONED SPEC]
 *
 * # Undefined Behaviour
 * None.
 *
 * # Errors
 * None.
 *
 * # Notes
 * This is technically an implementation detail, and since LSB is abandoned
 * there is no longer a spec to guarantee its presence; the primary reason this
 * function still exists at all is because most Linux-based libc implementations
 * use it for compatibility with one another, and non-C programming languages
 * generally have to rely on it to access `errno`.
 *
 * For the aforementioned reasons, non-C programs that require portable access
 * to `errno` should prefer creating their own `extern` FFI function in C that
 * returns the result of the `errno` macro, then binding to that function from
 * their code instead.
 *
 * As an extension, mavitix-libc provides `__error`, `__errno`, and
 * `__llvm_libc_errno` as symbol aliases to `__errno_location` for
 * compatibility; this extension is runtime-only, and not exposed in C headers.
 *
 * -------------------------------------------
 * | mavitix-libc      | `__errno_location`  |
 * | gnu-libc          | `__errno_location`  |
 * | musl-libc         | `__errno_location`  |
 * | bionic-libc       | `__errno`           |
 * | llvm-libc         | `__llvm_libc_errno` |
 * | managarm-libc     | `__errno_location`  |
 * | redox-libc        | `__errno_location`  |
 * | cosmopolitan-libc | `__errno_location`  |
 * | bsd-libc          | `__errno`           |
 * | apple-libc        | `__error`           |
 * | mingw-w64-libc    | `_errno`            |
 * | ucrt-libc         | `_errno`            |
 * | newlib-libc       | `__errno`           |
 * | kernel-libc       | [non-applicable]    |
 * -------------------------------------------
 */
__RETURNS_NONNULL__ __MUST_USE__ __CONST__ __NOTHROW__ extern
int *__errno_location(void);

#define errno (*__errno_location())

extern char *_Nullable program_invocation_name __WEAK__;
extern char *_Nullable program_invocation_short_name __WEAK__;

__EXT_CXX_END__
