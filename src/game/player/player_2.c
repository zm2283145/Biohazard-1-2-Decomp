/* BOTH GAMES | game > player > player_2.c */
/* Player. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "options.h"
#include "relation.h"
#include "room.h"
#include "thing.h"
#include "game.h"
#include "talkcond.h"
#include "effect.h"
#include "camera.h"
#include "job.h"
#include "zone.h"
#include "item.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"
#include "doormot.h"
#include "shot.h"
#include "model.h"

/* A label the code reads by its absolute address. */
extern u8 D_00491370[];

extern u8 *D_00360104[];

void Char_SaveStart(DrawObjFull *o);
s32 Char_RunAction(DrawObjFull *o);
s32 actor_gauge_threshold(DrawObjFull *o, f32 percent);
void initialize_category_ten_work_matrix_then_service_state_one_model_update(u8 *t);
s32 Char_TakeMotionChange(DrawObjFull *o);

#define ENTER_ACTION_ONE(o, kind) \
    (o)->act[0] = 1; \
    (o)->act[1] = (kind); \
    (o)->act[2] = 0; \
    (o)->act[3] = 0

extern DrawObjFull *gNpcList;
void Char_DropHeldItems(DrawObjFull *o, s32 a);
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
void initialize_or_advance_scripted_actor_motion_and_apply_pending_track_two_motion(DrawObjFull *o);
void initialize_each_bank_track_and_store_motion_selector_candidate(DrawObjFull *o, void *set, s32 motion, f32 start,
                                                                    f32 blend);
void lookup_first_nonzero_actor_motion_variant_descriptor_entry_candidate(DrawObjFull *o, void *table, s32 id);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
#ifdef VERSION_F2
void func_0055F9D0(DrawObjFull *o, void *table, s32 id);
#endif
extern u8 D_006D5988[];
extern u8 D_0023AC60[];
extern u8 D_006D57D0[];
extern u16 D_0023A7F8;
extern u8 D_006D5980[];

void construct_context_attached_type15_effect_with_random_counter_candidate(DrawObjFull *player);
void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 start, f32 blend);
void or_primary_animation_track_flags_82(DrawObjFull *o);
void InteractionJob_FinishForPlayer(DrawObjFull *o);
#ifdef VERSION_F2
void func_00590380(DrawObjFull *o); /* File 2's InteractionJob_FinishForPlayer */
#endif
void Char_PushOffFrontWall(DrawObjFull *o);
void func_00590380(DrawObjFull *o);
/* The character index, as a row number. */
#define CHAR_KIND(o) ((u8)(o)->motionGroup)

s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how);
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, s32 layer, f32 frame, f32 speed);

u8 classify_rotated_side_offset_forward_probe_surface_bits_candidate(DrawObjFull *o, s16 angle);
#ifdef VERSION_F2
u8 func_00559050(DrawObjFull *o, s16 angle); /* File 2's side probe, with a fifth answer */
#endif
void consume_motion_x_distance_budget_and_set_phase_when_nonpositive(Thing *t, s32 step);
extern f32 D_0023BE50;
extern f32 D_0023BE54;

void func_00683D40(DrawObjFull *o, u8 model);
extern u8 func_00341EB0[];
Obj250L *Effect_Alloc(Obj250L *at, u8 list, s8 where);
void scroll_room_work_effect(Obj250L *e);

/* The scroll speed of a room work effect. */
typedef struct {
    u8 pad0[0xC8];
    f32 scroll;
} ScrollView;
extern f32 D_00239DB4;
extern f32 D_00239DB8;
s32 Effect_Free(Obj250L *p);

s32 Player_GetHealthLevel(u8 player);

/* In step 2 of its action, picks phase 3 or 4: by the chance table for its health level when the table is active,
   otherwise by the motion frame (below 120: 4, 120 to 130: 3) while the pressed bit 0x20 is set, and then sends its state.
   Returns 1 when it sent the state. */
s32 choose_phase_three_or_four_from_scripted_probability_or_frame120_to130_input_window(DrawObjFull *o);

/* A motion layer: the frame it is at and its last one. */
typedef struct {
    f32 frame;
    f32 end;
    u8 pad8[4];
    s8 unkC;
} AnimTrack;

extern u8 gOptionsHalfRate[];
s8 advance_animation_track_frame_and_boundary_flags(void *l, f32 speed);
void Anim_PoseLayer(void *anim, f32 frame, u16 layer);

void initialize_actor_animation_channel_in_selected_node_bank_candidate(
    f32 start, DrawObjFull *o, void *set, s32 motion, s32 layer, s32 d);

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

/* The players' and NPCs' per-frame collision pass (D_0023BF48 set while it runs). */

/* The room's item things, once a frame. */
extern Updatable *gLastItemObj;

extern s8 D_0023BF44;
void RoomObj_AddAllCollision(void);

#ifdef VERSION_F2
void func_00566DA0(void);
void func_00566E60(void);
#endif

