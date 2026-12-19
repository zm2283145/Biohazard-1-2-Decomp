/* FILE 2 ONLY | game > not sorted yet > not_sorted_yet_f2.c */
/* Not sorted yet. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"
#include "effect.h"
#include "item.h"
#include "options.h"
#include "message.h"
#include "actor_f2.h"
#include "cri.h"
#include "sce.h"
#include "job.h"
#include "vu0.h"

s32 initialize_record_route_work_phase_from_flags_candidate(void *a, void *b);
s32 func_006B2460(void *a, void *b);

extern DrawObjFull gPlayers[];
void *func_005B2910(s32 id, void *m, f32 *ofs, s32 counter);
extern u16 D_003AEF56[];
extern u8 D_003AEF75[];
void Char_SaveStart(DrawObjFull *o);
void func_005B7E40(void *t);

typedef struct {
    u8 pad[0xC0];
} ObjC4;

extern ObjC4 D_003B2290[0x80];
extern ObjC4 *D_00386410[0x80];
extern Thing *D_003937A0[0x40];
extern s32 D_0023BD8C;
extern s32 gZoneList;
extern f32 D_006D6CF0[];

Obj250L *Effect_SpawnSurfaceEffect(Thing *t, s32 kind, f32 *pos);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
extern s32 D_0071A350[];
void Effect_UpdateSimple(Obj250L *e);
Obj250L *Effect_Spawn();
void Effect_SetDefaultTint(Obj250L *p);
void dispatch_actor_secondary_action_immediately_candidate(DrawObjFull *o);
void Player_StepHeldStill(DrawObjFull *o);
void Npc_StepWay(DrawObjFull *o);
void Char_TakePendingHit(DrawObjFull *o);
s32 Char_DropHeldItems(DrawObjFull *o, s32 a);
extern DrawObjFull *gNpcList;
void func_00637630(DrawObjFull *o);
void Enemy_MoveAllOntoFloor(void);
extern void *D_0074ECF0[];
extern void *D_00750ED0[];
extern void *D_0074FDC0[];
extern void *D_00750440[];
extern void *D_24A628[];
extern void *D_0076AE20[];
void Effect_FreePartsAndSlotBF2(s32 sound);
void Effect_FreePartsAndSlotCF2(s32 sound);
void Effect_FreePartsAndSlotDF2(s32 sound);

void Enemy_UpdatePlayerInterest(Thing *t, f32 c, s32 a, f32 d, s32 b);
s32 Thing_PickTarget(Thing *t, s32 a);
void func_00548E30(Thing *t, s32 a);
void func_00548D70(Thing *t, s32 a);
void activate_actor_animation_track_banks(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
extern void (*D_0071A2E0[])(Thing *);
s32 refresh_variant_f_contact_and_priority_target_returning_boolean_candidate(Thing *t);
f32 read_category_resource_float_at_bba_index(Thing *t);

void Enemy_PlaySoundAtFrame(s32 id, Thing *t, s32 a, s32 b, f32 speed);

#define ENTER_ACTION_ONE(o, kind) \
    (o)->act[0] = 1; \
    (o)->act[1] = (kind); \
    (o)->act[2] = 0; \
    (o)->act[3] = 0

extern u8 *D_00313814[];
extern Obj250L *D_0024AF94;
void func_005B1210(f32 a);
void Job_Clear(void *j);
void func_005521C0(void);
void Job_SetStepOfOwnJob(void *h, s32 category, s32 phase);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
extern void (*D_007173F0[])(Thing *);
extern u8 gFrameStep;
void func_00551560(Thing *t);
void func_005511F0(Thing *t);

/* The task as this reads it. */
typedef struct {
    s8 active;          /* 0x00 */
    s8 visible;         /* 0x01 */
    u8 kind;            /* 0x02 */
    u8 slot;            /* 0x03: the item slot it mirrors */
    u8 pad4[4];
    u8 state;           /* 0x08 */
    u8 pad9[2];
    u8 step;            /* 0x0B: the owner's step it was made in */
    u8 padC[6];
    s16 life;           /* 0x12 */
    u8 pad14[0x28 - 0x14];
    DrawObjFull *owner; /* 0x28 */
    u8 pad2C[0x38 - 0x2C];
    f32 pos[3];         /* 0x38 */
    u8 pad44[0x50 - 0x44];
    Mat44 mat;          /* 0x50 */
    u8 pad90[0x115 - 0x90];
    u8 flags;           /* 0x115 */
} MirrorTask;
extern void (*D_0071A190[])(Thing *t);

void Actor_QueueReaction(void *o, u8 code);

extern Job D_00387890[];
void func_005719B0(Job *j, DrawObjFull *o);

