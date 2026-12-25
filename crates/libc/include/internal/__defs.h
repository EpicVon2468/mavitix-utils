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
#if defined(__MAVITIX_VERBOSE_LIFETIME_SAFETY) ||                              \
	(defined(_FORTIFY_SOURCE) && _FORTIFY_SOURCE + 0 >= 2)
#if __has_warning("-Wlifetime-safety-validations")
#pragma GCC diagnostic error "-Wlifetime-safety-validations"
#endif
#endif
#if defined(__MAVITIX_LIFETIME_SAFETY) || defined(_FORTIFY_SOURCE)
#if __has_warning("-Wlifetime-safety-use-after-scope")
#pragma GCC diagnostic error "-Wlifetime-safety-use-after-scope"
#endif
#if __has_warning("-Wlifetime-safety-use-after-free")
#pragma GCC diagnostic error "-Wlifetime-safety-use-after-free"
#endif
#if __has_warning("-Wlifetime-safety-return-stack-addr")
/* Should probably make this one be enabled regardless. */
#pragma GCC diagnostic error "-Wlifetime-safety-return-stack-addr"
#endif
#if __has_warning("-Wlifetime-safety-noescape")
#pragma GCC diagnostic error "-Wlifetime-safety-noescape"
#endif
#endif

#include <internal/__compilers.h>

/* This isn't actually used right now, but it's here for when it is. */
#if defined(__OPTIMIZE__) && !defined(__OPTIMISE__)
#define __OPTIMISE__ __OPTIMIZE__
#endif /* __OPTIMISE__ */

#include <internal/__tags.h>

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
#elif __has_keyword(__nullptr)
#define __nullptr__ __nullptr
#elif __C23__
#define __nullptr__ nullptr
#endif /* __nullptr__ */

#ifdef __nullptr__
#define __NULL__ __nullptr__
#else
#define __NULL__ ((void *) 0)
#endif /* __NULL__ */

#if __has_keyword(__typeof__)
#define __typeof__(x) __typeof__(x)
#elif __has_keyword(__typeof)
#define __typeof__(x) __typeof(x)
#elif __C23__
#define __typeof__(x) typeof(x)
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

#if __has_attribute(__returns_nonnull__)
#define __RETURNS_NONNULL__ __attribute__((__returns_nonnull__))
#elif __C23__ && __has_c_attribute(__gnu__::__returns_nonnull__)
#define __RETURNS_NONNULL__ [[__gnu__::__returns_nonnull__]]
#else
#define __RETURNS_NONNULL__
#endif /* __RETURNS_NONNULL__ */

#if __C2Y__ || defined(__MAVITIX_USE_N3322)
#define __PRE_N3322_RET_NONNULL__
#else
#define __PRE_N3322_RET_NONNULL__ __RETURNS_NONNULL__
#endif /* __PRE_N3322_RET_NONNULL__ */

#if __has_attribute(__nonnull_if_nonzero__)
#define __NULL_NONZERO_IS_UB__(...) __attribute__((__nonnull_if_nonzero__(__VA_ARGS__)))
#else
#define __NULL_NONZERO_IS_UB__(...)
#endif /* __NULL_NONZERO_IS_UB__ */

#define __N3322_UB__ __NULL_NONZERO_IS_UB__(1, 3) __NULL_NONZERO_IS_UB__(2, 3)

#if __has_attribute(__nonnull__)
#define __NULL_IS_UB__(...) __attribute__((__nonnull__(__VA_ARGS__)))
#else
#define __NULL_IS_UB__(...)
#endif /* __NULL_IS_UB__ */

/* TODO: Phase this out when Clang supports `__nonnull_if_nonzero__`. */
#if __C2Y__ || defined(__MAVITIX_USE_N3322)
#define __PRE_N3322_NULL_IS_UB__(...)
#else
#define __PRE_N3322_NULL_IS_UB__ __NULL_IS_UB__
#endif /* __PRE_N3322_NULL_IS_UB__ */

#if __has_attribute(__unsafe_buffer_usage__)
#define __UNSAFE_BUF_USE__ __attribute__((__unsafe_buffer_usage__))
#elif __C23__ && __has_c_attribute(_Clang::__unsafe_buffer_usage__)
#define __UNSAFE_BUF_USE__ [[_Clang::__unsafe_buffer_usage__]]
#else
#define __UNSAFE_BUF_USE__
#endif /* __UNSAFE_BUF_USE__ */

