#ifdef UPSTREAM_F2_PORT
/* Declarations for Sony's PlayStation 2 libraries: the names, record layouts and function lists that the code in
   libraries/sony shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifndef EESDK_H
#define EESDK_H

/* Types and kernel calls for the Sony library files compiled with ee-gcc. common.h is the game code's header and
   cannot be used there: ee-gcc 2.9x has no __int128, and its `long` is 64-bit. */

typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef signed long s64;
typedef unsigned long u64;
typedef float f32;
typedef int u128 __attribute__((mode(TI)));

/* Disable and enable interrupts; DIntr returns non-zero when they were enabled. */
s32 DIntr(void);
s32 EIntr(void);

#endif

#else
#ifndef EESDK_H
#define EESDK_H

/* Types and kernel calls for the Sony library files compiled with ee-gcc. common.h is the game code's header and
   cannot be used there: ee-gcc 2.9x has no __int128, and its `long` is 64-bit. */

typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef signed long s64;
typedef unsigned long u64;
typedef float f32;
typedef int u128 __attribute__((mode(TI)));

/* Disable and enable interrupts; DIntr returns non-zero when they were enabled. */
s32 DIntr(void);
s32 EIntr(void);

#endif

#endif