/* Where the character is told to go (unkFDC) and the yaw to take there; object.h's File 2 layout has them 4 bytes too
   low. */
#define WAY_POS(o) ((f32 *)((u8 *)(o) + 0xFFC))
#define WAY_YAW(o) FIELD(o, s16, 0x1014)

void Char_RunKindStep(DrawObjFull *o);
s32 classify_explicit_target_yaw_against_actor_into_four_action_codes_candidate(DrawObjFull *o, s16 ang, s16 w);
u8 Char_GetStepToward(DrawObjFull *o, f32 *to, s16 tol);
f32 Char_GetFloorDistance(DrawObjFull *o, f32 *to);
void Char_TurnToward(DrawObjFull *o, s32 a);

void PointToPoint(f32 *out, const f32 *a, const f32 *b);

void func_0059D490(void *o, u8 model);

s32 Char_TakeMotionChange(DrawObjFull *o);
s32 is_locally_controlled_actor(DrawObjFull *o);
void request_class0_actor_sound(DrawObjFull *o, s32 a);

/* Sets up a route for step 0: the usual way for variant 0, another way for variant 1. Returns its result, 0 for any
   other step or variant. One of two identical copies.
   File 2 only. */
s32 func_00545410(void *a, void *b, u8 x, u8 y) {
    s32 r = 0;

    if (y == 0) {
        switch (x) {
        case 0:
            r = initialize_record_route_work_phase_from_flags_candidate(a, b);
            break;
        }
    }
    if (y == 1) {
        switch (x) {
        case 0:
            r = func_006B2460(a, b);
            break;
        }
    }
    return r;
}

/* The same as func_00545410 (the second of two identical copies).
   File 2 only. */
s32 func_005454A0(void *a, void *b, u8 x, u8 y) {
    s32 r = 0;

    if (y == 0) {
        switch (x) {
        case 0:
            r = initialize_record_route_work_phase_from_flags_candidate(a, b);
            break;
        }
    }
    if (y == 1) {
        switch (x) {
        case 0:
            r = func_006B2460(a, b);
            break;
        }
    }
    return r;
}

/* Returns the entry for the given index of the current scenario's callback table, or NULL for a scenario without a
   table.
   File 2 only. */
void *resolve_scenario_callback_pointer(u8 idx) {
    switch (gOptions.scenario) {
    case 6:
        return D_0074ECF0[idx];
    case 0xA:
        return D_00750ED0[idx];
    case 0xF:
        return D_0074FDC0[idx];
    case 0x1A:
        return D_00750440[idx];
    case 0x1E:
        return D_24A628[idx];
    case 0x28:
        return D_0076AE20[idx];
    }
    return NULL;
}

/* Releases an effect's matrix records and returns its slot to the pool. One of four identical copies that different
   effect tables point at.
   File 2 only. */
void Effect_FreePartsAndSlotAF2(s32 sound) {
    Effect_ReleaseParts(sound);
    Effect_Free(sound);
}

/* Releases an effect's matrix records and returns its slot to the pool. One of four identical copies that different
   effect tables point at.
   File 2 only. */
void Effect_FreePartsAndSlotBF2(s32 sound) {
    Effect_ReleaseParts(sound);
    Effect_Free(sound);
}

/* Releases an effect's matrix records and returns its slot to the pool. One of four identical copies that different
   effect tables point at.
   File 2 only. */
void Effect_FreePartsAndSlotCF2(s32 sound) {
    Effect_ReleaseParts(sound);
    Effect_Free(sound);
}

/* Updates the enemy's interest in the players, plays one of two motions and counts down its wait; when it picks a
   target within range it reacts to it.
   File 2 only. */
void Enemy_WaitLookingForTarget(Thing *t) {
    s32 n;

    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0xD);
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_00548E30(t, (t->act[3] & 1) + 0x64);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            n = t->timer0 - 1;
            t->timer0 = n;
            if ((s16)n < 0) {
                t->act[2] = 0;
            }
        } else if (Thing_PickTarget(t, 0xFA)) {
            func_00548D70(t, 2);
        }
        break;
    }
}

/* Plays the sounds of motions 100 and 101 at their frames.
   File 2 only. */
void Enemy_PlayWaitMotionSounds(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x64:
        Enemy_PlaySoundAtFrame(0x14, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x64, t, 0, 2, speed);
        break;
    case 0x65:
        Enemy_PlaySoundAtFrame(0x28, t, 0, 2, speed);
        break;
    }
}

/* Puts in `out` the point at distance r1 from a toward b and returns 1, unless b is further than r1 + r2 away (then
   returns 0).
   File 2 only. */
