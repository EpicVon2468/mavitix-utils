#pragma once
#include <internal/__defs.h>

#define __alignas_is_defined 1

#if (__C11__ || __has_keyword(_Alignas)) && !__C23__
#define alignas(value) _Alignas(value)
#endif /* alignas */

#define __alignof_is_defined 1

#if defined(_Alignof) && !__C23__
#define alignof(value) _Alignof(value)
#endif /* alignof */