#if __has_attribute(__acquire_handle__)
#define __ACQ_HDL__(tag) __attribute__((__acquire_handle__(tag)))
#elif __C23__ && __has_c_attribute(_Clang::__acquire_handle__)
#define __ACQ_HDL__(tag) [[_Clang::__acquire_handle__(tag)]]
#else
#define __ACQ_HDL__(__ignored)
#endif /* __ACQ_HDL__ */

#if __has_attribute(__use_handle__)
#define __USE_HDL__(tag) __attribute__((__use_handle__(tag)))
#elif __C23__ && __has_c_attribute(_Clang::__use_handle__)
#define __USE_HDL__(tag) [[_Clang::__use_handle__(tag)]]
#else
#define __USE_HDL__(__ignored)
#endif /* __USE_HDL__ */

#if __has_attribute(__release_handle__)
#define __RLS_HDL__(tag) __attribute__((__release_handle__(tag)))
#elif __C23__ && __has_c_attribute(_Clang::__release_handle__)
#define __RLS_HDL__(tag) [[_Clang::__release_handle__(tag)]]
#else
#define __RLS_HDL__(__ignored)
#endif /* __RLS_HDL__ */

#if defined(_FORTIFY_SOURCE) || defined(__MAVITIX_VERBOSE_UB_CHECKS)
#define __UB_IF_LVL__ "error"
#else
#define __UB_IF_LVL__ "warning"
#endif /* __UB_IF_LVL__ */
#if defined(_FORTIFY_SOURCE)
#define __IMP_IF_LVL__ "error"
#define __ERR_IF_LVL__ "error"
#else
#define __IMP_IF_LVL__ "warning"
#define __ERR_IF_LVL__ "warning"
#endif /* __IMP_IF_LVL__ & __ERR_IF_LVL__ */
#if defined(_FORTIFY_SOURCE) && _FORTIFY_SOURCE + 0 >= 3
#define __RDT_IF_LVL__ "error"
#else
#define __RDT_IF_LVL__ "warning"
#endif /* __RDT_IF_LVL__ */

#if __has_attribute(__diagnose_if__)
#define __UB_IF__(expr) __attribute__((__diagnose_if__(expr, "undefined behaviour precondition met: `" #expr "`", __UB_IF_LVL__)))
#define __IMP_IF__(expr) __attribute__((__diagnose_if__(expr, "implementation-defined behaviour precondition met: `" #expr "`", __IMP_IF_LVL__)))
#define __ERR_IF__(errnum, expr) __attribute__((__diagnose_if__(expr, "errno `" errnum "` precondition met: `" #expr "`", __ERR_IF_LVL__)))
#define __RDT_IF__(expr) __attribute__((__diagnose_if__(expr, "redundant call precondition met: `" #expr "`", __RDT_IF_LVL__)))
#else
#define __UB_IF__(__ignored)
#define __IMP_IF__(__ignored)
#define __ERR_IF__(__ignored_0, __ignored_1)
#define __RDT_IF__(__ignored)
#endif /* __UB_IF__ & __IMP_IF__ & __ERR_IF__ & __RDT_IF__ */

#if __has_attribute(__warn_unused_result__)
#define __MUST_USE__ __attribute__((__warn_unused_result__))
#elif __C23__ && __has_c_attribute(__gnu__::__warn_unused_result__)
#define __MUST_USE__ [[__gnu__::__warn_unused_result__]]
#elif __C23__ && __has_c_attribute(__nodiscard__)
#define __MUST_USE__ [[__nodiscard__]]
#else
#define __MUST_USE__
#endif /* __MUST_USE__ */

#if __has_attribute(__nonstring__)
#define __NONSTR__ __attribute__((__nonstring__))
#elif __C23__ && __has_c_attribute(__gnu__::__nonstring__)
#define __NONSTR__ [[__gnu__::__nonstring__]]
#else
#define __NONSTR__
#endif /* __NONSTR__ */

#if __has_attribute(__null_terminated_string_arg__)
#define __STR__(idx) __attribute__((__null_terminated_string_arg__(idx)))
#else
#define __STR__(__ignored)
#endif /* __STR__ */

#if __has_attribute(__access__)
#define __RD__(...) __attribute__((__access__(__read_only__, __VA_ARGS__)))
#define __WR__(...) __attribute__((__access__(__write_only__, __VA_ARGS__)))
#define __RD_WR__(...) __attribute__((__access__(__read_write__, __VA_ARGS__)))
#elif __C23__ && __has_c_attribute(__gnu__::__access__)
#define __RD__(...) [[__gnu__::__access__(__read_only__, __VA_ARGS__)]]
#define __WR__(...) [[__gnu__::__access__(__write_only__, __VA_ARGS__)]]
#define __RD_WR__(...) [[__gnu__::__access__(__read_write__, __VA_ARGS__)]]
#else
#define __RD__(...)
#define __WR__(...)
#define __RD_WR__(...)
#endif /* __RD_ONLY__ & __WR_ONLY__ & __RD_WR__ */

