// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 2 ONLY | game > enemies > targeting > targeting_6_f2.c */
/* File 2 version of the check whether a character notices a player or NPC. */

#include "common.h"
#include "options.h"
#include "game.h"
#include "model.h"
#include "enemy.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"

s32 Char_IsOutOfGame(DrawObjFull *o, s32 a);
s32 test_actor_category_two_substate_forty_one_candidate(DrawObjFull *o);
u8 read_cached_target_auxiliary_byte_unless_actor_flag10_candidate(Thing *t, s8 p);
f32 Thing_MeasurePlayerDistance(Thing *t, s8 p);
f32 Thing_MeasureNpcDistance(Thing *t, s8 n);
s32 Thing_IsInView(Thing *t, f32 *to, u32 range);
s32 Coll_IsBlockedOnGrid0(f32 *from, f32 *to, u32 mask, s32 a, u8 *out);

/* Tells whether thing t notices character o: o must be within farLimit and in t's view, and then either a close,
   flagged player or one the cached target check or the collision grid does not hide. Players that are out of the game
   or flagged are never noticed. */
s8 Thing_Notices(Thing *t, DrawObjFull *o, s32 range, s32 b, f32 farLimit) {
    f32 dist;
    s32 blocked;

    if (range == 0) {
        return 0;
    }
    if (o->type == 0) {
        if (o->unkBA0 & 0x400) {
            return 0;
        }
        if (Char_IsOutOfGame(o, 0)) {
            return 0;
        }
        if (o->unkBA0 & 8) {
            return 0;
        }
        if (test_actor_category_two_substate_forty_one_candidate(o)) {
            return 0;
        }
        if (!(o->unkCE8 & 0xFF000000)) {
            return 0;
        }
    }
    switch (o->type) {
    case 0:
        dist = Thing_MeasurePlayerDistance(t, o->kind);
        break;
    case 1:
        dist = Thing_MeasureNpcDistance(t, o->kind);
        break;
    default:
        dist = t->unkBD4;
        break;
    }
    if (!(farLimit < dist)) {
        if (Thing_IsInView(t, o->unk38, range)) {
            if (o->type == 0 && !(300.0f < dist) && (o->unkBA0 & 0x800)) {
                return 1;
            }
            switch (o->type) {
            case 0:
                return read_cached_target_auxiliary_byte_unless_actor_flag10_candidate(t, o->kind) == 0;
            }
            return Coll_IsBlockedOnGrid0(t->pos, o->unk38, 0x4FFFF, 0, (u8 *)&blocked) != 1;
        }
    }
    return 0;
}
