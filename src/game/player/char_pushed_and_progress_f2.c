// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > char_pushed_and_progress_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's players: another machine's player as it is moved along, and what a player starts over with. */

#include "common.h"
#include "enums/actor_type.h"
#include "char_pushed_and_progress_f2.h"

f32 D_00728440[4] = {
    0.0f,
    0.3f,
    0.5f,
    0.8f,
};

/* Moves a player that another machine runs along to where that machine says it is. Returns 2 while it moves, 1 on its
   last frame, 0 when there is nothing to do.
   Runs when Players_Update calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Player_StepBeingMoved(DrawObjFull *o) {
    f32 *vy;
    f32 *vz;

    if (is_session_submode_1_or_2() == 0) {
        return 0;
    }
    if (is_session_offline() == 1) {
        return 0;
    }
    if (o->type != ACTOR_TYPE_PLAYER) {
        return 0;
    }
    if (o->kind == gGame.playerNo) {
        return 0;
    }
    if (!(o->moveFlags & 0x4000)) {
        if (Char_NeedsPeriodicSync(o) != 0) {
            o->moveFlags &= ~0x4000;
        } else {
            o->moveFlags |= 0x4000;
        }
    }
    if (o->moveFlags & 0x4000) {
        o->pushTime = 0;
        o->pushStep[0] = 0.0f;
        o->pushStep[1] = 0.0f;
        o->pushStep[2] = 0.0f;
        o->pushTurn = 0;
        return 0;
    }
    if (Char_NeedsPeriodicSync(o) == 0) {
        if (o->pushTime != 0) {
            *(Vec3 *)o->pos = *(Vec3 *)o->pushEnd;
            o->rot[1] = o->pushEndHeading;
            o->pushTime = 0;
            o->pushStep[0] = 0.0f;
            o->pushStep[1] = 0.0f;
            o->pushStep[2] = 0.0f;
            o->pushTurn = 0;
        }
        return 0;
    }
    Char_SetUpPush(o);
    vy = &o->pushStep[1];
    vz = &o->pushStep[2];
    o->pos[0] += o->pushStep[0];
    o->pos[1] += *vy;
    o->pos[2] += *vz;
    o->rot[1] += o->pushTurn;
    Char_ChoosePushStep(o);
    if (o->pushTime == 0) {
        return 0;
    }
    if (--o->pushTime != 0) {
        o->moveFlags |= 1;
        return 2;
    }
    *(Vec3 *)o->pos = *(Vec3 *)o->pushEnd;
    o->rot[1] = o->pushEndHeading;
    if (o->pushTime == 0) {
        o->pushStep[0] = 0.0f;
        *vy = 0.0f;
        *vz = 0.0f;
        o->pushTurn = 0;
    }
    return 1;
}

/* Starts a player's chances and virus over: the virus by character and difficulty when online, and what the scenario
   adds.
   Runs when reset_actor_progression_modifiers_for_configured_actor_count_candidate calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Player_ResetProgressF2(DrawObjFull *o) {
    if (o->active == 0) {
        return;
    }
    *(s32 *)&((ActorF2 *)o)->unkD30 = -1;
    *(s32 *)&((ActorF2 *)o)->unkD2C = -1;
    o->critChance = D_00758B40[o->character];
    if (get_session_mode_byte() == 1) {
        o->virus = (u32)((f32)(u32)gVirusMax[o->character] * D_00728440[D_308094[0] & 3]);
    }
    o->virusHold1 = 0;
    o->virusHold2 = 0;
    o->unk_FB0[0] = 0;
    if (is_session_offline() == 1) {
        func_7E9290(o);
    }
    switch (gOptionsScenario[0]) {
    case 0:
    case 1:
    case 2:
    case 28:
    case 35:
    case 41:
    case 6:
    case 10:
    case 15:
    case 26:
    case 40:
        break;
    case 20:
        o->flags |= 0x1000;
        if (is_session_offline() == 1 && o->isNpc != 0) {
            o->unk10BA |= 0x9FF;
        }
        break;
    case 21:
    case 22:
    case 23:
    case 27:
    case 29:
    case 30:
        break;
    }
}
