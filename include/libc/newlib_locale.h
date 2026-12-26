#ifdef UPSTREAM_F2_PORT
/* Declarations for the C library: the standard names, record layouts and function lists that C programs share.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
/* newlib's locale and multibyte conversion (libc/locale, libc/stdlib/mbtowc_r.c) as vfprintf uses them. */
#ifndef DW4_NEWLIB_LOCALE_H
#define DW4_NEWLIB_LOCALE_H

#include "libc/newlib_reent.h"

/* only the field vfprintf reads; the full struct lives in the retail data */
struct lconv {
    char *decimal_point;
};

extern int __mb_cur_max;
struct lconv *localeconv(void);
int _mbtowc_r(struct _reent *, int *, const char *, unsigned int, int *);

#endif

#else
/* newlib's locale and multibyte conversion (libc/locale, libc/stdlib/mbtowc_r.c) as vfprintf uses them. */
#ifndef DW4_NEWLIB_LOCALE_H
#define DW4_NEWLIB_LOCALE_H

#include "libc/newlib_reent.h"

/* only the field vfprintf reads; the full struct lives in the retail data */
struct lconv {
    char *decimal_point;
};

extern int __mb_cur_max;
struct lconv *localeconv(void);
int _mbtowc_r(struct _reent *, int *, const char *, unsigned int, int *);

#endif

#endif
