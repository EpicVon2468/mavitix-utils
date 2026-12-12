#pragma once
#include <internal/__checks.h>
#include <internal/__lang_versions.h>

#include <features.h>

#if !defined(__has_c_attribute)
#define __has_c_attribute(x) 0
#endif /* __has_c_attribute */

#if !defined(__has_declspec_attribute)
#define __has_declspec_attribute(x) 0
#endif /* __has_declspec_attribute */

#if !defined(__has_attribute)
#define __has_attribute(x) 0
#endif /* __has_attribute */

#if !defined(__has_builtin)
#define __has_builtin(x) defined(x)
#endif /* __has_builtin */

#if defined(__is_identifier) && !defined(__has_keyword)
#define __has_keyword(x) !__is_identifier(x)
#elif !defined(__has_keyword)
#define __has_keyword(x) 0
#endif /* __has_keyword */

#if !defined(__has_warning)
#define __has_warning(x) 0
#endif /* __has_warning */

#if !defined(__has_feature)
#define __has_feature(x) 0
#endif /* __has_feature */

#if !defined(__has_extension)
#define __has_extension(x) __has_feature(x)
#endif /* __has_extension */

#if defined(__clang__) || defined(__llvm__) || defined(__GNUC__) ||            \
	defined(__slimcc__) || defined(__TINYC__) || defined(__PCCC__)
#define __CLANG_LIKE__ 1
#else
#define __CLANG_LIKE__ 0
#endif /* __CLANG_LIKE__ */

#if __has_warning("-Wunknown-pragmas")
#pragma GCC diagnostic ignored "-Wunknown-pragmas"
#endif
#if __has_warning("-Wnullability-extension")
#pragma GCC diagnostic ignored "-Wnullability-extension"
#endif
#if __has_warning("-Wgcc-compat")
#pragma GCC diagnostic ignored "-Wgcc-compat"
#endif
#if __has_warning("-Walloc-size")
#if defined(_FORTIFY_SOURCE)
#pragma GCC diagnostic error "-Walloc-size"
#else
#pragma GCC diagnostic warning "-Walloc-size"
#endif
#endif
#if __has_warning("-Wnonnull") && defined(_FORTIFY_SOURCE)
#pragma GCC diagnostic error "-Wnonnull"
#endif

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
#else
#define __gcc_bad__
#endif /* __gcc_bad__ */

/* This isn't actually used right now, but it's here for when it is. */
#if defined(__OPTIMIZE__) && !defined(__OPTIMISE__)
#define __OPTIMISE__ __OPTIMIZE__
#endif /* __OPTIMISE__ */

/*
 * The "complicated" relationship between libc++ and libc [paraphrased]:
 * 1. Currently, libc++'s <cstddef> includes libc++'s own <stddef.h>.
 * 2. Currently, libc++'s <stddef.h> unconditionally includes libc's <stddef.h>.
 * 3. libc++'s <stddef.h> also defines nullptr_t as decltype(nullptr).
 */
#ifdef __cplusplus
#define __EXT_CXX_BEGIN__ extern "C" {
#define __EXT_CXX_END__ }
#else
#define __EXT_CXX_BEGIN__
#define __EXT_CXX_END__
#endif /* __EXT_CXX_BEGIN__ & __EXT_CXX_END__ */

#if __has_keyword(__restrict__)
#define __restrict__ __restrict__
#elif __has_keyword(__restrict)
#define __restrict__ __restrict
#elif __C99__ || __has_keyword(restrict)
#define __restrict__ restrict
#else
#define __restrict__
#endif /* __restrict__ */

#if __has_keyword(__nullptr__)
#define __nullptr__ __nullptr__
#elif __C23__
#define __nullptr__ nullptr
#elif __has_keyword(__nullptr)
#define __nullptr__ __nullptr
#endif /* __nullptr__ */

#ifdef __nullptr__
#define __NULL__ __nullptr__
#else
#define __NULL__ ((void *) 0)
#endif /* __NULL__ */

