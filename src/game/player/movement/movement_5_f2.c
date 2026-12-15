/* FILE 2 ONLY | game > player > movement > movement_5_f2.c */
/* GAME.BIN, File 2: actor handlers between 0x5C0000 and 0x640000, part 9. */
#include "common.h"
#include "ver.h"
#include "actord.h"
#include "enemy.h"
#include "gamedecl.h"
#include "item.h"
#include "options.h"
#include "rwork.h"
#include "sce.h"
extern u16 D_0071EB32[][12];
extern u16 D_0071EB34[][12];

s32 Char_CheckObstacle(ActorD *a);
s32 Char_CheckTurn(ActorD *a, u8 set);
s32 Char_CheckZonesAndIdle(ActorD *a);
void Char_SaveStart(ActorD *a);
void Char_StartMotion(ActorD *a, s16 id, f32 x, f32 y);
void activate_actor_animation_track_banks(ActorD *a);
void serialize_actor_state_message_candidate(ActorD *a, s32 x);

/* Control chain for a standing state: zone and obstacle checks first, then the button flags choose action 1 step 0x59
   (flags 0x440), 0x5A (flag 0x10 with 2 of the second word) or 0x4A (second flag 2 clear), after a turn check; returns
   1 when it switched action. */
s32 func_006222E0(ActorD *a) {
    if (a->type == 0 && Char_CheckObstacle(a) != 0) {
        return 1;
    }
    if (a->type == 0 && Char_CheckZonesAndIdle(a) != 0) {
        return 1;
    }
    if (!(a->unkBB8.word & 0x28) && (a->unkF88 & 0x440)) {
        a->act[0] = 1;
        a->act[1] = 0x59;
        a->act[2] = 0;
        a->act[3] = 0;
        Char_SaveStart(a);
        return 1;
    }
    if ((a->unkF88 & 0x10) && (a->unkF90 & 2)) {
        a->act[0] = 1;
        a->act[1] = 0x5A;
        a->act[2] = 0;
        a->act[3] = 0;
        Char_SaveStart(a);
        return 1;
    }
    if (a->type == 0 && Char_CheckTurn(a, 1) != 0) {
        return 1;
    }
    if (!(a->unkF90 & 2)) {
        a->act[0] = 1;
        a->act[1] = 0x4A;
        a->act[2] = 0;
        a->act[3] = 0;
        Char_SaveStart(a);
        return 1;
    }
    return 0;
}

/* The same control chain with a different order: step 0x4A before the turn check and step 0x53 (phase 1) when flag 2 of
   the second word is set. */
s32 func_00622430(ActorD *a) {
    if (a->type == 0 && Char_CheckObstacle(a) != 0) {
        return 1;
    }
    if (a->type == 0 && Char_CheckZonesAndIdle(a) != 0) {
        return 1;
    }
    if (!(a->unkBB8.word & 0x28) && (a->unkF88 & 0x440)) {
        a->act[0] = 1;
        a->act[1] = 0x59;
        a->act[2] = 0;
        a->act[3] = 0;
        Char_SaveStart(a);
        return 1;
    }
    if (!(a->unkF90 & 2)) {
        a->act[0] = 1;
        a->act[1] = 0x4A;
        a->act[2] = 0;
        a->act[3] = 0;
        Char_SaveStart(a);
        return 1;
    }
    if (a->type == 0 && Char_CheckTurn(a, 1) != 0) {
        return 1;
    }
    if (a->unkF90 & 2) {
        a->act[0] = 1;
        a->act[1] = 0x53;
        a->act[2] = 1;
        a->act[3] = 0;
        Char_SaveStart(a);
        return 1;
    }
    return 0;
}

/* Takes the pending answer at 0xB4C (1 or 2) into the fourth action byte and drops it when byte 0xB4D is not the
   request number at 0xDAB. In phases 1 and 2, answer 1 moves to phase 3, and answer 2 or the end of the countdown at
   0xC restarts action 1 with motion 0x2050. Returns 1 when it switched. */
s32 func_00621630(ActorD *a) {
    switch (a->unkB4C) {
    case 1:
        a->act[3] = 1;
        break;
    case 2:
        a->act[3] = 2;
        break;
    }
    a->unkB4C = 0;
    if (a->unkB4D != a->unkDAB) {
        a->act[3] = 0;
    }
    switch (a->act[2]) {
    case 1:
    case 2:
        if (a->act[3] == 1) {
            a->act[2] = 3;
            serialize_actor_state_message_candidate(a, 1);
            return 1;
        }
        if (a->unkC != 0) {
            a->unkC--;
        }
        if (a->unkC == 0 || a->act[3] == 2) {
            a->unk54B = 0;
            a->unk544 &= ~1;
            a->act[0] = 1;
            a->act[1] = 0;
            a->act[2] = 1;
            a->act[3] = 0;
            Char_SaveStart(a);
            Char_StartMotion(a, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(a);
            return 1;
        }
        break;
    }
    return 0;
}

/* Ends a walking state once direction flag 2 is let go: flag 8 or 4 switches to the turning step for the actor's byte
   0x54B (D_0071EB32 for flag 8, D_0071EB34 for flag 4); with neither held it leaves the phase (0xFF). Returns 1 unless
   flag 2 is still held. */
s32 leave_walk_state(ActorD *a) {
    s32 flags = a->unkF90;
    u8 row;

    if (!(flags & 2)) {
        switch (a->unk54B) {
        case 3:
        case 1:
        case 2:
            row = 0;
            break;
        case 0x2E:
        case 0x2F:
            row = 2;
            break;
        case 0x22:
        case 0x24:
        case 0x23:
            row = 1;
            break;
        default:
            row = 0;
            break;
        }
        if (flags & 8) {
            a->act[0] = 1;
            a->act[1] = D_0071EB32[row][0];
            a->act[2] = 0;
            a->act[3] = 0;
            Char_SaveStart(a);
            return 1;
        }
        if (flags & 4) {
            a->act[0] = 1;
            a->act[1] = D_0071EB34[row][0];
            a->act[2] = 0;
            a->act[3] = 0;
            Char_SaveStart(a);
            return 1;
        }
        a->act[2] = 0xFF;
        return 1;
    }
    return 0;
}
