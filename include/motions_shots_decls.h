/* BOTH GAMES | include > motions_shots_decls.h */
#ifndef MOTIONS_SHOTS_DECLS_H
#define MOTIONS_SHOTS_DECLS_H

#include "common.h"
#include "thing.h"

extern u16 gOptionsRoom[];

extern s8 D_006D56A0[][VER(5, 4)];   /* File 2 rows are 4 bytes */

extern s8 D_006D56A1[][VER(5, 4)];

#ifdef VERSION_F2
void func_00341EB0(void *obj);
#endif

#endif