s32 Math_PointTowardIfInReach(f32 *a, f32 *b, f32 *out, f32 r1, f32 r2) {
    Vec3 dir;

    if (r1 + r2 < flAbs(flvecCalcDistance(a, b))) {
        return 0;
    }
    dir.x = b[0] - a[0];
    dir.y = b[1] - a[1];
    dir.z = b[2] - a[2];
    flvecNormalize((f32 *)&dir);
    out[0] = a[0] + dir.x * r1;
    out[1] = a[1] + dir.y * r1;
    out[2] = a[2] + dir.z * r1;
    return 1;
}

/* Puts the character in action 1, step 217 and saves where it started. A File 2 copy of Char_StartStepD9.
   File 2 only. */
void Char_StartStepD9F2(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xD9);
    Char_SaveStart(o);
}

/* Puts the character in action 1, step 219 and saves where it started. A File 2 copy of Char_StartStepDB.
   File 2 only. */
void Char_StartStepDBF2(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xDB);
    Char_SaveStart(o);
}

/* Puts the character in action 1, step 223 (variant 0), saves where it started and tells the other players. A File
   2 copy of Char_StartStepDFSynced.
   File 2 only. */
void Char_StartStepDFSyncedF2(Thing *t) {
    t->act[0] = 1;
    t->act[1] = 0xDF;
    t->act[2] = 0;
    t->act[3] = 0;
    Char_SaveStart((DrawObjFull *)t);
    t->act[3] = 0;
    serialize_actor_state_message_candidate((DrawObjFull *)t, 3);
}

/* The same as Char_StartStepDFSyncedF2 with variant 1.
   File 2 only. */
void Char_StartStepDFSyncedVariant1(Thing *t) {
    t->act[0] = 1;
    t->act[1] = 0xDF;
    t->act[2] = 0;
    t->act[3] = 0;
    Char_SaveStart((DrawObjFull *)t);
    t->act[3] = 1;
    serialize_actor_state_message_candidate((DrawObjFull *)t, 3);
}

/* Returns the model number at index `id` of the room data's table of 16, or 0 for an index above 15.
   File 2 only. */
s32 resolve_resource_byte_id_table16(u8 id) {
    if (id >= 16) {
        return 0;
    }
    return (*(u8 **)(D_00313814[0] + 0x8000))[id];
}

/* Sets the enemy's flags by its health, runs the function for its current action and tells the other players what
   changed.
   File 2 only. */
void Enemy_RunActionTableAndTell(Thing *t) {
    t->moveFlags = 0x17;
    t->noFloor = 1;
    t->tellOthers = 0;
    if (t->unk4 == 0) {
        t->enemyFlags &= ~0x100;
        if (t->hp <= 0) {
            t->enemyFlags |= 0x201;
        } else {
            t->enemyFlags &= ~0x201;
        }
    }
    D_007173F0[t->act[0]](t);
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->tellOthers);
}

/* With no health left the enemy is made unhittable (its no-hit timer set to 255); otherwise it is hittable, runs
   its steps and, when its health runs out, goes to action 3 with a timer and tells the other players.
   File 2 only. */
void Enemy_StepOrDieByHealth(Thing *t) {
    if (t->hp <= 0) {
        t->noHitTimer = 0xFF;
    } else {
        t->noHitTimer = 0;
        func_00551560(t);
        if (t->parts[75]) {
            func_005511F0(t);
        }
        if (t->hp <= 0) {
            t->act[0] = 3;
            t->act[1] = 0;
            t->timer2 = 0x2D / gFrameStep;
            t->tellOthers = 2;
        }
    }
}

/* Calls func_005521C0.
   File 2 only. */
void f2_func_005521B0(void) {
    func_005521C0();
}

/* Shows the character in the first step of its action.
   File 2 only. */
void Char_ShowAtActionStart(DrawObjFull *o) {
    /* match: a one-case switch gives the original's beq-over-jump layout; an if gives a short branch. */
    switch (o->act[0]) {
    case 0:
        o->act[0]++;
        o->visible = 1;
        break;
    }
}

/* Per-frame task: copies the held item's position and matrix while the item has an object and the owner is still in
   action 2 at the step the task started in; otherwise it ends and clears the owner's flag bit 0.
   File 2 only. */
void Effect_FollowHeldItemMuzzleF2(MirrorTask *t) {
    DrawObjFull *owner = t->owner;
    ItemObj *item;

    switch (t->state) {
    case 0:
        t->state++;
        t->visible = 0;
        t->step = owner->act[1];
    case 1:
        if (FIELD(t, u8, 0x13F) != 0 || (item = gRoomItems[t->slot].obj) == NULL || (owner->contactFlags & 1) ||
            owner->act[0] != 2 || owner->act[1] != t->step) {
            t->state++;
            t->flags |= 1;
            t->life = 1;
            owner->contactFlags &= 0xFE;
        } else {
            *(Vec3 *)t->pos = *(Vec3 *)item->pos;
            t->mat = *(Mat44 *)((ItemObj *)gRoomItems[t->slot].obj)->mat;
        }
        break;
    }
}

