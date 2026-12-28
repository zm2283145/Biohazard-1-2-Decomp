/* BOTH GAMES | game > not sorted yet > effects_pools_and_room_camera.c */
/* Effects, the shot pool, the room camera's special views and small character actions. A catch-all file whose subjects
 * are not split yet.
 *
 * The room camera's override (RoomCamera_UpdateOverride, once a frame) has five kinds: 1 follow a character using an
 * item, 2 look through a door (RoomCamera_RunItemOrDoorView runs both), 3 and 4 a timed forced camera, 5 a task with
 * four values (queue_camera_mode_five_task_parameters_and_clear_phase_candidate).
 *
 * Other groups: effects (those that spawn the scenario 1 room effects, end the flagged ones, show one after a delay,
 * and find the first of a kind); the joint effect (func_00554810, JointEffect_UpdateParts); shots (Shot_Alloc,
 * clear_pose_work_active_and_render_flags_then_return_pool_record, Shot_ShowOnFirstFrame); character actions that
 * start or play a short motion (Char_StartStepD9 and its kin, Char_PlayShortMotionThenStand, the one that walks to a
 * door's spot, Char_StartPush); the sliding model (SlidingModel_Update, SlidingModel_FinishCycle); and zone functions
 * (Zone_SetRoomBitOnEntry, Zone_SetOrClearRoomBit, Zone_TurnOff). */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "camera.h"
#include "job.h"
#include "talkcond.h"
#include "thing.h"
#include "zone.h"
#include "item.h"
#include "game.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"
#include "shot.h"

#define ENTER_ACTION_ONE(o, kind) \
    (o)->act[0] = 1; \
    (o)->act[1] = (kind); \
    (o)->act[2] = 0; \
    (o)->act[3] = 0
extern Obj250L *gRenderWorkHead[2];
extern void *D_0023BD48;
extern void *D_0023BD4C;
extern u8 D_0048C01D[];
extern u8 *D_003065F4[];
extern Obj250L *D_0023BDDC;
extern void (*D_006D5680[])(DrawObjFull *o);
extern u32 gEventFlags[];
extern u8 D_003AEF52[];
extern u8 D_003AEF75[];
extern u8 D_003AEF77[];
extern s16 D_003AEF56[];
extern s16 D_003AEF7C[];
extern s16 D_003AEF7E[];
extern f32 D_003AEF80[];
void Shot_Free(void *p);
void Char_SaveStart(DrawObjFull *o);
s32 Effect_UpdateOnJoint(DrawObjFull *o);
void Job_Clear(void *j);
void Task_FlickerThenFadeLight(void);
void Job_SetStepOfOwnJob(void *h, s32 category,
                                                                                              s32 phase);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
s32 Char_CheckZonesAndIdle(DrawObjFull *o);
void allocate_eight_moving_work_variants_only_in_scenario1_room17(void);
void spawn_seven_parentless_follow_work_variants_in_scenario1_room14(void);
void Effect_UpdateRoomMotionTrack(Obj250L *e);
void JointEffect_FadeOutWhenOwnerGone(DrawObjFull *o);
void EvFlag_PutAsOurs(s32 id, s32 on);
void set_scene_auxiliary_work_bit_by_signed_index_candidate(s32 n);
void clear_scene_auxiliary_work_bit_by_signed_index_candidate(s32 n);
Obj250L *Effect_Spawn(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);
void Effect_UpdateSimple(Obj250L *p);
void flSetRenderState(int state, u32 value);
void Actor_QueueReaction(DrawObjFull *o, u8 code);
extern u8 D_0023A7D0;
extern u8 D_0023A7D8;
s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 start, f32 blend);
void or_primary_animation_track_flags_82(DrawObjFull *o);
s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how);

typedef struct Rec40 {
    struct Rec40 *next; /* 0x00 */
    struct Rec40 *prev; /* 0x04 */
    u8 pad[0x38];
} Rec40;

/* The six phase handlers, copied to a local array by the original (D_006D5FF0 is the data the compiler made for its
   initialiser). */
typedef struct {
    void (*f[6])(Thing *t);
} Phase6;
extern s16 D_0023BD98;      /* how many 0x40-byte records are free */
extern Rec40 *D_0023BD9C;   /* the list's back */
extern Rec40 *D_0023BDA0;   /* its front */
extern Rec40 *D_00386750[]; /* the free ones */
extern Shot *D_0023BDA8;    /* the last shot */
extern Shot *D_0023BDAC;    /* the first */
extern Shot *gFreeShotStack[];
extern Shot D_003BD5B0[];
extern Phase6 D_006D5FF0;
extern void (*D_006D5E70[])(Job *j, DrawObjFull *p);
extern DrawObjFull gPlayers[];
extern u8 D_0048C019[];
extern u8 gNetMsg[];
extern u8 D_0071A001[];
extern u8 D_0071A003[];
extern u8 D_0071A004[];
extern u8 gCharacterModelSlots[];
void push_shape_contacts_outside_sliding_model_xz_rectangle_candidate(Thing *t);
s32 test_selected_control_lock_byte_or_player_BA0_mask80000_candidate(void);
#ifdef VERSION_F2
s32 test_selected_control_lock_byte_or_player_BA0_mask80000_candidate(void);
#endif
s32 is_session_submode_1_or_2(void);
void func_001AF000(s32 type, void *msg, s32 a, s32 b);
void spawn_fade_effect51(s32 id, s16 flag);

typedef struct {
    u8 unk0[2];
    s8 step;            /* 0x02 */
    u8 unk3;            /* 0x03 */
    u8 unk4;
    u8 cur;             /* 0x05: the entry running (0xFF: none) */
    u16 timer;          /* 0x06: 0xFFFF, 0xFFFE: no count-down */
    u8 unk8[0x24 - 8];
    u8 player;          /* 0x24 */
    u8 mode;            /* 0x25 */
#ifndef VERSION_F2
    u8 unk26;
    u8 unk27;           /* 0x27 */
    u8 unk28[4];
    s16 unk2C;          /* 0x2C */
    s16 unk2E;          /* 0x2E */
    f32 unk30;          /* 0x30 */
#else
    u8 unk26[0x30 - 0x26];
#endif
    struct {
        s8 active;      /* 0x00 */
        u8 unk1[0x198 - 1];
    } entries[1];       /* 0x34 / 0x30 */
} ItemUse;

