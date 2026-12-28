/* FILE 2 ONLY | game > enemies > zombie > zombie_18_f2.c */
/* Zombie (type 1). */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
#include "options.h"
#include "actor_f2.h"
#include "ver.h"
#include "enemy.h"
#include "vu0.h"

void Zombie_SetMotionBlend(Thing *t, s32 motion, s8 mode);
void activate_actor_animation_track_banks(Thing *t);
extern f32 D_249310;
s32 tick_actor_animation_tracks_candidate(ActorF2 *a, f32 speed);
void Enemy_SaveStateAndEndAction(ActorF2 *a);
void f2_func_00687AD0(ActorF2 *a);
void Enemy_EndAction(ActorF2 *a);

extern EnemySet gEnemySets[];
extern void (*D_00726B80[])(ActorF2 *);
void *lookup_record_route_sequence_for_type_bank_and_selector_candidate(void *rec);
void advance_record_route_cursor_and_wrap_at_negative_sentinel_candidate(void *rec, void *seq);
void Enemy_PickRoutePoint(Vec3 *out, s32 node, s32 scen);
void EnemySet_MoveThroughLinkAndTell(ActorF2 *a, void *b, s32 c, s16 d);
void Enemy_EnterState(ActorF2 *a, s32 state,
                                                                                                  s32 x);
/* match: no prototype, func_0067BB30 passes a flag word as the third argument. */
s32 conditionally_encode_actor_action_and_flush_changed_record_candidate();
s32 classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(u8 id);

/* Clears byte 0xD40 and the nine halfwords from 0xD46 to 0xD57.
   File 2 only. */
/* match: opt_propagation off; with it on, the stores use $zero instead of the masked u8. */
#pragma push
#pragma opt_propagation off

void Zombie_HoldAtPlace();
void Zombie_PlacedGrabHold();
void Zombie_PlacedGrabStart();
void Zombie_PlacedGrabWait();
void func_0067BB30(ActorF2 *a);
void func_0067BBD0();

/* Zombie_PlacedGrab */
void (*gZombiePlacedGrabPieces[6])(ActorF2 *) = {
    (void (*)(ActorF2 *))Zombie_PlacedGrabStart, (void (*)(ActorF2 *))Zombie_PlacedGrabWait,
    (void (*)(ActorF2 *))Zombie_PlacedGrabHold, (void (*)(ActorF2 *))Zombie_HoldAtPlace,
    (void (*)(ActorF2 *))func_0067BB30, (void (*)(ActorF2 *))func_0067BBD0,
};

void func_005E9C10(Thing *t) {
    u8 z = 0;

    FIELD(t, u8, 0xD40) = z;
    FIELD(t, s16, 0xD4A) = z;
    FIELD(t, s16, 0xD48) = z;
    FIELD(t, s16, 0xD46) = z;
    FIELD(t, s16, 0xD56) = z;
    FIELD(t, s16, 0xD54) = z;
    FIELD(t, s16, 0xD52) = z;
    FIELD(t, s16, 0xD50) = z;
    FIELD(t, s16, 0xD4E) = z;
    FIELD(t, s16, 0xD4C) = z;
}
#pragma pop

/* Slows the actor's motion by D_249310 a frame down to normal speed; when the timer at 0xE has counted enough passes of
   it, saves the state and starts the next action.
   File 2 only. */
void func_00676100(ActorF2 *a) {
    f32 speed;
    s16 left;

    speed = a->unkC5C - D_249310;
    a->unkC5C = speed;
    if (speed <= 1.0f) {
        a->unkC5C = 1.0f;
    }
    if ((s8)tick_actor_animation_tracks_candidate(a, a->unkC5C) == 2) {
        left = a->timer1 - 1;
        a->timer1 = left;
        if (left <= 0) {
            Enemy_SaveStateAndEndAction(a);
        }
    }
}

/* Counts two timers down. The end of the second picks the next action; until then, each pass of the motion after the
   first has ended lets f2_func_00687AD0 look for a target.
   File 2 only. */
void Zombie_PauseTick(ActorF2 *a) {
    s16 left;

    left = a->timer0 - 1;
    a->timer0 = left;
    if (left <= 0) {
        a->timer0 = 0;
    }
    left = a->timer1 - 1;
    a->timer1 = left;
    if (left < 0) {
        Enemy_EndAction(a);
        return;
    }
    if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) == 2 && a->timer0 <= 0) {
        f2_func_00687AD0(a);
    }
}

