/* FILE 2 ONLY | game > player > player_47_f2.c */
/* Player. */

#include "common.h"
#include "object.h"
#include "game.h"
#include "doormot.h"
#include "actor_f2.h"

/* One motion of a list (motion 0xFFFF ends it). */
typedef struct MotRec {
    s32 motion;
    f32 start;
    f32 blend;
} MotRec;

s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s32 motion, f32 start, f32 blend);
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

/* The motion being played, kept at 0xBA4.
   match: read through an integer address; plain member reads compile to 3 instructions fewer. */
#define REC(o) (*(MotRec **)((s32)(o) + 0xBA4))

/* Puts the character back in action 1 with the idle motion 0x2050. */
#define RETURN_TO_ACTION_ONE_IDLE(o, blend) \
    (o)->motionKind = 0; \
    (o)->unk548 &= ~1; \
    (o)->act[0] = 1; \
    (o)->act[1] = 0; \
    (o)->act[2] = 1; \
    (o)->act[3] = 0; \
    Char_SaveStart(o); \
    Char_StartMotion(o, 0x2050, 0.0f, blend); \
    activate_actor_animation_track_banks(o)

void func_00703A60(void);

extern u32 D_0048AC10[];

MotRec D_006DF0A0[2] = {
    {8246, 0.0f, 8.0f},
    {65535, 0.0f, 0.0f},
};

MotRec D_006DF0C0[5] = {
    {12351, 0.0f, 8.0f}, {12362, 0.0f, 8.0f}, {12360, 0.0f, 8.0f}, {12352, 0.0f, 8.0f}, {65535, 0.0f, 0.0f},
};

/* Plays the list of motions of action 1 step 0x21 or 0x22, turning a remote player by the stored step meanwhile, then
   returns the character to idle.
   File 2 only. */
void actor_action_one_states21_22_motion(DrawObjFull *o) {
    o->moveFlags |= 0xD;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
    case 1:
        o->act[2]++;
        switch (o->act[1]) {
        case 0x21:
            o->motionKind = 0x12;
            FIELD(o, MotRec *, 0xBA4) = D_006DF0A0;
            break;
        case 0x22:
            o->motionKind = 0x13;
            FIELD(o, MotRec *, 0xBA4) = D_006DF0C0;
            break;
        }
    case 2:
        o->act[2]++;
        o->motionSpeed = 1.0f;
        Char_StartMotion(o, (s16)REC(o)->motion, REC(o)->start, REC(o)->blend);
        FIELD(o, MotRec *, 0xBA4) += 1;
        if (o->kind != gGame.playerNo) {
            *(s16 *)o->unkC4E = 0;
            o->timer0 = 0;
        }
        break;
    case 3:
        if (o->timer0 != 0) {
            o->timer0--;
            o->unk92 += *(s16 *)o->unkC4E;
        }
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) > 0) {
            o->act[2]++;
        }
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) > 0) {
            if (REC(o)->motion == 0xFFFF) {
                o->act[2]++;
            } else {
                Char_StartMotion(o, (s16)REC(o)->motion, REC(o)->start, REC(o)->blend);
                FIELD(o, MotRec *, 0xBA4) += 1;
            }
        }
        break;
    case 5:
        RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        break;
    }
}

/* Clears the actor's transition bytes and counts one more transition.
   File 2 only. */
static void func_00703840(ActorF2 *a) {
    a->unkFEC = 0;
    a->unk1168++;
    a->unkFEE = 0;
    a->unkFEF = 0;
}

/* Raises flag 0x4000, resets the step and shows the actor when flag 0x8000000 is clear, and runs the two follow-up
   steps when bit 0x400 of the global flags is set.
   File 2 only. */
void func_00703860(ActorF2 *a) {
    a->unkBB8 |= 0x4000;
    ActorF2_EnterState(a, 0);
    if (D_0048AC10[1] & 0x400) {
        func_00703840(a);
        func_00703A60();
    }
}

/* Sets the actor up for the pose 0x65B in state 8 and runs the two follow-up steps.
   File 2 only. */
void func_007038F0(ActorF2 *a) {
    a->unkBB8 |= 0x4000;
    a->moveFlags &= ~1;
    a->unkBB8 |= 0x10000000;
    a->noHitTimer = 0xFF;
    a->unkFF0 = 0x65B;
    a->unkFF2 = 0;
    a->unk1167 = 1;
    a->unkFE8 = 1;
    a->unkFD3 = 0xFF;
    ActorF2_EnterState(a, 8);
    a->hp = 2;
    func_00703840(a);
    func_00703A60();
}
