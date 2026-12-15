#ifndef COMMON_H
#define COMMON_H

typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef signed long long s64;
typedef unsigned long long u64;
typedef float f32;

/* 128-bit quadwords (GIF tags, DMA tags with VIF codes, VU vectors). The PS2 compiler has a
   128-bit integer; 32-bit x86 doesn't, so on PC a quadword is a 16-byte struct and code that
   clears one writes U128_ZERO. */
#ifdef PLATFORM_PC
typedef struct { u64 lo, hi; } __attribute__((aligned(16))) u128;
#define U128_ZERO ((u128){0, 0})
#else
typedef unsigned __int128 u128;
#define U128_ZERO 0
#endif

/* A field not named in its struct yet (first drafts; grep for FIELD to name them). */
#define FIELD(p, type, off) (*(type *)((u8 *)(p) + (off)))

/* Stops the compiler when a shared struct no longer has its proven size. */
#define SIZE_CHECK(type, size) typedef char type##_has_a_wrong_size[sizeof(type) == (size) ? 1 : -1]

/* Stops the compiler when a member of a shared struct is no longer at its proven offset. */
#define OFFSET_CHECK(type, member, offset) \
    typedef char type##_##member##_has_a_wrong_offset[(u32)&((type *)0)->member == (offset) ? 1 : -1]

#ifndef NULL
#define NULL 0
#endif

typedef struct Vec3 {
    f32 x, y, z;
} Vec3;

typedef struct Mat44 {
    f32 m[4][4];
} Mat44;

#endif
