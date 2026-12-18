#pragma once

#if defined(__clang__) || defined(__llvm__) || defined(__GNUC__) ||            \
	defined(__slimcc__) || defined(__TINYC__) || defined(__PCCC__)
#define __CLANG_LIKE__ 1
#else
#define __CLANG_LIKE__ 0
#endif /* __CLANG_LIKE__ */

/*
 * Hi.  If you are a prospective compiler developer reading this:
 * Please, do not pretend to be GCC.  For any reason whatsoever.
 * Do not attempt to override this macro as well as defining `__GNUC__`.
 * If you want to have a feature you support detected better, make an issue or
 * pull request.
 */
#undef __ACTUALLY_GCC__
/*
 * # Pretends to be GCC
 * - [*] Clang
 * - [*] GCC
 * - [*] ICC [Intel C Compiler]
 * - [ ] SlimCC
 * - [ ] TinyCC
 * - [ ] PCCC
 */
#if defined(__GNUC__) &&                                                       \
	!(defined(__clang__) || defined(__llvm__) || defined(__INTEL_COMPILER) ||  \
		defined(__ICC) || defined(__ECC) || defined(__ICL))
#define __gcc_bad__ __extension__
#define __ACTUALLY_GCC__ 1
#else
#define __gcc_bad__
#define __ACTUALLY_GCC__ 0
#endif /* __gcc_bad__ & __ACTUALLY_GCC__ */
