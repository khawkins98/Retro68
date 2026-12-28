#ifndef RETRO68_TEST_REENT_H
#define RETRO68_TEST_REENT_H
#include <stddef.h>
#include <time.h>
#include <sys/times.h>
#define _CLOCK_T_ clock_t
struct _reent { int _errno; };
#ifdef TEST_THREAD_ERRNO
extern int test_thread_errno;
#define _REENT_ERRNO(ptr) test_thread_errno
#else
#define _REENT_ERRNO(ptr) ((ptr)->_errno)
#endif
#endif
