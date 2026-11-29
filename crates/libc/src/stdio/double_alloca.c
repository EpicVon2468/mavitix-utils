#define __MAVITIX_INTERNAL__
#include <internal/__defs.h>

#include <stddef.h> /* size_t */
#define ZMIJ_API __RETURNS_NONNULL__ __INLINE__ __NOTHROW__ static
#include <zmij-c.h> /* zmij_double_buffer_size; zmij_write */

__USED__ __NOTHROW__ extern
size_t __mavitix_double_alloca(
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
	char buf[precision] = {};
	const char *const dst = zmij_write(buf, precision, value);
	const size_t len = dst - buf;
	if ((*write_all)(fd, (unsigned char *) buf, len)) {
		return len;
	} else {
		return 0;
	};
}
