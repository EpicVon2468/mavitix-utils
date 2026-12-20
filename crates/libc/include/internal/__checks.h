#pragma once

/* FIXME: Use `sed` to refactor & prefix these. */

#if defined(__x86_64__) || defined(__x86_64) || defined(__amd64__) ||          \
	defined(__amd64) || defined(_M_AMD64)
#undef __x86_64__
#define __x86_64__ 1
#else
#define __x86_64__ 0
#endif /* __x86_64__ */

#if defined(__aarch64__) || defined(__aarch64) || defined(_M_ARM64)
#undef __aarch64__
#define __aarch64__ 1
#if !defined(__CHAR_UNSIGNED__)
#define __CHAR_UNSIGNED__ 1
#endif
#else
#define __aarch64__ 0
#endif /* __aarch64__ */

#if defined(__riscv64__) || defined(__riscv64) || defined(__riscv__) ||        \
	defined(__riscv)
#undef __riscv64__
#define __riscv64__ 1
#if !defined(__CHAR_UNSIGNED__)
#define __CHAR_UNSIGNED__ 1
#endif
#else
#define __riscv64__ 0
#endif /* __riscv64__ */

#if defined(__powerpc64__) || defined(_M_PPC)
#undef __powerpc64__
#define __powerpc64__ 1
#if !defined(__CHAR_UNSIGNED__)
#define __CHAR_UNSIGNED__ 1
#endif
#else
#define __powerpc64__ 0
#endif /* __powerpc64__ */

#if defined(__loongarch__) && defined(__loongarch_lp64)
#undef __loongarch64__
#define __loongarch64__ 1
#else
#define __loongarch64__ 0
#endif /* __loongarch64__ */

#if !(defined(__linux__) || defined(__linux))
#error "Unsupported operating system!"
#endif

#if !(defined(__LP64__) || defined(__LLP128__))
/* https://archive.opengroup.org/public/tech/aspen/lp64_wp.htm */
#error "Unsupported 64-bit programming model!"
#endif

#if !__x86_64__ && !__aarch64__ && !__riscv64__ && !__powerpc64__
#error "Unsupported target architecture!"
#endif

#if defined(__cplusplus) && defined(__MAVITIX_FORBID_CXX)
#error "libc headers used in C++ compilation when C++ is forbidden!"
#endif /* C++ */
