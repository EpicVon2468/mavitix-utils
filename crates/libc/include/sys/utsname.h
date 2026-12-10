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

__NULL_IS_UB__(1) __MUST_USE__ __NOTHROW__ extern
int uname(struct utsname *_Nonnull name);

__EXT_CXX_END__