#if __has_attribute(alloc_align)
#define __ALLOC_ALIGN__(idx) __attribute__((__alloc_align__(idx)))
#elif __C23__ && __has_c_attribute(__gnu__::__alloc_align__)
#define __ALLOC_ALIGN__(idx) [[__gnu__::__alloc_align__(idx)]]
#else
#define __ALLOC_ALIGN__(__ignored)
#endif /* __ALLOC_ALIGN */

#if __has_attribute(__alloc_size__)
#define __ALLOC_SIZE__(...) __attribute__((__alloc_size__(__VA_ARGS__)))
#elif __C23__ && __has_c_attribute(__gnu__::__alloc_size__)
#define __ALLOC_SIZE__(...) [[__gnu__::__alloc_size__(__VA_ARGS__)]]
#else
#define __ALLOC_SIZE__(...)
#endif /* __ALLOC_SIZE__ */

#if __has_attribute(__malloc__)
#define __ALLOCATOR__(...) __ALLOC_SIZE__(__VA_ARGS__) __attribute__((__malloc__))
#elif __C23__ && __has_c_attribute(__gnu__::__malloc__)
#define __ALLOCATOR__(...) __ALLOC_SIZE__(__VA_ARGS__) [[__gnu__::__malloc__]]
#elif __has_declspec_attribute(__restrict__)
#define __ALLOCATOR__(...) __ALLOC_SIZE__(__VA_ARGS__) __declspec(__restrict__)
#else
#define __ALLOCATOR__(...) __ALLOC_SIZE__(__VA_ARGS__)
#endif /* __ALLOCATOR__ */

#if __has_attribute(__callback__)
#define __CALLBACK__(...) __attribute__((__callback__(__VA_ARGS__)))
#elif __C23__ && __has_c_attribute(_Clang::__callback__)
#define __CALLBACK__(...) [[_Clang::__callback__(__VA_ARGS__)]]
#else
#define __CALLBACK__(...)
#endif /* __CALLBACK__ */

#if __has_attribute(__unavailable__)
#if __has_extension(__attribute_unavailable_with_message__)
#define __UNAVAILABLE__(msg) __attribute__((__unavailable__(msg)))
#else
#define __UNAVAILABLE__(__ignored) __attribute__((__unavailable__))
#endif /* __attribute__((__unavailable__)) */
#elif __C23__ && __has_c_attribute(_Clang::__unavailable__)
#if __has_extension(__attribute_unavailable_with_message__)
#define __UNAVAILABLE__(msg) [[_Clang::__unavailable__(msg)]]
#else
#define __UNAVAILABLE__(__ignored) [[_Clang::__unavailable__]]
#endif /* [[_Clang::__unavailable__]] */
#else
#define __UNAVAILABLE__(__ignored)
#endif /* __UNAVAILABLE__ */

#if __has_attribute(__deprecated__)
#if __has_extension(__attribute_deprecated_with_message__)
#define __DEPRECATED__(msg) __attribute__((__deprecated__(msg)))
#else
#define __DEPRECATED__(__ignored) __attribute__((__deprecated__))
#endif /* __attribute__((__deprecated__)) */
#elif __C23__ && __has_c_attribute(__gnu__::__deprecated__)
#if __has_extension(__attribute_deprecated_with_message__)
#define __DEPRECATED__(msg) [[__gnu__::__deprecated__(msg)]]
#else
#define __DEPRECATED__(__ignored) [[__gnu__::__deprecated__]]
#endif /* [[__gnu__::__deprecated__]] */
#elif __C23__ && __has_c_attribute(__deprecated__)
#if __has_extension(__attribute_deprecated_with_message__)
#define __DEPRECATED__(msg) [[__deprecated__(msg)]]
#else
#define __DEPRECATED__(__ignored) [[__deprecated__]]
#endif /* [[__deprecated__]] */
#elif __has_declspec_attribute(__deprecated__)
#if __has_extension(__attribute_deprecated_with_message__)
#define __DEPRECATED__(msg) __declspec(__deprecated__(msg))
#else
#define __DEPRECATED__(__ignored) __declspec(__deprecated__)
#endif /* __declspec(__deprecated__) */
#else
#define __DEPRECATED__(__ignored)
#endif /* __DEPRECATED__ */

