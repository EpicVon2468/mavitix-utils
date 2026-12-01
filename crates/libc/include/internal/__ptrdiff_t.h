#pragma once
#include <internal/__defs.h>

#ifdef __PTRDIFF_TYPE__
typedef __PTRDIFF_TYPE__ ptrdiff_t;
#elif __x86_64__ || __aarch64__ || __riscv64__
/*
 * `ptrdiff_t` is `signed long int` for x86-64 & aarch64 & riscv64 on Linux.
 * I've checked these definitions against what clang says they are.
 * See:
 * - llvm-project/clang/lib/Basic/Targets/X86.h
 * - llvm-project/clang/lib/Basic/Targets/X86.cpp
 * - llvm-project/clang/lib/Basic/Targets/AArch64.h
 * - llvm-project/clang/lib/Basic/Targets/AArch64.cpp
 * - llvm-project/clang/lib/Basic/Targets/RISCV.h
 * - llvm-project/clang/lib/Basic/Targets/RISCV.cpp
 * (AArch64 & RISC-V don't explicitly set `PtrDiffType`, uses default instead).
 */
typedef signed long int ptrdiff_t;
#endif /* ptrdiff_t */
