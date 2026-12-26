#ifdef UPSTREAM_F2_PORT
/* FILE 2 ONLY | include > caterpillar_moves_f2.h */
#ifndef CATERPILLAR_MOVES_F2_H
#define CATERPILLAR_MOVES_F2_H

/* File 2 picks one of sixteen movement records with the low four random bits. */
#include "common.h"

extern u8 D_0073C790[4][16][4];
extern u8 D_0073C890[16][4];
extern u8 D_0073C893[];             /* byte 3 of the first D_0073C890 record */
extern u8 D_0073C8D0[16][4];

#endif

#else
#ifndef CATERPILLAR_MOVES_F2_H
#define CATERPILLAR_MOVES_F2_H

/* File 2 picks one of sixteen movement records with the low four random bits. */
#include "common.h"

extern u8 D_0073C790[4][16][4];
extern u8 D_0073C890[16][4];
extern u8 D_0073C893[];             /* byte 3 of the first D_0073C890 record */
extern u8 D_0073C8D0[16][4];

#endif

#endif
