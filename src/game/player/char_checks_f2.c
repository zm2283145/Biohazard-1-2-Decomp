// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > char_checks_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's test of which side a character is on, and what a character standing ready does each frame. */

#include "common.h"
#include "enums/actor_type.h"
#include "char_checks_f2.h"

/* Which side of the range ahead of t (width wide) the character is on: 0 inside it, 1 past its positive end, 0xFF
   past its negative end. A width of 0x10000 or more takes everything in.
   File 2 only. */
u8 Char_GetSideOfRange(Thing *t, DrawObjFull *to, u32 width) {
    s16 angle;
    s16 half;

    if (width >= 0x10000) {
        return 0;
    }
    switch (to->type) {
    case ACTOR_TYPE_PLAYER:
        angle = Enemy_GetPlayerAngleOrOverride(t, (s8)to->kind);
        break;
    case ACTOR_TYPE_NPC:
        angle = Enemy_GetAngleToPlayerOrOverride(t, (s8)to->kind);
        break;
    default:
        angle = func_00346C50(t->pos, to->pos) - t->rot[1];
        break;
    }
    half = (width >> 1) & 0x7FFF;
    if (angle > 0 && angle > half) {
        return 1;
    }
    if (angle < 0 && angle < -half) {
        return 0xFF;
    }
    return 0;
}

/* A character standing ready: a player first looks for something to do in its zones. Step 2 goes on to step 3 at frame
   4, or to step 4 when button 0x20 is let go before; once its motion allows it, a held button gets the weapon ready.
   Returns 1 when something else started.
   File 2 only. */
s32 Char_StepStandingReady(ActorF2 *o) {
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->act[1] == 0x13) {
        switch (o->act[2]) {
        case 2:
            if (o->motionTracks < 4.0f) {
                if (!(o->unkF90 & 0x20)) {
                    o->act[2] = 4;
                    serialize_actor_state_message_candidate(o, 1);
                }
            } else {
                o->act[2] = 3;
                serialize_actor_state_message_candidate(o, 1);
            }
            break;
        case 3:
        case 4:
        case 5:
            break;
        }
    }
    if (o->unkCEA & 0x80) {
        if ((o->unkF90 & 0xB3F) && Char_StepReadyWeapon(o)) {
            return 1;
        }
    }
    return 0;
}
