#pragma once
#include <internal/__defs.h>

#ifdef __PTRDIFF_TYPE__
typedef __PTRDIFF_TYPE__ ptrdiff_t;
#elif __libc_x86_64__ || __libc_aarch64__ || __libc_riscv64__ ||               \
	__libc_powerpc64__ || __libc_loongarch64__ || __libc_s390x__
/*
 * I've checked against what Clang says this type is.
 * See:
 * - llvm-project/clang/lib/Basic/Targets/X86.h
 * - llvm-project/clang/lib/Basic/Targets/X86.cpp
 * - llvm-project/clang/lib/Basic/Targets/AArch64.h
 * - llvm-project/clang/lib/Basic/Targets/AArch64.cpp
 * - llvm-project/clang/lib/Basic/Targets/RISCV.h
 * - llvm-project/clang/lib/Basic/Targets/RISCV.cpp
 * - llvm-project/clang/lib/Basic/Targets/PPC.h
 * - llvm-project/clang/lib/Basic/Targets/PPC.cpp
 * (AArch64 & RISC-V & PowerPC don't explicitly set `PtrDiffType`).
 */
typedef signed long int ptrdiff_t;
#endif /* ptrdiff_t */