/* Puts the character in action 1, step 207, saves where it started and tells the other players.
   File 2 only. */
void Char_StartStepCFAndTell(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xCF);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 3);
}

/* Hides the enemy, resets a byte and marks its enemy set dead.
   File 2 only. */
void EnemySet_HideAndMarkDead(DrawObjFull *o) {
    o->visible = 0;
    o->unk31[1] = 0xFF;
    gEnemySetsDead[o->character * 96] |= 1;
}

/* Puts the character in action 1, step 190, saves where it started and tells the other players.
   File 2 only. */
void Char_StartStepBEAndTell(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xBE);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 3);
}

/* Ends the job: a table entry that only calls Job_Clear.
   File 2 only. */
void Job_ClearViaTableEntryF2(void *j) {
    Job_Clear(j);
}

/* Sets the step of the first matching job of kind 3 to 7.
   File 2 only. */
void Job_SendOwnKind3ToStep7(void *h) {
    Job_SetStepOfOwnJob(h, 3, 7);
}

/* Sets the step of the first matching job of kind 4 to 5.
   File 2 only. */
void Job_SendOwnKind4ToStep5F2(void *h) {
    Job_SetStepOfOwnJob(h, 4, 5);
}

/* Starts an interaction job at step 1 and gives the character reaction 5.
   File 2 only. */
void InteractionJob_BeginAtStep1(Job *j, void *o) {
    j->step = 1;
    j->unk5 = 0;
    j->count = 0;
    j->unk7[0] = 0;
    j->unk7[1] = 0;
    j->unk3 = 5;
    Actor_QueueReaction(o, 5);
}

/* Ends the player's job in slot 3 when it is of kind 11, with its count set so that the player is not told.
   File 2 only. */
void route_matching_actor_event_record(DrawObjFull *o) {
    Job *j;

    if (is_session_offline() == 1) {
        j = &gJobs[o->kind][3];
    } else {
        j = D_00387890;
    }
    if (o->kind == j->player && j->active != 0 && j->slot == 3 && j->kind == 11) {
        j->count = 1;
        func_005719B0(j, o);
    }
}

/* A computer-run character's frame: at health 0 it goes down (action 4, dropping what it holds); then it takes its
   pending hit and runs its action, on its own for actions 3 and up and with status 0x8000000, otherwise by its way
   of moving.
   File 2 only. */
void update_command_actor_terminal_flags_then_secondary_or_FB7_dispatch_candidate(DrawObjFull *o) {
    if (o->hp == 0) {
        switch (o->act[0]) {
        case 3:
        case 4:
        case 5:
            break;
        default:
            if (o->flags & 2) {
                o->status |= 0xC0;
                Char_DropHeldItems(o, 0);
                o->motionKind = 0xA0;
                o->act[0] = 4;
                o->act[1] = 1;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
            } else {
                Char_DropHeldItems(o, 0);
                o->motionKind = 0xA0;
                o->act[0] = 4;
                o->act[1] = 0;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
            }
            break;
        }
    }
    Player_StepHeldStill(o);
    if (disabled_feature_query_zero(8)) {
        o->status |= 0x10000000;
    }
    Char_TakePendingHit(o);
    if (o->act[0] >= 3) {
        dispatch_actor_secondary_action_immediately_candidate(o);
        if (o->act[0] < 3) {
            o->wayStep = 0;
            o->unkFB9[0] = 0;
            o->unkFB9[1] = 0;
            o->unkFB9[2] = 0;
        }
        return;
    } else {
        if (o->status & 0x8000000) {
            dispatch_actor_secondary_action_immediately_candidate(o);
        } else {
            Npc_StepWay(o);
        }
    }
}

/* Way 2: turns the character toward its point, then moves to it (step 6) until it is within 20 units.
   File 2 only. */
