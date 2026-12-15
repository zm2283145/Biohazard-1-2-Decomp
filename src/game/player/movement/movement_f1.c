/* FILE 1 ONLY | game > player > movement > movement_f1.c */
/* GAME.BIN (File 1): animation clip sound and collision schedules. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "enemy.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "options.h"

s32 is_session_submode_1_or_2(void);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
void Char_SaveStart(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void activate_actor_animation_track_banks(DrawObjFull *o);

/* Takes the server's answer to a pending pickup request: an accepted one moves the action to step 4, a refused or expired one returns the actor to its first action. Returns 1 when the action changed. */
s32 consume_sequenced_action_latch_or_expire_to_primary_idle_candidate(DrawObjFull *o);
#ifdef NON_MATCHING   /* 3 words (80 against 82): the original keeps the final return 0 as its own block after return 1 (an extra jump and a nop in the branch delay slot); the compile fills the delay slot and drops the block, so it is 2 words shorter */
s32 consume_sequenced_action_latch_or_expire_to_primary_idle_candidate(DrawObjFull *o) {
    s16 left;

    if (!is_session_submode_1_or_2()) {
        return 0;
    }
    switch (o->unkB34) {
    case 1:
        o->act[3] = 1;
        break;
    case 2:
        o->act[3] = 2;
        break;
    }
    o->unkB34 = 0;
    if (o->unkB35 != o->unkDA7) {
        o->act[3] = 0;
    }
    if (o->act[2] != 3 && o->act[2] != 2) {
        return 0;
    }
    if (o->act[3] == 1) {
        o->act[2] = 4;
        serialize_actor_state_message_candidate(o, 1);
        return 1;
    }
    left = o->unkC - 1;
    o->unkC = left;
    if (left == 0 || o->act[3] == 2) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return 1;
    } else {
        return 0;
    }
}
#endif
typedef struct {
    u16 s[16];
} WalkStepSet;
extern WalkStepSet D_006DD930[];
s32 return_one_actor_action_admission_stub(void);
void Char_SaveStart(DrawObjFull *o);

/* Ends a walking state: while the held buttons do not include bit 1, picks a step set by the actor's kind and, when button 8 or 4 is held, switches to that set's step; with neither held it leaves the phase (0xFF). Returns 1 when it acted. */
s32 leave_walk_state(DrawObjFull *o) {
    u8 row;

    if (!(o->ctrl.cur & 2)) {
        if (!return_one_actor_action_admission_stub()) {
            return 0;
        }
        switch (o->unk54F) {
        case 3:
        case 1:
        case 2:
        case 4:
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
        if (o->ctrl.cur & 8) {
            o->act[0] = 1;
            o->act[1] = D_006DD930[row].s[1];
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        if (o->ctrl.cur & 4) {
            o->act[0] = 1;
            o->act[1] = D_006DD930[row].s[2];
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        o->act[2] = 0xFF;
        return 1;
    }
    return 0;
}