/* The camera task that follows a player while it uses an item. */
typedef struct {
    u8 unk0[4];
    u8 kind;            /* 0x04: 1 behind our player, 2 at the door it went through */
    u8 unk5[3];
    u8 step;            /* 0x08 */
    u8 unk9[0x30 - 9];
    f32 m[16];          /* 0x30: (kind 1) the player's turn when it started, inverted */
    f32 at[3];          /* 0x70: (kind 1) what the camera looked at then */
} CamFollow;

typedef struct {
    u8 unk0[0x54];
    s32 unk54;          /* 0x54: which view (D_006D7A60, D_006D7A90) */
} DoorDef;

extern ItemUse gRoomCameras;
extern f32 D_006D7AC0[3];       /* (kind 1) what it looks at: up from the player's model */
extern f32 D_006D7ACC[3];       /* the eye from there (D_006D7AD8 in danger) */
extern f32 D_006D7AD8[3];
extern f32 D_006D7A60[][3];     /* (kind 2) the eye, per view, in the door's frame (File 2: four more, in danger) */
extern f32 D_006D7A90[][3];     /* what it looks at */
extern u16 D_0023A918;          /* the field of view */
extern u8 D_00470090[];

void RoomCamera_RunItemOrDoorView();
void Task_PlaceDoorLight(void);
void Task_LightFollowPlayer(void);
void Task_StepCamHeightCurve(void);
s32 Room_FindModelIndex(u8 door);
void *Zone_FindDoor(u8 id);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void Vec3_Sub(f32 *out, const f32 *a, const f32 *b);
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);

#ifdef VERSION_F2
extern f32 D_00249800; /* (kind 2) the eye's height over the player's scale (95 in File 1; in danger D_00249804) */

extern f32 D_00249804;
#endif

#ifdef VERSION_F2
extern u16 D_24980A;
#endif
s32 test_actor_substate_blocks_resource_action_with_auxiliary_mode_exception_candidate(DrawObjFull *o, u8 item);
extern EnemySet gEnemySets[];
void Zombie_SetWait();
void Enemy_Wither(Thing *t);
s32 Enemy_IsRunByThisMachine(Thing *t);
s32 Enemy_HasNoHealthAndSetFlagged(Thing *t);
void refresh_actor_control_and_store_explicit_substate_candidate(Thing *t, u8 motion);
void Enemy_SetEventCode(Thing *t, s32 n);

#ifndef VERSION_F2
void Job_InitFourTargetPoses();
void PoseJob_ResumeOrCancel();
void PoseJob_Start(Job *j, Character *o);
void advance_positive_x_return_and_snap();
void begin_negative_x_acceleration_after_signed_timer_expiry_candidate();
void begin_positive_x_return_after_pause();
void enable_sliding_contact_flag();
void finish_pose_request_clear_two_session_flags_and_recycle_candidate();
void initialize_sliding_wait_phase();
void slide_door_to_stop();
#endif
void Effect_UpdateModelWork();
void JointEffect_UpdateParts(Character *o);
void init_model_bound_effect();
void release_room_gated_effect_resources();
#ifdef VERSION_F2
void func_005719B0();
void func_006FC0C0();
void func_006FC0F0();
void func_006FC230();
#endif

void (*D_006D5680[4])(Character *o) = {
    (void (*)(Character *o))init_model_bound_effect, (void (*)(Character *o))Effect_UpdateModelWork,
    (void (*)(Character *o))JointEffect_UpdateParts, (void (*)(Character *o))release_room_gated_effect_resources,
};

#ifdef VERSION_F2
void (*D_006D5E70[4])(Job *j, Character *p) = {
    (void (*)(Job *j, Character *p))func_006FC0C0, (void (*)(Job *j, Character *p))func_006FC0F0,
    (void (*)(Job *j, Character *p))func_005719B0, (void (*)(Job *j, Character *p))func_006FC230,
};

f32 D_006D7A60[8][3] = {
    { 50.0f, 30.0f, 187.0f },
    { -50.0f, 30.0f, 187.0f },
    { 50.0f, 30.0f, -187.0f },
    { -50.0f, 30.0f, -187.0f },
    { 50.0f, 50.0f, 187.0f },
    { -50.0f, 50.0f, 187.0f },
    { 50.0f, 50.0f, -187.0f },
    { -50.0f, 50.0f, -187.0f },
};
#else
void (*D_006D5E70[4])(Job *j, Character *p) = {
    (void (*)(Job *j, Character *p))PoseJob_Start, (void (*)(Job *j, Character *p))Job_InitFourTargetPoses,
    (void (*)(Job *j, Character *p))finish_pose_request_clear_two_session_flags_and_recycle_candidate,
    (void (*)(Job *j, Character *p))PoseJob_ResumeOrCancel,
};

Phase6 D_006D5FF0 = {
    {
        (void (*)(Enemy *t))initialize_sliding_wait_phase,
        (void (*)(Enemy *t))begin_negative_x_acceleration_after_signed_timer_expiry_candidate,
        (void (*)(Enemy *t))enable_sliding_contact_flag, (void (*)(Enemy *t))slide_door_to_stop,
        (void (*)(Enemy *t))begin_positive_x_return_after_pause,
        (void (*)(Enemy *t))advance_positive_x_return_and_snap,
    },
};

f32 D_006D7A60[4][3] = {
    { 50.0f, 85.0f, 150.0f },
    { -50.0f, 85.0f, 150.0f },
    { 50.0f, 85.0f, -150.0f },
    { -50.0f, 85.0f, -150.0f },
};
#endif

