#define __MAVITIX_INTERNAL__
#include <internal/__defs.h>

#include <stddef.h>
#include <stdio.h>
#define ZMIJ_API __RETURNS_NONNULL__ __INLINE__ __NOTHROW__ static
#include <zmij-c.h>

typedef struct ffi_option_t {
	const int has_value;

	union ffi_option_value_t {
		const size_t some;
		const void *const none;
	} value;
} ffi_option_t;

__USED__ __NOTHROW__ extern
ffi_option_t __mavitix_double_alloca(
	const int fd,
	int precision,
	bool (*const _Nonnull write_all)(
		int fd,
		const unsigned char *_Nonnull ptr,
		size_t len
	),
	const double value
) {
	if (precision < zmij_double_buffer_size) {
		precision = zmij_double_buffer_size;
	};
	unsigned char buf[precision] = {};
	unsigned char *const dst =
		(unsigned char *) zmij_write((char *) buf, precision, value);
	const size_t len = dst - buf;
	if ((*write_all)(fd, buf, len)) {
		return (ffi_option_t) {
			.has_value = 1,
			.value = { .some = len },
		};
	} else {
		return (ffi_option_t) {
			.has_value = 0,
			.value = { .none = NULL },
		};
	};
}
