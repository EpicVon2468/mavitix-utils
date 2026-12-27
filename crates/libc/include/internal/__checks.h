#pragma once

#undef __libc_x86_64__
#if defined(__x86_64__) || defined(__x86_64) || defined(__amd64__) ||          \
	defined(__amd64) || defined(_M_AMD64)
#define __libc_x86_64__ 1
#else
#define __libc_x86_64__ 0
#endif /* __libc_x86_64__ */

#undef __libc_aarch64__
#if defined(__aarch64__) || defined(__aarch64) || defined(_M_ARM64)
#define __libc_aarch64__ 1
#if !defined(__LP64__)
#define __LP64__ 1
#endif
#if !defined(__CHAR_UNSIGNED__)
#define __CHAR_UNSIGNED__ 1
#endif
#else
#define __libc_aarch64__ 0
#endif /* __libc_aarch64__ */

#undef __libc_riscv64__
#if (                                                                          \
	defined(__riscv64__) || defined(__riscv64) || defined(__riscv__) ||        \
	defined(__riscv)                                                           \
) && __riscv_xlen + 0 >= 64
#define __libc_riscv64__ 1
#if !defined(__LP64__) && __riscv_xlen == 64
#define __LP64__ 1
#elif !defined(__LLP128__) && __riscv_xlen == 128
#define __LLP128__ 1
#endif
#if !defined(__CHAR_UNSIGNED__)
#define __CHAR_UNSIGNED__ 1
#endif
#else
#define __libc_riscv64__ 0
#endif /* __libc_riscv64__ */

#undef __libc_powerpc64__
#if defined(__powerpc64__) || defined(__PPC64__) || defined(_M_PPC)
#if !(defined(_CALL_ELF) && _CALL_ELF + 0 == 2)
#error "Unsupported PowerPC ELF ABI version!"
#endif
#ifdef __BIG_ENDIAN__
#error "Unsupported PowerPC endianness!"
#endif
#define __libc_powerpc64__ 1
#if !defined(__LP64__)
#define __LP64__ 1
#endif
#if !defined(__CHAR_UNSIGNED__)
#define __CHAR_UNSIGNED__ 1
#endif
#if !defined(__LITTLE_ENDIAN__)
#warning "`__LITTLE_ENDIAN__` was not set (required by PowerPC ELFv2 ABI)!"
#define __LITTLE_ENDIAN__ 1
#endif
#else
#define __libc_powerpc64__ 0
#endif /* __libc_powerpc64__ */

#undef __libc_loongarch64__
#if defined(__loongarch__) && defined(__loongarch_lp64)
#define __libc_loongarch64__ 1
#if !defined(__LP64__)
#define __LP64__ 1
#endif
#else
#define __libc_loongarch64__ 0
#endif /* __libc_loongarch64__ */

#undef __libc_s390x__
#if defined(__s390x__) || defined(__zarch__)
#define __libc_s390x 1
#if !defined(__LP64__)
#define __LP64__ 1
#endif
#if !defined(__CHAR_UNSIGNED__)
#define __CHAR_UNSIGNED__ 1
#endif
#else
#define __libc_s390x__ 0
#endif /* __libc_s390x__ */

#if !(defined(__linux__) || defined(__linux))
#error "Unsupported operating system!"
#endif

#if !(defined(__LP64__) || defined(__LLP128__))
/* https://archive.opengroup.org/public/tech/aspen/lp64_wp.htm */
#error "Unsupported 64-bit programming model!"
#endif

#if !__libc_x86_64__ && !__libc_aarch64__ && !__libc_riscv64__ &&              \
	!__libc_powerpc64__ && !__libc_loongarch64__ && !__libc_s390x__
#error "Unsupported target architecture!"
#endif

#if defined(__cplusplus) && defined(__MAVITIX_FORBID_CXX)
#error "libc headers used in C++ compilation when C++ is forbidden!"
#endif /* C++ */