#if __has_attribute(__nothrow__)
#define __NOTHROW__ __attribute__((__nothrow__))
#elif __C23__ && __has_c_attribute(__gnu__::__nothrow__)
#define __NOTHROW__ [[__gnu__::__nothrow__]]
#elif __has_declspec_attribute(__nothrow__)
#define __NOTHROW__ __declspec(__nothrow__)
#else
#define __NOTHROW__
#endif /* __NOTHROW__ */

#if __has_attribute(__used__)
#define __USED__ __attribute__((__used__))
#elif __C23__ && __has_c_attribute(__gnu__::__used__)
#define __USED__ [[__gnu__::__used__]]
#else
#define __USED__
#endif /* __USED__ */

#if __has_attribute(__const__)
#define __CONST__ __attribute__((__const__))
#elif __C23__ && __has_c_attribute(__gnu__::__const__)
#define __CONST__ [[__gnu__::__const__]]
#define __CONST__
#endif /* __CONST__ */

#if __has_keyword(__inline__)
#define __INLINE__ __inline__
#elif __has_keyword(__inline)
#define __INLINE__ __inline
#elif __C11__ || defined(__cplusplus) || __has_keyword(inline)
#define __INLINE__ inline
#else
#define __INLINE__
#endif /* __INLINE__ */

#if __has_attribute(__noinline__)
#define __NOINLINE__ __attribute__((__noinline__))
#elif __C23__ && __has_c_attribute(_Clang::__noinline__)
#define __NOINLINE__ [[_Clang::__noinline__]]
#elif __C23__ && __has_c_attribute(__gnu__::__noinline__)
#define __NOINLINE__ [[__gnu__::__noinline__]]
#elif __C23__ && __has_c_attribute(msvc::__noinline__)
#define __NOINLINE__ [[msvc::__noinline__]]
#elif __has_declspec_attribute(__noinline__)
#define __NOINLINE__ __declspec(__noinline__)
#elif __has_keyword(__noinline__)
#define __NOINLINE__ __noinline__
#else
#define __NOINLINE__
#endif /* __NOINLINE__ */

#if __has_attribute(__pure__)
#define __PURE__ __attribute__((__pure__))
#elif __C23__ && __has_c_attribute(__gnu__::__pure__)
#define __PURE__ [[__gnu__::__pure__]]
#else
#define __PURE__
#endif /* __PURE__ */

#if __has_attribute(__visibility__)
#define __PROTECTED__ __attribute__((__visibility__("protected")))
#define __HIDDEN__ __attribute__((__visibility__("hidden")))
#elif __C23__ && __has_c_attribute(__gnu__::__visibility__)
#define __PROTECTED__ [[__gnu__::__visibility__("protected")]]
#define __HIDDEN__ [[__gnu__::__visibility__("hidden")]]
#else
#define __PROTECTED__
#define __HIDDEN__
#endif /* __PROTECTED__ & __HIDDEN__ */

#if __has_attribute(__weak_import__)
#define __WEAK__ __attribute__((__weak_import__))
#elif __has_attribute(__weak__)
#define __WEAK__ __attribute__((__weak__))
#elif __C23__ && __has_c_attribute(_Clang::__weak_import__)
#define __WEAK__ [[_Clang::__weak_import__]]
#elif __C23__ && __has_c_attribute(__gnu__::__weak__)
#define __WEAK__ [[__gnu__::__weak__]]
#else
#define __WEAK__
#endif /* __WEAK__ */

#if __has_attribute(__noreturn__)
#define __NORETURN__ __attribute__((__noreturn__))
#elif __C23__ && __has_c_attribute(__gnu__::__noreturn__)
#define __NORETURN__ [[__gnu__::__noreturn__]]
#elif __C23__ && __has_c_attribute(__noreturn__)
#define __NORETURN__ [[__noreturn__]]
#elif __C23__ && __has_c_attribute(_Noreturn)
#define __NORETURN__ [[_Noreturn]]
#elif __has_declspec_attribute(__noreturn__)
#define __NORETURN__ __declspec(__noreturn__)
#elif __C11__ || __has_keyword(_Noreturn)
#define __NORETURN__ _Noreturn
#else
#define __NORETURN__
#endif /* __NORETURN__ */

#if __has_attribute(__cold__)
#define __COLD__ __attribute__((__cold__))
#elif __C23__ && __has_c_attribute(__gnu__::__cold__)
#define __COLD__ [[__gnu__::__cold__]]
#endif /* __COLD__ */

