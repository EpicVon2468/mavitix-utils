#pragma once
#include <internal/__defs.h>

__EXT_CXX_BEGIN__

#include <fcntl.h> /* "Inclusion of the `<sys/mman.h>` header may make visible all symbols from the `<fcntl.h>` header." */

#include <asm/mman.h>
#include <internal/__off_t.h>
#include <internal/__size_t.h>

__MUST_USE__ __NOTHROW__ extern
void *mmap(
	void *addr,
	size_t len,
	int prot,
	int flags,
	int fd __USE_HDL__(__FD_TAG__),
	off_t off
);

__MUST_USE__ __NOTHROW__ extern
void *mmap64(
	void *addr,
	size_t len,
	int prot,
	int flags,
	int fd __USE_HDL__(__FD_TAG__),
	off_t off
);

__MUST_USE__ __NOTHROW__ extern
int munmap(void *addr, size_t len);

__ACQ_HDL__(__PKEY_TAG__) __MUST_USE__ __NOTHROW__ extern
int pkey_alloc(unsigned int flags, unsigned int access_rights);

__MUST_USE__ __NOTHROW__ extern
int pkey_free(
	int pkey __RLS_HDL__(__PKEY_TAG__) /* pkey: i32 */
) __ERR_IF__("EINVAL", pkey == -1);

__MUST_USE__ __NOTHROW__ extern
int pkey_mprotect(
	void *addr,
	size_t len,
	int prot,
	int pkey __USE_HDL__(__PKEY_TAG__)
);

__MUST_USE__ __NOTHROW__ extern
int mprotect(void *addr, size_t len, int prot);

__MUST_USE__ __NOTHROW__ extern
int msync(void *addr, size_t len, int flags);

/* https://pubs.opengroup.org/onlinepubs/9799919799/basedefs/sys_mman.h.html */

__EXT_CXX_END__
