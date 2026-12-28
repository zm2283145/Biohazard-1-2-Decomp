/* BOTH GAMES | game > not sorted yet > not_sorted_yet_2.c */
/* Not sorted yet. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"
#include "job.h"
#include "options.h"
#include "gamedecl.h"
#include "model.h"
#include "doormot.h"
#include "vu0.h"

typedef struct {
    u32 v[8];
} Tbl8;

/* The task that speaks for a character giving an item away. */
typedef struct {
    u8 unk0[8];
    u8 step;            /* 0x08 */
    u8 unk9[0x28 - 9];
    DrawObjFull *who;   /* 0x28 */
    u8 unk2C[0x80 - 0x2C];
    u8 slot;            /* 0x80: the item slot */
} ItemVoiceTask;
extern u32 gEventFlags[];
extern u8 D_00363950[];
extern u8 func_00341EB0[];
extern Tbl8 D_006D79D0;
extern Thing gEnemyPool[50];

s32 initialize_record_route_work_phase_from_flags_candidate(void *a, void *b);
s32 advance_record_route_work_phase_and_select_next_segment_candidate(void *a, void *b);
Obj250L *Effect_AllocForId(s32 id);
void Effect_SelectVariant(Obj250L *p, u16 id, s16 variant);
void Effect_UpdateTrailAfterParent(Obj250L *e);
void Job_Clear(void *j);
void start_item_action_nine(s32 slot);
void TimedText_ShowMode2For60(s32 text);
s32 request_actor_voice_stream(DrawObjFull *who, s32 a, s32 b);
void ItemSlot_RemoveObj(u8 i);
s32 Zone_Contains(Zone *z, f32 *p);
void EvFlag_PutAsOurs(s32 id, s32 on);

#ifdef VERSION_F2
typedef struct Updatable {
    u8 pad0[0x14];
    void (*update)(struct Updatable *o);
    u8 pad18[4];
    struct Updatable *next;
} Updatable;
#else
typedef struct Updatable {
    s8 active;          /* 0x00 */
    u8 unk1[0x14 - 1];
    void (*update)(struct Updatable *o); /* 0x14 */
    u8 unk18[4];
    struct Updatable *next; /* 0x1C */
} Updatable;
#endif

/* Per player, ten timed jobs (offline: players 1 and 2's too, each as "us"). */

typedef struct {
    s8 active;          /* 0x000 */
    u8 unk1[0x14 - 1];
    void (*update)(void *o); /* 0x014 */
    u8 unk18[0x1F0 - 0x18];
} Obj1F0;

/* The room's switches (16 of 0x60 bytes at D_00470090 + 0x4730), each worked by a zone of
   kind 0 or 2 with its number. */
typedef struct {
    u8 unk0;
    u8 unk1;            /* 0x01: (D_006ED780) */
    u8 unk2;
    u8 state;           /* 0x03: 2 running */
    u8 unk4;            /* 0x04 */
    u8 unk5;
    u8 model;           /* 0x06: its room model */
    u8 anim;            /* 0x07: D_006ED840 entry */
    u8 step;            /* 0x08: in the anim */
    u8 unk9;            /* 0x09 */
    u8 unkA;            /* 0x0A */
    u8 unkB;            /* 0x0B */
    s16 frame;          /* 0x0C */
    s16 key;            /* 0x0E: in D_006ED8D0[unk9] */
    s16 ev;             /* 0x10: in D_006EDD70[unk9] (-1 done) */
    u8 unk12[3];
    u8 unk15;           /* 0x15 */
    s16 unk16;          /* 0x16 */
    u8 unk18[0x20 - 0x18];
    Mat44 mtx;          /* 0x20 */
} RoomSwitch;

/* D_00470090 seen as the switches and the players' pending flags. */
typedef struct {
    u8 unk0[VER(0x4730, 0x4F40)];
    RoomSwitch sw[0x10];        /* 0x4730 / 0x4F40 */
    u8 unk4D30[VER(0x6D35 - 0x4D30, 0x7545 - 0x5540)];
    u8 pend[8];                 /* 0x6D35 / 0x7545: per player, func_00540750 to run */
} RoomSw;

#define ROOMSW ((RoomSw *)D_00470090)

/* A task (create_callback_task's, kind 5 in D_0023BDE8's list) that makes a kind-5 zone's effect
   at its point until event flag (or flag, bit 15) unk52 is set. */

typedef struct {
    s8 active;          /* 0x00 */
    u8 unk1;
    u8 kind;            /* 0x02 */
    u8 unk3[5];
    u8 state;           /* 0x08 */
    u8 unk9[3];
    s16 timer;          /* 0x0C */
    s16 unkE;           /* 0x0E: (spawn_random_resource_periodic_effect_and_update_packed_cycle_candidate's) the next wait, low 12 bits */
    u8 unk10[4];
    void (*update)(void *t); /* 0x14 */
    s32 unk18;          /* 0x18 */
    u8 unk1C[0x28 - 0x1C];
    void *owner;        /* 0x28 */
    u8 unk2C[0x70 - 0x2C];
    f32 pos[3];         /* 0x70 */
} ZoneTask;

typedef struct {
    f32 v[3];
} F3;

/* An item glint: a sparkle effect (one of three) at pos, and the next wait: wait's top bits
   count 0..2, its low 12 the frames. */

typedef struct {
    f32 v[3];
} GlintVec;

extern DrawObjFull gPlayers[];
extern Npc *gNpcList;
extern DrawObjFull *gEnemyList;
extern Updatable *D_0023BDAC;
extern Updatable *D_0023BDE8;
extern Obj1F0 D_003939E0[4];

/* The room's animated textures and such (D_00470090). */
extern u8 D_00470090[0x6D40];

extern u32 D_003938E8[];

/* (In D_00470090) the room object models' matrices: model k's is copied to m, and m is
   remembered (with a bit) as where k is drawn from. */
extern u32 D_00472D00[];

extern Mat44 *D_00472D10[];
extern Mat44 D_00470BB0[];
extern u16 D_0048AFB4[][6];      /* (gRoomState column 2: the room's switches) */
extern u8 *D_006ED840[];        /* the switch animations */
extern u8 D_006ED780[][2];
extern u16 D_0048AFB6[][6];      /* (column 3) */
extern u8 D_004747C0[][0x60];
extern u32 D_0023BE14;          /* players */

extern f32 D_00239DCC;

void reset_actor_contact_result_and_enqueue_collision_shape_with_cooldown_candidate(void *o);
void transform_terminated_model_joint_collision_points_into_world_xyz_candidate(void *o);
void transform_terminated_collision_points_by_actor_matrix50_candidate(void *o);
void Char_StepMove(void *o);
void Enemy_MoveAllOntoFloor(void);
void func_00663560(void);
void start_door_slot_program_from_zone(u8 i);
void service_deferred_actor_cleanup_and_sixteen_scripted_interactions_candidate(void);
void *Zone_FindDoor(u8 id);
void *find_linked_interaction_proxy_kind_one_by_id_candidate(u8 id);
void func_00540750(DrawObjFull *o);
void tick_scene_slot_matrix_curve_and_scheduled_position_sound_candidate(u8 i);
s32 FlagBank_Test(u16 id);
void Zone_RunPeriodicEffect(ZoneTask *t);
#ifdef VERSION_F2
extern Vec4f D_00719910;
void func_005AFE00(f32 *pos, s16 *cycle, f32 *tint);
#endif

Obj250L *Effect_Spawn(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);

void Effect_UpdateDelayed(Obj250L *e);
void Effect_UpdateSimple(Obj250L *e);
void func_00550220(s32 a, u8 b, s32 c);
void Zone_PlaceActorAtKind1Pose(u8 a, s32 b);
void restart_current_scene_program_curve_group_at_existing_cursor_candidate(u8 i);
void restart_scene_slot_curve_from_direct_remap_selector_candidate(u8 v, u8 i);

#ifdef VERSION_F2
void func_005B0640(DrawObjFull *o, s32 b, f32 a);
#endif
extern u8 D_006D54B0[];
extern u8 D_006D54B8[];

