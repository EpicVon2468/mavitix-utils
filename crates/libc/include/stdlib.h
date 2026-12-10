#pragma once
#include <internal/__defs.h>

__EXT_CXX_BEGIN__

#define __STDC_VERSION_STDLIB_H__ 202311L

#define EXIT_FAILURE 1

#define EXIT_SUCCESS 0

#define NULL ((void *) 0)
#include <internal/__size_t.h>
#include <internal/__wchar_t.h>

__MUST_USE__ __ALLOCATOR__(1) __NOTHROW__ extern
void *malloc(size_t size) __UB_IF__(size == 0);

__MUST_USE__ __ALLOCATOR__(1, 2) __NOTHROW__ extern
void *calloc(size_t num, size_t size) __UB_IF__(size == 0);

__MUST_USE__ __ALLOCATOR__(2) __NOTHROW__ extern
void *realloc(void *_Nullable ptr, size_t size) __UB_IF__(size == 0);

__MUST_USE__ __ALLOC_ALIGN__(1) __ALLOCATOR__(2) __NOTHROW__ extern
void *aligned_alloc(size_t align, size_t size) __UB_IF__(size == 0);

__NOTHROW__ extern
int posix_memalign(void **memptr, size_t align, size_t size);

__NOTHROW__ extern
void free(void *_Nullable ptr);

__NOTHROW__ extern
void free_sized(void *ptr, size_t size);

__NOTHROW__ extern
void free_aligned_sized(void *ptr, size_t align, size_t size);

__NORETURN__ extern
void abort(void);

__NORETURN__ extern
void exit(int status);

__NORETURN__ extern
void _Exit(int status);

/* "The string pointed to shall not be modified by the program" */
__MUST_USE__ __NOTHROW__ extern
const char *getenv(const char *name);

__NOTHROW__ extern
int setenv(const char *name, const char *value, int overwrite);

__NOTHROW__ extern
int unsetenv(const char *name);

__NOTHROW__ extern
int on_exit(void (*fn)(int status, void *usr_ptr), void *usr_ptr);

__NOTHROW__ extern
int atexit(void (*fn)(void));

__EXT_CXX_END__
