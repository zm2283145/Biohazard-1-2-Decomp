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

extern DrawObjFull D_00476DD0[];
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
extern s32 D_0023BD90;
extern f32 D_006D6CF0[];

Obj250L *allocate_actor_owned_surface_effect_from_mode_table_candidate(Thing *t, s32 kind, f32 *pos);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
extern s32 D_0071A350[];
void update_effect_with_random_yaw(void);
Obj250L *create_child_render_work_and_optional_parent_matrix_candidate(Mat44 *m, f32 *ofs, s32 a, s32 id, s32 b, s32 c,
    void *update);
void func_005BA250(Obj250L *p);
void dispatch_actor_secondary_action_immediately_candidate(DrawObjFull *o);
void Player_StepHeldStill(DrawObjFull *o);
void Npc_StepWay(DrawObjFull *o);
void Char_TakePendingHit(DrawObjFull *o);
s32 Char_DropHeldItems(DrawObjFull *o, s32 a);
extern DrawObjFull *D_0023BE04;
void func_00637630(DrawObjFull *o);
void walk_secondary_actor_list_apply_collision_and_surface_state_candidate(void);
extern void *D_0074ECF0[];
extern void *D_00750ED0[];
extern void *D_0074FDC0[];
extern void *D_00750440[];
extern void *D_24A628[];
extern void *D_0076AE20[];
void func_00547C30(s32 sound);
void func_00548710(s32 sound);
void func_005BD9B0(s32 sound);

void func_00604750(Thing *t, f32 c, s32 a, f32 d, s32 b);
s32 Thing_PickTarget(Thing *t, s32 a);
void func_00548E30(Thing *t, s32 a);
void func_00548D70(Thing *t, s32 a);
void activate_actor_animation_track_banks(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
extern void (*D_0071A2E0[])(Thing *);
s32 refresh_variant_f_contact_and_priority_target_returning_boolean_candidate(Thing *t);
f32 read_category_resource_float_at_bba_index(Thing *t);

void request_actor_sound_on_primary_animation_frame_crossing_candidate(s32 id, Thing *t, s32 a, s32 b, f32 speed);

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
void set_first_matching_selected_owner_callback_phase_by_category_and_exact_handler_candidate(void *h, s32 category, s32 phase);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
extern void (*D_007173F0[])(Thing *);
extern u8 D_0023BF7C;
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

void publish_actor_pending_interaction_code_candidate(void *o, u8 code);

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

void func_00340410(f32 *out, const f32 *a, const f32 *b);

void func_0059D490(void *o, u8 model);

s32 Char_TakeMotionChange(DrawObjFull *o);
s32 is_locally_controlled_actor(DrawObjFull *o);
void request_class0_actor_sound(DrawObjFull *o, s32 a);

/* Sets up a record's route for step 0: the usual way for variant 0, func_006B2460 for variant 1. Returns its result, 0
   for any other step or variant. */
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

/* Sets up a record's route for step 0: the usual way for variant 0, func_006B2460 for variant 1. Returns its result, 0
   for any other step or variant. */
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

/* Returns the entry of the current scenario's callback table for the given index, or NULL for a scenario without a
   table. */
void *resolve_scenario_callback_pointer(u8 idx) {
    switch (D_00306590.scenario) {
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

/* Releases an effect's matrix records and returns its slot to the pool. */
void func_005477A0(s32 sound) {
    release_render_work_child_matrix_records_candidate(sound);
    func_00620530(sound);
}

/* Releases an effect's matrix records and returns its slot to the pool. */
void func_00547C30(s32 sound) {
    release_render_work_child_matrix_records_candidate(sound);
    func_00620530(sound);
}

/* Releases an effect's matrix records and returns its slot to the pool. */
void func_00548710(s32 sound) {
    release_render_work_child_matrix_records_candidate(sound);
    func_00620530(sound);
}

/* Updates the enemy's interest in the players, plays one of two motions and counts down its wait, reacting to a
   target. */
void func_00548A30(Thing *t) {
    s32 n;

    func_00604750(t, t->unkBCC, t->unkC8C, t->unkBD0, 0xD);
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_00548E30(t, (t->act[3] & 1) + 0x64);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            n = FIELD(t, s16, 0xC) - 1;
            FIELD(t, s16, 0xC) = n;
            if ((s16)n < 0) {
                t->act[2] = 0;
            }
        } else if (Thing_PickTarget(t, 0xFA)) {
            func_00548D70(t, 2);
        }
        break;
    }
}

/* Plays the sounds of motions 0x64 and 0x65 at their frames. */
void func_00548E80(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0x64:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x64, t, 0, 2, speed);
        break;
    case 0x65:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x28, t, 0, 2, speed);
        break;
    }
}

