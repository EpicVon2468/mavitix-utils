#pragma once
#include <internal/__defs.h>

#ifdef __WCHAR_TYPE__
typedef __WCHAR_TYPE__ wchar_t;
#elif __x86_64__ || __riscv64__ || __powerpc64__ || __loongarch64__
typedef signed int wchar_t;
#elif __aarch64__
typedef unsigned int wchar_t;
#endif /* wchar_t */
