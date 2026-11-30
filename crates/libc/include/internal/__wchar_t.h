#pragma once
#include <internal/__defs.h>

#ifdef __WCHAR_TYPE__
typedef __WCHAR_TYPE__ wchar_t;
#elif __X86_64__ || __RISCV64__
typedef signed int wchar_t;
#elif __AARCH64__
typedef unsigned int wchar_t;
#endif /* wchar_t */