void tick_FB7_two_point_approach_using_substate_six_candidate(DrawObjFull *o) {
    u8 before = o->act[1];

    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep++;
        o->act[0] = 1;
        o->act[1] = Char_GetStepToward(o, WAY_POS(o), 0x600);
        switch (o->act[1]) {
        case 3:
            o->wayStep = 4;
            o->act[1] = 6;
            break;
        case 1:
            o->wayStep = 2;
            break;
        case 2:
            o->wayStep = 2;
            break;
        case 0x15:
            o->wayStep = 3;
            break;
        }
        if (o->act[1] != before) {
            o->act[3] = 0;
            o->act[2] = 0;
            Char_RunKindStep(o);
        }
        break;
    case 2:
        Char_RunKindStep(o);
        o->act[0] = 1;
        o->act[1] = Char_GetStepToward(o, WAY_POS(o), 0x600);
        if (o->act[1] == 3) {
            o->act[1] = 6;
        }
        if (o->act[1] == 6) {
            o->wayStep = 4;
            o->act[3] = 0;
            o->act[2] = 0;
        }
        break;
    case 3:
        Char_RunKindStep(o);
        if (o->act[1] != 0x15) {
            o->wayStep = 4;
            o->act[0] = 1;
            o->act[1] = 6;
            o->act[3] = 0;
            o->act[2] = 0;
        }
        break;
    case 4:
        if (Char_GetFloorDistance(o, WAY_POS(o)) < 20.0f) {
            o->unkFCC = 0;
        }
        Char_TurnToward(o, 1);
        Char_RunKindStep(o);
        break;
    }
}

/* Way 7: turns the character's back to its point, then moves to it facing away (step 9) until it is within 20
   units.
   File 2 only. */
void tick_FB7_seven_reverse_point_approach_then_face_away_candidate(DrawObjFull *o) {
    u8 before = o->act[1];

    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep++;
        o->act[0] = 1;
        o->act[1] = Char_GetStepToward(o, WAY_POS(o), 0x600);
        switch (o->act[1]) {
        case 3:
            o->wayStep = 3;
            o->act[1] = 0x15;
            break;
        case 1:
            o->wayStep = 2;
            o->act[1] = 2;
            break;
        case 2:
            o->wayStep = 2;
            o->act[1] = 1;
            break;
        case 0x15:
            o->wayStep = 4;
            o->act[1] = 9;
            break;
        }
        if (o->act[1] != before) {
            o->act[3] = 0;
            o->act[2] = 0;
            Char_RunKindStep(o);
        }
        break;
    case 2:
        Char_RunKindStep(o);
        o->act[0] = 1;
        o->act[1] = Char_GetStepToward(o, WAY_POS(o), 0x600);
        switch (o->act[1]) {
        case 3:
            o->act[1] = 0x15;
            break;
        case 1:
            o->act[1] = 2;
            break;
        case 2:
            o->act[1] = 1;
            break;
        case 0x15:
            o->act[1] = 9;
            o->act[3] = 0;
            o->act[2] = 0;
            o->wayStep = 4;
            break;
        }
        break;
    case 3:
        Char_RunKindStep(o);
        if (o->act[1] != 0x15) {
            o->wayStep = 4;
            o->act[0] = 1;
            o->act[1] = 9;
            o->act[3] = 0;
            o->act[2] = 0;
        }
        break;
    case 4:
        if (Char_GetFloorDistance(o, WAY_POS(o)) < 20.0f) {
            o->unkFCC = 0;
        }
        Char_TurnToward(o, 2);
        Char_RunKindStep(o);
        break;
    }
}

/* Way 13: turns the character to the facing it is given, then stands and ends the way.
   File 2 only. */
void tick_FB7_thirteen_align_explicit_command_yaw_and_clear_acknowledgement_candidate(DrawObjFull *o) {
    u8 before = o->act[1];

    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep++;
        o->act[0] = 1;
        o->act[1] = classify_explicit_target_yaw_against_actor_into_four_action_codes_candidate(o, WAY_YAW(o), 0x400);
        switch (o->act[1]) {
        case 3:
            o->wayStep = 4;
            break;
        case 1:
            o->wayStep = 2;
            break;
        case 2:
            o->wayStep = 2;
            break;
        case 0x15:
            o->wayStep = 3;
            break;
        }
        if (o->act[1] != before) {
            o->act[3] = 0;
            o->act[2] = 0;
            Char_RunKindStep(o);
        }
        break;
    case 2:
        Char_RunKindStep(o);
        o->act[0] = 1;
        o->act[1] = classify_explicit_target_yaw_against_actor_into_four_action_codes_candidate(o, WAY_YAW(o), 0x400);
        if (o->act[1] == 3) {
            o->wayStep = 4;
            o->act[3] = 0;
            o->act[2] = 0;
        }
        break;
    case 3:
        Char_RunKindStep(o);
        if (o->act[1] != 0x15) {
            o->wayStep = 4;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[3] = 0;
            o->act[2] = 0;
        }
        break;
    case 4:
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[3] = 0;
        o->act[2] = 0;
        o->unkFCC = 0;
        break;
    }
}

/* Way 15: turns the character to the facing it is given, then moves on (step 6) while it turns toward its point.
   File 2 only. */
