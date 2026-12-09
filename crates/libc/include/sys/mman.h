#pragma once
#include <internal/__defs.h>

#include <fcntl.h> /* "Inclusion of the `<sys/mman.h>` header may make visible all symbols from the `<fcntl.h>` header." */

#include <asm/mman.h>
#include <internal/__off_t.h>
#include <internal/__size_t.h>

__NOTHROW__ extern
void *mmap(void *addr, size_t len, int prot, int flags, int fd, off_t off);
__NOTHROW__ extern
void *mmap64(void *addr, size_t len, int prot, int flags, int fd, off_t off);

__NOTHROW__ extern
int munmap(void *addr, size_t len);

__NOTHROW__ extern
int mprotect(void *addr, size_t len, int prot);

/* https://pubs.opengroup.org/onlinepubs/9799919799/basedefs/sys_mman.h.html
 */
