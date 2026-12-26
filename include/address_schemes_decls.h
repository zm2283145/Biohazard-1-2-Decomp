#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > address_schemes_decls.h */
#ifndef ADDRESS_SCHEMES_DECLS_H
#define ADDRESS_SCHEMES_DECLS_H

#include "common.h"

extern char *D_0023B5F8[2]; /* "javascript:" */
void BsUrlCopy_SS(char *dst, char *src);
extern char *UrlSchemeList[]; /* "file://", "http://", "https://", "memory://", "lbs://", "afs://" */

#endif

#else
/* BOTH GAMES | include > address_schemes_decls.h */
#ifndef ADDRESS_SCHEMES_DECLS_H
#define ADDRESS_SCHEMES_DECLS_H

#include "common.h"

extern char *D_0023B5F8[2]; /* "javascript:" */
void BsUrlCopy_SS(char *dst, char *src);
extern char *UrlSchemeList[]; /* "file://", "http://", "https://", "memory://", "lbs://", "afs://" */

#endif

#endif
