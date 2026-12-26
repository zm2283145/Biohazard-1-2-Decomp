#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > licker_turn_onto_surface_f2.h */
#ifndef LICKER_TURN_ONTO_SURFACE_F2_H
#define LICKER_TURN_ONTO_SURFACE_F2_H

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "vu0.h"
#include "gamedecl.h"
#include "enemy_ai.h"
#include "game_enemies_licker_decls.h"
#include "licker_follow_surface.h"

typedef struct {
    u8 unk0[0xBBB];
    u8 surface;
} SurfaceLicker;





void Licker_TurnOntoSurface(Thing *t);

#endif
#endif