s32 Char_CheckZonesAndIdle(DrawObjFull *o);
f32 Char_GetDistance(DrawObjFull *o, f32 *p);
void Char_RunKindStep(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void Char_StartMotionRef(DrawObjFull *o, void *ref, f32 start, f32 blend);
s32 Char_TakeMotionChange(DrawObjFull *o);
void activate_actor_animation_track_banks(void *o);   /* a DrawObjFull or a Thing */
s32 apply_ordered_action_two_control_resource_target_and_repeat_timing_policy(DrawObjFull *o);
s32 enter_character_specific_secondary_action_fourteen_to_twentyseven(DrawObjFull *o);
void or_primary_animation_track_flags_82(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(void *o, f32 speed);   /* a DrawObjFull or a Thing */
u8 Char_FindItemSlot(void *o, s32 id);      /* inventory.c takes a u16; this caller passes id on as it is */
void MotEvent_Effect(s32 frame, DrawObjFull *o, s32 a, s32 b, s32 c, f32 speed);
void MotEvent_Footstep(s32 frame, DrawObjFull *o, s32 se, f32 speed);
void MotEvent_Sound(s32 frame, DrawObjFull *o, s32 n, s32 base, f32 speed);
void create_class_two_actor_callback(s32 frame, DrawObjFull *o, f32 speed);
s32 Char_DoZoneAction(DrawObjFull *o, u8 b);
void Char_RunSecondaryAction(DrawObjFull *o);

void Item_SelectUseAction(DrawObjFull *o);

s32 classify_explicit_target_yaw_against_actor_into_four_action_codes_candidate(DrawObjFull *o, s16 ang, s16 w);

u8 Char_GetStepToward(DrawObjFull *o, f32 *to, s16 tol);
f32 Char_GetFloorDistance(DrawObjFull *o, f32 *to);
void Char_TurnToward(DrawObjFull *o, s32 a);

s32 Char_PickAimTarget(DrawObjFull *o);

#ifndef VERSION_F2
u8 D_006D54B0[16] = {
    0x10, 0, 0, 0, 0xFC, 2, 0xFC, 2, 0x10, 0, 0, 0, 0xFD, 2, 0xFD, 2,
};
#endif

f32 D_006D7560[8] = {
    13.0f, 13.0f, 13.0f, 13.0f, 13.0f, 13.0f,
    13.0f, 13.0f,
};

f32 D_006D7580[8] = {
    3.0f, 3.0f, 3.0f, 3.0f, 3.0f, 3.0f,
    3.0f, 3.0f,
};

#ifdef VERSION_F2
Vec4f D_00719910 = { 0.6f, 0.9f, 0.6f, 1.0f };
#else
Tbl8 D_006D79D0 = {
    { 688, 688, 689, 734, 734, 734, 734, 734 },
};
#endif

#ifdef VERSION_F2
DrawObjFull *func_0063E0D0(u8 id);
void get_angles_between_bones(DrawObjFull *o, u16 bone, DrawObjFull *p, u16 pbone, s16 *ang);
s32 func_00346C50(const f32 *a, const f32 *b);

/* The character o aims at, or NULL.
   File 2 only. */
static inline DrawObjFull *Char_GetAimTarget(DrawObjFull *o) {
    DrawObjFull *target = NULL;

    if (o->unkCDC != 0xFF) {
        target = func_0063E0D0(o->unkCDC);
    }
    return target;
}

/* Turns the character's gun elevation toward its aim target, within +-0x2000.
   File 2 only. */
static inline void Char_LeanToAim(DrawObjFull *o) {
    s16 ang[4];
    DrawObjFull *target;

    if (o->unkCDC != 0xFF) {
        target = Char_GetAimTarget(o);
        if (target != NULL) {
            get_angles_between_bones(o, 0xB, target, target->unk550[1], ang);
            o->aimPitch = ang[0];
            if (o->aimPitch > 0x2000) {
                o->aimPitch = 0x2000;
            }
            if (o->aimPitch < -0x2000) {
                o->aimPitch = -0x2000;
            }
        }
    }
}
#endif

/* The world matrix of a bone: scale, then the bone's position moved by the scale's translation. */
typedef struct {
    u8 unk0[8];
    f32 scale;          /* 0x08 */
    u8 unkC[8];
} IkNpcModel;           /* 0x14 */

/* The character's two arm chains (obj + 0x560 and + 0x620), when its skeleton is loaded. */
extern f32 D_00239E00;

extern f32 D_00239E04;
extern f32 D_006D7560[];        /* per character: its feet's height above the floor */
extern f32 D_006D7580[];        /* (in danger) */
extern f32 D_0023BE78;          /* the feet's height this frame */
extern f32 D_0023BE74;
extern s8 D_0048BF88[];
extern IkNpcModel gNpcModelTable[];     /* per NPC model (from 1) */
typedef struct { f32 v[3]; } IkVec3A;
extern IkVec3A D_006D7550;         /* (1, 1, 1) */

void compose_model_node_matrix(u8 *bone, f32 *parent, f32 *scale, f32 px, f32 py, f32 pz);
void update_model_hierarchy(void *root, f32 *m);
void func_005A5370(IkChain *ik, u8 *bone, f32 *parent);
void solve_two_link_model_constraint(IkChain *ik, u8 *bone, f32 *parent);
void construct_two_link_constraint_frames(IkChain *ik, s32 mode, f32 angle, u8 *b0, u8 *b1, u8 *b2,
                                          f32 *scale, f32 x, f32 y, f32 z);
void Actor_PoseSkeleton(void *p);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, u8 want); /* match: the floor kind is passed without a widening */
void func_005A5BA0(DrawObjFull *o);
void walk_model_node_child(u8 *bone, f32 *parent, f32 sx, f32 sy, f32 sz);

/* Runs the route of a record of kind 0: y 0 starts it, y 1 moves it on. Other kinds return 0.
   File 1 only. */
s32 dispatch_optional_pair_handler_candidate_00543300(void *a, void *b, u8 x, u8 y) {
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
            r = advance_record_route_work_phase_and_select_next_segment_candidate(a, b);
            break;
        }
    }
    return r;
}

/* Both games. */
void func_005437C0(void) {
    Updatable *o;

    for (o = D_0023BDE8; o != NULL; o = o->next) {
        o->update(o);
    }
}

/* Both games. */
void run_four_active_large_callbacks(void) {
    Obj1F0 *o;
    s32 i;

    for (o = D_003939E0, i = 0; i < 4; i++, o++) {
        if (o->active != 0) {
            o->update(o);
        }
    }
}

/* Plays the motion D_006D54B0 of action 0x25 and stays in it.
   File 1 only. */