f32 D_006D5890[8][3] = {
    { 0.0f, 0.0f, 837.5f },
    { 4000.0f, 0.0f, 837.5f },
    { 0.0f, 0.0f, 2512.5f },
    { 4000.0f, 0.0f, 2512.5f },
    { 0.0f, 0.0f, 4187.5f },
    { 4000.0f, 0.0f, 4187.5f },
    { 0.0f, 0.0f, 5862.5f },
    { 4000.0f, 0.0f, 5862.5f },
};

f32 D_006D58F0[2][6] = {
    { 75.0f, 65.0f, 50.0f, 40.0f, 40.0f, 10.0f },
    { 65.0f, 50.0f, 35.0f, 30.0f, 30.0f, 10.0f },
};

u8 D_006D5960[16] = {
    0x10, 0, 0, 0, 0x7B, 3, 0x7B, 3, 0x10, 0, 0, 0, 0x90, 3, 0x90, 3,
};

#ifdef VERSION_F2
u8 D_006D57D0[208] = {
    0x10, 0, 0, 0, 4, 3, 4, 3, 0x10, 0, 0, 0, 2, 3, 2, 3, 0x10, 0, 0, 0, 3, 3, 3, 3, 0x10, 0, 0, 0, 5, 3, 5, 3, 0x10,
    0, 0, 0, 6, 3, 6, 3, 0x10, 0, 0, 0, 9, 3, 9, 3, 0x10, 0, 0, 0, 0x0A, 3, 0x0A, 3, 0x10, 0, 0, 0, 7, 3, 7, 3, 0x10,
    0, 0, 0, 8, 3, 8, 3, 0x10, 0, 0, 0, 0x0C, 3, 0x0C, 3, 0x10, 0, 0, 0, 0x0E, 3, 0x0E, 3, 0x10, 0, 0, 0, 0x11, 3,
    0x11, 3, 0x10, 0, 0, 0, 0x12, 3, 0x12, 3, 0x10, 0, 0, 0, 0x80, 3, 0x80, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0x20, 0x42, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x80, 0xBF, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x80,
    0xBF, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

u8 D_007179C0[32] = {
    0x10, 0, 0, 0, 0x10, 3, 0x10, 3, 0x60, 0xFC, 0x55, 0, 0xE0, 0xFC, 0x55, 0, 0x20, 0xFD, 0x55, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
};

s8 D_00728F80[4][4][2] = {
    { { 21, 8 }, { 21, 8 }, { 20, 8 }, { 20, 8 } },
    { { 11, 10 }, { 10, 10 }, { 17, 10 }, { 13, 10 } },
    { { 4, 10 }, { 7, 10 }, { 3, 10 }, { 10, 10 } },
    { { 5, 10 }, { 8, 10 }, { 6, 10 }, { 9, 8 } },
};
#else
s8 D_006E77F0[4][4][2] = {
    { { 21, 8 }, { 21, 8 }, { 20, 8 }, { 20, 8 } },
    { { 11, 10 }, { 10, 10 }, { 17, 10 }, { 13, 10 } },
    { { 4, 10 }, { 7, 10 }, { 3, 10 }, { 10, 10 } },
    { { 5, 10 }, { 8, 10 }, { 6, 10 }, { 9, 8 } },
};
#endif

#ifdef VERSION_F2
u8 D_006D5950[16] = {
    0x10, 0, 0, 0, 0x79, 3, 0x79, 3, 0x10, 0, 0, 0, 0x7A, 3, 0x7A, 3,
};
#endif

#ifndef VERSION_F2
u8 D_006D57D0[72] = {
    0x10, 0, 0, 0, 4, 3, 4, 3, 0x10, 0, 0, 0, 2, 3, 2, 3, 0x10, 0, 0, 0, 3, 3, 3, 3, 0x10, 0, 0, 0, 5, 3, 5, 3, 0x10,
    0, 0, 0, 6, 3, 6, 3, 0x10, 0, 0, 0, 9, 3, 9, 3, 0x10, 0, 0, 0, 0x0A, 3, 0x0A, 3, 0x10, 0, 0, 0, 7, 3, 7, 3, 0x10,
    0, 0, 0, 8, 3, 8, 3,
};
#endif

/* Updates the objects in use among the 16 at D_00360104, when GameState.unk28 is set.
   Both games. */
void service_active_category_ten_model_records_in_fixed_sixteen_slot_bank(void) {
    u8 *t;
    s32 i;

    if (gGame.unk28 == 0) {
        return;
    }
    t = D_00360104[0];
    if (t == NULL) {
        return;
    }
    for (i = 0; i < 16; i++, t += 0x11A0) {
        if (*(s8 *)t != 0) {
            initialize_category_ten_work_matrix_then_service_state_one_model_update(t);
        }
    }
}

/* Starts action 1, step 0xCF and tells the others (message 3).
   File 1 only. */
void enter_primary_one_secondary_cf_and_publish_state_mode_three(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xCF);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 3);
}

/* Starts action 1, step 0xCE and tells the others (message 3).
   File 1 only. */
void enter_primary_one_secondary_ce_and_publish_state_mode_three(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xCE);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 3);
}

/* Letting go of left starts action 1, step 0xCD; returns 1 when it did.
   File 1 only. */