#if __has_keyword(__typeof__)
#define __typeof__(x) __typeof__(x)
#elif __C23__
#define __typeof__(x) typeof(x)
#elif __has_keyword(__typeof)
#define __typeof__(x) __typeof(x)
#endif /* __typeof__ */

#if __C23__
#define _Alignof(value) alignof(value)
#elif __C11__ || __has_keyword(_Alignof)
#define _Alignof(value) _Alignof(value)
#endif /* _Alignof */

#if __C11__ || __has_keyword(_Generic)
#define _Generic _Generic
#endif /* _Generic */

#if !__has_keyword(_Nonnull)
#undef _Nonnull /* TinyCC (& others?) define this out-of-the-box */
#define _Nonnull
#endif /* _Nonnull */

#if !__has_keyword(_Nullable)
#undef _Nullable /* TinyCC (& others?) define this out-of-the-box */
#define _Nullable
#endif /* _Nullable */

/*
 * Future-proofing.
 * In 2029, if N3322 & C2Y are ratified, then make this `_Nullable` in C2Y.
 */
#ifdef __MAVITIX_USE_N3322
#define _PreN3322Nonnull _Nullable
#else
#define _PreN3322Nonnull _Nonnull
#endif /* _PreN3322Nonnull */

#if __C23__
#define __auto_type auto
#elif __has_keyword(__auto_type)
#define __auto_type __auto_type
#endif /* __auto_type */

#if __has_attribute(returns_nonnull)
#define __RETURNS_NONNULL__ __attribute__((returns_nonnull))
#elif __has_attribute(__returns_nonnull__)
#define __RETURNS_NONNULL__ __attribute__((__returns_nonnull__))
#elif __C23__ && __has_c_attribute(gnu::returns_nonnull)
#define __RETURNS_NONNULL__ [[gnu::returns_nonnull]]
#else
#define __RETURNS_NONNULL__
#endif /* __RETURNS_NONNULL__ */

/*
 * Future-proofing.
 * In 2029, if N3322 & C2Y are ratified, then make this do nothing in C2Y.
 */
#ifdef __MAVITIX_USE_N3322
#define __PRE_N3322_RET_NONNULL__
#else
#define __PRE_N3322_RET_NONNULL__ __RETURNS_NONNULL__
#endif /* __PRE_N3322_RET_NONNULL__ */

#if __has_attribute(nonnull)
#define __NULL_IS_UB__(...) __attribute__((nonnull(__VA_ARGS__)))
#else
#define __NULL_IS_UB__(...)
#endif /* __NULL_IS_UB__ */

#if defined(_FORTIFY_SOURCE) || defined(__MAVITIX_VERBOSE_UB_CHECKS)
#define __UB_IF_LVL__ "error"
#else
#define __UB_IF_LVL__ "warning"
#endif
#if defined(_FORTIFY_SOURCE)
#define __IMP_IF_LVL__ "error"
#define __ERR_IF_LVL__ "error"
#else
#define __IMP_IF_LVL__ "warning"
#define __ERR_IF_LVL__ "warning"
#endif
#if defined(_FORTIFY_SOURCE) && _FORTIFY_SOURCE + 0 >= 3
#define __RDT_IF_LVL__ "error"
#else
#define __RDT_IF_LVL__ "warning"
#endif

#if __has_attribute(diagnose_if)
#define __UB_IF__(expr) __attribute__((diagnose_if(expr, "undefined behaviour precondition met: `" #expr "`", __UB_IF_LVL__)))
#define __IMP_IF__(expr) __attribute__((diagnose_if(expr, "implementation-defined behaviour precondition met: `" #expr "`", __IMP_IF_LVL__)))
#define __ERR_IF__(errnum, expr) __attribute__((diagnose_if(expr, "errno `" errnum "` precondition met: `" #expr "`", __ERR_IF_LVL__)))
#define __RDT_IF__(expr) __attribute__((diagnose_if(expr, "redundant call precondition met: `" #expr "`", __RDT_IF_LVL__)))
#else
#define __UB_IF__(expr)
#define __IMP_IF__(expr)
#define __ERR_IF__(errnum, expr)
#define __RDT_IF__(expr)
#endif /* __UB_IF__ & __IMP_IF__ & __ERR_IF__ & __RDT_IF__ */