f32 D_006D7A90[4][3] = {
    { 50.0f, 0.0f, 0.0f },
    { -50.0f, 0.0f, 0.0f },
    { 50.0f, 0.0f, 0.0f },
    { -50.0f, 0.0f, 0.0f },
};

#ifdef VERSION_F2
f32 D_006D7AC0[3] = {
    0.0f, 20.0f, 0.0f,
};
#else
f32 D_006D7AC0[3] = {
    0.0f, 10.0f, 0.0f,
};
#endif

f32 D_006D7AD8[3] = { 0.0f, VER(60.0f, 20.0f), VER(-78.0f, -90.0f) };

f32 D_006D7ACC[3] __attribute__((aligned(4))) = { 0.0f, VER(60.0f, 20.0f), VER(-90.0f, -105.0f) };

/* Makes the effects of room 23 (kind 0) or room 20 (kind 1) of scenario 1.
   Both games. */
void func_005479C0(s32 mode) {
    switch (mode) {
    case 0:
        allocate_eight_moving_work_variants_only_in_scenario1_room17();
        break;
    case 1:
        spawn_seven_parentless_follow_work_variants_in_scenario1_room14();
        break;
    }
}

/* Sends every effect that carries the end flag to step 2.
   Both games. */
void func_00547A10(void) {
    Obj250L *p;

    for (p = D_0023BDDC; p != NULL; p = p->next) {
        if (p->flags & 0x20000) {
            p->act[0] = 2;
        }
    }
}

/* Waits out an effect's delay, then shows it and runs its step 2.
   Both games. */
void func_00548970(DrawObjFull *o) {
    /* match: the s16 temporary gives the original's sign re-extension of the decremented halfword. */
    s16 n = o->timer0 - 1;

    o->timer0 = n;
    if (n < 0) {
        o->act[0] = 2;
        o->visible = 1;
        Effect_UpdateRoomMotionTrack((Obj250L *)o);
    }
}

/* Starts action 1, step 0xD9 (what the step does is not known).
   File 1 only. */
void Char_StartStepD9(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xD9);
    Char_SaveStart(o);
}

/* Starts action 1, step 0xDA and tells the other players (message 3).
   File 1 only. */
void Char_StartStepDASynced(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xDA);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 3);
}

/* Starts action 1, step 0xDB (what the step does is not known).
   File 1 only. */
void Char_StartStepDB(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xDB);
    Char_SaveStart(o);
}

/* Starts action 1, step 0xDC and tells the other players (message 3).
   File 1 only. */
void Char_StartStepDCSynced(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xDC);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 3);
}

/* Starts action 1, step 0xDF and tells the other players (message 3).
   File 1 only. */
void Char_StartStepDFSynced(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xDF);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 3);
}

#ifdef VERSION_F2
void start_actor_ce8_highbyte_increase(DrawObjFull *o, s32 a, s32 b);
#endif

/* Plays a short motion from a table without a blend, waits for it to end, then makes the character stand.
   File 2 also starts a timer (15 or 30 frames by the frame rate) and ends in step 0xFF.
   Both games. */
void Char_PlayShortMotionThenStand(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x26;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
#ifdef VERSION_F2
        start_actor_ce8_highbyte_increase(o, 0, gOptions.halfRate ? 15 : 30); /* File 2 only */
#endif
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, &D_0023A7D0);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f)) {
#ifdef VERSION_F2
            o->act[2] = 0xFF; /* File 2 ends in step 0xFF */
#else
            o->act[2]++;
#endif
        }
        break;
    case VER(3, 0xFF):
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

/* Walks a character to the spot in front of a door, plays a short motion there and then makes it stand.
   File 2 blends the motion in from 16 frames back for character type 2 and 8 for the others.
   Both games. */
void Char_WalkToDoorSpotThenPlayMotion(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x35;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        Char_StepToDoorSpot(o, 0);
    default:
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
#ifdef VERSION_F2
        /* File 2 blends in over 16 frames back for character type 2 (byte 0xBB2), 8 for the others */
        Char_StartMotionRef(o, 0.0f, *((u8 *)o + 0xBB2) == 2 ? -16.0f : -8.0f, &D_0023A7D8);
#else
        Char_StartMotionRef(o, 0.0f, 0.0f, &D_0023A7D8);
#endif
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f)) {
            o->act[2]++;
        }
        break;
    case 3:
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

/* Returns the room model number for entry id (below 16) of the room data's first table; 0 for a higher id.
   File 1 only. */
s32 resolve_resource_byte_id_table16_00551650(u8 id) {
    if (id >= 16) {
        return 0;
    }
    return (*(u8 **)(D_003065F4[0] + 0x8000))[id];
}

/* A new (cleared) shot with its place in the pool, put last in the list, or first when last is 0; NULL when none is
   free.
   Both games. */
Shot *Shot_Alloc(s32 last) {
    Shot *t;

    if (gFreeShotCount == 0) {
        return NULL;
    }
    gFreeShotCount--;
    t = gFreeShotStack[gFreeShotCount];
    memset(t, 0, sizeof(Shot));
    t->index = (u32)((u8 *)t - (u8 *)D_003BD5B0) / sizeof(Shot);
    if (D_0023BDAC == NULL) {
        D_0023BDA8 = t;
        D_0023BDAC = t;
        t->prev = NULL;
        t->next = NULL;
    } else if (last == 0) {
        t->next = D_0023BDAC;
        t->prev = NULL;
        D_0023BDAC->prev = t;
        D_0023BDAC = t;
    } else {
        t->next = NULL;
        t->prev = D_0023BDA8;
        D_0023BDA8->next = t;
        D_0023BDA8 = t;
    }
    return t;
}

/* Hides a shot and gives it back to its pool.
   Both games. */
void clear_pose_work_active_and_render_flags_then_return_pool_record(u8 *w) {
    w[0] = 0;
    w[1] = 0;
    Shot_Free(w);
}

