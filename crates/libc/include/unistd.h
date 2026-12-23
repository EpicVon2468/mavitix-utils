#pragma once
#include <internal/__defs.h>

__EXT_CXX_BEGIN__

/*
 * This link is very annoying to find, so hold my beer:
 * https://pubs.opengroup.org/onlinepubs/9799919799.2024edition/basedefs/unistd.h.html
 */

#define _POSIX_VERSION 202405L
#define _POSIX2_VERSION 202405L
#define _XOPEN_VERSION 800

#define _POSIX_CHOWN_RESTRICTED 0
/*
 * My network does not support IPv6; I cannot perform any tests for
 * potential function implementations.
 */
#define _POSIX_IPV6 -1
#define _POSIX_NO_TRUNC _POSIX_VERSION
#define _POSIX_REGEXP _POSIX_VERSION
#define _POSIX_SAVED_IDS _POSIX_VERSION
#define _POSIX_SHELL _POSIX_VERSION
#define _POSIX_SPAWN _POSIX_VERSION
#define _POSIX_SPIN_LOCKS _POSIX_VERSION
#define _POSIX_THREAD_SAFE_FUNCTIONS _POSIX_VERSION
#define _POSIX_THREADS _POSIX_VERSION
#define _POSIX_TIMEOUTS _POSIX_VERSION
#define _POSIX_TIMERS _POSIX_VERSION
#define _POSIX_PRIORITY_SCHEDULING _POSIX_VERSION
/* Begin LP64 */
#define _XBS5_LP64_OFF64
#define _POSIX_V6_LP64_OFF64
#define _POSIX_V7_LP64_OFF64
#define _POSIX_V8_LP64_OFF64
/* End LP64 */
#define _POSIX2_C_BIND _POSIX2_VERSION
#define _POSIX2_C_DEV _POSIX2_VERSION
#define _POSIX2_CHAR_TERM _POSIX2_VERSION
/*
 * Unless this becomes a hard requirement by specification,
 * it isn't worth the effort to support.
 */
#define _POSIX2_LOCALEDEF -1
#define _POSIX2_SYMLINKS 1
#define _XOPEN_SHM 1
#define _XOPEN_UNIX 1
#define _POSIX_VDISABLE 0

#define _PC_LINK_MAX 0
#define _PC_MAX_CANON 1
#define _PC_MAX_INPUT 2
#define _PC_NAME_MAX 3
#define _PC_PATH_MAX 4
#define _PC_PIPE_BUF 5
#define _PC_CHOWN_RESTRICTED 6
#define _PC_NO_TRUNC 7
#define _PC_VDISABLE 8
#define _PC_SYNC_IO 9
#define _PC_ASYNC_IO 10
#define _PC_PRIO_IO 11
#define _PC_SOCK_MAXBUF 12
#define _PC_FILESIZEBITS 13
#define _PC_REC_INCR_XFER_SIZE 14
#define _PC_REC_MAX_XFER_SIZE 15
#define _PC_REC_MIN_XFER_SIZE 16
#define _PC_REC_XFER_ALIGN 17
#define _PC_ALLOC_SIZE_MIN 18
#define _PC_SYMLINK_MAX 19
#define _PC_2_SYMLINKS 20

#define STDIN_FILENO 0
#define STDOUT_FILENO 1
#define STDERR_FILENO 2

#include <internal/__id_t.h>
#include <internal/__null.h>
#include <internal/__off_t.h>
#include <internal/__size_t.h>
#include <internal/__ssize_t.h>

__MUST_USE__ __WR__(2, 3) __NOTHROW__ extern
ssize_t read(
	int fd __USE_HDL__(__FD_TAG__), /* fd: i32 */
	void *_Nonnull dst __NOESC__,	/* dst: *mut u8 */
	size_t len						/* len: usize */
) __IMP_IF__(len > __SSIZE_MAX__) __ERR_IF__("EFAULT", dst == __NULL__)
__ERR_IF__("EBADF", fd == -1) __RDT_IF__(len == 0);

__MUST_USE__ __RD__(2, 3) __NOTHROW__ extern
ssize_t write(
	int fd __USE_HDL__(__FD_TAG__),		/* fd: i32 */
	const void *_Nonnull src __NOESC__, /* buf: *const u8 */
	size_t len							/* len: usize */
) __IMP_IF__(len > __SSIZE_MAX__) __ERR_IF__("EFAULT", src == __NULL__)
__ERR_IF__("EBADF", fd == -1) __RDT_IF__(len == 0);

__MUST_USE__ __NOTHROW__ extern
int close(int fd __RLS_HDL__(__FD_TAG__)) __ERR_IF__("EBADF", fd == -1);

__MUST_USE__ __NOTHROW__ extern
int rmdir(
	const char *_Nonnull path __NOESC__ /* path: *const c_char */
) __ERR_IF__("EFAULT", path == __NULL__);

__NORETURN__ extern
void _exit(int status);

__MUST_USE__ __NOTHROW__ extern
char *getcwd(
	char *buf __BORROW__, /* buf: *mut c_char */
	size_t size			  /* size: usize */
) __ERR_IF__("EINVAL", buf != __NULL__ && size == 0);

__UNSAFE_BUF_USE__ __UNAVAILABLE__("Use of `getwd` is strictly prohibited")
__DEPRECATED__("Use of `getwd` is highly discouraged") __CONST__
__NOTHROW__ extern
char *getwd(
	char *_Nonnull buf __BORROW__ /* buf: *mut c_char */
) __ERR_IF__("EINVAL", buf == __NULL__);

