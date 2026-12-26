#ifdef UPSTREAM_F2_PORT
/* Declarations for the C library: the standard names, record layouts and function lists that C programs share.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
/* newlib's environment lookup (libc/stdlib/getenv_r.c) and the lock around it (envlock.c). */
#ifndef DW4_NEWLIB_ENV_H
#define DW4_NEWLIB_ENV_H

#include "libc/newlib_reent.h"

char *_findenv_r(struct _reent *, const char *, int *);
void __env_lock(struct _reent *);
void __env_unlock(struct _reent *);

#endif

#else
/* newlib's environment lookup (libc/stdlib/getenv_r.c) and the lock around it (envlock.c). */
#ifndef DW4_NEWLIB_ENV_H
#define DW4_NEWLIB_ENV_H

#include "libc/newlib_reent.h"

char *_findenv_r(struct _reent *, const char *, int *);
void __env_lock(struct _reent *);
void __env_unlock(struct _reent *);

#endif

#endif
