#pragma once
#include <internal/__defs.h>

__EXT_CXX_BEGIN__

#define __STDC_VERSION_UCHAR_H__ 202311L

#include <internal/__size_t.h>

#if !defined(__cplusplus)
typedef unsigned char char8_t;
#endif /* char8_t */

#ifdef __CHAR16_TYPE__
typedef __CHAR16_TYPE__ char16_t;
#else
typedef unsigned short int char16_t;
#endif /* char16_t */

#ifdef __CHAR32_TYPE__
typedef __CHAR32_TYPE__ char32_t;
#else
typedef unsigned int char32_t;
#endif /* char32_t */

__EXT_CXX_END__
