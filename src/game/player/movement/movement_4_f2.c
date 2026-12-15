/* FILE 2 ONLY | game > player > movement > movement_4_f2.c */
/* Standing, walking, running, turning and aiming from the controls. */

#include "common.h"
#include "object.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "ver.h"
#include "actord.h"
#include "gamedecl.h"

s32 enter_substate_b7_from_flag80_and_f78_bit20(DrawObjFull *o);
s32 Char_CheckConditionChange(DrawObjFull *o);
s32 Char_CheckObstacle(DrawObjFull *o);
s32 Char_CheckZonesAndIdle(DrawObjFull *o);
s32 Char_CheckAim(DrawObjFull *o);
s32 Char_CheckQuickTurn(DrawObjFull *o);
s32 Char_CheckTurn(DrawObjFull *o, u8 set);
s32 leave_walk_state(DrawObjFull *o);
void activate_actor_animation_track_banks(ActorD *a);
void Char_SaveStart(ActorD *a);
void Char_StartMotion(ActorD *a, s16 id, f32 start, f32 blend);
void serialize_actor_state_message_candidate(ActorD *a, s32 x);
void Char_RunAction(ActorD *a);

/* Runs the checks that can end a character's walk, most of them for players only; returns 1 when one took over. */
s32 func_00620E30(DrawObjFull *o) {
    if (o->type == 0 && enter_substate_b7_from_flag80_and_f78_bit20(o)) {
        return 1;
    }
    if (Char_CheckConditionChange(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckAim(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckQuickTurn(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 0)) {
        return 1;
    }
    if (o->type == 0 && leave_walk_state(o)) {
        return 1;
    }
    return 0;
}

/* For a player (type 0), runs the zone and idle checks; returns 1 when they start an action. */
s32 func_006212A0(DrawObjFull *o) {
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    return 0;
}

/* For a player (type 0), runs the zone and idle checks; returns 1 when they start an action. */
s32 func_006213F0(DrawObjFull *o) {
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    return 0;
}

/* When the actor's fourth action byte is 1, the value at 0xC58 has not passed the one at 0x4EC and one of the buttons
   0xF3F is held, sets flag 0x20 at 0xCEA, restarts action 1 with motion 0x2050, sends the state and runs the action.
   Returns 1 when it did. */
s32 f2_func_006214C0(ActorD *a) {
    switch (a->act[3]) {
    case 1:
        if (a->unkC58 - a->unk4EC <= 0.0f && (a->unkF90 & 0xF3F)) {
            a->unkCEA |= 0x20;
            a->unk54B = 0;
            a->unk544 &= ~1;
            a->act[0] = 1;
            a->act[1] = 0;
            a->act[2] = 1;
            a->act[3] = 0;
            Char_SaveStart(a);
            Char_StartMotion(a, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(a);
            serialize_actor_state_message_candidate(a, 1);
            Char_RunAction(a);
            return 1;
        }
    }
    return 0;
}
