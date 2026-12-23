#pragma once
#include <internal/__defs.h>

__EXT_CXX_BEGIN__

#define __STDC_VERSION_TIME_H__ 202311L

#include <internal/__null.h>
#include <internal/__time_t.h>

__MUST_USE__ __NOTHROW__ extern
time_t time(time_t *_Nullable dst __NOESC__);

__EXT_CXX_END__
