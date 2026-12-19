// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > rooms > lights > weapon_select_motion_set.c */
/* GAME.BIN: the scene's lights, fog and camera defaults. */

#include "common.h"
#include "options.h"
#include "scene.h"
#include "object.h"
#include "model.h"
#include "enemy.h"
#include "camera.h"
#include "game.h"
#include "gamedecl.h"
#include "vu0.h"
#include "effect_parts.h"

/* Selects the held weapon's motion channel table from the player's bank and resets its frame and flags.
   Both games. */
void Weapon_SelectMotionSet(DrawObjFull *o, s32 which) {
    ItemObj *w;
    s32 **hdr;

    if (o->unkC7C == 0) {
        return;
    }
    w = gRoomItems[o->unkC7C].obj;
    if (w == NULL) {
        return;
    }
    if (o->type == 0) {
        w->anim = 1;
        hdr = (s32 **)D_00713FC0[o->kind];
        w->animData = (u8 *)hdr;
    } else {
        w->anim = 0;
        return;
    }
    if (which == 0) {
        if (gRoomItems[o->unkC7C].count != 0) {
            if (*(u8 *)&o->unkB99 == 0) {
                w->animTbl = hdr[0];
            } else {
                w->animTbl = hdr[1];
            }
        } else {
            if (*(u8 *)&o->unkB99 == 0) {
                w->animTbl = hdr[8];
            } else {
                w->animTbl = hdr[9];
            }
        }
    } else if (which == 1) {
        if (*(u8 *)&o->unkB99 == 0) {
            w->animTbl = hdr[2];
        } else {
            w->animTbl = hdr[3];
        }
    } else if (which == 2) {
        if (*(u8 *)&o->unkB99 == 0) {
            w->animTbl = hdr[4];
        } else {
            w->animTbl = hdr[5];
        }
    } else {
        if (*(u8 *)&o->unkB99 == 0) {
            w->animTbl = hdr[6];
        } else {
            w->animTbl = hdr[7];
        }
    }
    if (w->animTbl == NULL) {
        w->anim = 0;
        return;
    }
    w->frame = 0;
    w->done[0] = 0;
    w->done[1] = 0;
    w->done[2] = 0;
    w->done[3] = 0;
    w->done[4] = 0;
    w->done[5] = 0;
    w->unk3E[0] = 0;
    w->animTbl = (s32 *)((u32)w->animTbl + (u32)w->animData);
}
