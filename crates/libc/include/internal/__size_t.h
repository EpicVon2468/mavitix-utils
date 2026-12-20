#pragma once
#include <internal/__defs.h>

#if defined(__SIZE_TYPE__)
typedef __SIZE_TYPE__ size_t;
#elif __C23__
typedef typeof_unqual(sizeof(int)) size_t;
#elif __x86_64__ || __aarch64__ || __riscv64__ || __powerpc64__ ||             \
	__loongarch64__
typedef unsigned long int size_t;
#endif /* size_t */