/* The same as SeveredArms_HoldStep for another enemy kind, which enters state 2 step 7 instead of running the handler.
   File 2 only.
   */
void Zombie_PlacedGrab(ActorF2 *a) {
    ActorF2 *target = a->target;

    a->moveFlags = 0x2C;
    a->enemyFlags |= 0x2000;
    a->unkC9E = 1;
    if (target->motionKind != 0xB0 && a->act[2] > 1 && a->act[2] < 5) {
        Enemy_EnterState(a, 2, 7);
        a->enemyFlags &= ~0x2000;
    } else {
        D_00726B80[a->act[2]](a);
    }
}

/* Plays the motion out, then answers the target with 2 (byte 0xB36), enters state 5 step 0x11, sets byte 0xC48 to match
   and sends the action record.
   File 2 only. */
void func_0067BB30(ActorF2 *a) {
    ActorF2 *target;
    u32 flags;

    target = a->target;
    a->unkC9E = 0;
    a->noHitTimer = 0xFF;
    if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) == 1) {
        target->unkB36 = 2;
        Enemy_EnterState(a, 5, 0x11);
        flags = a->enemyFlags;
        a->enemyFlags = flags & ~0x2000;
        a->unkC48 = 0x11;
        conditionally_encode_actor_action_and_flush_changed_record_candidate(a, 0x32, flags);
    }
}

/* Plays the motion and picks the next step by the state of the door at 0xAD0: 3 for states 1 and 6, 6 for states 2 to
   4.
   File 2 only. */
void Zombie_DoorRecheck(ActorF2 *a) {
    a->moveFlags = 5;
    tick_actor_animation_tracks_candidate(a, 1.0f);
    switch (classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(a->doorId)) {
    case 1:
    case 6:
        a->act[2] = 3;
        break;
    case 2:
    case 3:
    case 4:
        a->act[2] = 6;
        break;
    case 0:
    case 5:
    default:
        break;
    }
}

/* Moves the enemy to its next step, starts motion 0 and sets unkC37.
   File 2 only. */
void Zombie_OpenDoorStart(Thing *t) {
    t->act[2]++;
    Zombie_SetMotionBlend(t, 0, 0);
    activate_actor_animation_track_banks(t);
    t->unkC37 = 1;
}

/* Takes the first route point of a node for the actor, advances its set's route, stores the arrival with a random one
   of eight offsets and enters state 7 step 2.
   File 2 only. */
void Zombie_MoveThroughDoor(ActorF2 *a, s8 node, void *rec) {
    void *seq;
    Vec3 pt;

    seq = lookup_record_route_sequence_for_type_bank_and_selector_candidate(&gEnemySets[a->unkBB0]);
    if (seq != NULL) {
        advance_record_route_cursor_and_wrap_at_negative_sentinel_candidate(&gEnemySets[a->unkBB0], seq);
    }
    Enemy_PickRoutePoint(&pt, node, (s8)((ActorAltF2 *)a)->unk1E2);
    EnemySet_MoveThroughLinkAndTell(a, rec, 0x23,
                                                                                (s16)(random_number(1) & 7));
    Enemy_EnterState(a, 7, 2);
}

/* Clears byte 0xD04 and the nine halfwords from 0xCF2 to 0xD03.
   File 2 only. */
/* match: opt_propagation off; with it on, the stores use $zero instead of the masked u8. */
#pragma push
#pragma opt_propagation off
void func_00688410(Thing *t) {
    u8 z = 0;

    FIELD(t, u8, 0xD04) = z;
    FIELD(t, s16, 0xCF6) = z;
    FIELD(t, s16, 0xCF4) = z;
    FIELD(t, s16, 0xCF2) = z;
    FIELD(t, s16, 0xD02) = z;
    FIELD(t, s16, 0xD00) = z;
    FIELD(t, s16, 0xCFE) = z;
    FIELD(t, s16, 0xCFC) = z;
    FIELD(t, s16, 0xCFA) = z;
    FIELD(t, s16, 0xCF8) = z;
}
#pragma pop