s32 enter_primary_one_state_cd_when_f7c_bit8_is_set(DrawObjFull *o) {
    if (o->ctrl.released & 8) {
        ENTER_ACTION_ONE(o, 0xCD);
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* Letting go of right starts action 1, step 0xCD; returns 1 when it did.
   File 1 only. */
s32 enter_primary_one_state_cd_when_f7c_bit4_is_set(DrawObjFull *o) {
    if (o->ctrl.released & 4) {
        ENTER_ACTION_ONE(o, 0xCD);
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* Plays the looping motion of action 0x27 and ticks its animation.
   Both games. */
void initialize_numeric_action27_contact(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x27;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        Char_PushOffFrontWall(o);
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006D57D0);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Rolls to one side (substate 0xD0 or 0xD1); by what the probe finds there it rolls on, stops after one of two
   distances and enters that follow-up substate, or stays in place.
   Both games; File 2's side probe can also answer 4, handled like 0.
   Both games. */
void Char_StepSideRoll(DrawObjFull *o) {
    u8 side;

    o->moveFlags |= 0x1F;
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0xCD;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x27;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006D57D0 + (o->act[1] == 0xD0 ? 3 : 4) * 8);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        side = VER(classify_rotated_side_offset_forward_probe_surface_bits_candidate, func_00559050)(
            o, o->act[1] == 0xD0 ? 0xC000 : 0x4000);
        switch (side) {
        case 0:
#ifdef VERSION_F2
        case 4:   /* File 2 has a fifth answer, handled like 0 */
#endif
            tick_actor_animation_tracks_candidate(o, 1.0f);
            break;
        case 1:
            o->act[2] = 3;
            o->moveSum[0] = D_0023BE50;
            tick_actor_animation_tracks_candidate(o, 1.0f);
            consume_motion_x_distance_budget_and_set_phase_when_nonpositive((Thing *)o, 4);
            break;
        case 2:
            o->act[2] = 5;
            o->moveSum[0] = D_0023BE54;
            tick_actor_animation_tracks_candidate(o, 1.0f);
            consume_motion_x_distance_budget_and_set_phase_when_nonpositive((Thing *)o, 6);
            break;
        case 3:
            tick_actor_animation_tracks_candidate(o, 1.0f);
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            break;
        }
        break;
    case 3:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        consume_motion_x_distance_budget_and_set_phase_when_nonpositive((Thing *)o, 4);
        break;
    case 4:
        o->act[0] = 1;
        o->act[1] = o->act[1] == 0xD0 ? 0xD2 : 0xD3;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        serialize_actor_state_message_candidate(o, 1);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        break;
    case 5:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        consume_motion_x_distance_budget_and_set_phase_when_nonpositive((Thing *)o, 6);
        break;
    case 6:
        o->act[0] = 1;
        o->act[1] = o->act[1] == 0xD0 ? 0xD4 : 0xD5;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        serialize_actor_state_message_candidate(o, 1);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        break;
    }
}

s32 Grid_ShortenSegment(
    f32 *from, f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);

#ifndef VERSION_F2
extern f32 D_00239D30;

/* Which side wall a sideways roll would meet: a probe 10 to the given side (0x4000 or the other) at height 10,
   reaching 100 forward along the facing, against collision mask 0x700FFFF. 1, 2 or 3 for a hit of surface
   class 0x200, 0x400 or 0x100 (with bit 0x1000 set), else 0.
   File 1 only. */
u8 classify_rotated_side_offset_forward_probe_surface_bits_candidate(DrawObjFull *o, s16 angle) {
    s32 kind;
    Vec3 hit;
    Vec3 normal;
    Vec3 a;
    Vec3 b;
    f32 x;

    if (angle == 0x4000) {
        x = 10.0f;
    } else {
        x = -10.0f;
    }
    a.x = x;
    a.y = 10.0f;
    a.z = 0.0f;
    b.x = x;
    b.y = 10.0f;
    b.z = 100.0f;
    flvecRotY(&a.x, D_00239D30 * (s32)(u16)o->unk92 / 65536.0f);
    flvecRotY(&b.x, D_00239D30 * (s32)(u16)o->unk92 / 65536.0f);
    /* match: two struct views prevent keeping the vector base address in a register */
    ((f32 *)&a)[0] += ((Vec3 *)o->pos)->x;
    ((f32 *)&a)[1] += ((Vec3 *)o->pos)->y;
    ((f32 *)&a)[2] += ((Vec3 *)o->pos)->z;
    ((f32 *)&b)[0] += ((Vec3 *)o->pos)->x;
    ((f32 *)&b)[1] += ((Vec3 *)o->pos)->y;
    ((f32 *)&b)[2] += ((Vec3 *)o->pos)->z;
    if (Grid_ShortenSegment(&a.x, &b.x, &hit.x, &normal.x, 0x700FFFF, 0, &kind)) {
        if (!(kind & 0x1000)) {
            return 0;
        }
        kind = ((u32)(kind & 0xFFFF0000) >> 16) & 0x700;
        switch (kind) {
        case 0x200:
            return 1;
        case 0x400:
            return 2;
        case 0x100:
            return 3;
        }
    }
    return 0;
}
#endif

#ifndef VERSION_F2
/* File 1 only. */
static inline void Wall_Set(f32 *v, f32 x, f32 y, f32 z) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

extern f32 D_00239D30;

/* Moves a character off a wall ahead of it: a probe at height 10 from its position to 100 ahead along its facing,
   against every collision kind; on a hit it is put 41 back from the hit point towards where it came from, at its own
   height.
   File 1 only. */
void Char_PushOffFrontWall(DrawObjFull *o) {
    Vec3 hit;
    Vec3 normal;
    Vec3 a;
    Vec3 b;
    Vec3 c;
    s32 kind;
    f32 *py;
    f32 *pz;

    Wall_Set(&a.x, 0.0f, 10.0f, 0.0f);
    Wall_Set(&b.x, 0.0f, 10.0f, 100.0f);
    flvecRotY(&a.x, D_00239D30 * (s32)(u16)o->unk92 / 65536.0f);
    flvecRotY(&b.x, D_00239D30 * (s32)(u16)o->unk92 / 65536.0f);
    py = &o->pos[1];
    pz = &o->pos[2];
    a.x += o->pos[0];
    a.y += *py;
    a.z += *pz;
    b.x += o->pos[0];
    b.y += *py;
    b.z += *pz;
    if (Grid_ShortenSegment(&a.x, &b.x, (f32 *)&hit, &normal.x, -1, 0, &kind)) {
        Wall_Set(&c.x, 0.0f, 0.0f, 41.0f);
        flvecRotY(&c.x, D_00239D30 * (s32)(u16)(o->unk92 + 0x8000) / 65536.0f);
        /* match: writing hit.y through a struct pointer invalidates o->pos[0] aliasing without promoting &hit.y */
        ((Vec3 *)&hit)->y = o->pos[1];
        o->pos[0] = hit.x + c.x;
        *py = hit.y + c.y;
        *pz = hit.z + c.z;
    }
}
#endif

/* Plays the motion of step 0xD2 or 0xD3, turns a quarter turn to that step's side and goes back to step 0xCD.
   Both games. */
void play_d2_d3_recovery_motion(DrawObjFull *o) {
    s32 angle;

    o->moveFlags |= 0x1F;
    o->status |= VER(0x800000, 0x2000);   /* File 2 moved this bit */
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0xCD;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x27;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006D57D0 + (o->act[1] == 0xD2 ? 5 : 6) * 8);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, D_006D57D0);
        angle = o->act[1] == 0xD2 ? 0x4000 : 0xC000;
        o->unk92 += (s16)angle;
        o->act[0] = 1;
        o->act[1] = 0xCD;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}

