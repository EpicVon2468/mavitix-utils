#pragma once
#include <internal/__defs.h>

__EXT_CXX_BEGIN__

#define __STDC_VERSION_STDLIB_H__ 202311L

#define EXIT_FAILURE 1

#define EXIT_SUCCESS 0

#include <internal/__null.h>
#include <internal/__size_t.h>
#include <internal/__wchar_t.h>

__MUST_USE__ __ALLOCATOR__(1) __NOTHROW__ extern
void *malloc(size_t size) __IMP_IF__(size == 0);

__MUST_USE__ __ALLOCATOR__(1, 2) __NOTHROW__ extern
void *calloc(size_t num, size_t size) __IMP_IF__(size == 0);

__MUST_USE__ __ALLOCATOR__(2) __NOTHROW__ extern
void *realloc(
	void *_Nullable ptr, /* ptr: *mut c_void */
	size_t size			 /* size: usize */
) __UB_IF__(ptr == __NULL__ && size == 0)
__IMP_IF__(ptr != __NULL__ && size == 0);

__MUST_USE__ __ALLOC_ALIGN__(1) __ALLOCATOR__(2) __NOTHROW__ extern
void *aligned_alloc(size_t align, size_t size) __IMP_IF__(size == 0);

__MUST_USE__ __WR__(1) __NOTHROW__ extern
int posix_memalign(
	void *_Nullable *_Nonnull memptr, /* memptr: *mut *mut c_void */
	size_t align,					  /* align: usize */
	size_t size						  /* size: usize */
) __IMP_IF__(size == 0);

__NOTHROW__ extern
void free(void *_Nullable ptr) __RDT_IF__(ptr == __NULL__);

__NOTHROW__ extern
void free_sized(
	void *_Nullable ptr, /* ptr: *mut c_void */
	size_t size			 /* size: usize */
) __UB_IF__(ptr == __NULL__ && size != 0) __RDT_IF__(ptr == __NULL__);

__NOTHROW__ extern
void free_aligned_sized(
	void *_Nullable ptr, /* ptr: *mut c_void */
	size_t align,		 /* align: usize */
	size_t size			 /* size: usize */
) __UB_IF__(ptr == __NULL__ && (align != 0 || size != 0))
__RDT_IF__(ptr == __NULL__);

__NORETURN__ extern
void abort(void);

__NORETURN__ extern
void exit(int status);

__NORETURN__ extern
void _Exit(int status);

#ifdef __MAVITIX_SOURCE__
#define __RET_TYPE__ const char *
#else
#define __RET_TYPE__ char *
#endif
__NULL_IS_UB__(1) __MUST_USE__ __RD__(1) __NOTHROW__ extern
__RET_TYPE__ getenv(
	const char *_Nonnull name __NOESC__ /* name: *const c_char */
) __UB_IF__(name == __NULL__);
#undef __RET_TYPE__

__MUST_USE__ __RD__(1) __RD__(2) __NOTHROW__ extern
int setenv(
	const char *_Nonnull name, /* name: *const c_char */
	const char *value,		   /* value: *const c_char */
	int overwrite			   /* overwrite: i32 */
) __ERR_IF__("EINVAL", name == __NULL__ || *name == 0);

__MUST_USE__ __RD__(1) __NOTHROW__ extern
int unsetenv(
	const char *_Nonnull name __NOESC__ /* name: *const c_char */
) __UB_IF__(name == __NULL__) __ERR_IF__("EINVAL", *name == 0);

__MUST_USE__ __RD_WR__(2) __CALLBACK__(fn, __, usr_ptr) __NOTHROW__ extern
int on_exit(
	void (*_Nonnull fn)(int status, void *_Nullable usr_ptr),
	void *_Nullable usr_ptr
);

__MUST_USE__ __CALLBACK__(fn) __NOTHROW__ extern
int atexit(void (*_Nonnull fn)(void));

__EXT_CXX_END__
