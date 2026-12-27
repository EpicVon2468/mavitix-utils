#pragma once
#include <internal/__defs.h>

__EXT_CXX_BEGIN__

#include <internal/__id_t.h>
#include <internal/__mode_t.h>
#include <internal/__off_t.h>

#define F_DUPFD 0 /* Duplicate file descriptor. */
#define F_GETFD 1 /* Get file descriptor flags. */
#define F_SETFD 2 /* Set file descriptor flags. */
#define F_GETFL 3 /* Get file status flags and file access modes. */
#define F_SETFL 4 /* Set file status flags. */
#define F_GETLK 5 /* Get information about file locks. */
#define F_SETLK 6 /* Set a process-owned file lock. */
#define F_SETLKW 7 /* Set a process-owned file lock; wait if blocked. */
#define F_SETOWN 8 /* Set process or process group ID to receive `SIGURG` signals, via `int` type. */
#define F_GETOWN 9 /* Get process or process group ID to receive `SIGURG` signals, via `int` type. */
#define F_SETSIG 10
#define F_GETSIG 11
#define F_SETOWN_EX 15 /* Set process or process group ID to receive `SIGURG` signals, via `pid_t` type. */
#define F_GETOWN_EX 16 /* Get process or process group ID to receive `SIGURG` signals, via `pid_t` type. */
#define F_GETOWNER_UIDS 17
#define F_OFD_GETLK 36 /* Get information about file locks. */
#define F_OFD_SETLK 37 /* Set an OFD-owned file lock. */
#define F_OFD_SETLKW 38 /* Set an OFD-owned file lock; wait if blocked. */
#define F_DUPFD_CLOEXEC 1030 /* Duplicate file descriptor with the close-on-exec flag `FD_CLOEXEC` set. */

/*
 * POSIX.1-2024 specifies `FD_CLOFORK` and `F_DUPFD_CLOFORK`,
 * but Linux doesn't support them.
 */

#define AT_FDCWD -100
#define AT_SYMLINK_NOFOLLOW 0x100
#define AT_REMOVEDIR 0x200
#define AT_SYMLINK_FOLLOW 0x400
#define AT_EACCESS 0x200

/*
 * Apparently the kernel hasn't given numbers for certain modes.
 * https://sourceware.org/bugzilla/show_bug.cgi?id=18228
 */

/* "POSIX.1-2024 specifies `O_CLOFORK`, but Linux doesn't support it." */

/* aarch64 swaps `O_DIRECTORY` and `O_DIRECT` from x86-64 & riscv64 */
#define __MAVITIX_O_BITS_A 0x10000
#define __MAVITIX_O_BITS_B 0x4000

#if __libc_x86_64__ || __libc_riscv64__ || __libc_loongarch64__ ||             \
	__libc_s390x__
#define O_DIRECTORY __MAVITIX_O_BITS_A /* Fail if file is a non-directory file. */
#elif __libc_aarch64__ || __libc_powerpc64__
#define O_DIRECTORY __MAVITIX_O_BITS_B /* Fail if file is a non-directory file. */
#endif /* O_DIRECTORY */

#if __libc_x86_64__ || __libc_riscv64__ || __libc_loongarch64__ ||             \
	__libc_s390x__
#define O_DIRECT __MAVITIX_O_BITS_B
#elif __libc_aarch64__
#define O_DIRECT __MAVITIX_O_BITS_A
#elif __libc_powerpc64__
#define O_DIRECT 0x20000
#endif /* O_DIRECT */

#define O_LARGEFILE 0
#define O_CREAT 0x40 /* Create file if it does not exist. */
#define O_EXCL 0x80 /* Exclusive use flag. */
#define O_NOCTTY 0x100 /* Do not assign controlling terminal. */
#define O_TRUNC 0x200 /* Truncate flag. */
#define O_APPEND 0x400 /* Set append mode. */
#define O_NONBLOCK 0x800 /* Non-blocking mode. */
#define O_NDELAY O_NONBLOCK
#define O_DSYNC 0x1000 /* Write according to synchronised I/O data integrity completion. */
#define O_ASYNC 0x2000
#define O_NOATIME 0x40000 /* Do not update the file last access time (`st_atime` in the inode) when the file is read. */
#if __libc_x86_64__ || __libc_riscv64__ || __libc_loongarch64__ ||             \
	__libc_s390x__
