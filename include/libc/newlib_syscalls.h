#ifdef UPSTREAM_F2_PORT
/* Declarations for the C library: the standard names, record layouts and function lists that C programs share.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
/* newlib's reentrant system-call stubs (libc/reent) over the kernel's file calls, and the process exit. */
#ifndef DW4_NEWLIB_SYSCALLS_H
#define DW4_NEWLIB_SYSCALLS_H

#include "libc/newlib_reent.h"

struct stat;

long _read_r(struct _reent *, int, void *, int);
long _write_r(struct _reent *, int, const void *, int);
int _close_r(struct _reent *, int);
int _fstat_r(struct _reent *, int, struct stat *);
int _kill_r(struct _reent *, int, int);
int _getpid_r(struct _reent *);
void _exit(int) __attribute__((noreturn));

#endif

#else
/* newlib's reentrant system-call stubs (libc/reent) over the kernel's file calls, and the process exit. */
#ifndef DW4_NEWLIB_SYSCALLS_H
#define DW4_NEWLIB_SYSCALLS_H

#include "libc/newlib_reent.h"

struct stat;

long _read_r(struct _reent *, int, void *, int);
long _write_r(struct _reent *, int, const void *, int);
int _close_r(struct _reent *, int);
int _fstat_r(struct _reent *, int, struct stat *);
int _kill_r(struct _reent *, int, int);
int _getpid_r(struct _reent *);
void _exit(int) __attribute__((noreturn));

#endif

#endif
