#ifdef UPSTREAM_F2_PORT
/* Declarations for CRI's sound and movie library (ADX sound, Sofdec movies): the names, record layouts and function
   lists that the code in libraries/cri shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/common_8.h"

void func_0011EDD0(s32*, s32*, s32, s32);
s32 func_00120590(char*, s32, s32 (*)(void), s32); // TODO LOOK AT
void* func_0011ED30(s32, s32 (*func)(void));
s32 func_00155ED8(s32, s32);
s32 func_00120438(const char* fileName, void* dst);
void func_001208B8();

#else
#include "cri/common_8.h"

void func_0011EDD0(s32*, s32*, s32, s32);
s32 func_00120590(char*, s32, s32 (*)(void), s32); // TODO LOOK AT
void* func_0011ED30(s32, s32 (*func)(void));
s32 func_00155ED8(s32, s32);
s32 func_00120438(const char* fileName, void* dst);
void func_001208B8();

#endif
