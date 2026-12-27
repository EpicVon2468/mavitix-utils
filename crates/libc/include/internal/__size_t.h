#pragma once
#include <internal/__defs.h>

#if defined(__SIZE_TYPE__)
typedef __SIZE_TYPE__ size_t;
#elif __C23__
typedef typeof_unqual(sizeof(int)) size_t;
#elif __libc_x86_64__ || __libc_aarch64__ || __libc_riscv64__ ||               \
	__libc_powerpc64__ || __libc_loongarch64__ || __libc_s390x__
typedef unsigned long int size_t;
#endif /* size_t */