/* Puts in out the point r1 from a toward b and returns 1, unless b is further than r1 + r2 away (then 0). */
s32 func_0054A750(f32 *a, f32 *b, f32 *out, f32 r1, f32 r2) {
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

/* Puts the actor in action 1, substate 0xD9 and saves its start state. */
void func_0054D5C0(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xD9);
    Char_SaveStart(o);
}

/* Puts the actor in action 1, substate 0xDB and saves its start state. */
void func_0054D630(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xDB);
    Char_SaveStart(o);
}

/* Puts the actor in action 1, substate 0xDF, saves its start state and publishes the change. */
void func_0054D6A0(Thing *t) {
    t->act[0] = 1;
    t->act[1] = 0xDF;
    t->act[2] = 0;
    t->act[3] = 0;
    Char_SaveStart((DrawObjFull *)t);
    t->act[3] = 0;
    serialize_actor_state_message_candidate((DrawObjFull *)t, 3);
}

/* Puts the actor in action 1, substate 0xDF, saves its start state, sets its variant to 1 and publishes the
   change. */
void func_0054D6F0(Thing *t) {
    t->act[0] = 1;
    t->act[1] = 0xDF;
    t->act[2] = 0;
    t->act[3] = 0;
    Char_SaveStart((DrawObjFull *)t);
    t->act[3] = 1;
    serialize_actor_state_message_candidate((DrawObjFull *)t, 3);
}

/* Returns the byte at id of the 16-entry table, or 0 for an id above 15. */
s32 resolve_resource_byte_id_table16(u8 id) {
    if (id >= 16) {
        return 0;
    }
    return (*(u8 **)(D_00313814[0] + 0x8000))[id];
}

/* Sets the actor's flags by its health, runs the handler for its action and publishes the change. */
void func_00550E10(Thing *t) {
    t->unk54A = 0x17;
    t->unkBA5 = 1;
    t->unkC36 = 0;
    if (t->unk4 == 0) {
        t->unkC94 &= ~0x100;
        if (t->hp <= 0) {
            t->unkC94 |= 0x201;
        } else {
            t->unkC94 &= ~0x201;
        }
    }
    D_007173F0[t->act[0]](t);
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->unkC36);
}

/* Hides or shows the actor by its health and runs its step; moves it to action 3 when its health is gone. */
void func_00551050(Thing *t) {
    if (t->hp <= 0) {
        t->unk32 = 0xFF;
    } else {
        t->unk32 = 0;
        func_00551560(t);
        if (t->parts[75]) {
            func_005511F0(t);
        }
        if (t->hp <= 0) {
            t->act[0] = 3;
            t->act[1] = 0;
            FIELD(t, s16, 0x10) = 0x2D / D_0023BF7C;
            t->unkC36 = 2;
        }
    }
}

/* Calls func_005521C0. */
void f2_func_005521B0(void) {
    func_005521C0();
}

/* Shows the actor in its first action step. */
void func_00552600(DrawObjFull *o) {
    /* match: a one-case switch gives the original's beq-over-jump layout; an if gives a short branch. */
    switch (o->act[0]) {
    case 0:
        o->act[0]++;
        o->visible = 1;
        break;
    }
}

/* Follows the item thing in the task's slot (its position and matrix) while the item has a thing and the owner is still
   in action 2 at the step the task started in; otherwise ends the task and clears the owner's flag bit 0. */
