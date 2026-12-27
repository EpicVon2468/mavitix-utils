#pragma once
#include <internal/__defs.h>
#include <internal/__lang_versions.h>

/*
 * It seems to be rather difficult to query for this specific feature, and it's
 * probably a bit late to request standardisation of extension detection.
 * The following compilers definitely implement this type:
 * - `clang` (`__clang__`)
 * - `gcc` (`__GNUC__`)
 * - `slimcc` (`__slimcc__`)
 * - `tinycc` (`__TINYC__`)
 * Clang can be queried with `__has_keyword` (AKA `!__is_identifier`), but
 * `defined(__GNUC__)` cannot be used, as there is a long history of compilers
 * pretending to be GCC when they aren't always fully compliant.
 */
#if (                                                                          \
	__has_keyword(__builtin_va_list) || __has_builtin(__builtin_va_list) ||    \
	defined(__slimcc__) || defined(__TINYC__)                                  \
) && !(defined(__MAVITIX_AVOID_BUILTINS) ||                                    \
		 defined(__MAVITIX_AVOID_BUILTINS_STDARG_H))
/* GCC doesn't provide `__is_identifier`, so this never passes for GCC. */
typedef __builtin_va_list va_list;
#elif __libc_x86_64__
/* System V x86-64 ABI */
typedef struct {
	unsigned int gp_offset;
	unsigned int fp_offset;
	void *overflow_arg_area;
	void *reg_save_area;
} va_list[1];
#elif __libc_aarch64__
/*
 * AArch64 Procedure Call Standard
 * https://developer.arm.com/Additional%20Resources/ABI-Procedure%20Call%20Standard%20for%20the%20Arm%2064-bit%20Architecture
 * https://github.com/ARM-software/abi-aa/blob/main/aapcs64/aapcs64.rst#1015definition-of-va_list
 */
typedef struct __va_list {
	void *__stack;
	void *__gr_top;
	void *__vr_top;
	signed int __gr_offs;
	signed int __vr_offs;
} va_list;
#elif __libc_riscv64__
/*
 * RISC-V ABIs Specification
 * https://riscv-non-isa.github.io/riscv-elf-psabi-doc/
 */
typedef void *va_list;
#elif __libc_powerpc64__
/*
 * PowerPC ELFv1 ABI
 * https://refspecs.linuxfoundation.org/ELF/ppc64/PPC-elf64abi-1.9.html
 * PowerPC ELFv2 ABI
 * https://openpowerfoundation.org/specifications/64bitelfabi/
 */
typedef void *va_list;
#elif __libc_loongarch64__
#error "https://github.com/loongson/la-abi-specs/issues/17"
#elif __libc_s390x__
/*
 * s390x ELF ABI
 * https://ibm.github.io/s390x-abi/lzsabi_s390x.pdf
 * TODO:
 * Can the `__x86_64_va_arg.h` implementation be reused with adjusted register
 * sizes for s390x?
 */
typedef struct __va_list_tag {
	signed long int __gpr;
	signed long int __fpr;
	void *__overflow_arg_area;
	void *__reg_save_area;
} va_list[1];
#endif /* va_list */
