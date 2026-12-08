#define __MAVITIX_INTERNAL__
#include <internal/__defs.h>

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

FILE *stdin = &(FILE) {
	.fd = STDIN_FILENO,
};
FILE *stdout = &(FILE) {
	.fd = STDOUT_FILENO,
};
FILE *stderr = &(FILE) {
	.fd = STDERR_FILENO,
};

extern
int __mavitix_libc__stdio_init(void) {
	return true;
}

extern
int __mavitix_libc__stdio_fini(void) {
	// SANITY(unusual):
	// `fclose` automagically flushes the stream(s).
	if (fclose(stdin) == EOF) {
		return false;
	};
	if (fclose(stdout) == EOF) {
		return false;
	};
	if (fclose(stderr) == EOF) {
		return false;
	};
	return true;
}