void tick_FB7_fifteen_classify_command_yaw_then_point_steer_substate_six_candidate(DrawObjFull *o) {
    u8 before = o->act[1];

    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep++;
        o->act[0] = 1;
        o->act[1] = classify_explicit_target_yaw_against_actor_into_four_action_codes_candidate(o, WAY_YAW(o), 0x600);
        switch (o->act[1]) {
        case 3:
            o->wayStep = 4;
            o->act[1] = 6;
            break;
        case 1:
            o->wayStep = 2;
            break;
        case 2:
            o->wayStep = 2;
            break;
        case 0x15:
            o->wayStep = 3;
            break;
        }
        if (o->act[1] != before) {
            o->act[3] = 0;
            o->act[2] = 0;
            Char_RunKindStep(o);
        }
        break;
    case 2:
        Char_RunKindStep(o);
        o->act[0] = 1;
        o->act[1] = classify_explicit_target_yaw_against_actor_into_four_action_codes_candidate(o, WAY_YAW(o), 0x600);
        if (o->act[1] == 3) {
            o->act[1] = 6;
        }
        if (o->act[1] == 6) {
            o->wayStep = 4;
            o->act[3] = 0;
            o->act[2] = 0;
        }
        break;
    case 3:
        Char_RunKindStep(o);
        if (o->act[1] != 0x15) {
            o->wayStep = 4;
            o->act[0] = 1;
            o->act[1] = 6;
            o->act[3] = 0;
            o->act[2] = 0;
        }
        break;
    case 4:
        Char_TurnToward(o, 1);
        Char_RunKindStep(o);
        break;
    }
}

/* Gives the character a push to a point that lasts `frames` frames (at least 1), with no step or turn of its own
   yet.
   File 2 only. */
void Char_SetPushTo(DrawObjFull *o, f32 *pos, s32 frames) {
    s32 n = 1;

    if (frames != 0) {
        n = (u16)frames;
    }
    o->pushTime = n;
    *(Vec3 *)o->pushEnd = *(Vec3 *)pos;
    o->pushStep[0] = 0.0f;
    o->pushStep[1] = 0.0f;
    o->pushStep[2] = 0.0f;
    o->pushTurn = 0;
}

/* Clears the forced room camera's timer and override kind, and one more flag byte.
   File 2 only. */
void reset_camera_notification_duration(void) {
    D_003AEF56[0] = 0;
    D_003AEF75[0] = 0;
    *(u8 *)0x3B31F7 = 0;
}

/* Tells whether point p is in front of the plane through q with normal n.
   File 2 only. */
s32 Plane_IsPointInFrontF2(f32 *p, f32 *q, f32 *n) {
    f32 w[4];

    PointToPoint(w, p, q);
    return flvecInnerProduct(w, n) > 0.0f;
}

/* Tells whether a position is nearer to the camera than the distance a table gives for the range (measured from 100
   units above the point for ranges over 0); never while the game's hold flag is set.
   File 2 only. */
s32 func_005902F0(f32 *pos, s8 range) {
    Vec3 p;

    if (gGame.unk28 != 0) {
        return 0;
    }
    p = *(Vec3 *)pos;
    if (range > 0) {
        p.y += 100.0f;
    }
    if (flvecCalcDistance(&p.x, gCameraPos) < D_006D6CF0[range]) {
        return 1;
    }
    return 0;
}

/* The same test as func_005902F0 with a longer reach for some characters: range 3 counts as 4 when `alive`
   is 0.
   File 2 only. */
s32 Camera_IsPointInRangeLongReach(f32 *pos, s8 range, u8 alive) {
    Vec3 p;

    if (gGame.unk28 != 0) {
        return 0;
    }
    if (range == 3 && alive == 0) {
        range = 4;
    }
    p = *(Vec3 *)pos;
    if (range > 0) {
        p.y += 100.0f;
    }
    if (flvecCalcDistance(&p.x, gCameraPos) < D_006D6CF0[range]) {
        return 1;
    }
    return 0;
}

/* Clears the pool of 128 zones and lists each one as free.
   File 2 only. */
void Zone_ResetPool(void) {
    u8 i;

    memset(D_003B2290, 0, sizeof(D_003B2290));
    D_0023BD8C = 0;
    gFreeZoneCount = 0x80;
    gZoneList = 0;
    for (i = 0; i < 128; i++) {
        D_00386410[i] = &D_003B2290[i];
    }
}

/* Only passes on to func_0059D490.
   File 2 only. */
void f2_func_0059F8D0(void *o, u8 model) {
    func_0059D490(o, model);
}

/* Takes a character out of play: hides it, sets its flags, empties its health and stops it; for a player it
   announces that it left the room, and this machine's own player also sets a game flag and plays sound 0. One of
   three identical copies.
   File 2 only. */
