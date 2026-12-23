#pragma once
#include <internal/__defs.h>

__EXT_CXX_BEGIN__

/* https://pubs.opengroup.org/onlinepubs/9799919799/basedefs/sched.h.html */

#include <internal/__id_t.h>

struct sched_param {
	signed int sched_priority;
};

__MUST_USE__ __NOTHROW__ extern
int sched_get_priority_max(int policy);

__MUST_USE__ __NOTHROW__ extern
int sched_get_priority_min(int policy);

__MUST_USE__ __NOTHROW__ extern
int sched_getparam(pid_t pid, struct sched_param *param __NOESC__);

__MUST_USE__ __NOTHROW__ extern
int sched_setparam(pid_t pid, const struct sched_param *param);

__MUST_USE__ __NOTHROW__ extern
int sched_getscheduler(pid_t pid);

__MUST_USE__ __NOTHROW__ extern
int sched_setscheduler(pid_t pid, int policy, const struct sched_param *param);

__MUST_USE__ __NOTHROW__ extern
int sched_yield(void);

__EXT_CXX_END__
