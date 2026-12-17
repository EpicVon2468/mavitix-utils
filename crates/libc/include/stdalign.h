#pragma once
#include <internal/__defs.h>

#define __alignas_is_defined 1

#if (__C11__ || __has_keyword(_Alignas)) && !__C23__
#define alignas _Alignas
#endif /* alignas */

#define __alignof_is_defined 1

#if (__C11__ || __has_keyword(_Alignof)) && !__C23__
#define alignof _Alignof
#endif /* alignof */