/* Makes the eight scrolling effects of scenario 1's room 0x17, when eight are free.
   Both games. */
void allocate_eight_moving_work_variants_only_in_scenario1_room17(u8 variant) {
    s32 i;
    Obj250L *e;

    if (gOptions.scenario == 1 && gOptions.room == 0x17 && D_0023BDC0 >= 8) {
        for (i = 0; i < 8; i++) {
            e = Effect_Alloc(NULL, 1, 0);
            if (e == NULL) {
                break;
            }
            e->active = 1;
            e->unk4 = i;
            e->unk30 = i;
            e->unk1FC[2] = variant;
            e->update = scroll_room_work_effect;
            e->draw = VER(D_00341EB0, func_00341EB0);
            e->unk1F4 = D_0036397C;
        }
    }
}

/* An effect that starts at a position of the table by its number and moves along z; every 150 frames, if it has
   reached 0 or less, it jumps back to a fixed far z.
   Both games. */
void scroll_room_work_effect(Obj250L *e) {
    switch (e->act[0]) {
    case 0:
        e->flags = 0x2C003;
        e->pos = *(Vec3 *)D_006D5890[e->unk4];
        ((ScrollView *)e)->scroll = D_00239DB4;
        e->velocity[2] = 1.0f;
        e->velocity[1] = 1.0f;
        e->velocity[0] = 1.0f;
        e->timer0 = 0x96;
        e->visible = 1;
        e->act[0]++;
    case 1:
        e->pos.z += ((ScrollView *)e)->scroll;
        if (--e->timer0 <= 0) {
            e->timer0 = 0x96;
            if (e->pos.z <= 0.0f) {
                e->pos.z = D_00239DB8;
            }
        }
        break;
    case 2:
        e->act[0]++;
        e->visible = 0;
        break;
    default:
    case 3:
        Effect_Free(e);
        break;
    }
}

/* Starts action 1, step 0xB9 with the button-mash count at 60.
   File 1 only. */
void set_cdd_metric_sixty_then_enter_primary_one_state_b9(DrawObjFull *o) {
    o->unkCDD = 0x3C;
    ENTER_ACTION_ONE(o, 0xB9);
    Char_SaveStart(o);
}

/* Starts action 1, step 0xBE and tells the others (message 3).
   File 1 only. */
void enter_primary_one_secondary_be_and_publish_state_mode_three(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xBE);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 3);
}

/* Starts action 1, step 0xC2 and tells the others (message 3).
   File 1 only. */
void enter_primary_one_secondary_c2_and_publish_state_mode_three(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xC2);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 3);
}

