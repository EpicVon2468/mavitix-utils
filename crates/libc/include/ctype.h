#pragma once
#include <internal/__defs.h>

__EXT_CXX_BEGIN__

#define __STDC_VERSION_CTYPE_H__ 202311L /* This define isn't in spec; mavitix-libc extension */

#include <internal/__eof.h>
#include <internal/__locale_t.h>

/*
 * Locale in `ctype.h` by libc:
 *
 * -------------------------------
 * | mavitix-libc      | ignored |
 * | gnu-libc          | used    |
 * | musl-libc         | ignored |
 * | bionic-libc       | ignored |
 * | llvm-libc         | ignored |
 * | managarm-libc     | used    |
 * | redox-libc        | ignored |
 * | cosmopolitan-libc | ignored |
 * | bsd-libc          | ignored |
 * | apple-libc        | used    |
 * | mingw-w64-libc    | used    |
 * | ucrt-libc         | used    |
 * | newlib-libc       | used    |
 * | kernel-libc       | ignored |
 * -------------------------------
 */

/*
 * # Overview
 * Tests for an alphabetical or numerical character.
 *
 * Returns whether `(char) ch` is a character considered alphabetical or
 * numerical in `locale` (or the current global locale).
 * In the `C` / `POSIX` locale, the characters `[A-Za-z0-9]` match.
 *
 * # Standards
 * - ISO/IEC 9899 [C]
 * - IEEE Std 1003.1 [POSIX.1]
 *
 * # Undefined Behaviour
 * - `ch` cannot be represented as `unsigned char` or `EOF`.
 * - `locale` is `LC_GLOBAL_LOCALE`.
 * - `locale` is an invalid handle.
 *
 * # Errors
 * None.
 *
 * # Notes
 * The `__isalnum_l` variant is only present for compatibility with gnu-libc.
 * This function is equivalent to `isalpha(ch) || isdigit(ch)`.
 */
__MUST_USE__ __NOTHROW__ extern
int isalnum(int ch);
__MUST_USE__ __NOTHROW__ extern
int isalnum_l(int ch, locale_t locale);
__MUST_USE__ __NOTHROW__ extern
int __isalnum_l(int ch, locale_t locale);

/*
 * # Overview
 * Tests for an alphabetical character.
 *
 * Returns whether `(char) ch` is a character considered alphabetical in
 * `locale` (or in the current global locale).
 * In the `C` / `POSIX` locale, the characters `[A-Za-z]` match.
 *
 * # Standards
 * - ISO/IEC 9899 [C]
 * - IEEE Std 1003.1 [POSIX.1]
 *
 * # Undefined Behaviour
 * - `ch` cannot be represented as `unsigned char` or `EOF`.
 * - `locale` is `LC_GLOBAL_LOCALE`.
 * - `locale` is an invalid handle.
 *
 * # Errors
 * None.
 *
 * # Notes
 * The `__isalpha_l` variant is only present for compatibility with gnu-libc.
 */
__MUST_USE__ __NOTHROW__ extern
int isalpha(int ch);
__MUST_USE__ __NOTHROW__ extern
int isalpha_l(int ch, locale_t locale);
__MUST_USE__ __NOTHROW__ extern
int __isalpha_l(int ch, locale_t locale);

__MUST_USE__ __NOTHROW__ extern
int isblank(int ch);
__MUST_USE__ __NOTHROW__ extern
int isblank_l(int ch, locale_t locale);
__MUST_USE__ __NOTHROW__ extern
int __isblank_l(int ch, locale_t locale);

__MUST_USE__ __NOTHROW__ extern
int iscntrl(int ch);
__MUST_USE__ __NOTHROW__ extern
int iscntrl_l(int ch, locale_t locale);
__MUST_USE__ __NOTHROW__ extern
int __iscntrl_l(int ch, locale_t locale);

/*
 * # Overview
 * Tests for a numerical character.
 *
 * Returns whether `(char) ch` is a character considered alphabetical in
 * `locale` (or in the current global locale).
 * In the `C` / `POSIX` locale, the characters `[0-9]` match.
 *
 * # Standards
 * - ISO/IEC 9899 [C]
 * - IEEE Std 1003.1 [POSIX.1]
 *
 * # Undefined Behaviour
 * - `ch` cannot be represented as `unsigned char` or `EOF`.
 * - `locale` is `LC_GLOBAL_LOCALE`.
 * - `locale` is an invalid handle.
 *
 * # Errors
 * None.
 *
 * # Notes
 * The `__isdigit_l` variant is only present for compatibility with gnu-libc.
 */
