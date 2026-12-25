#pragma once
#include <internal/__defs.h>

#if __has_builtin(__builtin_inff) &&                                           \
	!(defined(__MAVITIX_AVOID_BUILTINS) ||                                     \
		defined(__MAVITIX_AVOID_BUILTINS_MATHS_H) ||                           \
		defined(__MAVITIX_AVOID_BUILTINS_FLOAT_H))
#define INFINITY __builtin_inff()
#else
#define INFINITY (1.0f / 0.0f)
#endif /* INFINITY */

#if __has_builtin(__builtin_nanf) &&                                           \
	!(defined(__MAVITIX_AVOID_BUILTINS) ||                                     \
		defined(__MAVITIX_AVOID_BUILTINS_MATHS_H) ||                           \
		defined(__MAVITIX_AVOID_BUILTINS_FLOAT_H))
#define NAN __builtin_nanf("")
#else
#define NAN (0.0f / 0.0f)
#endif /* NAN */
