#pragma once
#include <internal/__defs.h>

#ifdef __WCHAR_TYPE__
typedef __WCHAR_TYPE__ wchar_t;
#elif __libc_x86_64__ || __libc_riscv64__ || __libc_powerpc64__ ||             \
	__libc_loongarch64__ || __libc_s390x__
typedef signed int wchar_t;
#elif __libc_aarch64__
typedef unsigned int wchar_t;
#endif /* wchar_t */
