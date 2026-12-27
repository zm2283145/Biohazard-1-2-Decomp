/* FILE 1 ONLY | game > player > push and scripted > push_and_scripted_f1.c */
/* GAME.BIN (File 1): actor turn, approach, roam, glide, fade and relocation states. */

#include "common.h"
#include "ver.h"
#include "object.h"

/* The members of an actor that object.h does not name yet. */
typedef struct {
    u8 pad0[CHR(0xCB0)];
    u8 unkCB0;
} ObjectView;
extern u32 D_0023BE14;
extern DrawObjFull gPlayers[];

void activate_actor_animation_track_banks(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);

s8 classify_actor_room_grid_object_direction_interaction_candidate(u8 id, DrawObjFull *o);

/* Starts action 1 with the given step.
   File 1 only. */
static inline void StartObjectAction(DrawObjFull *o, u8 step) {
    o->act[0] = 1;
    o->act[1] = step;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o);
}

/* Settles who owns a room object several players push: an actor without an object restarts action 1 in motion 0x2050; one next to another pusher of the same object follows that actor's step, or (at step 3) takes the object itself. Returns 1 when it started an action.
   File 1 only. */
s32 route_shared_room_object_flag_owner_and_phase3_direction_candidate(DrawObjFull *o) {
    u8 i;
    u8 id = ((ObjectView *)o)->unkCB0;

    if (id == 0) {
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return 1;
    }
    for (i = 0; i < D_0023BE14; i++) {
        if (o->kind != i) {
            if ((gPlayers[i].status & 0x04000000) && id == ((ObjectView *)&gPlayers[i])->unkCB0) {
                switch (classify_actor_room_grid_object_direction_interaction_candidate(id, o)) {
                case 0:
                    break;
                case 1:
                    StartObjectAction(o, 0xB1);
                    return 1;
                case 2:
                    StartObjectAction(o, 0xB1);
                    return 1;
                case 3:
                    StartObjectAction(o, 0xB1);
                    return 1;
                case 4:
                    break;
                }
                {
                    /* match: the other actor's step byte as an array of its own, so it is re-read after the store */
                    u8 (*steps)[CHARACTER_SIZE] = (u8 (*)[CHARACTER_SIZE])((u8 *)gPlayers + 9);

                    switch (steps[i][0]) {
                    case 0xB2:
                        o->act[0] = 1;
                        o->act[1] = steps[i][0];
                        o->act[2] = 0;
                        o->act[3] = 0;
                        Char_SaveStart(o);
                        return 1;
                    }
                }
                if (gPlayers[i].motionKind != 8) {
                    StartObjectAction(o, 0xB1);
                    return 1;
                }
                return 0;
            }
        }
    }
    if (o->act[2] == 3) {
        switch (classify_actor_room_grid_object_direction_interaction_candidate(id, o)) {
        case 0:
            o->status |= 0x04000000;
            StartObjectAction(o, 0xB2);
            return 1;
        case 1:
            StartObjectAction(o, 0xB0);
            return 1;
        case 2:
            StartObjectAction(o, 0xB1);
            return 1;
        case 3:
            StartObjectAction(o, 0xB1);
            return 1;
        case 4:
            StartObjectAction(o, 0xB1);
            return 1;
        }
    }
    return 0;
}

/* Gives up a shared room object when another player holding the same one has a lower player number: an actor without an object restarts action 1 in motion 0x2050; one that lost the arbitration ends step 3 by starting action 1/0xB4. Returns 1 when it started an action.
   File 1 only. */
s32 arbitrate_shared_object(DrawObjFull *o) {
    u8 i;
    DrawObjFull *other;
    ObjectView *v = (ObjectView *)o;

    if (v->unkCB0 == 0) {
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return 1;
    }
    if (o->status & 0x04000000) {
        for (i = 0; i < D_0023BE14; i++) {
            if (o->kind != i) {
                other = &gPlayers[i];
                if ((other->status & 0x04000000) && v->unkCB0 == ((ObjectView *)other)->unkCB0
                        && other->kind < o->kind) {
                    o->status &= ~0x04000000;
                }
            }
        }
    }
    if (o->act[2] == 3) {
        o->act[0] = 1;
        o->act[1] = 0xB4;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* Joins a push of a shared room object: an actor without an object stands again in motion 0x2050, one whose flags
   word (0xF80) lacks bit 0 goes to step 0xB1. When another player already pushes the same object it follows that
   player's step 0xB2 or goes to 0xB1; otherwise the side it stands on picks step 0xB2 (and it holds the object),
   0xB0 or 0xB1. Returns 1 when it started an action.
   File 1 only. */
s32 Char_JoinSharedObjectPush(DrawObjFull *o) {
    u8 i;
    u8 id = ((ObjectView *)o)->unkCB0;

    if (id == 0) {
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return 1;
    }
    if (!(FIELD(o, u32, CHR(0xF80)) & 1)) {
        StartObjectAction(o, 0xB1);
        return 1;
    }
    for (i = 0; i < D_0023BE14; i++) {
        if (o->kind != i) {
            if ((gPlayers[i].status & 0x04000000) && id == ((ObjectView *)&gPlayers[i])->unkCB0) {
                {
                    /* match: the other actor's step byte as an array of its own, so it is re-read after the store */
                    u8 (*steps)[CHARACTER_SIZE] = (u8 (*)[CHARACTER_SIZE])((u8 *)gPlayers + 9);

                    switch (steps[i][0]) {
                    case 0xB2:
                        o->act[0] = 1;
                        o->act[1] = steps[i][0];
                        o->act[2] = 0;
                        o->act[3] = 0;
                        Char_SaveStart(o);
                        return 1;
                    }
                }
                if (gPlayers[i].motionKind != 8) {
                    StartObjectAction(o, 0xB1);
                    return 1;
                }
                return 0;
            }
        }
    }
    switch (classify_actor_room_grid_object_direction_interaction_candidate(id, o)) {
    case 0:
        o->status |= 0x04000000;
        StartObjectAction(o, 0xB2);
        return 1;
    case 1:
        StartObjectAction(o, 0xB0);
        return 1;
    case 2:
        StartObjectAction(o, 0xB1);
        return 1;
    case 3:
        StartObjectAction(o, 0xB1);
        return 1;
    case 4:
        StartObjectAction(o, 0xB1);
        return 1;
    }
    return 0;
}