void actor_phase_sequence_motion02fc(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->castsShadow = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x25;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006D54B0, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Plays the motion D_006D54B8 of action 0x25 and stays in it.
   File 1 only. */
void actor_phase_sequence_motion02fd(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->castsShadow = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x25;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006D54B8, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Switch id's zone (ids from 0x10 are pooled objects, find_linked_interaction_proxy_kind_one_by_id_candidate): *kind, *room and *bit as the
   switch flags take them; 0 when there is none.
   Both games. */
s32 unpack_linked_interaction_proxy_endpoint_bank_and_id_candidate(u8 id, u8 *kind, u8 *room, u8 *bit) {
    u8 *z;

    if (id >= 0x10) {
        if ((z = find_linked_interaction_proxy_kind_one_by_id_candidate(id - 0x10)) == NULL) {
            return 0;
        }
    } else {
        if ((z = Zone_FindDoor(id)) == NULL) {
            return 0;
        }
    }
    switch (z[0x30]) {
    case 0:
        *kind = 1;
        *room = FIELD(z, s32, 0x44);
        *bit = FIELD(z, s32, 0x48);
        return 1;
    case 2:
        *kind = 0;
        return 1;
    case 1:
        *kind = 1;
        *room = FIELD(z, s32, 0x44);
        *bit = FIELD(z, s32, 0x48) + 0x10;
        return 1;
    }
    return 0;
}

/* func_00550220 for a below 0x10, Zone_PlaceActorAtKind1Pose for the rest (from 0).
   Both games. */
void route_encoded_interaction_id_to_kind0_or_kind1_actor_placement(u8 a, s32 b) {
    if (a >= 0x10) {
        Zone_PlaceActorAtKind1Pose(a - 0x10, b);
    } else {
        func_00550220(0, a, b);
    }
}

/* Whether bit of row's word 3 is set.
   Both games. */
s32 test_route_edge_bit_in_node_halfword_offset_six_candidate(u16 row, u8 bit) {
    u16 w = gRoomState[row][3];

    return (w & (1 << bit)) != 0;
}

/* Whether bit of row's word 0 is set.
   Both games. */
s32 test_route_edge_bit_in_node_halfword_offset_zero_candidate(u16 row, u8 bit) {
    u16 w = gRoomState[row][0];

    return (w & (1 << bit)) != 0;
}

/* The state of the room's switch id: 1 / 2 / 3 by its flags (columns 2, 0, 3 of the room's row);
   else by its kind (4-6), 0 if the room has no such switch.
   Both games. */
s32 classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(s32 id) {
    s32 bit = 1 << (u16)id;
    u16 room = gOptions.room;
    u16 *w;

    w = &D_0048AFB4[room][0];
    if (*w & bit) {
        return 1;
    }
    w = &gRoomState[room][0];
    if (*w & bit) {
        return 2;
    }
    w = &D_0048AFB6[room][0];
    if (*w & bit) {
        return 3;
    }
    if (Zone_FindDoor(id) == NULL) {
        return 0;
    }
    switch (D_004747C0[(u16)id][1]) {
    case 0:
        return 4;
    case 1:
        return 5;
    case 2:
        return 6;
    }
    return 0;
}

/* Both games. */
void func_00551FF0(void) {
    Updatable *o;

    for (o = D_0023BDAC; o != NULL; o = o->next) {
        o->update(o);
    }
}

/* Breaks off the actor's action: for a zone, for a pressed 0x20 or 0x10, and (to action 2, substate 9) once control 8
   or both controls of 0x440 are let go; returns 1 when it did.
   File 1 only. */
s32 interrupt_direction_eight_state_on_control_loss_primary_request_or_target_reset(DrawObjFull *o) {
    u32 f;

    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (!(o->ctrl.cur & 0x440)) {
        o->act[0] = 2;
        o->act[1] = 9;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    f = o->ctrl.pressed;
    if (f & 0x20) {
        apply_ordered_action_two_control_resource_target_and_repeat_timing_policy(o);
        return 1;
    }
    if (f & 0x10) {
        if (enter_character_specific_secondary_action_fourteen_to_twentyseven(o)) {
            return 1;
        }
    }
    o->unkCDC = 0xFF;
    if (!(o->ctrl.cur & 8)) {
        o->act[0] = 2;
        o->act[1] = 9;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* As interrupt_direction_eight_state_on_control_loss_primary_request_or_target_reset, with control 4.
   File 1 only. */
s32 interrupt_direction_four_state_on_control_loss_primary_request_or_target_reset(DrawObjFull *o) {
    u32 f;

    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (!(o->ctrl.cur & 0x440)) {
        o->act[0] = 2;
        o->act[1] = 9;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    f = o->ctrl.pressed;
    if (f & 0x20) {
        apply_ordered_action_two_control_resource_target_and_repeat_timing_policy(o);
        return 1;
    }
    if (f & 0x10) {
        if (enter_character_specific_secondary_action_fourteen_to_twentyseven(o)) {
            return 1;
        }
    }
    o->unkCDC = 0xFF;
    if (!(o->ctrl.cur & 4)) {
        o->act[0] = 2;
        o->act[1] = 9;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* The heading (0x10000 a turn) that matrix m turns the y axis to, seen from above.
   Both games. */
u16 calculate_turn16_xz_bearing_transformed(f32 *m) {
    f32 v[3];
    f32 out[3];

    v[1] = 1.0f;
    v[0] = 0.0f;
    v[2] = 0.0f;
    flvecApplyMat33(out, v, m);
    return flConvertRtoS(flArcTan2(out[2], out[0]));
}

/* Event job: sets its event flag when an enemy of kind 1 stands in the zone (kind 3) with the flag's id, then ends.
   File 1 only. */
void consume_position_trigger_task_after_fifty_entity_scan_candidate(Job *job) {
    Zone *z;
    Zone *found;
    Thing *t;
    s32 i;
    s32 hit;

    if (gFreeZoneCount != 0x80) {
        found = NULL;
        z = gZoneList;
        while (z != NULL) {
            if (z->kind == 3) {
                if (z->u.id == job->args[1]) {
                    found = z;
                    break;
                }
                z = z->next;
            } else {
                z = z->next;
            }
        }
        if (found != NULL) {
            hit = 0;
            t = gEnemyPool;
            for (i = 0; i < 50; i++, t++) {
                if (t->active != 0 && t->kind == 1 && Zone_Contains(found, t->pos) != 0) {
                    hit = 1;
                }
            }
            if (hit != 0) {
                EvFlag_PutAsOurs(job->args[1], 1);
            }
            Job_Clear(job);
        }
    }
}

/* Event job: once its event flag is set, one time in 16 plays sound 0x85 or 0x86 and sets player flag 0x32 or 0x33
   (by args[4]).
   File 1 only. */
void consume_session_flag_with_one_in_sixteen_audio_response_candidate(Job *job) {
    s8 step = job->step;
    u32 n;
    s16 r;

    switch (step) {
    case 0:
        job->step = step + 1;
        break;
    case 1:
        n = job->args[1];
        if ((1 << (n & 0x1F)) & ((u32 *)&D_0048AC10)[n >> 5]) {
            r = random_number(1) % 16;
            if (r == 1) {
                job->step++;
                if (job->args[4] == 8) {
                    request_bank2_sound_remapped(NULL, 0x85 + (random_number(1) & 1));
                    PlayerFlag_Put(0x32, 1, job->player);
                }
                if (job->args[4] == 0x12) {
                    request_bank2_sound_remapped(NULL, 0x85 + (random_number(1) & 1));
                    PlayerFlag_Put(0x33, 1, job->player);
                }
            } else {
                job->step++;
            }
        }
        break;
    case 2:
        Job_Clear(job);
        break;
    }
}

/* Event job: once event flag 0x2000 of word 3 is set, plays sound 0x35 and 20 frames later 0x36.
   File 1 only. */
void sequence_audio35_36_after_flag2000_with_twenty_tick_gap_candidate(Job *job) {
    s8 step = job->step;

    switch (step) {
    case 0:
        if (gEventFlags[3] & 0x2000) {
            job->step = step + 1;
        }
        break;
    case 1:
        job->step = step + 1;
        job->unk5 = 0x14;
        request_bank2_sound_remapped(NULL, 0x35);
        break;
    case 2:
        if (--*(s8 *)&job->unk5 <= 0) {
            job->step++;
            request_bank2_sound_remapped(NULL, 0x36);
        }
        break;
    case 3:
        Job_Clear(job);
        break;
    }
}

/* Moves an action on to step 1 with its speeds and its timer cleared.
   File 1 only. */
void initialize_sliding_wait_phase(DrawObjFull *o) {
    o->act[1] = 1;
    o->vel[0] = 0.0f;
    o->accel[0] = 0.0f;
    o->moveScale = 0.0f;
    o->pushLocal[0] = 0.0f;
    o->timer0 = 0;
}

/* Whether o holds item id (Char_FindItemSlot finds a slot).
   Both games. */
s32 test_inventory_resource_ID_low_byte(void *o, s32 id) {
    return Char_FindItemSlot(o, id) != 0;
}

/* Both games. */
void dispatch_active_callback_bank_zero_and_session_mode_extra_banks_candidate(void) {
    Job *j;
    s32 i;
    s32 k;

    for (i = 0; i < 10; i++) {
        j = &gJobs[0][i];
        if (j->active != 0) {
            j->fn(j);
        }
    }
    if (is_session_offline() == 1) {
        for (i = 1; i < 3; i++) {
            gGame.playerNo = i;
            for (k = 0; k < 10; k++) {
                j = &gJobs[i][k];
                if (j->active != 0) {
                    j->fn(j);
                }
            }
        }
        gGame.playerNo = 0;
    }
}

/* Start job `slot` of the given kind for `player` (offline) or for us.
   Both games. */
void install_callback_record_in_mode_selected_bank_without_clearing_payload_candidate(u8 slot, u8 kind, void (*fn)(Job *j), u8 player) {
    u8 me;
    s32 p;

    if (fn != NULL) {
        if (is_session_offline() == 1) {
            me = player;
            p = me;
        } else {
            p = 0;
            me = gGame.playerNo;
        }
        gJobs[p][slot].active = 1;
        gJobs[p][slot].slot = slot;
        gJobs[p][slot].fn = fn;
        gJobs[p][slot].kind = kind;
        gJobs[p][slot].player = me;
    }
}

/* The same as dispatch_optional_pair_handler_candidate_00543300, for another caller.
   File 1 only. */
s32 dispatch_optional_pair_handler_candidate_0058A9E0(void *a, void *b, u8 x, u8 y) {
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
            r = advance_record_route_work_phase_and_select_next_segment_candidate(a, b);
            break;
        }
    }
    return r;
}
#ifndef VERSION_F2 /* File 2 has its own copy of this function */

/* Plays the footsteps, sounds and effects of seven motions of a character's second layer as their listed frames pass;
   motion 0x125 also makes a class two callback on its first frame.
   File 1 only. */
void dispatch_ce_four_motion_indexed_surface(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x65:
        MotEvent_Footstep(0x22, o, 0, speed);
        MotEvent_Footstep(0x4C, o, 0, speed);
        MotEvent_Effect(0x22, o, 6, 0x81, 0, speed);
        MotEvent_Effect(0x4C, o, 6, 0x82, 0, speed);
        break;
    case 0x66:
        MotEvent_Footstep(0x1C, o, 0, speed);
        MotEvent_Footstep(0x46, o, 0, speed);
        MotEvent_Footstep(0x72, o, 0, speed);
        MotEvent_Footstep(0xA0, o, 0, speed);
        MotEvent_Effect(0x1C, o, 6, 0x41, 0, speed);
        MotEvent_Effect(0x46, o, 6, 0x42, 0, speed);
        MotEvent_Effect(0x72, o, 6, 0x41, 0, speed);
        MotEvent_Effect(0xA0, o, 6, 0x42, 0, speed);
        break;
    case 0x67:
        MotEvent_Footstep(0x14, o, 1, speed);
        MotEvent_Footstep(0x2A, o, 1, speed);
        MotEvent_Sound(0x36, o, 2, 8, speed);
        MotEvent_Effect(0x14, o, 6, 0x81, 0, speed);
        MotEvent_Effect(0x2A, o, 6, 0x82, 0, speed);
        break;
    case 0x68:
        MotEvent_Footstep(8, o, 0, speed);
        MotEvent_Footstep(0x18, o, 0, speed);
        break;
    case 0x125:
        create_class_two_actor_callback(0, o, speed);
        MotEvent_Sound(0x5E, o, 0, 0x10, speed);
        MotEvent_Sound(0xB6, o, 0, 0x11, speed);
        break;
    case 0x12C:
        MotEvent_Sound(0, o, 0, 0x12, speed);
        MotEvent_Footstep(0x20, o, 2, speed);
        break;
    case 0x12D:
        MotEvent_Footstep(0x28, o, 0, speed);
        break;
    case 0x6B:
    case 0x122:
    case 0x123:
    case 0x124:
        break;
    }
}
#endif

/* Way 2: turns the character toward its point (File 2 keeps it at 0xFFC), then moves to it (step 6) until it
   is within 20 units.
   Both games. */
void tick_FB7_two_point_approach_using_substate_six_candidate(DrawObjFull *o) {
    u8 before = o->act[1];

    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep++;
        o->act[0] = 1;
        o->act[1] = Char_GetStepToward(o, VER_LABEL(o->walkGoal, &FIELD(o, f32, 0xFFC)), 0x600);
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
        o->act[1] = Char_GetStepToward(o, VER_LABEL(o->walkGoal, &FIELD(o, f32, 0xFFC)), 0x600);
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
        if (Char_GetFloorDistance(o, VER_LABEL(o->walkGoal, &FIELD(o, f32, 0xFFC))) < 20.0f) {
            o->unkFCC = 0;
        }
        Char_TurnToward(o, 1);
        Char_RunKindStep(o);
        break;
    }
}

s32 check_action_button_for_local_player(DrawObjFull *o);

/* File 2's way step 3 reads its goal angle from aiStep, 4 bytes past goal. */
#define FB7_GOAL(o) VER_LABEL((o)->goal, (o)->aiStep)

/* Way step 3: turns to face the goal angle (in 0x800 steps, then 0x400), takes it as its facing, then waits for the
   local player's action button and plays the closing action (0x34 for form 0x1A) until it ends. File 2 keeps the
   goal angle and the other fields at other offsets.
   Both games. */
void Npc_WayFaceGoalThenAwaitButton(DrawObjFull *o) {
    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep++;
        o->act[0] = 1;
        o->act[1] = classify_explicit_target_yaw_against_actor_into_four_action_codes_candidate(o, (s16)FB7_GOAL(o), 0x800);
        o->act[2] = o->act[3] = 0;
        switch (o->act[1]) {
        case 3:
            switch (FIELD(o, u8, VER(0x54F, 0x54B))) {
            case 0x1A:
                o->act[0] = 1;
                o->act[1] = 0x34;
                o->act[2] = o->act[3] = 0;
                o->wayStep = 4;
                break;
            default:
                o->act[0] = 1;
                o->act[1] = 0;
                o->act[2] = o->act[3] = 0;
                o->wayStep = 2;
                break;
            }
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
        Char_RunKindStep(o);
        break;
    case 2:
        Char_RunKindStep(o);
        o->act[0] = 1;
        o->act[1] = classify_explicit_target_yaw_against_actor_into_four_action_codes_candidate(o, (s16)FB7_GOAL(o), 0x400);
        if (o->act[1] == 3) {
            o->wayStep = 4;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = o->act[3] = 0;
            o->unk92 = FB7_GOAL(o);
        }
        break;
    case 3:
        Char_RunKindStep(o);
        if (o->act[1] != 0x15) {
            o->wayStep = 2;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = o->act[3] = 0;
        }
        break;
    case 4:
        if (check_action_button_for_local_player(o)) {
            o->wayStep++;
        }
        Char_RunKindStep(o);
        break;
    case 5:
        o->wayStep++;
        if (FIELD(o, u8, 0xABA) != 0) {
            FIELD(o, s16, CHR_VER(0x115E, 0x1172)) = 1;
        }
    case 6:
        Char_RunKindStep(o);
        switch (o->act[1]) {
        case 0:
        case 0x34:
            o->wayStep++;
            o->unkFCC = 0;
            break;
        }
        break;
    case 7:
        Char_RunKindStep(o);
        break;
    }
}

/* Steps the actor toward its goal in substate 0xF until it is within 50 units, then holds.
   Both games. */
void tick_FB7_four_substate_F_approach_until_full_distance_below_fifty_candidate(DrawObjFull *o) {
    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep++;
        if (o->act[1] == 0xF) {
            break;
        }
        o->act[0] = 1;
        o->act[1] = 0xF;
        o->act[3] = 0;
        o->act[2] = 0;
    case 2:
        Char_RunKindStep(o);
        if (Char_GetDistance(o, (f32 *)((u8 *)o + CHR_VER(0xFDC, 0xFFC))) < 50.0f) {
            o->unkFCC = 0;
            o->wayStep++;
        }
        break;
    case 3:
        Char_RunKindStep(o);
        break;
    }
}

/* Steps the actor toward its goal in substate 0x10 until it is within 50 units, then holds.
   Both games. */
void tick_FB7_five_substate_10_approach_until_full_distance_below_fifty_candidate(DrawObjFull *o) {
    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep++;
        if (o->act[1] == 0x10) {
            break;
        }
        o->act[0] = 1;
        o->act[1] = 0x10;
        o->act[3] = 0;
        o->act[2] = 0;
    case 2:
        Char_RunKindStep(o);
        if (Char_GetDistance(o, (f32 *)((u8 *)o + CHR_VER(0xFDC, 0xFFC))) < 50.0f) {
            o->unkFCC = 0;
            o->wayStep++;
        }
        break;
    case 3:
        Char_RunKindStep(o);
        break;
    }
}

/* Starts a zone action for the actor, then runs its step until the actor reaches substate 0 or 0x34.
   Both games. */
void tick_FB7_six_interaction_request_and_substate_completion_candidate(DrawObjFull *o) {
    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep++;
        Char_DoZoneAction(o, 1);
        Char_RunKindStep(o);
    case 2:
        Char_RunKindStep(o);
        switch (o->act[1]) {
        case 0:
        case 0x34:
            o->wayStep++;
            o->unkFCC = 0;
            break;
        }
        break;
    case 3:
        Char_RunKindStep(o);
        break;
    }
}

/* Way 7: turns the character's back to its point (File 2 keeps it at 0xFFC), then moves to it facing away
   (step 9) until it is within 20 units.
   Both games. */
void tick_FB7_seven_reverse_point_approach_then_face_away_candidate(DrawObjFull *o) {
    u8 before = o->act[1];

    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep++;
        o->act[0] = 1;
        o->act[1] = Char_GetStepToward(o, VER_LABEL(o->walkGoal, &FIELD(o, f32, 0xFFC)), 0x600);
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
        o->act[1] = Char_GetStepToward(o, VER_LABEL(o->walkGoal, &FIELD(o, f32, 0xFFC)), 0x600);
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
        if (Char_GetFloorDistance(o, VER_LABEL(o->walkGoal, &FIELD(o, f32, 0xFFC))) < 20.0f) {
            o->unkFCC = 0;
        }
        Char_TurnToward(o, 2);
        Char_RunKindStep(o);
        break;
    }
}