/* Shows a shot on its first frame.
   File 1 only. */
void Shot_ShowOnFirstFrame(DrawObjFull *o) {
    switch (o->act[0]) {
    case 0:
        o->act[0]++;
        o->visible = 1;
        break;
    case 1:
        break;
    }
}

/* Ends the fade of a joint effect when its owner is gone (JointEffect_FadeOutWhenOwnerGone), then runs the effect's
   step.
   Both games. */
void func_00554810(DrawObjFull *o) {
    JointEffect_FadeOutWhenOwnerGone(o);
    D_006D5680[o->act[0]](o);
}

/* Updates the parts of an effect on a joint and moves it to its last step once they are through.
   Both games. */
void JointEffect_UpdateParts(DrawObjFull *o) {
    if (Effect_UpdateOnJoint(o)) {
        o->act[0] = 3;
    }
}

/* Step 8 of action 2: for a player's character, checks the zones and idle actions and returns 1 when one started.
   File 1 only. */
s32 Char_ItemStep8ZoneCheck(DrawObjFull *o) {
    if (o->type == 0) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    return 0;
}

/* Step 12 of action 2: the same check as step 8, for a player's character.
   File 1 only. */
s32 Char_ItemStep12ZoneCheck(DrawObjFull *o) {
    if (o->type == 0) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    return 0;
}

/* Finds which of a character's four item places holds a given item with the smallest count (mode 0) or the largest
   (mode 1), leaving out counts of 0; returns 0xFF when none does.
   Both games. */
/* match: `q >= bestq` for the maximum search (the compare lands in v1, not $at). */
u8 select_actor_inventory_slot_by_type_and_positive_quantity_candidate(DrawObjFull *o, u8 mode, u16 id) {
    u16 q;
    u8 slot;
    ItemSlot *e;
    u8 best = 0xFF;
    u8 i;
    u16 bestq = 0xFFFF;

    switch (mode) {
    case 0:
        break;
    case 1:
        bestq = 0;
        break;
    }
    for (i = 0; i < 4; i++) {
        slot = o->items[i];
        if (slot != 0) {
            e = &gRoomItems[slot];
            if (id == e->itemId) {
                switch (mode) {
                case 0:
                    q = (u16)e->count;
                    if (!(q > bestq) && q != 0) {
                        bestq = q;
                        best = i;
                    }
                    break;
                case 1:
                    q = (u16)e->count;
                    if (q >= bestq && q != 0) {
                        bestq = q;
                        best = i;
                    }
                    break;
                }
            }
        }
    }
    return best;
}

/* Tells whether another active player is in action 1, step 0xC5 or 0xC8; always 0 for a job whose first argument is
   10.
   File 1 only. */
s32 Job_IsOtherPlayerInStepC5OrC8(Job *j, DrawObjFull *self) {
    DrawObjFull *p;

    if (j->args[0] != 0xA) {
        for (p = gPlayers; p < (DrawObjFull *)gCharacterModelSlots; p++) {
            if (p == self) {
                continue;
            }
            if (p->active != 0 && p->act[0] == 1 && (p->act[1] == 0xC5 || p->act[1] == 0xC8)) {
                return 1;
            }
        }
    }
    return 0;
}

/* Runs a pose job's step; the job is cut short when the control lock is set.
   Both games. */