__MUST_USE__ __NOTHROW__ extern
int isdigit(int ch);
__MUST_USE__ __NOTHROW__ extern
int isdigit_l(int ch, locale_t locale);
__MUST_USE__ __NOTHROW__ extern
int __isdigit_l(int ch, locale_t locale);

__MUST_USE__ __NOTHROW__ extern
int isgraph(int ch);
__MUST_USE__ __NOTHROW__ extern
int isgraph_l(int ch, locale_t locale);
__MUST_USE__ __NOTHROW__ extern
int __isgraph_l(int ch, locale_t locale);

__MUST_USE__ __NOTHROW__ extern
int islower(int ch);
__MUST_USE__ __NOTHROW__ extern
int islower_l(int ch, locale_t locale);
__MUST_USE__ __NOTHROW__ extern
int __islower_l(int ch, locale_t locale);

__MUST_USE__ __NOTHROW__ extern
int isprint(int ch);
__MUST_USE__ __NOTHROW__ extern
int isprint_l(int ch, locale_t locale);
__MUST_USE__ __NOTHROW__ extern
int __isprint_l(int ch, locale_t locale);

__MUST_USE__ __NOTHROW__ extern
int ispunct(int ch);
__MUST_USE__ __NOTHROW__ extern
int ispunct_l(int ch, locale_t locale);
__MUST_USE__ __NOTHROW__ extern
int __ispunct_l(int ch, locale_t locale);

__MUST_USE__ __NOTHROW__ extern
int isspace(int ch);
__MUST_USE__ __NOTHROW__ extern
int isspace_l(int ch, locale_t locale);
__MUST_USE__ __NOTHROW__ extern
int __isspace_l(int ch, locale_t locale);

__MUST_USE__ __NOTHROW__ extern
int isupper(int ch);
__MUST_USE__ __NOTHROW__ extern
int isupper_l(int ch, locale_t locale);
__MUST_USE__ __NOTHROW__ extern
int __isupper_l(int ch, locale_t locale);

__MUST_USE__ __NOTHROW__ extern
int isxdigit(int ch);
__MUST_USE__ __NOTHROW__ extern
int isxdigit_l(int ch, locale_t locale);
__MUST_USE__ __NOTHROW__ extern
int __isxdigit_l(int ch, locale_t locale);

/*
 * # Overview
 * Tests for an ASCII character.
 *
 * Returns whether `(char) ch` is a character considered ASCII in `locale` (or
 * the current global locale).
 *
 * # Standards
 * - ISO/IEC 9899 [C]
 * - GNU [gnu-libc] (`is_ascii_l`)
 *
 * # Undefined Behaviour
 * - `ch` cannot be represented as `unsigned char` or `EOF`.
 * - `locale` is `LC_GLOBAL_LOCALE`.
 * - `locale` is an invalid handle.
 *
 * # Errors
 * None.
 *
 * # Notes
 * The `__isascii_l` and `isascii_l` variants are only present for compatibility
 * with gnu-libc.
 * The `__is_ascii_l` and `isascii_l` variants are non-portable, and no known
 * implementations use the `locale` parameter.
 * This function is equivalent to `(ch as u32) < 0x80`.
 */
__MUST_USE__ __NOTHROW__ extern
int isascii(int ch);
__MUST_USE__ __NOTHROW__ extern
int isascii_l(int ch, locale_t locale);
__MUST_USE__ __NOTHROW__ extern
int __isascii_l(int ch, locale_t locale);

__MUST_USE__ __NOTHROW__ extern
int tolower(int ch);
__MUST_USE__ __NOTHROW__ extern
int tolower_l(int ch, locale_t locale);
__MUST_USE__ __NOTHROW__ extern
int __tolower_l(int ch, locale_t locale);

__MUST_USE__ __NOTHROW__ extern
int toupper(int ch);
__MUST_USE__ __NOTHROW__ extern
int tolower_l(int ch, locale_t locale);
__MUST_USE__ __NOTHROW__ extern
int __tolower_l(int ch, locale_t locale);

__UNAVAILABLE__("Use of `toascii` is strictly prohibited")
__DEPRECATED__("Use of `toascii` is highly discouraged") __CONST__ __INLINE__
__NOTHROW__ static
int toascii(const int ch) {
	return ch & 0x7F;
}

__EXT_CXX_END__
