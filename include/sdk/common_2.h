#ifdef UPSTREAM_F2_PORT
/* Declarations for Sony's PlayStation 2 libraries: the names, record layouts and function lists that the code in
   libraries/sony shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifndef COMMON_H
#define COMMON_H

#include "sdk/include_asm.h"

typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef signed long s64;      /* EE gcc 2.96: long is 64-bit */
typedef unsigned long u64;
typedef float f32;

#endif

#else
#ifndef COMMON_H
#define COMMON_H

#include "sdk/include_asm.h"

typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef signed long s64;      /* EE gcc 2.96: long is 64-bit */
typedef unsigned long u64;
typedef float f32;

#endif

#endif