#if __has_attribute(__no_sanitize_undefined__)
#define __NOUBSAN__ __attribute__((__no_sanitize_undefined__))
#elif __has_attribute(__no_sanitize__)
#define __NOUBSAN__ __attribute__((__no_sanitize__("undefined")))
#elif __C23__ && __has_c_attribute(_Clang::__no_sanitize__)
#define __NOUBSAN__ [[_Clang::__no_sanitize__("undefined")]]
#elif __C23__ && __has_c_attribute(__gnu__::__no_sanitize__)
#define __NOUBSAN__ [[__gnu__::__no_sanitize__("undefined")]]
#else
#define __NOUBSAN__
#endif /* __NOUBSAN__ */

#if __has_attribute(__flag_enum__)
#define __FLAG_ENUM__ __attribute__((__flag_enum__))
#elif __C23__ && __has_c_attribute(_Clang::__flag_enum__)
#define __FLAG_ENUM__ [[_Clang::__flag_enum__]]
#elif __C23__ && __has_c_attribute(__gnu__::__flag_enum__)
#define __FLAG_ENUM__ [[__gnu__::__flag_enum__]]
#else
#define __FLAG_ENUM__
#endif /* __FLAG_ENUM__ */

#if __has_attribute(__aligned__)
#define __ALIGNED__(align) __attribute__((__aligned__(align)))
#define __HAS_ALIGNED_ATTR__ 1
#elif __C23__ && __has_c_attribute(__gnu__::__aligned__)
#define __ALIGNED__(align) [[__gnu__::__aligned__(align)]]
#define __HAS_ALIGNED_ATTR__ 1
#else
#define __ALIGNED__(__ignored)
#define __HAS_ALIGNED__ATTR__ 0
#endif /* __ALIGNED__ */

#if __has_attribute(__lifetimebound__)
#define __BORROW__ __attribute__((__lifetimebound__))
#elif __C23__ && __has_c_attribute(_Clang::__lifetimebound__)
#define __BORROW__ [[_Clang::__lifetimebound__]]
#else
#define __BORROW__
#endif /* __BORROW__ */

#if __has_attribute(__noescape__)
#define __NOESC__ __attribute__((__noescape__))
#elif __C23__ && __has_attribute(_Clang::__noescape__)
#define __NOESC__ [[_Clang::__noescape__]]
#else
#define __NOESC__
#endif /* __NOESC__ */

#if __C23__ && !__ACTUALLY_GCC__
/*
 * NOTE:
 * GCC (including latest version; at time of writing: 16.2.0) falsely states
 * that you cannot apply these attributes at the start of functions, and instead
 * have to apply them after the closing parameter bracket.  This is proven false
 * by the code snippet in the paragraph directly above the documentation of
 * these attributes in N3220, which demonstrates that attributes may be placed
 * in the former position without error.
 */
#if __has_c_attribute(__unsequenced__)
#define __UNSEQUENCED__ [[__unsequenced__]]
#elif __has_c_attribute(unsequenced)
#define __UNSEQUENCED__ [[unsequenced]]
#else
#define __UNSEQUENCED__
#endif
#if __has_c_attribute(__reproducible__)
#define __REPRODUCIBLE__ [[__reproducible__]]
#elif __has_c_attribute(reproducible)
#define __REPRODUCIBLE__ [[reproducible]]
#else
#define __REPRODUCIBLE__
#endif
#endif

#if __C23__ && __has_c_attribute(_Clang::__likely__)
#define _AttrLikely(expr) (expr) [[_Clang::__likely__]]
#else
#define _AttrLikely(expr) (expr)
#endif /* _AttrLikely */

#if __C23__ && __has_c_attribute(_Clang::__unlikely__)
#define _AttrUnlikely(expr) (expr) [[_Clang::__unlikely__]]
#else
#define _AttrUnlikely(expr) (expr)
#endif /* _AttrUnlikely */

#if __has_builtin(__builtin_expect)
#define __likely(expr) _AttrLikely(__builtin_expect(expr, 1))
#define __unlikely(expr) _AttrUnlikely(__builtin_expect(expr, 0))
#else
#define __likely(expr) _AttrLikely(expr)
#define __unlikely(expr) _AttrUnlikely(expr)
#endif /* __likely & __unlikely */

#define __BUILTIN_EXT__ __INLINE__ static

#ifdef __MAVITIX_INTERNAL__

#define __LINKER_SYMBOL__(x) \
	__HIDDEN__ __WEAK__ extern \
	void (*const x[])(void)

typedef void (*__init_t)(void);
typedef void (*__fini_t)(void);

#endif