/*
 * Future-proofing.
 * In 2029, if N3322 & C2Y are ratified, then make this do nothing in C2Y.
 */
#ifdef __MAVITIX_USE_N3322
#define __PRE_N3322_NULL_IS_UB__(...)
#else
#define __PRE_N3322_NULL_IS_UB__ __NULL_IS_UB__
#endif /* __PRE_N3322_NULL_IS_UB__ */

#if __has_attribute(warn_unused_result)
#define __MUST_USE__ __attribute__((warn_unused_result))
#elif __has_attribute(__warn_unused_result__)
#define __MUST_USE__ __attribute__((__warn_unused_result__))
#elif __C23__ && __has_c_attribute(gnu::warn_unused_result)
#define __MUST_USE__ [[gnu::warn_unused_result]]
#elif __C23__ && __has_c_attribute(nodiscard)
#define __MUST_USE__ [[nodiscard]]
#else
#define __MUST_USE__
#endif /* __MUST_USE__ */

#if __has_attribute(access)
#define __RD__(...) __attribute__((access(read_only, __VA_ARGS__)))
#define __WR__(...) __attribute__((access(write_only, __VA_ARGS__)))
#define __RD_WR__(...) __attribute__((access(read_write, __VA_ARGS__)))
#elif __has_attribute(__access__)
#define __RD__(...) __attribute__((__access__(read_only, __VA_ARGS__)))
#define __WR__(...) __attribute__((__access__(write_only, __VA_ARGS__)))
#define __RD_WR__(...) __attribute__((__access__(read_write, __VA_ARGS__)))
#elif __C23__ && __has_c_attribute(gnu::access)
#define __RD__(...) [[gnu::access(read_only, __VA_ARGS__)]]
#define __WR__(...) [[gnu::access(write_only, __VA_ARGS__)]]
#define __RD_WR__(...) [[gnu::access(read_write, __VA_ARGS__)]]
#else
#define __RD__(...)
#define __WR__(...)
#define __RD_WR__(...)
#endif /* __RD_ONLY__ & __WR_ONLY__ & __RD_WR__ */

#if __has_attribute(alloc_align)
#define __ALLOC_ALIGN__(idx) __attribute__((alloc_align(idx)))
#elif __C23__ && __has_c_attribute(gnu::alloc_align)
#define __ALLOC_ALIGN__(idx)
#else
#define __ALLOC_ALIGN__(idx)
#endif /* __ALLOC_ALIGN */

#if __has_attribute(alloc_size)
#define __ALLOC_SIZE__(...) __attribute__((alloc_size(__VA_ARGS__)))
#elif __C23__ && __has_c_attribute(gnu::alloc_size)
#define __ALLOC_SIZE__(...) [[gnu::alloc_size(__VA_ARGS__)]]
#else
#define __ALLOC_SIZE__(...)
#endif /* __ALLOC_SIZE__ */

#if __has_attribute(malloc)
#define __ALLOCATOR__(...) __ALLOC_SIZE__(__VA_ARGS__) __attribute__((malloc))
#elif __C23__ && __has_c_attribute(gnu::malloc)
#define __ALLOCATOR__(...) __ALLOC_SIZE__(__VA_ARGS__) [[gnu::malloc]]
#elif __has_declspec_attribute(restrict)
#define __ALLOCATOR__(...) __ALLOC_SIZE__(__VA_ARGS__) __declspec(restrict)
#else
#define __ALLOCATOR__(...) __ALLOC_SIZE__(__VA_ARGS__)
#endif /* __ALLOCATOR__ */

#if __has_attribute(callback)
#define __CALLBACK__(...) __attribute__((callback(__VA_ARGS__)))
#elif __C23__ && __has_c_attribute(clang::callback)
#define __CALLBACK__(...) [[clang::callback(__VA_ARGS__)]]
#else
#define __CALLBACK__(...)
#endif /* __CALLBACK__ */

