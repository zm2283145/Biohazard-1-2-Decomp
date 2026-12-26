#ifdef UPSTREAM_F2_PORT
/* Declarations for the compiler's helper library (libgcc): arithmetic the processor cannot do in one step.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifndef SDK_LIBC_H
#define SDK_LIBC_H

#include "libgcc/common_10.h"

/* ee-gcc 2.9-991111, which builds the SDK units, has no __builtin_va_list. */
#if !(__GNUC__ == 2 && __GNUC_MINOR__ == 9)
typedef __builtin_va_list va_list;
s32 vsprintf(char *str, const char *fmt, va_list ap);
#endif

s32 printf(const char *format, ...);
s32 sprintf(char *destination, const char *format, ...);

void *memcpy(void *, const void *, size_t);

void *memset(void *a, s32 b, size_t c);

u32 strlen(const char *text);

void free(void *ptr);
void *malloc(size_t size);

char *strcpy(char *dst, const char *src);

s32 memcmp(const void *left, const void *right, size_t count);

s32 strcmp(const char *left, const char *right);

char *strcat(char *dst, const char *src);

s32 exponent(char *output, s32 value, s32 marker);

s32 fflush(void *stream);

char *strrchr(const char *s, s32 c);

s32 strcasecmp(const char *left, const char *right);

void *memmove(void *a, const void *b, size_t c);

f32 acosf(f32 x);

void qsort(void *array, size_t count, size_t size, s32 (*compare)(const void *, const void *));

long strtol(const char *s, char **end, s32 base);

char *strncpy(char *destination, const char *source, size_t count);

s32 strncmp(const char *, const char *, size_t);

char * strchr(const char *, s32);

long __sseek(void *cookie, s32 offset, s32 whence);

s32 raise(s32 sig);

void abort(void);

/* newlib's, which differs from glibc's __assert(expr, file, line). */
void __assert(const char *file, s32 line, const char *expr);

#endif

#else
#ifndef SDK_LIBC_H
#define SDK_LIBC_H

#include "libgcc/common_10.h"

/* ee-gcc 2.9-991111, which builds the SDK units, has no __builtin_va_list. */
#if !(__GNUC__ == 2 && __GNUC_MINOR__ == 9)
typedef __builtin_va_list va_list;
s32 vsprintf(char *str, const char *fmt, va_list ap);
#endif

s32 printf(const char *format, ...);
s32 sprintf(char *destination, const char *format, ...);

void *memcpy(void *, const void *, size_t);

void *memset(void *a, s32 b, size_t c);

u32 strlen(const char *text);

void free(void *ptr);
void *malloc(size_t size);

char *strcpy(char *dst, const char *src);

s32 memcmp(const void *left, const void *right, size_t count);

s32 strcmp(const char *left, const char *right);

char *strcat(char *dst, const char *src);

s32 exponent(char *output, s32 value, s32 marker);

s32 fflush(void *stream);

char *strrchr(const char *s, s32 c);

s32 strcasecmp(const char *left, const char *right);

void *memmove(void *a, const void *b, size_t c);

f32 acosf(f32 x);

void qsort(void *array, size_t count, size_t size, s32 (*compare)(const void *, const void *));

long strtol(const char *s, char **end, s32 base);

char *strncpy(char *destination, const char *source, size_t count);

s32 strncmp(const char *, const char *, size_t);

char * strchr(const char *, s32);

long __sseek(void *cookie, s32 offset, s32 whence);

s32 raise(s32 sig);

void abort(void);

/* newlib's, which differs from glibc's __assert(expr, file, line). */
void __assert(const char *file, s32 line, const char *expr);

#endif

#endif
