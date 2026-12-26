#ifdef UPSTREAM_F2_PORT_2
/* BOTH GAMES | include > game_items_f2_decls.h */
#ifndef GAME_ITEMS_F2_DECLS_H
#define GAME_ITEMS_F2_DECLS_H

#include "common.h"
#include "hit_sweep_types.h"

extern u8 *D_0074BF30[];
extern s16 D_00740E90[];
extern s16 D_0074C050[][2];     /* per weapon and distance: the percentage and the reaction */
extern u8 gRuleBits[];
extern s16 D_0074C710[];

#endif
#else
/* BOTH GAMES | include > game_items_f2_decls.h */
#ifndef GAME_ITEMS_F2_DECLS_H
#define GAME_ITEMS_F2_DECLS_H

#include "common.h"
#include "hit_sweep_types.h"

extern u8 *D_0074BF30[];
extern s16 D_00740E90[];
extern s16 D_0074C050[][2];     /* per weapon and distance: the percentage and the reaction */
extern u8 D_0048C026[];
extern s16 D_0074C710[];

#endif
#endif