#if __has_attribute(unavailable)
#if __has_extension(attribute_unavailable_with_message)
#define __UNAVAILABLE__(x) __attribute__((unavailable(x)))
#else
#define __UNAVAILABLE__(x) __attribute__((unavailable))
#endif /* __attribute__((unavailable)) */
#elif __C23__ && __has_c_attribute(clang::unavailable)
#if __has_extension(attribute_unavailable_with_message)
#define __UNAVAILABLE__(x) [[clang::unavailable(x)]]
#else
#define __UNAVAILABLE__(x) [[clang::unavailable]]
#endif /* [[clang::unavailable]] */
#else
#define __UNAVAILABLE__(x)
#endif /* __UNAVAILABLE__ */

#if __has_attribute(deprecated)
#if __has_extension(attribute_deprecated_with_message)
#define __DEPRECATED__(x) __attribute__((deprecated(x)))
#else
#define __DEPRECATED__(x) __attribute__((deprecated))
#endif /* __attribute__((deprecated)) */
#elif __C23__ && __has_c_attribute(gnu::deprecated)
#if __has_extension(attribute_deprecated_with_message)
#define __DEPRECATED__(x) [[gnu::deprecated(x)]]
#else
#define __DEPRECATED__(x) [[gnu::deprecated]]
#endif /* [[gnu::deprecated]] */
#elif __C23__ && __has_c_attribute(deprecated)
#if __has_extension(attribute_deprecated_with_message)
#define __DEPRECATED__(x) [[deprecated(x)]]
#else
#define __DEPRECATED__(x) [[deprecated]]
#endif /* [[deprecated]] */
#elif __has_declspec_attribute(deprecated)
#if __has_extension(attribute_deprecated_with_message)
#define __DEPRECATED__(x) __declspec(deprecated(x))
#else
#define __DEPRECATED__(x) __declspec(deprecated)
#endif /* __declspec(deprecated) */
#else
#define __DEPRECATED__(x)
#endif /* __DEPRECATED__ */

#if __has_attribute(nothrow)
#define __NOTHROW__ __attribute__((nothrow))
#elif __has_attribute(__nothrow__)
#define __NOTHROW__ __attribute__((__nothrow__))
#elif __C23__ && __has_c_attribute(gnu::nothrow)
#define __NOTHROW__ [[gnu::nothrow]]
#elif __has_declspec_attribute(nothrow)
#define __NOTHROW__ __declspec(nothrow)
#else
#define __NOTHROW__
#endif /* __NOTHROW__ */

#if __has_attribute(used)
#define __USED__ __attribute__((used))
#elif __has_attribute(__used__)
#define __USED__ __attribute__((__used__))
#elif __C23__ && __has_c_attribute(gnu::used)
#define __USED__ [[gnu::used]]
#else
#define __USED__
#endif /* __USED__ */

#if __has_attribute(const)
#define __CONST__ __attribute__((const))
#elif __has_attribute(__const)
#define __CONST__ __attribute__((__const))
#elif __C23__ && __has_c_attribute(gnu::const)
#define __CONST__ [[gnu::const]]
#elif __C23__ && __has_c_attribute(gnu::__const)
#define __CONST__ [[gnu::__const]]
#else
#define __CONST__
#endif /* __CONST__ */

#if __C11__ || defined(__cplusplus) || __has_keyword(inline)
#define __INLINE__ inline
#elif __has_keyword(__inline__)
#define __INLINE__ __inline__
#elif __has_keyword(__inline)
#define __INLINE__ __inline
#else
#define __INLINE__
#endif /* __INLINE__ */

#if __has_attribute(noinline)
#define __NOINLINE__ __attribute__((noinline))
#elif __C23__ && __has_c_attribute(clang::noinline)
#define __NOINLINE__ [[clang::noinline]]
#elif __C23__ && __has_c_attribute(gnu::noinline)
#define __NOINLINE__ [[gnu::noinline]]
#elif __C23__ && __has_c_attribute(msvc::noinline)
#define __NOINLINE__ [[msvc::noinline]]
#elif __has_declspec_attribute(noinline)
#define __NOINLINE__ __declspec(noinline)
#else
#define __NOINLINE__
#endif /* __NOINLINE__ */