void PoseJob_Run(Job *j) {
    DrawObjFull *p = &gPlayers[j->player];

#ifdef VERSION_F2
    if (test_selected_control_lock_byte_or_player_BA0_mask80000_candidate()) {
#else
    if (test_selected_control_lock_byte_or_player_BA0_mask80000_candidate()) {
#endif
        j->step = 2;
        FIELD(j, s16, 0xC) = 0;
    }
    if (p->isNpc == 0) {
        D_0048C019[0] = 3;
    }
    D_006D5E70[j->step](j, p);
}

/* Starts a pose job at step 1, with step 3 to go back to, and starts reaction 5 for the character.
   File 1 only. */
void PoseJob_Start(Job *j, DrawObjFull *o) {
    j->step = 1;
    j->unk5 = 0;
    j->count = 0;
    j->unk3 = 3;
    Actor_QueueReaction(o, 5);
}

/* For event 41 and event 47, starts fade effects on room models (each ends at its own event flag), then ends the
   job.
   File 1 only. */
void Job_FadeRoomModelsByEvent(Job *j) {
    switch (j->step) { /* match: a one-case switch gives the original's branch over the return */
    case 0:
        if (j->args[4] == 0x2F) {
            spawn_fade_effect51(1, 0x12D);
        }
        if (j->args[4] == 0x29) {
            if (j->args[3] == 0) {
                spawn_fade_effect51(0, 0x130);
            }
            if (j->args[3] == 1) {
                spawn_fade_effect51(2, 0x131);
            }
        }
        Job_Clear(j);
        break;
    }
}

/* Runs the handler for the sliding model's current step, then pushes anything touching it out of its rectangle.
   File 1 only. */
void SlidingModel_Update(Thing *t) {
    /* match: a struct copy of the table stands for the original's local array initialiser */
    Phase6 phases = D_006D5FF0;

    phases.f[t->act[1]](t);
    push_shape_contacts_outside_sliding_model_xz_rectangle_candidate(t);
}

/* Ends one cycle of the sliding model with a sound: back to action 1, and the event flag it set is cleared.
   File 1 only. */
void SlidingModel_FinishCycle(DrawObjFull *o) {
    if (gEventFlags[3] & 1) {
        EvFlag_PutAsOurs(0x60, 0);
    }
    o->act[0] = 1;
    request_bank2_sound_remapped(o->pos, 0x7B);
}

/* In an online game, tells the other players about an enemy set (event 0x49), unless it is scripted.
   Both games. */
void send_type49_record_event_with_ff_payload_candidate(EnemySet *rec) {
    if (is_session_submode_1_or_2()) {
        if (rec->scripted == 1) {
            return;
        }
        gNetMsg[0] = 0x49;
        D_0071A001[0] = 6;
        D_0071A003[0] = rec->index;
        D_0071A004[0] = 0xFF;
        func_001AF000(8, gNetMsg, 0, 4);
    }
}

/* Ends the job (the entry for job kind 20).
   File 1 only. */
void Job_EndKind20(void *j) {
    Job_Clear(j);
}

/* Sends this machine's player's job of kind 3 to step 7.
   File 1 only. */
void request_matching_category_three_callback_phase_seven_candidate(void *h) {
    Job_SetStepOfOwnJob(h, 3, 7);
}

/* Sends this machine's player's job of kind 4 to step 5.
   File 1 only. */
void Job_SendOwnKind4ToStep5(void *h) {
    Job_SetStepOfOwnJob(h, 4, 5);
}

/* Ends the job (the entry of a second kind that ends the same way).
   File 1 only. */
void Job_EndRegistered(void *j) {
    Job_Clear(j);
}

/* Sets a push that moves a character to a point over a number of frames (at least 1), with no movement or turn per
   frame yet.
   File 1 only. */
void Char_StartPush(DrawObjFull *o, f32 *pos, s32 frames) {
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

/* Once a frame, runs the room camera's special views: following a character who uses an item (kind 1) or goes
   through a door (kind 2), a timed forced camera (kinds 3 and 4) and, in File 1, a camera task with four values
   (kind 5).
   Both games. */
#pragma push
#pragma optimization_level 4 /* match: -O4 merges the per-step Camera_SendToRenderer tails */
void RoomCamera_UpdateOverride(void) {
    ItemUse *f = &gRoomCameras;
    DrawObjFull *p = &gPlayers[gRoomCameras.player];
    u8 *o;

    switch (gRoomCameras.mode) {
    case 1:
        switch (f->step) {
        case 0:
            if (p->motionKind != 0xA && p->motionKind != 0x3A) {
                goto choose;
            }
            f->step++;
        case 1:
            if (p->motionKind == 0xA || p->motionKind == 0x3A) {
                o = create_callback_task(0, RoomCamera_RunItemOrDoorView);
                if (o != NULL) {
                    o[4] = 1;
                    create_callback_task(0, VER_LABEL(Task_PlaceDoorLight, Task_LightFollowPlayer));
                    f->unk3 = 0xFF;
                    f->step++;
                } else {
                    f->mode = 0;
                }
                break;
            }
            f->mode = 0;
            goto choose;
        case 2:
            if (p->motionKind == 0xA || p->motionKind == 0x3A) {
                break;
            }
            f->mode = 0;
            goto choose;
        default:
            break;
        }
        Camera_SendToRenderer();
        return;
    case 2:
        switch (f->step) {
        case 0:
            f->step++;
            RoomCam_Choose();
        case 1:
            if (p->motionKind == 0xA) {
                o = create_callback_task(0, RoomCamera_RunItemOrDoorView);
                if (o != NULL) {
                    o[4] = 2;
                    create_callback_task(0, VER_LABEL(Task_PlaceDoorLight, Task_LightFollowPlayer));
                    f->unk3 = 0xFF;
                    f->step++;
                } else {
                    f->mode = 0;
                }
            }
            break;
        case 2:
            if (p->motionKind == 0xA) {
                break;
            }
            f->mode = 0;
            goto choose;
        default:
            break;
        }
        Camera_SendToRenderer();
        return;
    case 3:
        if (f->timer != 0) {
#ifdef VERSION_F2
            if (f->cur != 0xFF) {
                f->entries[f->cur].active = 0;
            }
#else
            f->entries[f->cur].active = 0;
#endif
            f->cur = 0xFF;
            f->timer = 0;
            f->mode = 0;
            break;
        }
        Camera_SendToRenderer();
        f->mode = 0;
        return;
    case 4:
        if (f->timer != 0) {
            gGame.unkB9 = 1;
            if (f->timer != 0xFFFF && f->timer != 0xFFFE) {
                gRoomCameras.timer--;
            }
            if (f->timer != 0xFFFE && (p->status & VER(0x20000, 0x4000000))) {
                f->timer = 0;
            }
            if (f->timer == 0) {
#ifdef VERSION_F2
                if (f->cur != 0xFF) {
                    f->entries[f->cur].active = 0;
                }
#else
                f->entries[f->cur].active = 0;
#endif
                f->cur = 0xFF;
                f->mode = 0;
            }
        } else {
#ifdef VERSION_F2
            gRoomCameras.mode = 0;
#else
            f->mode = 0;
#endif
            f->unk3 = 0xFF;
        }
        break;
#ifndef VERSION_F2
    case 5:
        switch (f->step) {
        case 0:
            o = create_callback_task(0, Task_StepCamHeightCurve);
            if (o != NULL) {
                o[4] = f->unk27;
                *(s16 *)(o + 0x10) = f->unk2C;
                *(s16 *)(o + 0x12) = f->unk2E;
                *(f32 *)(o + 0x70) = f->unk30;
                f->step++;
            } else {
                f->mode = 0;
            }
            break;
        case 1:
            break;
        }
        break;
#endif
    }
choose:
    RoomCam_Choose();
}
#pragma pop

/* Asks for the room camera's kind 5 view (started on the next frame) with four values.
   File 1 only. */
void queue_camera_mode_five_task_parameters_and_clear_phase_candidate(s16 a, u8 b, s16 c, f32 d) {
    D_003AEF77[0] = b;
    D_003AEF7E[0] = c;
    D_003AEF75[0] = 5;
    D_003AEF7C[0] = a;
    D_003AEF80[0] = d;
    D_003AEF52[0] = 0;
}

/* Clears the two camera records that RoomCamera_RememberRecord keeps, the forced camera's timer and four room
   bytes.
   Both games. */
void RoomCamera_ClearOverrides(void) {
    s32 i;

    D_0023BD48 = NULL;
    D_0023BD4C = NULL;
    D_003AEF56[0] = 0;
    for (i = 3; i >= 0; i--) {
        D_0048AC10.unk0[0x290 + i] = 0;
    }
}

/* Keeps a camera record in one of two places, by a byte of the record.
   Both games. */
void RoomCamera_RememberRecord(s8 *p) {
    if (p[1] == 0) {
        D_0023BD48 = p;
    } else {
        D_0023BD4C = p;
    }
}

/* Clears the work area of the cutscene camera.
   Both games. */
void CutWork_Clear(void) {
    memset(&D_0035FF60, 0, sizeof(CutWork));
}

/* A zone's function: a player's character that steps in sets the room flag bit that the zone names, when its id is
   0.
   Both games. */
void Zone_SetRoomBitOnEntry(Zone *z) {
    if (((DrawObjFull *)z->who)->type == 0) {
        switch (z->u.id) {
        case 0:
            set_scene_auxiliary_work_bit_by_signed_index_candidate(z->unk48);
            break;
        case 1:
            break;
        }
    }
}

/* A zone's function: sets or clears the room flag bit that the zone names (by the zone's value) and turns the zone
   off unless it is marked to stay on.
   Both games. */
void Zone_SetOrClearRoomBit(Zone *z) {
    if (z->unk44 != 0) {
        set_scene_auxiliary_work_bit_by_signed_index_candidate(z->unk48);
    } else {
        clear_scene_auxiliary_work_bit_by_signed_index_candidate(z->unk48);
    }
    if (z->unk4C == 0) {
        z->on = 0;
    }
}

/* Turns a zone off.
   File 1 only. */
void Zone_TurnOff(Zone *z) {
    z->on = 0;
}

/* Starts action 1, step 15 without saving where it starts.
   File 1 only. */
void Char_StartStepF(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xF);
}

/* Sets event flags on the first two motion tracks of a character: the low four bits of the byte go to the first and
   the high four to the second.
   Both games. */
void Char_OrMotionTrackEvents(DrawObjFull *o, s8 packed) {
    s8 lo = packed & 0xF;
    s8 hi = (packed & 0xF0) >> 4;

    o->motionTracks[0].event |= lo;
    o->motionTracks[1].event |= hi;
}

/* Ends an effect when the character it belongs to has left action 2, step 11, then passes on to the common effect
   update.
   Both games. */
void func_005A7D30(DrawObjFull *o) {
    DrawObjFull *t = (DrawObjFull *)o->unk24;

    if (t != NULL) {
        if (t->act[0] != 2 || t->act[1] != 0xB) {
            o->act[0] = 3;
        }
    }
    Task_FlickerThenFadeLight();
}

/* Passes straight on to the common effect update.
   File 1 only. */
void func_005A7D70(void) {
    Task_FlickerThenFadeLight();
}

/* Each frame, holds the room camera on this machine's player: behind and turning with the character while it uses
   an item (kind 1), or looking through the door it opens (kind 2). Ends when the forced camera ends.
   Both games. */
void RoomCamera_RunItemOrDoorView(CamFollow *t) {
    DrawObjFull *p = &gPlayers[gRoomCameras.player];
    f32 m[16];
    f32 b[3];
    f32 a[3];
    DoorDef *d;

    if ((u8)gRoomCameras.mode == 0 || (u8)gRoomCameras.mode == 4) {
        Task_Free(t);
        return;
    }
    switch (t->kind) {
    case 1:
        switch (t->step) {
        case 0:
            t->step++;
            flmatGetTrans((f32 *)&gCamera.target, (f32 *)p->model->unk82C);
            func_003404F0((f32 *)&gCamera.target, (f32 *)&gCamera.target, D_006D7AC0);
            if (p->condition != 2) {
                *(Vec3 *)a = *(Vec3 *)D_006D7ACC;
            } else {
                *(Vec3 *)a = *(Vec3 *)D_006D7AD8;
            }
            func_00340310(0, p->unk92, 0, m);
            flvecApplyMat33(b, a, m);
            func_003404F0((f32 *)&gCamera.pos, b, (f32 *)&gCamera.target);
            gCamera.fov = D_0023A918;
            gCamera.roll = 0;
            flmatInvert(t->m, m);
            *(Vec3 *)t->at = gCamera.target;
            break;
        case 1:
            flmatGetTrans(b, (f32 *)p->model->unk82C);
            Vec3_Sub(b, b, t->at);
            flvecApplyMat33(a, b, t->m);
            a[0] = a[1] = 0.0f;
            func_00340310(0, p->unk92, 0, m);
            flvecApplyMat33(b, a, m);
            func_003404F0((f32 *)&gCamera.target, t->at, b);
            if (p->condition != 2) {
                *(Vec3 *)a = *(Vec3 *)D_006D7ACC;
            } else {
                *(Vec3 *)a = *(Vec3 *)D_006D7AD8;
            }
            flvecApplyMat33(b, a, m);
            func_003404F0((f32 *)&gCamera.pos, b, (f32 *)&gCamera.target);
            break;
        }
        break;
    case 2:
        switch (t->step) {
        case 0:
            t->step++;
            d = Zone_FindDoor(Room_FindModelIndex((u8)p->doorModel));
            flmatGetTrans(b, (f32 *)(D_00470090 + (u8)p->doorModel * 64 + 0xB20));
#ifdef VERSION_F2
            if (p->condition != 2) {
                b[1] += D_00249800 * p->scale[1];
                flvecApplyMat33(a, D_006D7A60[d->unk54], (f32 *)(D_00470090 + (u8)p->doorModel * 64 + 0xB20));
            } else {
                b[1] += D_00249804 * p->scale[1];
                flvecApplyMat33(a, D_006D7A60[d->unk54 + 4], (f32 *)(D_00470090 + (u8)p->doorModel * 64 + 0xB20));
            }
#else
            b[1] += 95.0f * p->scale[1];
            flvecApplyMat33(a, D_006D7A60[d->unk54], (f32 *)(D_00470090 + (u8)p->doorModel * 64 + 0xB20));
#endif
            func_003404F0((f32 *)&gCamera.pos, b, a);
            flvecApplyMat33(a, D_006D7A90[d->unk54], (f32 *)(D_00470090 + (u8)p->doorModel * 64 + 0xB20));
            func_003404F0((f32 *)&gCamera.target, b, a);
#ifdef VERSION_F2
            gCamera.fov = D_24980A;
#else
            gCamera.fov = D_0023A918;
#endif
            gCamera.roll = 0;
            break;
        case 1:
            break;
        }
        break;
    }
    D_0048AEA0[0] = 0;
    D_0048AEA0[1] = 1;
    D_0048AEA0[2] = 1;
    D_0048AEA0[3] = 1;
}

/* Takes a cleared sound slot from the free ones and links it in (at the front when `at` is 0, else at the back);
   NULL when none is free.
   Both games. */
Rec40 *SoundSlot_Alloc(s32 at) {
    Rec40 *a;

    if (D_0023BD98 == 0) {
        return NULL;
    }
    D_0023BD98--;
    a = D_00386750[D_0023BD98];
    memset(a, 0, sizeof(Rec40));
    if (D_0023BDA0 == NULL) {
        D_0023BD9C = a;
        D_0023BDA0 = a;
        a->prev = NULL;
        a->next = NULL;
    } else if (at == 0) {
        a->next = D_0023BDA0;
        a->prev = NULL;
        D_0023BDA0->prev = a;
        D_0023BDA0 = a;
    } else {
        a->next = NULL;
        a->prev = D_0023BD9C;
        D_0023BD9C->next = a;
        D_0023BD9C = a;
    }
    return a;
}

/* Makes effect 98 at a point and marks it with a flag.
   File 1 only. */
void Effect_Spawn62AtPoint(f32 *pos) {
    Obj250L *e = Effect_Spawn(NULL, pos, 0xC, 0x62, 0, 0x1A193,
                                                                       Effect_UpdateSimple);

    if (e != NULL) {
        e->unk23E = 0x80;
    }
}

/* Finds the first effect of a kind in the first effect list, or NULL.
   File 1 only. */
Obj250L *Effect_FindFirstOfKind(s32 kind) {
    Obj250L *p;

    for (p = gRenderWorkHead[0]; p != NULL; p = p->next) {
        if (p->kind == kind) {
            break;
        }
    }
    return p;
}

/* NOT USED BY FILE 2: its own is in game/player/player_45_f2.c. */
/* Tells whether a character cannot do an action now (what: 1 pick up, 3, 9, 6, 7): its status forbids it, it is not
   standing, or it is too busy to use an item (kind 7 is also refused on a floor of kind 1).
   File 1 only. */
s32 test_actor_flags_and_mode_specific_resource_action_blocking_candidate(DrawObjFull *o, u8 what) {
    s32 f = o->status;

    if (f & 0x160) {
        return 1;
    }
    if (o->act[0] != 1) {
        return 1;
    }
    if (o->unkBD0 != 0) {
        return 1;
    }
    if (f & 0x80) {
        return 1;
    }
    if ((f & 0x18) && what != 2) {
        return 1;
    }
    switch (what) {
    case 9:
    case 1:
    case 3:
    case 6:
        if (test_actor_substate_blocks_resource_action_with_auxiliary_mode_exception_candidate(o, what) != 0) {
            return 1;
        }
        break;
    case 7:
        if (test_actor_substate_blocks_resource_action_with_auxiliary_mode_exception_candidate(o, what) != 0) {
            return 1;
        }
        if (o->floorKind == 1) {
            return 1;
        }
        break;
    }
    return 0;
}

/* Sets a flag that makes the item-text job end early.
   Both games. */
void set_control_gate_4bae8d(void) {
    D_0048C01D[0] = 1;
}

/* The same as Char_StartStepF, in the entry of another table: starts action 1, step 15 without saving where it
   starts.
   File 1 only. */
void Char_StartStepFByTable(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xF);
}

