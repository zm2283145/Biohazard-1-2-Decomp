/* BOTH GAMES | include > open_source_newlib_decls.h */
#ifndef OPEN_SOURCE_NEWLIB_DECLS_H
#define OPEN_SOURCE_NEWLIB_DECLS_H

#include "common.h"

void *strncpy(void *dst, const void *src, u32 n);
void *memmove(void *, void *, u32);
int sprintf(char *, const char *, ...);

#endif
