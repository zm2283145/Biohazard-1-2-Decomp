// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > rooms > collision > collision_2.c */
/* GAME.BIN: the characters' per-frame work: head and eye turning, looking for things in view, movement, pushing and
   floors, the hit shapes, bleeding, poison and breathing, picking up and using items, and their action handlers
   (D_006DEC90). */

#include "common.h"
#include "doormot.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "model.h"
#include "vu0.h"
#include "thing.h"
#include "relation.h"
#include "zone.h"
#include "item.h"
#include "gamedecl.h"

f32 Coll_FindFloor(const f32 *p, f32 *normal, f32 *m, u8 *kind, s32 want, u8 *sub, u16 *id, u8 doMtx);

/* The floor under p for character o (its height, normal, kind, sub-kind and id).
   Both games. */
void Char_FindFloor(DrawObjFull *o, f32 *p, s32 want) {
    f32 m[16];

    o->floorY = Coll_FindFloor(p, o->floorNormal, m, &o->floorKind, want, &o->floorSubKind, &o->floorId, 0);
}
