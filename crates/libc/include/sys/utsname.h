#pragma once
#include <internal/__defs.h>

__EXT_CXX_BEGIN__

/*
 * https://pubs.opengroup.org/onlinepubs/9799919799/basedefs/sys_utsname.h.html
 */

#define _SYS_NMLN 65

struct utsname {
	char sysname[_SYS_NMLN];
	char nodename[_SYS_NMLN];
	char release[_SYS_NMLN];
	char version[_SYS_NMLN];
	char machine[_SYS_NMLN];
	char domainname[_SYS_NMLN];
};

/*
 * # Description
 * TODO
 *
 * # Standards
 * - IEEE Std 1003.1 [POSIX.1]
 *
 * # Undefined Behaviour
 * None.
 *
 * # Errors
 * - `EFAULT` if `dst` is an invalid handle.
 *
 * # Notes
 * The `domainname` field is a GNU extension.
 * The size of each field is not defined by spec, and `_SYS_NMLN` is not
 * guaranteed to be the name of the define (if any) used for the field sizes.
 */
__MUST_USE__ __WR__(1) __NOTHROW__ extern
int uname(struct utsname *_Nonnull dst);

__EXT_CXX_END__