void Char_RemoveFromPlayA(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->visible = 0;
        o->motionKind = 0xA0;
        o->status |= 0x400140;
        o->unkD10[0] = 1;
        o->hp = 0;
        Char_SaveStart(o);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        if (o->type == 0) {
            announce_own_player_left_room(o->kind);
        }
        if (is_locally_controlled_actor(o) == 1) {
            gGame.unkA7 = 1;
            request_class0_actor_sound(o, 0);
        }
        break;
    case 1:
        break;
    }
}

/* The same as Char_RemoveFromPlayA (the second of three identical copies).
   File 2 only. */
void Char_RemoveFromPlayB(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->visible = 0;
        o->motionKind = 0xA0;
        o->status |= 0x400140;
        o->unkD10[0] = 1;
        o->hp = 0;
        Char_SaveStart(o);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        if (o->type == 0) {
            announce_own_player_left_room(o->kind);
        }
        if (is_locally_controlled_actor(o) == 1) {
            gGame.unkA7 = 1;
            request_class0_actor_sound(o, 0);
        }
        break;
    case 1:
        break;
    }
}

/* Takes a character with no health left out of play: hides it, flags it dead and, for a player, announces that it
   left the room. Unlike Char_RemoveFromPlayA it sets no game flag and plays no sound.
   File 2 only. */
void Char_RemoveFromPlayQuietly(DrawObjFull *t) {
    t->moveFlags |= 0x1F;
    t->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(t)) {
        t->act[2] = 0;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        t->motionKind = 0xA0;
        t->status |= 0x400140;
        t->unkD10[0] = 1;
        t->hp = 0;
        Char_SaveStart(t);
        t->unk4E4[0] = 0;
        t->unk4E4[1] = 0;
        t->unk4E4[2] = 0;
        if (t->type == 0) {
            announce_own_player_left_room(t->kind);
        }
        break;
    case 1:
        break;
    }
}

/* The same as Char_RemoveFromPlayA (the third of three identical copies).
   File 2 only. */
void Char_RemoveFromPlayC(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->visible = 0;
        o->motionKind = 0xA0;
        o->status |= 0x400140;
        o->unkD10[0] = 1;
        o->hp = 0;
        Char_SaveStart(o);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        if (o->type == 0) {
            announce_own_player_left_room(o->kind);
        }
        if (is_locally_controlled_actor(o) == 1) {
            gGame.unkA7 = 1;
            request_class0_actor_sound(o, 0);
        }
        break;
    case 1:
        break;
    }
}

/* Finds the first effect with the given kind in the list; NULL when there is none.
   File 2 only. */
Obj250L *func_005ABAA0(u8 kind) {
    Obj250L *p;

    for (p = D_0024AF94; p != NULL; p = p->next) {
        if (p->unk30 == kind) {
            return p;
        }
    }
    return NULL;
}

/* Runs the collision step on the eight players' characters and every computer-run character, then puts the enemies
   onto the floor.
   File 2 only. */
void func_005A9D20(void) {
    DrawObjFull *n;
    u32 i;

    for (i = 0; i < 8; i++) {
        func_00637630(&gPlayers[i]);
    }
    for (n = gNpcList; n != NULL; n = n->next) {
        func_00637630(n);
    }
    Enemy_MoveAllOntoFloor();
}

/* Clears a character's hits for the frame and, unless it is still in its no-hit wait (255 means never), lists it
   among the hit targets when it has a hit shape.
   File 2 only. */
void reset_actor_contact_result_and_enqueue_collision_shape_with_cooldown_candidate(Thing *t) {
    u8 w;

    t->damage = 0;
    t->staggerDamage = 0;
    t->hitStop = 0;
    t->hitPending = 0;
    t->touched = 0;
    FIELD(t, u8, 0x11B) = 0;
    w = t->noHitTimer;
    if (w != 0) {
        if ((w & 0xFF) != 0xFF) {
            t->noHitTimer = w - 1;
        }
        return;
    }
    if ((u16)D_0023BE08 < 0x40 && t->hitShape != NULL) {
        D_003937A0[(u16)D_0023BE08] = t;
        (*(u16 *)&D_0023BE08)++;
        return;
    }
}

/* Calls func_005B1210 with 1.0.
   File 2 only. */
void func_005B14E0(void) {
    func_005B1210(1.0f);
}

/* Spawns an effect by id with the given matrix, offset and counter.
   File 2 only. */
void *Effect_SpawnWithCounter(s32 id, void *m, f32 *ofs, s32 counter) {
    return func_005B2910(id, m, ofs, counter);
}

/* Updates the enemy's interest in the players (reach 10), then runs the function for its current step.
   File 2 only. */
void Enemy_StepWithInterest10(Thing *t) {
    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0xA);
    D_0071A190[t->act[1]](t);
}