/* Starts action 1, step 8 without saving where it starts.
   File 1 only. */
void Char_StartStep8(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 8);
}

/* Sets the opacity of one model part of a character (render state 0x67 to white with the stored opacity), when the
   part is the one the character names.
   Both games. */
void Char_SetPartOpacity(Thing *t, s32 selector) {
    s8 sel = FIELD(t, s8, ENM_VER(0xCA0, 0xCBA));

    if (sel != -1 && sel == selector) {
        flSetRenderState(0x67, (FIELD(t, u8, ENM_VER(0xCA1, 0xCBB)) << 24) | 0xFFFFFF);
    }
}

/* Empties the list of the room objects' triangles.
   Both games. */
void func_005E8600(void) {
    D_0023BEC4 = 0;
    D_0070E6D0[0] = -1;
}

#ifdef VERSION_F2
s32 f2_func_00688010(Thing *t);
#endif

/* While its enemy set is flagged to wither, an enemy that is standing (action 1, or action 2 at step 7) loses 5
   health a frame; when that would kill it, and this machine runs it, it goes down. Kinds 6 and 9 go down in step 6
   and 8 in File 1, 7 and 9 in File 2.
   Both games. */
void Enemy_Wither(Thing *t) {
    s32 die = 0;
    u8 m;
    s16 hp;

    if (!(gEnemySets[t->set].dead & 8)) {
        return;
    }
    if (t->act[0] == 1 || (t->act[0] == 2 && t->act[1] == 7)) {
    } else {
        return;
    }
    hp = t->hp;
    /* match: the two returns as one test */
    if (hp == 0x7FFF || hp <= 0) {
        return;
    }
    t->hp = hp - 5;
    if (hp > 0) {
        if (t->hp <= 0) {
            if (Enemy_IsRunByThisMachine(t)) {
                die = 1;
            } else {
                die = 0;
                t->hp = 1;
            }
        }
    }
    if (die) {
        if (t->unk4 == 6) {
#ifdef VERSION_F2
            t->act[1] = 7;
            t->posture = 2;
            m = 8;
#else
            t->act[1] = 6;
            m = 8;
            t->posture = 2;
#endif
        } else if (t->unk4 == 9) {
            m = 9;
            t->act[1] = VER(8, 9);
            t->posture = 1;
        } else {
            t->act[1] = 2;
            t->posture = 1;
#ifdef VERSION_F2
            if (f2_func_00688010(t)) {   /* File 2's own version */
#else
            if (Enemy_HasNoHealthAndSetFlagged(t)) {
#endif
                m = 0xB;
            } else {
                m = 2;
            }
        }
        refresh_actor_control_and_store_explicit_substate_candidate(t, m);
        gEnemySets[t->set].dead = 1;
        t->act[0] = 3;
        t->act[2] = 0;
        t->act[3] = 0;
        Zombie_SetWait(t);
        Enemy_SetEventCode(t, 1);
    }
}

/* Does nothing; a function table of the overlay points at it.
   Both games. */
void Overlay_EmptyStub(void) {
}

typedef struct EffectPartTable89B0 {
    s16 ids[16];
    void *parts[16];
} EffectPartTable89B0;

typedef struct {
    u8 unk0;
    u8 row;
    u16 block;
    u8 pad4[0x34 - 4];
    s16 unk34;
} ChildPiece89B0;

typedef struct {
    u8 pad0[0x18];
    u8 *a;
} PartTables89B0;

f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void request_actor_bank_twelve_sound_at_explicit_position_when_actor_tags_present(void *owner, s32 snd, f32 *pos);
void Effect_SetTint(Obj250L *e, f32 r, f32 g, f32 b);
Obj250L *Effect_SpawnStandard(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags);
void Eff_SpawnJitterBurst7B(void *owner, f32 *pos, s32 count, s32 mode);
s8 Eff_SampleChildTrack(Obj250L *e, ChildPiece89B0 *p, s32 id, s32 arg);

/* Both games. */
static inline f32 Value89B0(f32 x) {
    return x;
}

/* Advances a falling effect along its rotated local velocity until it reaches the room floor (or its owner's landing
   height for colour 0x13), spawning impact effects or sounds there; while airborne it samples its child tracks.
   Both games. */
void Effect_UpdateRoomMotionTrack(Obj250L *e) {
    u8 floorKind;
    Vec3 delta;
    Mat44 m;
    void *owner = e->unk_28;
    Obj250L *target = (Obj250L *)e->target;
    Obj250L *c;
    EffectPartTable89B0 *pt;
    ChildPiece89B0 *p;
    f32 floorY;
    s32 i;
    u32 j;
    u8 *a;
    s32 off;

    flmatInit((f32 *)&m);
    if (target->unk4 != 0x12) {
        func_00340310(*(s16 *)e->unk90, e->unk92, e->unk_94, (f32 *)&m);
    }
    flvecApplyMat33(&delta.x, (f32 *)&e->unk_C0, (f32 *)&m);
    e->pos.x += delta.x;
    e->pos.y = Value89B0(delta.y) + e->pos.y;
    e->pos.z = Value89B0(delta.z) + e->pos.z;
    *(f32 *)&e->unkC4 += e->unkD0;
    *(f32 *)&e->unkC8 += *(f32 *)e->unkD4;
    *(Vec3 *)e->ofs = e->pos;
    floorY = Coll_GetFloorHeight(&e->pos.x, &floorKind, 0xFF);
    if (e->unk32[0] == 0x13) {
        if (e->act[1] == 0) {
            if (target->act[0] == 3) {
                e->act[1] = 1;
                e->act[2] = target->act[3];
                *(Vec3 *)((u8 *)e + 0xE4) = target->pos;
            }
        } else {
            floorY = e->unkE8;
        }
    }
    if (e->pos.y <= floorY) {
        e->act[0] = 3;
        e->pos.y = floorY;
        e->visible = 0;
        switch (e->unk32[0]) {
        case 0x13:
            if (e->act[2] != 1) {
                request_actor_bank_twelve_sound_at_explicit_position_when_actor_tags_present(owner, 0xE, &e->pos.x);
            }
            break;
        case 7:
        case 0xA:
            if (e->unk5 == 0) {
                c = Effect_Spawn(NULL, &e->pos.x, 0, 0x87, 0, 0x1A193, Effect_UpdateSimple);
                if (c != NULL) {
                    if (e->unk32[0] == 7) {
                        Effect_SetTint(c, 0.6f, 0.6f, 0.45f);
                        e->scale = 0.8f;
                    } else {
                        Effect_SetTint(c, 0.95f, 1.0f, 0.7f);
                        e->scale = 1.0f;
                    }
                    *(Vec3 *)c->velocity = *(Vec3 *)e->velocity;
                    e->unk23E = 0x104;
                }
            }
            break;
        case 0x1D:
            if (e->unk5 == 0) {
                Effect_SpawnStandard(NULL, &e->pos.x, 0, 0x7C, 1, 0x1A193);
                Eff_SpawnJitterBurst7B(owner, &e->pos.x, 0, 0);
            }
            break;
        }
    } else if (e->timer1 >= 0) {
        pt = (EffectPartTable89B0 *)e->partIds;
        for (i = 0; i < e->nparts; i++) {
            p = pt->parts[i];
            e->unkF4[i] = Eff_SampleChildTrack(e, p, pt->ids[i], e->unk23E);
            a = ((PartTables89B0 *)e->unk1F4)->a;
            off = *(s16 *)(a + (p->block << 5) + (p->row << 1) + 0x1024) * 0x98;
            for (j = 0; j < *(u32 *)(off + *(s32 *)(a + 0x808) + 4); j++) {
                p->unk34 += (s16)e->unk234;
            }
        }
        e->timer1 -= 2;
        e->timer2 += 2;
    }
}