__MUST_USE__ __NOTHROW__ extern
int isatty(int fd __USE_HDL__(__FD_TAG__)) __ERR_IF__("EBADF", fd == -1);

__MUST_USE__ __NOTHROW__ extern
char *ttyname(int fd __USE_HDL__(__FD_TAG__)) __ERR_IF__("EBADF", fd == -1);

__MUST_USE__ __RD__(1) __RD__(2) __NOTHROW__ extern
int symlink(
	const char *_Nonnull target __NOESC__,
	const char *_Nonnull linkpath __NOESC__
) __ERR_IF__("EFAULT", target == __NULL__ || linkpath == __NULL__);

__MUST_USE__ __RD__(1) __RD__(3) __NOTHROW__ extern
int symlinkat(
	const char *_Nonnull target __NOESC__,
	int newdirfd,
	const char *_Nonnull linkpath __NOESC__
) __ERR_IF__("EFAULT", target == __NULL__ || linkpath == __NULL__);

__MUST_USE__ __RD__(1) __RD__(2) __NOTHROW__ extern
int link(
	const char *_Nonnull oldpath __NOESC__,
	const char *_Nonnull newpath __NOESC__
) __ERR_IF__("EFAULT", oldpath == __NULL__ || newpath == __NULL__);

__MUST_USE__ __RD__(2) __RD__(4) __NOTHROW__ extern
int linkat(
	int olddirfd,
	const char *_Nonnull oldpath __NOESC__,
	int newdirfd,
	const char *_Nonnull newpath __NOESC__,
	int flags
) __ERR_IF__("EFAULT", oldpath == __NULL__ || newpath == __NULL__);

__MUST_USE__ __RD__(1) __NOTHROW__ extern
int unlink(
	const char *_Nonnull path __NOESC__ /* path: *const c_char */
) __ERR_IF__("EFAULT", path == __NULL__);

__MUST_USE__ __RD__(2) __NOTHROW__ extern
int unlinkat(
	int dirfd,							 /* dirfd: i32 */
	const char *_Nonnull path __NOESC__, /* path: *const c_char */
	int flags							 /* flags: i32 */
) __ERR_IF__("EFAULT", path == __NULL__) __ERR_IF__("EBADF", dirfd == -1);

__MUST_USE__ __NOTHROW__ extern
uid_t getuid(void);
__MUST_USE__ __NOTHROW__ extern
uid_t geteuid(void);

__MUST_USE__ __NOTHROW__ extern
gid_t getgid(void);
__MUST_USE__ __NOTHROW__ extern
gid_t getegid(void);

__MUST_USE__ __RD__(1) __NOINLINE__ __NOTHROW__ extern
long int pathconf(
	const char *_Nonnull path __NOESC__, /* path: *const c_char */
	int name							 /* name: i32 */
) __ERR_IF__("EINVAL", path == __NULL__);

__MUST_USE__ __NOINLINE__ __NOTHROW__ extern
long int fpathconf(
	int fd __USE_HDL__(__FD_TAG__), /* fd: i32 */
	int name						/* name: i32 */
) __ERR_IF__("EBADF", fd == -1);

__NOTHROW__ extern
void sync(void);
__MUST_USE__ __NOTHROW__ extern
int syncfs(int fd __USE_HDL__(__FD_TAG__)) __ERR_IF__("EBADF", fd == -1);

__MUST_USE__ __NOTHROW__ extern
int fsync(int fd __USE_HDL__(__FD_TAG__)) __ERR_IF__("EBADF", fd == -1);
__MUST_USE__ __NOTHROW__ extern
int fdatasync(int fd __USE_HDL__(__FD_TAG__)) __ERR_IF__("EBADF", fd == -1);

__MUST_USE__ __RD__(1) __NOTHROW__ extern
int truncate(
	const char *_Nonnull path __NOESC__, /* path: *const c_char */
	off_t len							 /* len: i64 */
) __ERR_IF__("EFAULT", path == __NULL__);

__MUST_USE__ __NOTHROW__ extern
int ftruncate(
	int fd __USE_HDL__(__FD_TAG__), /* fd: i32 */
	off_t len						/* len: i64 */
) __ERR_IF__("EBADF", fd == -1);

/*
 * # Description
 * Invokes the system call specified by `number`.
 *
 * # Standards
 * None.
 *
 * # Undefined Behaviour
 * Always; see Notes.
 *
 * # Errors
 * - `ENOSYS` if the requested syscall is not implemented.
 * Other errors are determined by the syscall being made.
 *
 * # Notes
 * The lack of a length parameter for the variadic parameters necessitates that
 * implementations must invoke undefined behaviour and read random bytes from
 * registers or the stack when implementing this function.  On Linux, the kernel
 * simply ignores the other parameters, but undefined behaviour is still invoked
 * in userspace regardless.
 */
__MUST_USE__ __NOUBSAN__ __NOTHROW__ extern
long int syscall(long int number, ...) __ERR_IF__("ENOSYS", number < 0);

__MUST_USE__ __NOTHROW__ extern
int getopt(int argc, char *const argv[], const char *optstr);

extern char *optarg;
extern int opterr, optind, optopt;

__EXT_CXX_END__