/* Puts the actor in action 1, substate 0x48 or 0x49 by a flag, then runs its secondary action.
   Both games. */
void tick_FB7_eight_action_one_48_or_49_with_command_halfword_candidate(DrawObjFull *o) {
    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep++;
#ifdef VERSION_F2
        if (FIELD(o, s8, 0x1167) == 0) {
#else
        FIELD(o, s16, 0x522) = FIELD(o, s16, CHR(0xFD4));
        if (FIELD(o, s8, CHR(0x1155)) == 0) {
#endif
            o->act[0] = 1;
            o->act[1] = 0x48;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        } else {
            o->act[0] = 1;
            o->act[1] = 0x49;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        }
    case 2:
        Char_RunSecondaryAction(o);
        break;
    case 3:
        o->unkFCC = 0;
        break;
    }
}

/* Moves the actor from action 1 to action 2 and then runs its secondary action once.
   Both games. */
void tick_FB7_nine_enter_action_two_and_acknowledge_dispatch_phase_candidate(DrawObjFull *o) {
    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep++;
        if (o->act[0] != 2) {
            if (o->act[0] == 1) {
                o->act[0] = 2;
                o->act[1] = 0;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
            } else {
                o->wayStep = 3;
            }
        }
        break;
    case 2:
        Char_RunSecondaryAction(o);
    case 3:
        o->unkFCC = 0;
        break;
    }
}

/* Both games. */
void tick_FB7_ten_action_two_refresh_then_wait_for_substate_one_candidate(DrawObjFull *o) {
    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep++;
        if (o->act[0] == 2) {
            Item_SelectUseAction(o);
            o->wayStep = 3;
        } else if (o->act[0] == 1) {
            o->act[0] = 2;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        } else {
            o->wayStep = 5;
        }
        break;
    case 2:
        Char_RunSecondaryAction(o);
        if (o->act[1] == 1) {
            Item_SelectUseAction(o);
            o->wayStep++;
        }
        break;
    case 3:
        Char_RunSecondaryAction(o);
        if (o->act[1] == 1) {
            o->wayStep++;
        }
        break;
    case 4:
        Char_RunSecondaryAction(o);
    case 5:
        o->unkFCC = 0;
        break;
    }
}

/* Puts an actor in action 2 into substate 7 and runs it until it is back in action 1.
   Both games. */
void tick_FB7_eleven_action_two_substate_seven_until_return_to_action_one_candidate(DrawObjFull *o) {
    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep++;
        if (o->act[0] == 2) {
            o->act[0] = 2;
            o->act[1] = 7;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        } else {
            o->wayStep = 4;
        }
        break;
    case 2:
        Char_RunSecondaryAction(o);
        if (o->act[0] == 1) {
            o->wayStep++;
        }
        break;
    case 3:
        Char_RunSecondaryAction(o);
    case 4:
        o->unkFCC = 0;
        break;
    }
}

/* Repeats the aimed action on its target: File 2 also keeps the gun turned toward the target.
   Both games. */
void tick_FB7_twelve_or_fourteen_repeated_target_action_two_sequence_candidate(DrawObjFull *o) {
#ifdef VERSION_F2
    DrawObjFull *target;

#endif
    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep++;
        if (o->act[0] == 2) {
            o->unk24 = Char_PickAimTarget(o);
            if (o->act[1] == 1) {
                Item_SelectUseAction(o);
                o->wayStep = 3;
            } else {
                o->act[0] = 2;
                o->act[1] = 0;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
            }
        } else if (o->act[0] == 1) {
            o->act[0] = 2;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        } else {
            o->wayStep = 7;
        }
        break;
    case 2:
#ifdef VERSION_F2
        Char_LeanToAim(o);
        target = func_0063E0D0(o->unkCDC);
        if (target != NULL) {
            o->unk92 = func_00346C50(o->pos, target->pos);
        }
#endif
        Char_RunSecondaryAction(o);
        if (o->act[1] == 1) {
            Item_SelectUseAction(o);
            o->wayStep++;
        }
        break;
    case 3:
#ifdef VERSION_F2
        Char_LeanToAim(o);
#endif
        Char_RunSecondaryAction(o);
        if (o->act[1] == 1) {
            o->wayStep++;
        }
        if (o->act[0] == 1) {
            if (o->act[1] == 0x3F) {
                o->wayStep = 8;
            }
        }
        break;
    case 4:
        Char_RunSecondaryAction(o);
        if (--((Npc *)o)->unk113C != 0) {
            Item_SelectUseAction(o);
            o->wayStep = 3;
            o->unk24 = Char_PickAimTarget(o);
#ifdef VERSION_F2
            Char_LeanToAim(o);
#endif
        } else {
            o->wayStep++;
            o->act[0] = 2;
            o->act[1] = 7;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        }
        break;
    case 5:
        Char_RunSecondaryAction(o);
        if (o->act[0] == 1) {
            o->wayStep++;
        }
        break;
    case 6:
        Char_RunSecondaryAction(o);
    case 7:
        o->unkFCC = 0;
        break;
    case 8:
        Char_RunSecondaryAction(o);
        if (o->act[1] != 0x3F) {
            o->wayStep = 0;
        }
        break;
    }
}