void func_00552730(MirrorTask *t) {
    DrawObjFull *owner = t->owner;
    ItemObj *item;

    switch (t->state) {
    case 0:
        t->state++;
        t->visible = 0;
        t->step = owner->act[1];
    case 1:
        if (FIELD(t, u8, 0x13F) != 0 || (item = D_003967D0[t->slot].obj) == NULL || (FIELD(owner, u8, 0x115) & 1) ||
            owner->act[0] != 2 || owner->act[1] != t->step) {
            t->state++;
            t->flags |= 1;
            t->life = 1;
            FIELD(owner, u8, 0x115) &= 0xFE;
        } else {
            *(Vec3 *)t->pos = *(Vec3 *)item->pos;
            t->mat = *(Mat44 *)((ItemObj *)D_003967D0[t->slot].obj)->mat;
        }
        break;
    }
}

/* Puts the actor in action 1, substate 0xCF, and sends its state on with code 3. */
void func_005580F0(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xCF);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 3);
}

/* Hides the actor, resets a byte and flags its slot. */
void func_0055B780(DrawObjFull *o) {
    o->visible = 0;
    o->unk31[1] = 0xFF;
    D_0071A075[o->unkB98 * 96] |= 1;
}

/* Puts the actor in action 1, substate 0xBE, and sends its state on with code 3. */
void func_0055B7C0(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xBE);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 3);
}

/* Clears a job. */
void func_0058E230(void *j) {
    Job_Clear(j);
}

/* Sets the callback phase of the first matching owner in category 3 to 7. */
void func_0058E9A0(void *h) {
    set_first_matching_selected_owner_callback_phase_by_category_and_exact_handler_candidate(h, 3, 7);
}

/* Sets the callback phase of the first matching owner in category 4 to 5. */
void func_0058E9B0(void *h) {
    set_first_matching_selected_owner_callback_phase_by_category_and_exact_handler_candidate(h, 4, 5);
}

/* Starts a request job at step 1 and gives the character interaction code 5. */
void initialize_actor_request_task(Job *j, void *o) {
    j->step = 1;
    j->unk5 = 0;
    j->count = 0;
    j->unk7[0] = 0;
    j->unk7[1] = 0;
    j->unk3 = 5;
    publish_actor_pending_interaction_code_candidate(o, 5);
}

/* Ends the player's job in slot 3 when it is of kind 11, with its count set so that the player is not told. */
void route_matching_actor_event_record(DrawObjFull *o) {
    Job *j;

    if (is_idle() == 1) {
        j = &D_00387670[o->kind][3];
    } else {
        j = D_00387890;
    }
    if (o->kind == j->player && j->active != 0 && j->slot == 3 && j->kind == 11) {
        j->count = 1;
        func_005719B0(j, o);
    }
}

/* An NPC's frame: at health 0 it goes down (action 4, dropping what it holds); then it takes its pending hit and runs
   its action, on its own for actions 3 and up and with status 0x8000000, otherwise by its way of moving. */