/* Puts the character in action 3, step 7 when a flag is set and step 6 otherwise.
   File 2 only. */
void Char_StartAction3ByFlag(DrawObjFull *o) {
    o->act[0] = 3;
    o->act[2] = 0;
    o->act[3] = 0;
    if (FIELD(o, u8, 0xBBD) != 0) {
        o->act[1] = 7;
    } else {
        o->act[1] = 6;
    }
}

/* Stores x, y and z in a vector.
   File 2 only. */
void func_005BA1A0(f32 *v, f32 x, f32 y, f32 z) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

/* Updates the enemy's interest in the players (reach 4), looks for a target in steps 3 to 6, shows the enemy in
   white at its type's scale on its first frame and runs the function for its current step.
   File 2 only. */
void Enemy_StepWithInterest4(Thing *t) {
    f32 f;

    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 4);
    if (t->act[1] >= 3 && t->act[1] <= 6) {
        refresh_variant_f_contact_and_priority_target_returning_boolean_candidate(t);
    }
    if (t->act[2] == 0) {
        t->visible = 1;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        f = read_category_resource_float_at_bba_index(t);
        t->scale[0] = t->scale[1] = t->scale[2] = f;
    }
    D_0071A2E0[t->act[1]](t);
}

/* Saves the enemy's action and moves it to action 1 with a random step from 0 to 2, and tells the other players.
   File 2 only. */
void choose_variant_f_random_primary_one_state_zero_to_two_candidate(Thing *t) {
    u16 r;

    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = 1;
    r = random_number(1);
    t->act[1] = r % 3;
    t->act[2] = 0;
    t->act[3] = 0;
    func_005B7E40(t);
    t->tellOthers = 1;
}

/* Releases an effect's matrix records and returns its slot to the pool. One of four identical copies that different
   effect tables point at.
   File 2 only. */
void Effect_FreePartsAndSlotDF2(s32 sound) {
    Effect_ReleaseParts(sound);
    Effect_Free(sound);
}

/* Starts an effect at the floor height under a position when that floor is of kind 0x81; an optional vector becomes
   the effect's velocity.
   File 2 only. */
void Effect_SpawnSurfaceEffectOnFloor(f32 *pos, f32 *scale, s32 kind) {
    Vec3 p;
    u8 floor;
    Obj250L *e;

    p = *(Vec3 *)pos;
    p.y = Coll_GetFloorHeight(&p.x, &floor, 0x81);
    if (floor == 0x81) {
        e = Effect_SpawnSurfaceEffect(NULL, kind, &p.x);
        if (e != NULL && scale != NULL) {
            *(Vec3 *)e->velocity = *(Vec3 *)scale;
            e->unk23E |= 4;
        }
    }
}

/* Creates an effect of the given kind at an offset from its owner: the effect id comes from a table by kind, the
   matrix is the owner's and the flags are fixed.
   File 2 only. */
Obj250L *Effect_SpawnSurfaceEffect(Thing *owner, s32 kind, f32 *ofs) {
    Obj250L *p;
    Mat44 *m;
    s32 id;

    id = D_0071A350[kind];
    m = NULL;
    if (owner != NULL) {
        m = (Mat44 *)owner->mtx;
    }
    p = Effect_Spawn(m, ofs, gEffectMasks[id], id, 0, 0x1A193,
        Effect_UpdateSimple);
    if (p != NULL) {
        p->unk4 = kind;
        p->mtxCopy.m[3][2] = 0.0f;
        p->mtxCopy.m[3][1] = 0.0f;
        p->mtxCopy.m[3][0] = 0.0f;
        p->mtxCopy.m[3][3] = 1.0f;
        p->unk23E = 0;
        p->owner = (DrawObjFull *)owner;
        Effect_SetDefaultTint(p);
    }
    return p;
}

/* Puts the character in action 1, step 46, variant 2, and saves where it started.
   File 2 only. */
void Char_StartStep2EVariant2(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x2E);
    Char_SaveStart(o);
    o->act[3] = 2;
    o->unkBD0 = 1;
}

/* Puts the character in action 1, step 46, variant 3, and saves where it started.
   File 2 only. */
void Char_StartStep2EVariant3(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x2E);
    Char_SaveStart(o);
    o->act[3] = 3;
    o->unkBD0 = 1;
}

/* Puts the character in action 1, step 46, variant 4, and saves where it started.
   File 2 only. */
void Char_StartStep2EVariant4(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x2E);
    Char_SaveStart(o);
    o->act[3] = 4;
    o->unkBD0 = 1;
}

/* Puts the character in action 1, step 184, saves where it started and tells the other players.
   File 2 only. */
void f2_func_00601D10(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xB8);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 1);
}
