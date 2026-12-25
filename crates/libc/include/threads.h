#pragma once
#include <internal/__defs.h>

__EXT_CXX_BEGIN__

#if !defined(__STDC_NO_THREADS__)

#if !__C23__
#if __C11__ || __has_extension(__c_thread_local__) ||                          \
	__has_keyword(_Thread_local)
#define thread_local _Thread_local
#elif __has_keyword(__thread)
#define thread_local __thread
#endif
#endif /* thread_local */

#endif /* __STDC_NO_THREADS__ */

__EXT_CXX_END__
