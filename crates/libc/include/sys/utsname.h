#pragma once
#include <internal/__defs.h>

__EXT_CXX_BEGIN__

/*
 * https://pubs.opengroup.org/onlinepubs/9799919799/basedefs/sys_utsname.h.html
 */

#define SYS_NMLN 65

struct utsname {
	char sysname[65];
	char nodename[65];
	char release[65];
	char version[65];
	char machine[65];
	char domainname[65];
};

__MUST_USE__ __NOTHROW__ extern
int uname(struct utsname *name);

__EXT_CXX_END__
