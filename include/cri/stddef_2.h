#if defined(UPSTREAM_F2_PORT_2)
/* Declarations for CRI's sound and movie library (ADX sound, Sofdec movies): the names, record layouts and function
   lists that the code in libraries/cri shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifndef DW4_LIBC_STDDEF_H
#define DW4_LIBC_STDDEF_H
/* Only what the stock libraries include: the game links Sony's newlib-based libc. */
#ifdef __cplusplus
extern "C" {
#endif
typedef unsigned int size_t;
typedef int ptrdiff_t;
#define NULL 0
#define offsetof(type, member) ((size_t)&((type *)0)->member)
#ifdef __cplusplus
}
#endif
#endif
#elif defined(UPSTREAM_F2_PORT)
/* Declarations for CRI's sound and movie library (ADX sound, Sofdec movies): the names, record layouts and function
   lists that the code in libraries/cri shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifndef DW4_LIBC_STDDEF_H
#define DW4_LIBC_STDDEF_H
/* Only what the stock libraries include: the game links Sony's newlib-based libc. */
#ifdef __cplusplus
extern "C" {
#endif
typedef unsigned int size_t;
typedef int ptrdiff_t;
#define NULL 0
#define offsetof(type, member) ((size_t)&((type *)0)->member)
#ifdef __cplusplus
}
#endif
#endif

#else
#ifndef DW4_LIBC_STDDEF_H
#define DW4_LIBC_STDDEF_H
/* Only what the stock libraries include: the game links Sony's newlib-based libc. */
#ifdef __cplusplus
extern "C" {
#endif
typedef unsigned int size_t;
typedef int ptrdiff_t;
#define NULL 0
#define offsetof(type, member) ((size_t)&((type *)0)->member)
#ifdef __cplusplus
}
#endif
#endif

#endif