/* Starts action 1, step 0xC3 and tells the others (message 3).
   File 1 only. */
void enter_primary_one_secondary_c3_and_publish_state_mode_three(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xC3);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 3);
}

/* Returns 0.
   File 1 only. */
s32 func_00558920(void) {
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_00558A40(void) {
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_00558A50(void) {
    return 0;
}
/* Chooses phase 3 or 4 when in step 2: for an NPC, rolls against D_006D58F0 by health or status level; for a player,
   checks confirmation press inside frame window 120 to 130 (below 130) and sends the updated state.
   Both games. */
s32 choose_phase_three_or_four_from_scripted_probability_or_frame120_to130_input_window(DrawObjFull *o) {
    s32 level;

    /* match: one-case switch with shared return-0 label emits the original branch and delay-slot layout */
    switch (o->act[2]) {
    case 2:
        break;
    default:
        goto no;
    }
    if (o->isNpc != 0) {
        if (o->status & 1) {
            level = 4;
        } else if (o->status & 2) {
            level = 5;
        } else {
            level = Player_GetHealthLevel(o->kind);
        }
        if ((f32)(random_number(1) % 100) < D_006D58F0[(u8)o->motionGroup][level]) {
            o->act[2] = 3;
        } else {
            o->act[2] = 4;
        }
    } else if (o->unk1E4 < 130.0f) {
        if (o->ctrl.pressed & 0x20) {
            if (o->unk1E4 >= 120.0f && o->unk1E4 < 130.0f) {
                o->act[2] = 3;
                serialize_actor_state_message_candidate(o, 1);
            } else {
                o->act[2] = 4;
                serialize_actor_state_message_candidate(o, 1);
            }
            return 1;
        }
    }
no:
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_00558BE0(void) {
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_00558BF0(void) {
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_00558C00(void) {
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_00558C10(void) {
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_00558D00(void) {
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_00558E50(void) {
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_00558E60(void) {
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_00559000(void) {
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_00559010(void) {
    return 0;
}

/* Plays motion D_006D5960 without a shadow, then goes on to step 0xC8.
   Both games. */
void play_hidden_flag_action30(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->unk31[1] = 0xFF;
    o->castsShadow = 0;
    if (Char_TakeMotionChange(o)) {
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x30;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006D5960);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->act[0] = 1;
        o->act[1] = 0xC8;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}

/* Waits D_0023A7F8 frames, plays motion D_006D5980 without a shadow, completes the event job's request and stands.
   Both games. */
void delay_action3d_motion(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->flags |= 0x40;
    o->unk31[1] = 0xFF;
    o->castsShadow = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0xC5;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motionKind = 0x3D;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->status |= VER(0x80000, 0x8000000);
        o->timer0 = D_0023A7F8;
    case 1:
        if (o->timer0-- == 0) {
            o->act[2]++;
        }
        break;
    case 2:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006D5980);
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->status &= ~VER(0x80000, 0x8000000);
#ifdef VERSION_F2
        func_00590380(o);
#else
        InteractionJob_FinishForPlayer(o);
#endif
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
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

/* Plays motion D_006D5988 without a shadow, completes the event job's request and stands.
   Both games. */
void play_ba0_flagged_action30(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->status |= VER(0x800000, 0x2000);   /* File 2 moved this bit */
    o->flags |= 0x40;
    o->unk31[1] = 0xFF;
    o->castsShadow = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x30;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006D5988);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        VER(InteractionJob_FinishForPlayer, func_00590380)(o);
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

#ifdef VERSION_F2

extern u8 D_007179C0[]; /* the motion this copy plays */

/* A second copy of play_ba0_flagged_action30 in File 2: it also starts the track banks with the motion, and after
   the motion it goes to step 0xFF, which clears 0x4E4 to 0x4EC again before it finishes.
   File 2 only. */
void play_ba0_flagged_action30_with_banks(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->status |= 0x2000;
    o->flags |= 0x40;
    o->unk31[1] = 0xFF;
    o->castsShadow = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x30;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, D_007179C0);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        func_00590380(o);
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

#endif

/* Starts a motion of the actor's own motion set on all layers.
   File 1 only. */
void select_all_track_motion_from_actor_bank51c_adapter_candidate_0055BC70(DrawObjFull *o, s32 motion, f32 start,
                                                                           f32 blend) {
    initialize_each_bank_track_and_store_motion_selector_candidate(o, o->motions[2], motion, start, blend);
}

/* Sets the local matrix of one of the model's bones from three angles.
   Both games. */
void apply_three_signed_angles_to_selected_model_node_matrix40(DrawObjFull *o, u8 node, s16 *ang) {
    FlBone **bones = (FlBone **)((u8 *)o->model + 0x820);

    func_00340310(ang[0], ang[1], ang[2], bones[node]->local[0]);
}

/* Advances one animation track by the frame speed (doubled when the flag is set) and applies the frame it reaches to
   the model.
   Both games. */
s32 tick_track_frame(void *model, AnimTrack *track, f32 speed) {
    s32 result;

    if (gOptionsHalfRate[0]) {
        speed *= 2.0f;
    }
    if (track->unkC == 0 && !(track->frame < track->end)) {
        return 1;
    }
    result = advance_animation_track_frame_and_boundary_flags(track, speed);
    /* match: both arms are the same call; the original keeps two copies of it. */
    switch (result) {
    case 2:
        Anim_PoseLayer(model, track->frame, 0);
        break;
    default:
        Anim_PoseLayer(model, track->frame, 0);
        break;
    }
    return result;
}

/* Starts a motion of the character's own set (motions[2]) on a layer, from frame start.
   Both games. */
void initialize_animation_channel(f32 start, DrawObjFull *o, s32 motion, s32 layer, s32 d) {
    initialize_actor_animation_channel_in_selected_node_bank_candidate(start, o, o->motions[2], motion, layer, d);
}

/* Looks up a motion's variant in the actor's own motion set.
   Both games. */
void lookup_actor_motion_variant_through_current_descriptor_adapter_candidate(DrawObjFull *o, s32 id) {
#ifdef VERSION_F2
    func_0055F9D0(o, o->motions[2], id);
#else
    lookup_first_nonzero_actor_motion_variant_descriptor_entry_candidate(o, o->motions[2], id);
#endif
}

/* Both games. */
void update_resource_instance_list_and_conditional_followup_candidate(void) {
    Updatable *o;

#ifdef VERSION_F2
    if (*(s8 *)D_00491370 != 0) {
#else
    if (gGame.unkCA != 0) {
#endif
        return;
    }
    o = gLastItemObj;
    D_0023BF44 = 0;
    for (; o != NULL; o = o->next) {
        o->update(o);
    }
#ifdef VERSION_F2
    func_00566DA0();
    func_00566E60();
#endif
    if (D_0023BF44 != 0) {
        RoomObj_AddAllCollision();
    }
}

/* Once the motion is past its cancel frame (0xCE2 & 0x80), any held button of 0xF3F ends it: action 1, step 0 starts
   and runs at once. Returns 1 when it did.
   File 1 only. */
s32 actor_action_one_ce2_f80_transition(DrawObjFull *o) {
    u8 flags = o->motionPassed;

    if (flags & 0x80) {
        if (o->ctrl.cur & 0xF3F) {
            o->motionPassed = flags | 0x20;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_RunAction(o);
            return 1;
        }
    }
    return 0;
}

/* Sets status 0x400 (File 2: 0x10) and, for our own player, drops what it holds.
   Both games. */
void set_actor_flag400_and_reset_motion_candidate(DrawObjFull *o) {
    o->status |= VER(0x400, 0x10);
    Char_DropHeldItems(o, 0);
}

/* NOT USED BY FILE 2: its own is in game/player/player_45_f2.c. */
/* Sets a state flag on the actor for mode 1, or for mode 2 starts a random-length countdown and an effect, once.
   File 1 only. */
/* match: each range bound is written out as its own ternary (the original evaluates the low bound twice), the
   remainder is a u16. */
void set_actor_ba0_state_bit_and_initialize_mode_two_random_counters_candidate(DrawObjFull *o, s32 mode) {
    switch (mode) {
    case 1:
        o->status |= 1;
        break;
    case 2:
        if (!(o->status & 2)) {
            o->status |= 2;
            o->poisonTick = gOptions.halfRate ? 0x1E : 0x3C;
            o->poisonTime = (gOptions.halfRate ? 0x4B0 : 0x960) +
                        (u16)(random_number(1) %
                              (u16)((gOptions.halfRate ? 0x1194 : 0x2328) - (gOptions.halfRate ? 0x4B0 : 0x960)));
            construct_context_attached_type15_effect_with_random_counter_candidate(o);
            serialize_actor_state_message_candidate(o, 0xE);
        }
        break;
    }
}

/* Sets the character and its form (0x54D), with its first costume and a shadow.
   Both games. */
void publish_actor_category_model_variant_and_pose_dirty_bytes(DrawObjFull *o, u8 model, u8 variant) {
    o->character = model;
    o->form = variant;
    o->costume = 0;
    o->castsShadow = 1;
}

void *Char_Get(u8 type, u8 n);
u16 random_number(s32 n);
extern s8 D_006E77F0[][4][2];
extern s8 D_00728F80[][4][2];
void spawn_category_selected_effect8f_and_seeded90_cloud_candidate(DrawObjFull *o);
void func_005B22E0(DrawObjFull *o, s32 a);
void Effect_SpawnContactByKind(DrawObjFull *o, Mat44 *m, f32 *pos, s32 kind);
void spawn_surface_effect1e(DrawObjFull *o, f32 *pos);
void Effect_SpawnTintedAtSurface(DrawObjFull *o, f32 *pos);

/* Both games. */
static inline void HitDir_Sub(f32 *out, const f32 *a, const f32 *b) {
    out[0] = a[0] - b[0];
    out[1] = a[1] - b[1];
    out[2] = a[2] - b[2];
}

/* A character's hit effect, at one of four model nodes picked at random for its reaction (D_006E77F0), moved along
   the line from it to whoever hit it: the smoke cloud for hit kind 10; for a hit by a player kinds 3 and 9 (as 3), 1
   and 6 (plus 12 and 13 in File 2, all on the character); for anyone else its own kind, with the surface effect for
   kind 1.
   match: outer one-case switch and default-first inner switch keep the compare chain's delay slots empty and reload
   hitKind after the player branch.
   Both games. */
void emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(DrawObjFull *o) {
    Vec3 at;
    Vec3 dir;
    Vec3 d;
    Vec3 ofs;
    Mat44 m;
    DrawObjFull *hitter;
    f32 *aty;
    f32 *atz;
    s32 r;

    if (o->hitKind == 10) {
#ifdef VERSION_F2
        func_005B22E0(o, 0);
#else
        spawn_category_selected_effect8f_and_seeded90_cloud_candidate(o);
#endif
        return;
    }
    r = random_number(1) & 3;
    m = *(Mat44 *)((Mat44 **)((u8 *)o->model + 0x820))[(u8)VER_LABEL(D_006E77F0, D_00728F80)[o->hitMotion][r][0]];
    aty = &at.y;
    atz = &at.z;
    at.x = m.m[3][0];
    *aty = m.m[3][1];
    *atz = m.m[3][2];
    ofs.x = 0.0f;
    ofs.y = 0.0f;
    ofs.z = VER_LABEL(D_006E77F0, D_00728F80)[o->hitMotion][r][1];
    if (o->hitterOwnerIndex != 0xFF) {
        hitter = Char_Get(o->hitterOwnerType, o->hitterOwnerIndex);
    } else {
        hitter = Char_Get(o->hitterType, o->hitterIndex);
    }
    if (hitter == NULL) {
        return;
    }
    HitDir_Sub(&dir.x, hitter->pos, o->pos);
    flvecNormalize(&dir.x);
    flmatInit(&m);
    flmatSetXYZ33(&m, dir.x, dir.y, dir.z);
    flvecApplyMat33(&d.x, &ofs.x, &m);
    at.x += d.x;
    *aty += d.y;
    *atz += d.z;
    switch (FIELD(hitter, u8, 2)) {
    case 0:
        switch (o->hitKind) {
        default:
            return;
        case 9:
        case 3:
            Effect_SpawnContactByKind(NULL, &m, &at.x, 3);
            return;
#ifdef VERSION_F2
        case 1:
        case 6:
        case 12:
        case 13:
            Effect_SpawnContactByKind(o, &m, &at.x, o->hitKind);
            return;
#else
        case 1:
            Effect_SpawnContactByKind(NULL, &m, &at.x, 1);
            return;
        case 6:
            Effect_SpawnContactByKind(o, &m, &at.x, 6);
            return;
#endif
        }
        break;
    }
    if ((r = o->hitKind) != 0) {
        Effect_SpawnContactByKind(o, &m, &at.x, r);
        if (o->hitKind == 1) {
            VER_LABEL(spawn_surface_effect1e, Effect_SpawnTintedAtSurface)(o, &at.x);
        }
    }
}

/* The frames left of the push (0xD90).
   Both games. */
u32 get_actor_d90_unsigned_halfword(DrawObjFull *o) {
    return o->pushTime;
}

/* The byte at 0x14B, or the one at 0x149 when 0x14A is 0xFF.
   Both games. */
s32 get_actor_primary_or_fallback_related_identity_byte(DrawObjFull *o) {
    if (o->hitterOwnerType != 0xFF) {
        return o->hitterOwnerIndex;
    }
    return o->hitterIndex;
}

/* Clears status 0x80000.
   File 1 only. */
void clear_actor_ba0_bit_80000(DrawObjFull *o) {
    o->status &= ~0x80000;
}

/* The NPC in use with model number id (their model + 1), or NULL.
   Both games. */
DrawObjFull *func_00634C00(s32 id) {
    DrawObjFull *p;

    for (p = gNpcList; p != NULL; p = p->next) {
        if (p->npcModel == id) {
            break;
        }
    }
    return p;
}

/* Clears a player's word at 0xD28.
   File 1 only. */
void clear_nonnull_class_zero_actor_d28_word(DrawObjFull *o) {
    if (o != NULL && o->type == 0) {
        o->unkD28 = 0;
    }
}

/* While byte 0x54F is 0x80, the mode at 0xBCD (0 to 2) as 1 to 3; else 0.
   Both games. */
/* match: the switch cases are written in the reverse of the original's compare order (2, 0, 1) */
s32 classify_substate_eighty_bcd_modes_into_one_two_three_candidate(DrawObjFull *o) {
    if (o->motionKind != 0x80) {
        return 0;
    }
    switch (o->unkBCA[3]) {
    case 1:
        return 2;
    case 0:
        return 1;
    case 2:
        return 3;
    }
    return 0;
}

/* The virus points at which o's gauge reaches level 0 to 3 (0, 50, 80 and 90 percent).
   Both games. */
s32 actor_gauge_threshold_adapter_for_zero_fifty_eighty_ninety_percent_candidate(DrawObjFull *o, u8 level) {
    f32 pct; /* @bug: never set for a level above 3 */

    switch (level) {
    case 0:
        pct = 0.0f;
        break;
    case 1:
        pct = 50.0f;
        break;
    case 2:
        pct = 80.0f;
        break;
    case 3:
        pct = 90.0f;
        break;
    }
    return actor_gauge_threshold(o, pct);
}

/* Clears status 0x200000.
   File 1 only. */
void clear_actor_flag_200000_candidate(DrawObjFull *o) {
    o->status &= ~0x200000;
}

/* Empty function.
   File 1 only. */
void actor_dispatch_noop(void) {
}

/* Empty function.
   File 1 only. */
void actor_action_one_state0c_secondary_noop(void) {
}

/* Empty function.
   File 1 only. */
void actor_action_one_state19_secondary_noop(void) {
}

/* Empty function.
   File 1 only. */
void actor_action_one_state1f_secondary_noop(void) {
}

/* Walks to the door spot, then plays the door's motion from the table and starts the door at the motion's event
   frame.
   Both games; File 2 starts no door model program for actions 0x26 and 0x27.
   Both games. */
void Char_StepDoorMotion(DrawObjFull *o) {
    o->moveFlags |= 0xD;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x38;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        Char_StepToDoorSpot(o, 1);
        break;
    default:
        if (Char_StepToDoorSpot(o, 1)) {
            o->act[2] = 2;
            switch (o->act[1]) {
            case 0x69:
            case 0x6A:
                o->motionKind = 0x39;
                break;
            case 0x28:
            case 0x29:
                o->motionKind = 0x3A;
                break;
            default:
                o->motionKind = 0xA;
                break;
            }
        }
        break;
    case 2:
        o->act[2]++;
        o->motionSpeed = 1.0f;
        switch (o->motion) {
        case 0x201B:
        case 0x201C:
            Char_StartMotion(o, D_006E78F0[o->doorAction].motion, 0.0f, -10.0f);
            break;
        default:
            Char_StartMotion(o, D_006E78F0[o->doorAction].motion, 0.0f, 2.0f);
            break;
        }
        break;
    case 3:
        switch (o->act[1]) {
        case 0x26:
        case 0x27:
            if (animation_event_crosses_frame_candidate_00543460(o, 0, D_006E78F0[o->doorAction].frame[CHAR_KIND(o)],
                                                                 o->motionSpeed)) {
#ifndef VERSION_F2
                func_00683D40(o, o->doorModel);   /* File 2 does not start this door model */
#endif
                o->act[2] = 4;
            }
            break;
        case 0x28:
        case 0x29:
            if (animation_event_crosses_frame_candidate_00543460(o, 0, D_006E78F0[o->doorAction].frame[CHAR_KIND(o)],
                                                                 o->motionSpeed)) {
                Actor_StartDoorModelProgram(o, o->doorModel);
                o->act[2] = 4;
            }
            break;
        }
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) > 0) {
            o->motionKind = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
        }
        break;
    case 4:
        o->unk31[1] = 0;
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) > 0) {
            o->motionKind = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
        }
        break;
    }
}

/* Action 1, step 0x30: the character stays where it is, hidden.
   Both games. */
void actor_action_one_state30_clear_actor_active1_candidate(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motionKind = 0x18;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
    case 1:
        o->visible = 0;
        break;
    }
}

/* Empty function.
   File 1 only. */
void actor_action_one_state32_noop(void) {
}

/* Levels the gun, plays motion D_0023AC60 and stands.
   Both games. */
void actor_action_two_state11(DrawObjFull *o) {
    if (Char_TakeMotionChange(o)) {
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x80;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->aimPitch = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_0023AC60);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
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

/* Runs the scripted motion while the actor is in step 0x23.
   Both games. */
void service_scripted_motion_callback_only_for_secondary23(DrawObjFull *o) {
    if (o->act[1] == 0x23) {
        initialize_or_advance_scripted_actor_motion_and_apply_pending_track_two_motion(o);
    }
}

/* The animation speed: 1, or a half while byte 0xB40 is set.
   Both games. */
f32 select_scripted_animation_tick_factor_one_or_half_from_b40(DrawObjFull *o) {
    return o->unkB40 == 0 ? 1.0f : 0.5f;
}

/* The factor for blend times: 1, or 2 while byte 0xB40 is set.
   Both games. */
f32 select_scripted_blend_duration_factor_one_or_two_from_b40(DrawObjFull *o) {
    return o->unkB40 == 0 ? 1.0f : 2.0f;
}

/* Both games. */
void reset_room_entity_payload_and_owner_change_queue_counts(void) {
    ((s32 *)D_0070F8B0)[0] = 0;
    ((s32 *)D_0070F8B0)[1] = 0;
}

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

#ifdef VERSION_F2
u8 D_006D5980[8] = {
    0x10, 0, 0, 0, 0x81, 3, 0x81, 3,
};

u8 D_006D5988[8] = {
    0x10, 0, 0, 0, 0x80, 3, 0x80, 3,
};
#else
u8 D_006D5980[16] = {
    0x10, 0, 0, 0, 0x81, 3, 0x81, 3, 0x10, 0, 0, 0, 0x80, 3, 0x80, 3,
};
#endif