void update_command_actor_terminal_flags_then_secondary_or_FB7_dispatch_candidate(DrawObjFull *o) {
    if (o->unk544 == 0) {
        switch (o->act[0]) {
        case 3:
        case 4:
        case 5:
            break;
        default:
            if (o->unkBA4 & 2) {
                o->unkBA0 |= 0xC0;
                Char_DropHeldItems(o, 0);
                o->unk54F = 0xA0;
                o->act[0] = 4;
                o->act[1] = 1;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
            } else {
                Char_DropHeldItems(o, 0);
                o->unk54F = 0xA0;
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
        o->unkBA0 |= 0x10000000;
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
        if (o->unkBA0 & 0x8000000) {
            dispatch_actor_secondary_action_immediately_candidate(o);
        } else {
            Npc_StepWay(o);
        }
    }
}

/* Way 2: turns the character toward its point, then moves to it (substate 6) until it is within 20 units. */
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

/* Way 7: turns the character's back to its point, then moves to it facing away (substate 9) until it is within 20
   units. */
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

/* Way 13: turns the character to the yaw it is given, then stands and ends the way. */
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

/* Way 15: turns the character to the yaw it is given, then moves on (substate 6) while it turns toward its point. */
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

/* Sets the actor a push to pos that lasts frames frames (at least 1), with no step or turn of its own yet. */
void func_00594380(DrawObjFull *o, f32 *pos, s32 frames) {
    s32 n = 1;

    if (frames != 0) {
        n = (u16)frames;
    }
    o->unkD90 = n;
    *(Vec3 *)o->unkD74 = *(Vec3 *)pos;
    o->unkD80[0] = 0.0f;
    o->unkD80[1] = 0.0f;
    o->unkD80[2] = 0.0f;
    o->unkD8E = 0;
}

/* Clears the camera notification's timer and state and the flag at 0x3B31F7. */
void reset_camera_notification_duration(void) {
    D_003AEF56[0] = 0;
    D_003AEF75[0] = 0;
    *(u8 *)0x3B31F7 = 0;
}

/* Whether p is in front of the plane through q with normal n. */
s32 func_00595E50(f32 *p, f32 *q, f32 *n) {
    f32 w[4];

    func_00340410(w, p, q);
    return flvecInnerProduct(w, n) > 0.0f;
}

/* Tells whether a position is nearer to the camera than the draw distance D_006D6CF0 gives for the level (measured from
   100 units above it for levels over 0); 0 while unk28 of the game state is set. */
s32 func_005902F0(f32 *pos, s8 range) {
    Vec3 p;

    if (D_0048BF60.unk28 != 0) {
        return 0;
    }
    p = *(Vec3 *)pos;
    if (range > 0) {
        p.y += 100.0f;
    }
    if (flvecCalcDistance(&p.x, D_00306338) < D_006D6CF0[range]) {
        return 1;
    }
    return 0;
}

/* The same test with a longer reach for some: range 3 counts as 4 when `alive` is 0. */
s32 func_00596B10(f32 *pos, s8 range, u8 alive) {
    Vec3 p;

    if (D_0048BF60.unk28 != 0) {
        return 0;
    }
    if (range == 3 && alive == 0) {
        range = 4;
    }
    p = *(Vec3 *)pos;
    if (range > 0) {
        p.y += 100.0f;
    }
    if (flvecCalcDistance(&p.x, D_00306338) < D_006D6CF0[range]) {
        return 1;
    }
    return 0;
}

/* Clears the pool of 128 zones and lists each one as free. */
void func_00590B60(void) {
    u8 i;

    memset(D_003B2290, 0, sizeof(D_003B2290));
    D_0023BD8C = 0;
    D_0023BD88 = 0x80;
    D_0023BD90 = 0;
    for (i = 0; i < 128; i++) {
        D_00386410[i] = &D_003B2290[i];
    }
}

/* Only passes on to func_0059D490. */
void f2_func_0059F8D0(void *o, u8 model) {
    func_0059D490(o, model);
}

/* Takes a character out of play: hides it, sets its flags, empties its health and stops it; a player's room owner is
   asked for, and the local player also sets GameState.unkA7 and plays sound 0. */
void func_005A3010(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->visible = 0;
        o->unk54F = 0xA0;
        o->unkBA0 |= 0x400140;
        o->unkD10[0] = 1;
        o->unk544 = 0;
        Char_SaveStart(o);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        if (o->type == 0) {
            request_room_owner_by_session_mode(o->kind);
        }
        if (is_locally_controlled_actor(o) == 1) {
            D_0048BF60.unkA7 = 1;
            request_class0_actor_sound(o, 0);
        }
        break;
    case 1:
        break;
    }
}

/* Takes a character out of play: hides it, sets its flags, empties its health and stops it; a player's room owner is
   asked for, and the local player also sets GameState.unkA7 and plays sound 0. */
void func_005A3100(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->visible = 0;
        o->unk54F = 0xA0;
        o->unkBA0 |= 0x400140;
        o->unkD10[0] = 1;
        o->unk544 = 0;
        Char_SaveStart(o);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        if (o->type == 0) {
            request_room_owner_by_session_mode(o->kind);
        }
        if (is_locally_controlled_actor(o) == 1) {
            D_0048BF60.unkA7 = 1;
            request_class0_actor_sound(o, 0);
        }
        break;
    case 1:
        break;
    }
}