/* Way 13: turns the character to the facing it is given (File 2 keeps it at 0x1014), then stands and ends
   the way.
   Both games. */
void tick_FB7_thirteen_align_explicit_command_yaw_and_clear_acknowledgement_candidate(DrawObjFull *o) {
    u8 before = o->act[1];

    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep++;
        o->act[0] = 1;
        o->act[1] = classify_explicit_target_yaw_against_actor_into_four_action_codes_candidate(o, (s16)VER_LABEL(o->goal, FIELD(o, u16, 0x1014)), 0x400);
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
        o->act[1] = classify_explicit_target_yaw_against_actor_into_four_action_codes_candidate(o, (s16)VER_LABEL(o->goal, FIELD(o, u16, 0x1014)), 0x400);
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

/* Way 15: turns the character to the facing it is given (File 2 keeps it at 0x1014), then steers it to the
   point in substate 6.
   Both games. */
void tick_FB7_fifteen_classify_command_yaw_then_point_steer_substate_six_candidate(DrawObjFull *o) {
    u8 before = o->act[1];

    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep++;
        o->act[0] = 1;
        o->act[1] = classify_explicit_target_yaw_against_actor_into_four_action_codes_candidate(o, (s16)VER_LABEL(o->goal, FIELD(o, u16, 0x1014)), 0x600);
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
        o->act[1] = classify_explicit_target_yaw_against_actor_into_four_action_codes_candidate(o, (s16)VER_LABEL(o->goal, FIELD(o, u16, 0x1014)), 0x600);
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

/* A bone's world matrix from its parent's (whose scale px, py, pz it takes back out): its own
   scale (0x104, also into scale for its children), turn (0x40) and place (0x70).
   Both games. */
void compose_model_node_matrix(u8 *bone, f32 *parent, f32 *scale, f32 px, f32 py, f32 pz) {
    f32 m110[16];
    f32 mD0[16];
    f32 m90[16];
    f32 m50[16];

    flmatInit(m110);
    scale[0] = *(f32 *)(bone + 0x104);
    scale[1] = *(f32 *)(bone + 0x108);
    scale[2] = *(f32 *)(bone + 0x10C);
    flmatMakeScale(m110, scale[0], scale[1], scale[2]);
    flmatInit(mD0);
    mD0[0] = 1.0f / px;
    mD0[5] = 1.0f / py;
    mD0[10] = 1.0f / pz;
    mD0[12] = *(f32 *)(bone + 0x70);
    mD0[13] = *(f32 *)(bone + 0x74);
    mD0[14] = *(f32 *)(bone + 0x78);
    flmatInit(m90);
    flmatMul33(m90, m110, (f32 *)(bone + 0x40));
    flmatMul(m50, m90, mD0);
    flmatMul((f32 *)bone, m50, parent);
}

/* Updates the skeleton from its root bone under the world matrix m.
   Both games. */
void update_model_hierarchy(void *root, f32 *m) {
    walk_model_node_child(root, m, 1.0f, 1.0f, 1.0f);
}

/* Updates bone and its children and siblings from parent: each with an IK chain on it runs its
   callback (0x178; compose_model_node_matrix also gets the scale and may change it for the children).
   Both games. */
void walk_model_node_child(u8 *bone, f32 *parent, f32 sx, f32 sy, f32 sz) {
    IkChain *ik;
    void (*cb)();
    f32 *pz;
    f32 *py;
    f32 s[3];

    py = &s[1];
    pz = &s[2];
    s[0] = sx;
    *py = sy;
    *pz = sz;
    ik = *(IkChain **)(bone + 0x17C);
    if (ik != NULL && ik->on) {
        cb = *(void (**)())(bone + 0x178);
        if (cb == (void (*)())compose_model_node_matrix) {
            compose_model_node_matrix(bone, parent, s, sx, sy, sz);
        } else {
            cb(ik, bone, parent);
        }
    }
    if (*(u8 **)(bone + 0xD0) != NULL) {
        walk_model_node_child(*(u8 **)(bone + 0xD0), (f32 *)bone, s[0], *py, *pz);
    }
    if (*(u8 **)(bone + 0xCC) != NULL) {
        walk_model_node_child(*(u8 **)(bone + 0xCC), parent, sx, sy, sz);
    }
}

/* The chain's middle bone: posed with its first (solve_two_link_model_constraint).
   Both games. */
void func_005A5370(IkChain *ik, u8 *bone, f32 *parent) {
}

/* The chain's first bone: aims the two bones at the target (0xAC), bending at the middle by
   the cosine rule, or straight when it is out of reach; the up vector by mode (0 none, 1 in
   the parent's frame, 2 a point).
   Both games. */
void solve_two_link_model_constraint(IkChain *ik, u8 *bone, f32 *parent) {
    f32 u[3];
    f32 d[3];
    IkVec3A sc;
    f32 m230[16];
    f32 m1F0[16];
    f32 m1B0[16];
    f32 m170[16];
    f32 m130[16];
    f32 mF0[16];
    f32 mB0[16];
    f32 m70[16];
    f32 *dy;
    f32 *dz;
    f32 *r1;
    f32 *r4;
    f32 *r5;
    f32 len0;
    f32 len1;
    f32 l2;
    f32 a2;
    f32 b2;
    f32 c;
    f32 sn;
    f32 px;
    f32 py;
    f32 pz;

    flmatInit(m70);
    flmatRotX33(m70, ik->unkBC);
    sc = D_006D7550;
    compose_model_node_matrix(bone, parent, sc.v, *(f32 *)(*(u8 **)(bone + 0xC8) + 0x104),
                  *(f32 *)(*(u8 **)(bone + 0xC8) + 0x108),
                  *(f32 *)(*(u8 **)(bone + 0xC8) + 0x10C));
    flmatCopy(m1F0, (f32 *)bone);
    px = m1F0[12];
    dy = &d[1];
    dz = &d[2];
    py = m1F0[13];
    d[0] = ik->tgt[0] - px;
    *dy = ik->tgt[1] - py;
    pz = m1F0[14];
    *dz = ik->tgt[2] - pz;
    switch (*(u16 *)&ik->mode) {
    case 0:
        break;
    case 1:
        flvecApplyMat33(u, ik->up, parent);
        break;
    case 2:
        u[0] = ik->up[0] - px;
        u[1] = ik->up[1] - py;
        u[2] = ik->up[2] - pz;
        break;
    }
    Mat_MakeBasisXAxisXY(m1F0, d, u);
    flmatInit(m1B0);
    flmatRotX33(m1B0, ik->angle);
    flmatMul2(m1B0, m1F0);
    flmatCopy(m1F0, m1B0);
    len0 = ik->len0;
    len1 = ik->len1;
    l2 = d[0] * d[0] + *dy * *dy + *dz * *dz;
    a2 = len0 * len0;
    b2 = len1 * len1;
    c = Math_SafeSqrt(l2);
    if (!(c < len0 + len1)) {
        flmatMul(m1B0, m70, m1F0);
        flmatCopy(m1F0, m1B0);
        flmatMul((f32 *)ik->b0, ik->m0, m1F0);
        flmatMul((f32 *)ik->b1, ik->m1, m1F0);
        *(f32 *)(ik->b1 + 0x30) += m1F0[0] * len0;
        *(f32 *)(ik->b1 + 0x34) += m1F0[1] * len0;
        *(f32 *)(ik->b1 + 0x38) += m1F0[2] * len0;
        return;
    }
    flmatInit(m230);
    c = (a2 + l2 - b2) / (2.0f * c * len0);
    if (c != 1.0f) {
        sn = Math_SafeSqrt(1.0f - c * c);
    } else {
        sn = 0.0f;
    }
    m230[0] = c;
    r1 = &m230[1];
    *r1 = sn;
    r4 = &m230[4];
    *r4 = -sn;
    r5 = &m230[5];
    *r5 = c;
    flmatMul(m170, m230, m1F0);
    flmatMul(mF0, m70, m170);
    flmatMul((f32 *)ik->b0, ik->m0, mF0);
    c = (b2 + a2 - l2) / (2.0f * len0 * len1);
    if (c != 1.0f) {
        sn = Math_SafeSqrt(1.0f - c * c);
    } else {
        sn = 0.0f;
    }
    m230[0] = -c;
    *r1 = -sn;
    *r4 = sn;
    *r5 = -c;
    m230[12] = ik->len0;
    m230[13] = 0.0f;
    m230[14] = 0.0f;
    flmatMul(m130, m230, m170);
    flmatMul(mB0, m70, m130);
    flmatMul((f32 *)ik->b1, ik->m1, mB0);
}

/* (angle goes in f12 wherever it is listed; listed third, callers load it first, as the original does)
   Both games. */
static inline void Ik_Vec3Add(Vec3 *dst, Vec3 *a, Vec3 *b) {
    dst->x = a->x + b->x;
    dst->y = a->y + b->y;
    dst->z = a->z + b->z;
}

/* Builds rest basis frames and bone callbacks for a two-bone IK chain.
   Both games. */
void construct_two_link_constraint_frames(IkChain *ik, s32 mode, f32 angle, u8 *b0, u8 *b1, u8 *b2,
                                          f32 *scale, f32 x, f32 y, f32 z) {
    IkVec3A sc;
    f32 up[3];
    f32 d[3];
    f32 p[3];
    f32 n[3];
    f32 w0[16];
    f32 w1[16];
    f32 w2[16];
    f32 t0[16];
    f32 inv0[16];
    f32 t1[16];
    f32 inv1[16];
    f32 m[16];
    f32 r[16];
    f32 len0;
    f32 len1;

    sc = *(IkVec3A *)scale;
    up[0] = x;
    up[1] = y;
    up[2] = z;
    flmatMakeScale(m, sc.v[0], sc.v[1], sc.v[2]);
    flvecApplyMat33(p, (f32 *)(b0 + 0xF4), m);
    Ik_Vec3Add((Vec3 *)p, (Vec3 *)p, (Vec3 *)&m[12]);
    flmatSetTrans(m, p[0], p[1], p[2]);
    flmatCopy(w0, m);
    flvecApplyMat33(p, (f32 *)(b1 + 0xF4), m);
    Ik_Vec3Add((Vec3 *)p, (Vec3 *)p, (Vec3 *)&m[12]);
    flmatSetTrans(m, p[0], p[1], p[2]);
    flmatCopy(w1, m);
    flvecApplyMat33(p, (f32 *)(b2 + 0xF4), m);
    Ik_Vec3Add((Vec3 *)p, (Vec3 *)p, (Vec3 *)&m[12]);
    flmatSetTrans(m, p[0], p[1], p[2]);
    flmatCopy(w2, m);
    d[0] = w2[12] - w0[12];
    d[1] = w2[13] - w0[13];
    d[2] = w2[14] - w0[14];
    Mat_MakeBasisXAxisXY(m, d, up);
    flmatInit(r);
    flmatRotX33(r, -angle);
    flmatMul(m, r, m);
    n[0] = m[8];
    n[1] = m[9];
    n[2] = m[10];
    d[0] = w1[12] - w0[12];
    d[1] = w1[13] - w0[13];
    d[2] = w1[14] - w0[14];
    len0 = Math_SafeSqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
    flmatCopy(t0, w0);
    Mat_BuildBasisXZ(t0, d, n);
    flmatInvert(inv0, t0);
    flmatMul(ik->m0, w0, inv0);
    d[0] = w2[12] - w1[12];
    d[1] = w2[13] - w1[13];
    d[2] = w2[14] - w1[14];
    len1 = Math_SafeSqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
    flmatCopy(t1, w1);
    Mat_BuildBasisXZ(t1, d, n);
    flmatInvert(inv1, t1);
    flmatMul(ik->m1, w1, inv1);
    ik->mode = mode;
    ik->on = 1;
    ik->up[0] = x;
    ik->up[1] = y;
    ik->up[2] = z;
    ik->angle = angle;
    ik->b0 = b0;
    ik->b1 = b1;
    ik->len0 = len0;
    ik->len1 = len1;
    ik->unkBC = 0.0f;
    *(void **)(b0 + 0x178) = solve_two_link_model_constraint;
    *(void **)(b0 + 0x17C) = ik;
    *(void **)(b1 + 0x178) = func_005A5370;
    *(void **)(b1 + 0x17C) = ik;
    *(void **)(b2 + 0x178) = compose_model_node_matrix;
    *(void **)(b2 + 0x17C) = ik;
}

/* The feet on the floor: with any chain on, each leg's chain (0x560, 0x620) aims at its foot
   and lifts it to the floor under it (0xAA0, 0xAA4), then the skeleton is posed again when
   one moved.
   Both games. */
void func_005A5BA0(DrawObjFull *o) {
    f32 m110[16];
    f32 mD0[16];
    f32 m90[16];
    f32 m50[16];
    f32 p[3];
    u8 k;
    u8 *bones = (u8 *)o->model + 0x820;
    u32 i;
    u8 n;
    u8 want; /* match: a byte, so the floor kind loads with daddiu */
    u8 r;
    f32 *py;

    if (D_0048BF88[0]) {
        Actor_PoseSkeleton(o);
        return;
    }
    n = 0;
    for (i = 0; i < 7; i++) {
        n += o->ik[i].on != 0;
    }
    if (!n) {
        Actor_PoseSkeleton(o);
        return;
    }
    switch (o->type) {
    case 0:
    case 1:
        D_0023BE78 = o->condition == 3 ? D_006D7580[o->character] : D_006D7560[o->character];
        D_0023BE78 +=
            o->gravity * (o->scale[1] / (o->npcModel ? gNpcModelTable[o->npcModel - 1].scale
                    : gCharacterScales[o->character][0]));
        D_0023BE74 = 0.0f;
        break;
    default:
        D_0023BE78 = 10.0f;
        D_0023BE78 += o->gravity;
        D_0023BE74 = 0.0f;
        break;
    }
    Actor_PoseSkeleton(o);
    if (!(o->ik[0].on | o->ik[1].on)) {
        return;
    }
    flmatCopy(m90, *(f32 **)(bones + 0x1C));
    flmatCopy(m110, *(f32 **)(bones + 0x24));
    flmatCopy(m50, *(f32 **)(bones + 0x10));
    flmatCopy(mD0, *(f32 **)(bones + 0x18));
    flmatGetTrans(o->ik[0].tgt, m110);
    o->ik[0].up[0] = m90[12] - 50.0f * m90[0];
    o->ik[0].up[1] = m90[13] - 50.0f * m90[1];
    o->ik[0].up[2] = m90[14] - 50.0f * m90[2];
    flmatGetTrans(o->ik[1].tgt, mD0);
    o->ik[1].up[0] = m50[12] + 50.0f * m50[0];
    o->ik[1].up[1] = m50[13] + 50.0f * m50[1];
    o->ik[1].up[2] = m50[14] + 50.0f * m50[2];
    switch (o->type) {
    case 0:
        /* match: both arms give 0xFF, and the original keeps the two branches */
        switch (o->motionKind) {
        case 0:
            want = 0xFF;
            break;
        default:
            want = 0xFF;
            break;
        }
        break;
    case 1:
        want = 0xFF;
        break;
    case 2:
        want = 0xFF;
        break;
    }
    py = &p[1];
    *(Vec3 *)p = *(Vec3 *)o->ik[0].tgt;
    *py = o->pos[1];
    if (o->floorKind == 1) {
        o->leftFootY = Coll_GetFloorHeight(p, &k, want);
        o->leftFootY += D_0023BE78 + D_0023BE74;
    } else {
        o->leftFootY = Coll_GetFloorHeight(p, &k, 0xFF);
        o->leftFootY += D_0023BE78;
    }
    *(Vec3 *)p = *(Vec3 *)o->ik[1].tgt;
    *py = o->pos[1];
    if (o->floorKind == 1) {
        o->rightFootY = Coll_GetFloorHeight(p, &k, want);
        o->rightFootY += D_0023BE78 + D_0023BE74;
    } else {
        o->rightFootY = Coll_GetFloorHeight(p, &k, 0xFF);
        o->rightFootY += D_0023BE78;
    }
    r = 0;
    if (o->ik[0].tgt[1] < o->leftFootY) {
        o->ik[0].tgt[1] = o->leftFootY;
        r = 1;
    }
    if (o->ik[1].tgt[1] < o->rightFootY) {
        r |= 2;
        o->ik[1].tgt[1] = o->rightFootY;
    }
    if (r) {
        update_model_hierarchy(*(void **)bones, (f32 *)((u8 *)o + 0x50));
    }
}

/* Fits two-link constraint frames to the actor's model bones.
   Both games. */
void func_005A5FC0(DrawObjFull *obj) {
    u8 *bones;

    if (gGame.unk28 != 0) {
        return;
    }
    bones = (u8 *)obj->model + 0x820;
    if (*(s32 *)bones != 0 && bones != NULL) {
        construct_two_link_constraint_frames((IkChain *)((u8 *)obj + 0x560), 2, D_00239E00, *(u8 **)(bones + 0x1C), *(u8 **)(bones + 0x20),
                      *(u8 **)(bones + 0x24), obj->scale, 1.0f, 0.0f, 0.0f);
        construct_two_link_constraint_frames((IkChain *)((u8 *)obj + 0x620), 2, D_00239E04, *(u8 **)(bones + 0x10), *(u8 **)(bones + 0x14),
                      *(u8 **)(bones + 0x18), obj->scale, -1.0f, 0.0f, 0.0f);
    }
}

/* Clears byte 2 of the room's 16 texture animations (0x60 each at 0x4730).
   Both games. */
void clear_active_byte_in_sixteen_interaction_records(void) {
    s32 i;

    for (i = 15; i >= 0; i--) {
        (D_00470090 + VER(0x4730, 0x4F40) + i * 0x60)[2] = 0;
    }
}

/* Each frame: the players' pending func_00540750, then the switches' animations. */
#pragma push

#pragma optimization_level 4

/* Both games. */
void service_deferred_actor_cleanup_and_sixteen_scripted_interactions_candidate(void) {
    s32 i;
    u8 p;
    u8 *a;
    u8 *c;

    if (is_session_offline() == 1) {
        for (i = 0; i < D_0023BE14; i++) {
            if (ROOMSW->pend[i] != 0 && gPlayers[i].motionKind != 0x32) {
                ROOMSW->pend[i] = 0;
                func_00540750(&gPlayers[i]);
            }
        }
    } else {
        p = gGame.playerNo;
        a = ROOMSW->pend;
        if (a[p] != 0 && gPlayers[p].motionKind != 0x32) {
            a[p] = 0;
            func_00540750(&gPlayers[p]);
        }
    }
    for (i = 0; i < 16; i++) {
        tick_scene_slot_matrix_curve_and_scheduled_position_sound_candidate(i);
#ifdef VERSION_F2
        if (ROOMSW->sw[i].unk16 != 0) {
            ROOMSW->sw[i].unk16--;
            if (ROOMSW->sw[i].unk16 == 0) {
                ROOMSW->sw[i].unk15 = 0;
            }
        }
#endif
        if (ROOMSW->sw[i].state != 2) {
            continue;
        }
        a = D_006ED840[ROOMSW->sw[i].anim];
        if (ROOMSW->sw[i].unk2 != 0 && ROOMSW->sw[i].unk1 == 2) {
            c = a + ROOMSW->sw[i].step;
            if ((a + ROOMSW->sw[i].step)[1] != 0xFF) {
                if (D_006ED780[c[1]][0] != 2) {
                    ROOMSW->sw[i].state = 1;
                    restart_scene_slot_curve_from_direct_remap_selector_candidate(a[ROOMSW->sw[i].step], i);
                }
            } else {
                ROOMSW->sw[i].unk1 = D_006ED780[c[-1]][1];
                ROOMSW->sw[i].state = 0;
            }
        } else {
            ROOMSW->sw[i].step++;
            c = a + ROOMSW->sw[i].step;
            if (*c != 0xFF) {
                ROOMSW->sw[i].unk1 = D_006ED780[*c][0];
                ROOMSW->sw[i].state = 1;
                restart_current_scene_program_curve_group_at_existing_cursor_candidate(i);
            } else {
                ROOMSW->sw[i].unk1 = D_006ED780[c[-1]][1];
                ROOMSW->sw[i].state = 0;
            }
        }
    }
}

#pragma pop

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_41_f2.c.
   File 1 only. */
void apply_model_style_override_and_advance_interaction_records_candidate(void) {
    s32 i;
    u8 *g;
    u8 *f;
    u8 *e;

    g = D_00470090;
    if (FIELD(D_00470090, s32, 0x894) != -1) {
        for (i = 0; i < 128; i++) {
            *(s32 *)(g + i * 4 + 0x920) = FIELD(g, s32, 0x894);
        }
    }
    if (disabled_feature_query_zero(0x64) != 0 && gOptions.scenario == 1 && gOptions.room == 0x19) {
        func_00663560();
    }
    for (i = 0; i < 16; i++) {
        e = g + i * 0x60;
        if (*(f = e + 0x473B) != 0 && e[0x4733] == 0) {
            start_door_slot_program_from_zone(i);
            *f = 0;
        }
    }
    service_deferred_actor_cleanup_and_sixteen_scripted_interactions_candidate();
    for (i = 23; i >= 0; i--) {
        *(s16 *)(D_00470090 + i * 2 + 0x4700) = 0;
    }
}

/* Both games. */
void bind_model_slot_to_external_pose_and_copy_current_pose(u8 k, Mat44 *m) {
    D_00472D00[k >> 5] |= 1 << (k & 0x1F);
    D_00472D10[k] = m;
    *m = D_00470BB0[k];
}

/* Sets the room's 0x80 words at 0x920 to -1.
   File 1 only. */
void reset_all_128_model_slot_style_words_to_minus_one(void) {
    s32 i;

    for (i = 127; i >= 0; i--) {
        *(s32 *)(D_00470090 + i * 4 + 0x920) = -1;
    }
}

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_41_f2.c. */
/* Task of a character handing over an item (action 1 step 0x24): makes the item, says the character's line when it
   is not our player, and removes the item when the action ends.
   File 1 only. */
void start_owned_resource_action_nine_and_request_remote_actor_voice_then_cleanup_models_candidate(
    ItemVoiceTask *task) {
    DrawObjFull *p = task->who;
    Tbl8 voices = D_006D79D0;

    if (p->act[0] != 1 || p->act[1] != 0x24) {
        task->step = 0xFF;
    }
    switch (task->step) {
    case 0:
        task->step++;
        task->slot = p->useItem;
        start_item_action_nine(task->slot);
        if (is_session_offline() == 1) {
            if (p->kind != 0) {
                TimedText_ShowMode2For60(0);
                request_actor_voice_stream(p, 0, voices.v[p->character]);
            }
        } else if (p->kind != gGame.playerNo) {
            TimedText_ShowMode2For60(0);
            request_actor_voice_stream(p, 0, voices.v[p->character]);
        }
        break;
    case 1:
        break;
    default:
        if (task->slot != 0) {
            ItemSlot_RemoveObj(task->slot);
        }
        Task_Free(task);
        break;
    }
}

/* Both games. */
void create_flag_gated_periodic_effect_task_at_source_payload_xyz_candidate(Zone *z) {
    ZoneTask *t = create_callback_task(z, Zone_RunPeriodicEffect);

    if (t != NULL) {
        *(F3 *)t->pos = *(F3 *)&z->unk44;
    }
}

/* Spawns a random effect at the zone's point at a steady interval until the flag the zone names is set.
   Both games. */
void Zone_RunPeriodicEffect(ZoneTask *t) {
    Zone *z = t->owner;
#ifdef VERSION_F2
    Vec4f tint = D_00719910;
#endif
    u16 f = z->unk52;

    if (f & 0x8000) {
        if (Map_IsLevelShown(f & VER(0x3FFF, 0x1FFF))) {
            t->state = 3;
        }
#ifdef VERSION_F2
    } else if (f & 0x4000) {
        s32 i;

        for (i = 0; i < *(u8 *)&D_0048AEA9; i++) { /* match: read through the address, so the count is reloaded each pass */
            if (*(u16 *)((u8 *)&D_0048AC10 + 0x12F6 + i * 2) == (z->unk52 & 0x1FFF)) {
                t->state = 3;
            }
        }
#endif
    } else {
        if (FlagBank_Test(f)) {
            t->state = 3;
        }
    }
    switch (t->state) {
    case 0:
        t->state++;
        t->timer = 0;
        t->unkE = 0;
    case 1:
        if (--t->timer < 0) {
#ifdef VERSION_F2
            if (z->unk52 & 0x4000) {
                func_005AFE00(t->pos, &t->unkE, tint.v);
            } else
#endif
            {
                spawn_random_resource_periodic_effect_and_update_packed_cycle_candidate(t->pos, &t->unkE);
            }
            t->state++;
            t->timer = 0;
        }
        break;
    case 2:
        t->timer++;
        if (t->timer >= 4) {
            t->timer = t->unkE & 0xFFF;
            t->state = 1;
        }
        break;
    default:
        Task_Free(t);
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_f2.c.
   File 1 only. */
void func_005A9D20(void) {
    Npc *n;
    u32 i;

    D_0023BF48 = 1;
    for (i = 0; i < 8; i++) {
        Char_StepMove(&gPlayers[i]);
    }
    for (n = gNpcList; n != NULL; n = n->next) {
        Char_StepMove(n);
    }
    D_0023BF48 = 0;
    Enemy_MoveAllOntoFloor();
}

/* Both games. */
void reset_and_transform_collision_points_for_eight_active_primary_actors_candidate(void) {
    DrawObjFull *p;
    u8 i;

    for (i = 0; i < 8; i++) {
        p = &gPlayers[i];
        if (p->active != 0) {
            reset_actor_contact_result_and_enqueue_collision_shape_with_cooldown_candidate(p);
            transform_terminated_model_joint_collision_points_into_world_xyz_candidate(p);
        }
    }
}

/* Both games. */
void func_005ABB40(void) {
    Npc *n;

    for (n = gNpcList; n != NULL; n = n->next) {
        reset_actor_contact_result_and_enqueue_collision_shape_with_cooldown_candidate(n);
        transform_terminated_model_joint_collision_points_into_world_xyz_candidate(n);
    }
}

/* Both games. */
void func_005ABB80(void) {
    DrawObjFull *t;

    for (t = gEnemyList; t != NULL; t = t->next) {
        reset_actor_contact_result_and_enqueue_collision_shape_with_cooldown_candidate(t);
        if (FIELD(t, s32, ENM_VER(0xC94, 0xCB0)) & 2) {
            transform_terminated_collision_points_by_actor_matrix50_candidate(t);
        } else {
            transform_terminated_model_joint_collision_points_into_world_xyz_candidate(t);
        }
    }
}

/* Clears bit n + 28 of D_003938E8.
   Both games. */
void clear_indexed_upper_scene_render_mask_bit_candidate(s32 n) {
    D_003938E8[0] &= ~(0x1000 << (n + 0x10));
}

/* Sets bit n + 28 of D_003938E8.
   Both games. */
void set_indexed_upper_scene_render_mask_bit_candidate(s32 n) {
    D_003938E8[0] |= 0x1000 << (n + 0x10);
}

/* Both games. */
void spawn_random_resource_periodic_effect_and_update_packed_cycle_candidate(f32 *pos, s16 *wait) {
    Obj250L *e;
    s16 n;
    s16 t;

    e = Effect_Spawn(NULL, pos, 0, (random_number(1) & 0xFFFF) % 3 + 0x24, 0, 0x1A193, Effect_UpdateDelayed);
    if (e == NULL) {
        return;
    }
    *(GlintVec *)&e->pos = *(GlintVec *)pos;
    e->timer0 = 0;
    e->unkF0 = 30.0f;
    n = *wait >> 12;
    t = (n == 2) ? 0 : n + 1;
    *wait = t << 12;
    if (t == 0) {
        n = e->timer1 / 2 + t * 30 - 4;
    } else {
        n = e->timer1 / 2 + (t + 1) * 30 - 4;
    }
    if (n < 0) {
        n = 0;
    }
    *wait |= n;
}

/* A splash effect (0x41) at t's model's point 0x848 (x, z) and t's height.
   Both games. */
#ifdef VERSION_F2
void spawn_effect41_at_actor_node_xz_and_actor_height_candidate(DrawObjFull *o) {
    func_005B0640(o, 10, 1.0f);
#else
void spawn_effect41_at_actor_node_xz_and_actor_height_candidate(u8 *t) {
    f32 v[3];
    Obj250L *e;
    u8 *m = FIELD(t, u8 *, 0x34);

    v[0] = FIELD(FIELD(m, u8 *, 0x848), f32, 0x30);
    v[1] = FIELD(t, f32, 0x3C);
    v[2] = FIELD(FIELD(m, u8 *, 0x848), f32, 0x38);
    e = Effect_Spawn(NULL, v, -1, 0x41, 0, 0x1A193, Effect_UpdateSimple);
    if (e != NULL) {
        e->unk23E = 0x100;
        e->scale = D_00239DCC;
#endif
    }
#ifndef VERSION_F2
}
#endif

#ifdef VERSION_F1
extern f32 D_00239CBC;
extern f32 D_00239CF0;
extern f32 D_00239CCC;
extern u8 D_00341EB0[];
void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void Effect_UpdateThenFadeOut(Obj250L *e);
void Effect_SetTint(Obj250L *p, f32 r, f32 g, f32 b);
Obj250L *Effect_SpawnStandard(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags);
void func_00547F30(void *t);
void request_spatial_actor_sound_bank12(DrawObjFull *o, s32 se, s32 unused);

/* Bursts effects from a bone of an enemy (type 1: bone 14 or 20 by its variant, others bone 2): effects 0x72 and
   0x73 on the bone, a fading effect 0x74 3 units above its feet turned a random way, then 8 to 11 pieces of 0x75
   from the bone, and sound 10.
   File 1 only. */
void Effect_SpawnBurst72To75(DrawObjFull *t) {
    f32 at[3] = {0};
    Mat44 m;
    Obj250L *e;
    ThingDef *defs;
    s32 n;
    FlBone **bones;
    s32 idx;
    FlBone **bone;

    bones = (FlBone **)(FIELD(t, u8 *, 0x34) + 0x820);
    defs = gThingKinds[t->kind].defs;
    if (t->kind == 1) {
        idx = (defs[FIELD(t, u16, CHR(0xBBA))].unk5 != 1) ? 20 : 14;
    } else {
        idx = 2;
    }
    bone = &bones[idx];
    if ((e = Effect_SpawnStandard((Mat44 *)*bone, at, 0, 0x72, 0, 0x1A193)) != NULL) {
        e->unk4 = 0;
        Effect_SetTint(e, D_00239CF0, 0.0f, 0.0f);
    }
    if ((e = Effect_SpawnStandard((Mat44 *)*bone, at, 0, 0x73, 0, 0x1A193)) != NULL) {
        e->unk4 = 1;
        Effect_SetTint(e, D_00239CF0, 0.0f, 0.0f);
    }
    flmatInit(m.m[0]);
    func_00340310(0x4000, random_number(1), 0, &m);
    *(Vec3 *)at = *(Vec3 *)t->pos;
    at[1] += 3.0f;
    if ((e = Effect_Spawn(&m, at, 0xFFFF, 0x74, 0, 0x1A193, Effect_UpdateThenFadeOut)) != NULL) {
        e->unk4 = 2;
        e->timer3 = 300;
        e->unkF0 = D_00239CCC;
        Effect_SetTint(e, D_00239CBC, 0.0f, 0.0f);
    }
    n = (random_number(1) & 3) + 8;
    do {
        if ((e = Effect_AllocForId(0x75)) != NULL) {
            Effect_SelectVariant(e, 0x75, 0);
            e->active = 1;
            e->visible = 0;
            e->update = func_00547F30;
            e->draw = D_00341EB0;
            e->kind = 0x13;
            *(Vec3 *)e->ofs = *(Vec3 *)(*bone)->world[3];
            e->timer0 = random_number(1) & 3;
            e->mtx = NULL;
            e->flags = 0x8193;
            e->unk1F4 = D_00363950;
            e->unk30 = random_number(1) & 3;
        }
    } while (--n != 0 && e != NULL);
    request_spatial_actor_sound_bank12(t, 10, 0);
}
#endif

typedef struct {
    u8 id;
    u8 base;
    u8 mask;
    u8 sub[8];
} Burst19Def;

extern Burst19Def D_006D7D20[];
void func_0055F560(Obj250L *e);
void Mtx_RotAngles(s32 rx, s32 ry, s32 rz, void *m);

/* Both games. */
void spawn_table_counted_directional_type19_effect_burst_candidate(f32 *pos, s16 yaw, s32 kind) {
    f32 at[3] = {0};
    Mat44 m;
    Obj250L *e;
    u16 id;
    s32 mode;
    s32 n;
    u16 r;
    f32 dy;
    f32 d;
    u32 v;

    mode = gOptions.scenario != 1;
    id = D_006D7D20[kind].id;
    r = random_number(1);
    n = D_006D7D20[kind].base;
    n += r & D_006D7D20[kind].mask;
    flmatInit(m.m[0]);
    Mtx_RotAngles(0, yaw, 0, &m);
    do {
        if ((e = Effect_AllocForId(id)) != NULL) {
            Effect_SelectVariant(e, id, 0);
            e->active = 1;
            e->visible = 0;
            e->kind = 0x19;
            e->update = func_0055F560;
            e->draw = VER_LABEL(D_00341EB0, func_00341EB0);
            e->kind = 0x19;
            e->unk5 = mode;
            e->flags = 0x8193;
            e->unk1F4 = D_00363950;
            *(Vec3 *)(e->unkC0 + 0x18) = *(Vec3 *)pos;
            e->mtx = NULL;
            e->unk32[0] = kind;
            e->unk234 = yaw;
            if (kind == 5) {
                dy = (f32)(random_number(1) % 201) - 70.0f;
            } else {
                dy = (f32)(random_number(1) % 101) - 50.0f;
            }
            d = (f32)(random_number(1) % 101) - 50.0f;
            e->pos.y = *(f32 *)(e->unkC0 + 0x1C) + dy;
            v = D_006D7D20[kind].sub[random_number(1) & 7];
            if (!mode) {
                e->pos.x = *(f32 *)(e->unkC0 + 0x18);
                e->pos.z = *(f32 *)(e->unkC0 + 0x20) + d;
                e->unk4 = v;
                e->unk30 = v;
            } else {
                f32 s;
                e->pos.x = *(f32 *)(e->unkC0 + 0x18) + d;
                e->pos.z = *(f32 *)(e->unkC0 + 0x20);
                e->unk4 = 0;
                e->unk30 = 0;
                s = (f32)v / 10.0f;
                e->velocity[0] = e->velocity[1] = e->velocity[2] = s;
                if (kind == 5) {
                    *(f32 *)&e->unk_C0 = (f32)(random_number(1) & 7);
                    if (d < 0.0f) {
                        *(f32 *)&e->unk_C0 = -*(f32 *)&e->unk_C0;
                    }
                    *(f32 *)&e->unkC4 = (f32)(random_number(1) & 3);
                    *(f32 *)&e->unkC8 = 1.0f + (f32)(random_number(1) & 0xF);
                    flvecApplyMat33_2(&e->unk_C0, &m);
                }
            }
        }
    } while (--n != 0);
    if (kind == 4) {
        Effect_SpawnStandard(NULL, pos, NULL, 0x2D, 0, 0x1A193);
    }
}

/* Makes a hidden effect of kind 0x1A that starts at o's matrix and follows o, adding effect 0x10 as it goes.
   Both games. */
void construct_type1a_effect_copying_parent_matrix_candidate(DrawObjFull *o) {
    Obj250L *p;

    if ((p = Effect_AllocForId(0x12)) != NULL) {
        p->active = 1;
        p->unk2 = 6;
        p->visible = 0;
        p->unk30 = 0;
        p->id = 0x12;
        p->unk1F4 = D_00363950;
        p->kind = 0x1A;
        p->update = Effect_UpdateTrailAfterParent;
        p->unk4 = 0;
        p->draw = VER_LABEL(D_00341EB0, func_00341EB0);
        p->target = o;
        p->mtxCopy = *(Mat44 *)o->unk50;
        p->mtx = &p->mtxCopy;
        p->flags = 0x8193;
    }
}

IkVec3A D_006D7550 = {
    { 1.0f, 1.0f, 1.0f },
};

Burst19Def D_006D7D20[7] = {
    { 0xC1, 3, 1, { 0, 1, 0, 1, 0, 2, 0, 1 } },
    { 0xC1, 5, 3, { 0, 1, 2, 0, 1, 2, 0, 1 } },
    { 0xC1, 7, 3, { 0, 1, 2, 3, 4, 0, 3, 4 } },
    { 0x63, 3, 1, { 0x0A, 9, 8, 7, 6, 7, 8, 7 } },
    { 0x63, 5, 3, { 9, 0x0A, 8, 7, 0x0A, 9, 8, 7 } },
    { 0x63, 0x0C, 0, { 0x14, 0x0D, 0x12, 0x0B, 0x10, 9, 0x0E, 7 } },
    { 0, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
};