#define O_NOFOLLOW 0x20000 /* Do not follow symbolic links. */
#elif __libc_aarch64__ || __libc_powerpc64__
#define O_NOFOLLOW 0x8000 /* Do not follow symbolic links. */
#endif /* O_NOFOLLOW */
#define O_CLOEXEC 0x80000 /* Atomically set the FD_CLOEXEC flag on the new file descriptor. */
#define O_SYNC 0x101000 /* Write according to synchronised I/O file integrity completion. */
#define O_PATH 0x200000
/* Kernel only does `| O_DIRECTORY` to cause failure on older kernels. */
#define O_TMPFILE (0x400000 | O_DIRECTORY)

/* FIXME: Can't find a number for `O_TTY_INIT` */
/* "Linux implements `O_SYNC` and `O_DSYNC`, but not `O_RSYNC`." */

#define O_RDONLY 0 /* Open for reading only. */
#define O_WRONLY 1 /* Open for writing only. */
#define O_RDWR 2 /* Open for reading and writing. */
#define O_ACCMODE 3 /* Mask for file access modes. */
/* FIXME: Can't find a number for `O_EXEC` */
/* FIXME: Can't find a number for `O_SEARCH` */

struct f_owner_ex {
	signed int type;
	pid_t pid;
};

struct flock {
	signed short int l_type;
	signed short int l_whence;
	off_t l_start;
	off_t l_len;
	off_t l_pid;
};

__ACQ_HDL__(__FD_TAG__) __MUST_USE__ __STR__(1) __RD__(1) __NOTHROW__ extern
int creat(
	const char *_Nonnull path, /* path: *const c_char */
	mode_t mode				   /* mode: u32 */
) __ERR_IF__("EFAULT", path == __NULL__);

__ACQ_HDL__(__FD_TAG__) __MUST_USE__ __STR__(1) __RD__(1) __NOTHROW__ extern
int creat64(
	const char *_Nonnull path, /* path: *const c_char */
	mode_t mode				   /* mode: u32 */
) __ERR_IF__("EFAULT", path == __NULL__);

__ACQ_HDL__(__FD_TAG__) __MUST_USE__ __STR__(1) __RD__(1) __NOTHROW__ extern
int open(
	const char *_Nonnull path, /* path: *const c_char */
	int flags,				   /* flags: i32 */
	...						   /* ... */
) __ERR_IF__("EFAULT", path == __NULL__);

__ACQ_HDL__(__FD_TAG__) __MUST_USE__ __STR__(1) __RD__(1) __NOTHROW__ extern
int open64(
	const char *_Nonnull path, /* path: *const c_char */
	int flags,				   /* flags: i32 */
	...						   /* ... */
) __ERR_IF__("EFAULT", path == __NULL__);

__ACQ_HDL__(__FD_TAG__) __MUST_USE__ __STR__(2) __RD__(2) __NOTHROW__ extern
int openat(
	int dirfd,				   /* dirfd: i32 */
	const char *_Nonnull path, /* path: *const c_char */
	int flags,				   /* flags: i32 */
	...						   /* ... */
) __ERR_IF__("EFAULT", path == __NULL__);

__ACQ_HDL__(__FD_TAG__) __MUST_USE__ __STR__(2) __RD__(2) __NOTHROW__ extern
int openat64(
	int dirfd,				   /* dirfd: i32 */
	const char *_Nonnull path, /* path: *const c_char */
	int flags,				   /* flags: i32 */
	...						   /* ... */
) __ERR_IF__("EFAULT", path == __NULL__);

__MUST_USE__ __NOTHROW__ extern
int fcntl(
	int fd __USE_HDL__(__FD_TAG__), /* fd: i32 */
	int op,							/* op: i32 */
	...								/* ... */
) __ERR_IF__("EBADF", fd == -1);

__MUST_USE__ __NOTHROW__ extern
int fcntl64(
	int fd __USE_HDL__(__FD_TAG__), /* fd: i32 */
	int op,							/* op: i32 */
	...								/* ... */
) __ERR_IF__("EBADF", fd == -1);

__EXT_CXX_END__