/* Takes a character with no health left out of play: hides it, flags it dead and, for a player, requests a new room
   owner. */
void func_005A31F0(DrawObjFull *t) {
    t->unk54A |= 0x1F;
    t->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(t)) {
        t->act[2] = 0;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        t->unk54F = 0xA0;
        t->unkBA0 |= 0x400140;
        t->unkD10[0] = 1;
        t->unk544 = 0;
        Char_SaveStart(t);
        t->unk4E4[0] = 0;
        t->unk4E4[1] = 0;
        t->unk4E4[2] = 0;
        if (t->type == 0) {
            request_room_owner_by_session_mode(t->kind);
        }
        break;
    case 1:
        break;
    }
}

/* Takes a character out of play: hides it, sets its flags, empties its health and stops it; a player's room owner is
   asked for, and the local player also sets GameState.unkA7 and plays sound 0. */
void f2_func_005A32B0(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->visible = 0;
        o->unk54F = 0xA0;
        o->unkBA0 |= 0x400140;
        o->unkD10[0] = 1;
        o->unk544 = 0;
        Char_SaveStart(o);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        if (o->type == 0) {
            request_room_owner_by_session_mode(o->kind);
        }
        if (is_locally_controlled_actor(o) == 1) {
            D_0048BF60.unkA7 = 1;
            request_class0_actor_sound(o, 0);
        }
        break;
    case 1:
        break;
    }
}

/* Finds the first record in a linked list with the given kind. */
Obj250L *func_005ABAA0(u8 kind) {
    Obj250L *p;

    for (p = D_0024AF94; p != NULL; p = p->next) {
        if (p->unk30 == kind) {
            return p;
        }
    }
    return NULL;
}

/* Runs the collision step on the eight primary actors and every secondary actor, then applies surface state to
   them. */
void func_005A9D20(void) {
    DrawObjFull *n;
    u32 i;

    for (i = 0; i < 8; i++) {
        func_00637630(&D_00476DD0[i]);
    }
    for (n = D_0023BE04; n != NULL; n = n->next) {
        func_00637630(n);
    }
    walk_secondary_actor_list_apply_collision_and_surface_state_candidate();
}

/* Clears a character's hits for the frame and, unless it is still in its hit wait (unk32; 0xFF: never), lists it among
   the targets when it has a hit shape (unk1D8). */
void reset_actor_contact_result_and_enqueue_collision_shape_with_cooldown_candidate(Thing *t) {
    u8 w;

    FIELD(t, s32, 0x138) = 0;
    FIELD(t, s16, 0x14E) = 0;
    FIELD(t, u8, 0x13C) = 0;
    t->unk13F = 0;
    FIELD(t, u8, 0x116) = 0;
    FIELD(t, u8, 0x11B) = 0;
    w = t->unk32;
    if (w != 0) {
        if ((w & 0xFF) != 0xFF) {
            t->unk32 = w - 1;
        }
        return;
    }
    if ((u16)D_0023BE08 < 0x40 && t->unk1D8 != NULL) {
        D_003937A0[(u16)D_0023BE08] = t;
        (*(u16 *)&D_0023BE08)++;
        return;
    }
}

/* Calls func_005B1210 with 1.0. */
void func_005B14E0(void) {
    func_005B1210(1.0f);
}

/* Spawns an effect by id with the given palette, offset and counter. */
void *spawn_effect_by_id_palette_with_optional_vector_and_counter_candidate(s32 id, void *m, f32 *ofs, s32 counter) {
    return func_005B2910(id, m, ofs, counter);
}

/* Runs func_00604750 with the actor's own values and 0xA, then the handler for its substate. */
void func_005B5C00(Thing *t) {
    func_00604750(t, t->unkBCC, t->unkC8C, t->unkBD0, 0xA);
    D_0071A190[t->act[1]](t);
}

