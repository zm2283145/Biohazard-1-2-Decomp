#ifdef UPSTREAM_F2_PORT
/* Declarations for CRI's sound and movie library (ADX sound, Sofdec movies): the names, record layouts and function
   lists that the code in libraries/cri shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifndef _STRING_H
#define _STRING_H

#include "capcom/types_6.h"

void* memset(void* s, int c, size_t n);
size_t strlen(const char* s);
char* strcpy(char* dest, const char* src);
char* strcat(char* dest, const char* src);
char* strupr(char* str);
char* strchr(const char*, int);

#endif

#else
#ifndef _STRING_H
#define _STRING_H

#include "capcom/types_6.h"

void* memset(void* s, int c, size_t n);
size_t strlen(const char* s);
char* strcpy(char* dest, const char* src);
char* strcat(char* dest, const char* src);
char* strupr(char* str);
char* strchr(const char*, int);

#endif

#endif