#if __has_attribute(pure)
#define __PURE__ __attribute__((pure))
#elif __C23__ && __has_c_attribute(gnu::pure)
#define __PURE__ [[gnu::pure]]
#else
#define __PURE__
#endif /* __PURE__ */

#if __has_attribute(visibility)
#define __PROTECTED__ __attribute__((visibility("protected")))
#define __HIDDEN__ __attribute__((visibility("hidden")))
#elif __C23__ && __has_c_attribute(gnu::visibility)
#define __PROTECTED__ [[gnu::visibility("protected")]]
#define __HIDDEN__ [[gnu::visibility("hidden")]]
#else
#define __PROTECTED__
#define __HIDDEN__
#endif /* __PROTECTED__ & __HIDDEN__ */

#if __has_attribute(weak)
#define __WEAK__ __attribute__((weak))
#elif __has_attribute(__weak__)
#define __WEAK__ __attribute__((__weak__))
#elif __C23__ && __has_c_attribute(gnu::weak)
#define __WEAK__ [[gnu::weak]]
#else
#define __WEAK__
#endif /* __WEAK__ */

#if __has_attribute(noreturn)
#define __NORETURN__ __attribute__((noreturn))
#elif __C23__ && __has_c_attribute(gnu::noreturn)
#define __NORETURN__ [[gnu::noreturn]]
#elif __C23__ && __has_c_attribute(noreturn)
#define __NORETURN__ [[noreturn]]
#elif __C23__ && __has_c_attribute(_Noreturn)
#define __NORETURN__ [[_Noreturn]]
#elif __has_declspec_attribute(noreturn)
#define __NORETURN__ __declspec(noreturn)
#elif __C11__ || __has_keyword(_Noreturn)
#define __NORETURN__ _Noreturn
#else
#define __NORETURN__
#endif /* __NORETURN__ */

#if __has_attribute(cold)
#define __COLD__ __attribute__((cold))
#elif __has_attribute(__cold__)
#define __COLD__ __attribute__((__cold__))
#elif __C23__ && __has_c_attribute(gnu::cold)
#define __COLD__ [[gnu::cold]]
#endif /* __COLD__ */

#if __has_attribute(no_sanitize_undefined)
#define __NOUBSAN__ __attribute__((no_sanitize_undefined))
#elif __has_attribute(__no_sanitize_undefined__)
#define __NOUBSAN__ __attribute__((__no_sanitize_undefined__))
#elif __has_attribute(no_sanitize)
#define __NOUBSAN__ __attribute__((no_sanitize("undefined")))
#elif __has_attribute(__no_sanitize__)
#define __NOUBSAN__ __attribute__((__no_sanitize__("undefined")))
#elif __C23__ && __has_c_attribute(clang::no_sanitize)
#define __NOUBSAN__ [[clang::no_sanitize("undefined")]]
#elif __C23__ && __has_c_attribute(gnu::no_sanitize)
#define __NOUBSAN__ [[gnu::no_sanitize("undefined")]]
#else
#define __NOUBSAN__
#endif /* __NOUBSAN__ */

#if __C23__ && __has_c_attribute(clang::likely)
#define _AttrLikely(x) (x) [[clang::likely]]
#else
#define _AttrLikely(x) (x)
#endif /* _AttrLikely */

#if __C23__ && __has_c_attribute(clang::unlikely)
#define _AttrUnlikely(x) (x) [[clang::unlikely]]
#else
#define _AttrUnlikely(x) (x)
#endif /* _AttrUnlikely */

#if __has_builtin(__builtin_expect)
#define __likely(x) _AttrLikely(__builtin_expect(x, 1))
#define __unlikely(x) _AttrUnlikely(__builtin_expect(x, 0))
#else
#define __likely(x) _AttrLikely(x)
#define __unlikely(x) _AttrUnlikely(x)
#endif /* __likely & __unlikely */

#ifdef __MAVITIX_INTERNAL__

#define __LINKER_SYMBOL__(x) \
	__HIDDEN__ __WEAK__ extern \
	void (*const x[])(void)

typedef void (*__init_t)(void);
typedef void (*__fini_t)(void);

#endif