/* Puts the actor in action 3 with substate 7 or 6, by a flag. */
void func_005B9F80(DrawObjFull *o) {
    o->act[0] = 3;
    o->act[2] = 0;
    o->act[3] = 0;
    if (FIELD(o, u8, 0xBBD) != 0) {
        o->act[1] = 7;
    } else {
        o->act[1] = 6;
    }
}

/* Stores x, y and z in a vector. */
void func_005BA1A0(f32 *v, f32 x, f32 y, f32 z) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

/* Updates the enemy's interest in the players, looks for a target in phases 3 to 6, shows it in white at its resource
   scale on its first frame and runs the handler for its current phase. */
void func_005BA9B0(Thing *t) {
    f32 f;

    func_00604750(t, t->unkBCC, t->unkC8C, t->unkBD0, 4);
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

/* Saves the actor's state and moves it to action 1 with a random substate from 0 to 2. */
void choose_variant_f_random_primary_one_state_zero_to_two_candidate(Thing *t) {
    u16 r;

    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = 1;
    r = random_number(1);
    t->act[1] = r % 3;
    t->act[2] = 0;
    t->act[3] = 0;
    func_005B7E40(t);
    t->unkC36 = 1;
}

/* Releases an effect's matrix records and returns its slot to the pool. */
void func_005BD9B0(s32 sound) {
    release_render_work_child_matrix_records_candidate(sound);
    func_00620530(sound);
}

/* Starts a surface effect at the floor height under a position when the floor is type 0x81, with an optional
   scale. */
void spawn_surface81_effect_at_query_height_with_optional_scale_candidate(f32 *pos, f32 *scale, s32 kind) {
    Vec3 p;
    u8 floor;
    Obj250L *e;

    p = *(Vec3 *)pos;
    p.y = Coll_GetFloorHeight(&p.x, &floor, 0x81);
    if (floor == 0x81) {
        e = allocate_actor_owned_surface_effect_from_mode_table_candidate(NULL, kind, &p.x);
        if (e != NULL && scale != NULL) {
            *(Vec3 *)e->unkB4 = *(Vec3 *)scale;
            e->unk23E |= 4;
        }
    }
}

/* Creates an effect of the given kind at an offset from its owner, with the matrix and flags the kind table gives. */
Obj250L *allocate_actor_owned_surface_effect_from_mode_table_candidate(Thing *owner, s32 kind, f32 *ofs) {
    Obj250L *p;
    Mat44 *m;
    s32 id;

    id = D_0071A350[kind];
    m = NULL;
    if (owner != NULL) {
        m = (Mat44 *)owner->mtx;
    }
    p = create_child_render_work_and_optional_parent_matrix_candidate(m, ofs, D_006DE480[id], id, 0, 0x1A193,
        update_effect_with_random_yaw);
    if (p != NULL) {
        p->unk4 = kind;
        p->unk50.m[3][2] = 0.0f;
        p->unk50.m[3][1] = 0.0f;
        p->unk50.m[3][0] = 0.0f;
        p->unk50.m[3][3] = 1.0f;
        p->unk23E = 0;
        p->owner = (DrawObjFull *)owner;
        func_005BA250(p);
    }
    return p;
}

/* Puts the actor in action 1, substate 0x2E, variant 2. */
void func_006015C0(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x2E);
    Char_SaveStart(o);
    o->act[3] = 2;
    o->unkBD0 = 1;
}

/* Puts the actor in action 1, substate 0x2E, variant 3. */
void func_00601610(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x2E);
    Char_SaveStart(o);
    o->act[3] = 3;
    o->unkBD0 = 1;
}

/* Puts the actor in action 1, substate 0x2E, variant 4. */
void func_00601660(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x2E);
    Char_SaveStart(o);
    o->act[3] = 4;
    o->unkBD0 = 1;
}

/* Puts the actor in action 1, substate 0xB8, and sends its state on with code 1. */
void f2_func_00601D10(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xB8);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 1);
}
