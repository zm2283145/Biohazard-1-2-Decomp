/* GAME.BIN: File 1's seven copies of one function (see src/shared/game/objcalls.c): each runs release_render_work_child_matrix_records_candidate (effects.c)
   and then func_00620530 (pools.c) on the object given, the shape of a matched decomp.me scratch
   (decomp.me/scratch/27Fn0). */

#include "common.h"
#include "object.h"
#include "scene.h"
#include "thing.h"
#include "effect.h"

typedef struct Obj250L Obj250L;
#include "effect.h"

/* The parts of the thing that the landing-effect update reads. */
typedef struct {
    u8 pad0[0x38];
    f32 pos[3];         /* 0x38 */
    u8 pad44[0xCE4 - 0x44];
    s16 timer;          /* 0xCE4 */
    u8 padCE6[2];
    u8 step;            /* 0xCE8 */
} LandingFx;

void Thing_RotateVector(void *t, f32 *v, f32 *out);
void spawn_surface81_effect_at_query_height_with_optional_scale_candidate(f32 *at, f32 *size, s32 a);
#include "effect.h"

void release_render_work_child_matrix_records_candidate(Obj250L *p);
s32 func_00620530(Obj250L *p);

typedef struct {
    u8 pad0[1];
    u8 visible;         /* 0x001 */
    u8 pad2[2];
    u8 kind;            /* 0x004 */
    u8 variant;         /* 0x005 */
    u8 pad6[2];
    u8 state;           /* 0x008 */
    u8 flag9;           /* 0x009 */
    u8 padA[2];
    s16 timer;          /* 0x00C */
    u8 padE[0x32 - 0xE];
    u8 mode;            /* 0x032 */
    u8 pad33[0x38 - 0x33];
    Vec3 pos;           /* 0x038 */
    Vec3 base;          /* 0x044 */
    u8 pad50[0x90 - 0x50];
    s16 rot[3];         /* 0x090 */
    u8 pad96[2];
    s16 rotVel[3];      /* 0x098 */
    u8 pad9E[0xC0 - 0x9E];
    f32 vel[3];         /* 0x0C0 */
    f32 acc[3];         /* 0x0CC */
    f32 off[3];         /* 0x0D8 */
    u8 padE4[0xF0 - 0xE4];
    f32 fade;           /* 0x0F0 */
    u8 padF4[0x214 - 0xF4];
    f32 opacity;        /* 0x214 */
    u8 pad218[0x234 - 0x218];
    s32 spin;           /* 0x234 */
} SpinFx;

void flmatInit(f32 *m);
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
void flvecApplyMat33(f32 *out, f32 *v, f32 *m);
void build_render_work_matrix_from_short_angles_and_position_candidate(SpinFx *e);
u16 func_001ADEF0(s32 n);
extern f32 D_00239DA4;
extern f32 D_00239D20;

/* Sets up a spinning particle: random spin speeds, a delay of 5, and a random drift direction and push. */
void func_0055F580(SpinFx *e);
#ifdef NON_MATCHING   /* all but the last block match: in the branch for variant != 0 the compiler schedules the float loads, the 1.5 and 10.0 constants and the stores in another order, one instruction shorter (89 words in the original, 88 here), so the later branch offsets shift by one */
void func_0055F580(SpinFx *e) {
    f32 t;
    f32 u;

    e->visible = 1;
    e->state = 1;
    e->flag9 = 0;
    build_render_work_matrix_from_short_angles_and_position_candidate(e);
    e->base = e->pos;
    if (e->kind < 2) {
        e->rotVel[1] = func_001ADEF0(1);
    } else {
        e->rotVel[1] = 0;
    }
    e->rotVel[0] = func_001ADEF0(1);
    e->rotVel[2] = func_001ADEF0(1);
    e->timer = 5;
    e->fade = D_00239DA4;
    e->acc[0] = 0.0f;
    e->acc[1] = D_00239D20;
    e->acc[2] = 0;
    e->vel[1] = 5.0f;
    if (e->variant == 0) {
        e->vel[0] = 5.0f;
        e->vel[2] = 0.0f;
        if (func_001ADEF0(1) & 1) {
            e->acc[0] = -e->acc[0];
            e->vel[0] = -e->vel[0];
        }
    } else if (e->mode != 5) {
        t = func_001ADEF0(1) & 3;
        e->vel[2] = -3.0f - t;
        u = t - 1.5f;
        e->vel[1] += u;
        e->vel[0] = u / 10.0f;
    }
}
#endif

/* Moves a spinning particle: its rotation, its offset (turned by the spin angle) around the base position, the offset's
   speed and its acceleration; once its delay has run out it fades out and ends. */
void Effect_UpdateSpinParticle(SpinFx *e) {
    f32 m[16];
    f32 rotated[3];
    s32 left;

    e->rot[0] += e->rotVel[0];
    e->rot[1] += e->rotVel[1];
    e->rot[2] += e->rotVel[2];
    flmatInit(m);
    func_00340310(0, e->spin, 0, m);
    flvecApplyMat33(rotated, e->off, m);
    e->pos.x = e->base.x + rotated[0];
    e->pos.y = e->base.y + rotated[1];
    e->pos.z = e->base.z + rotated[2];
    e->off[0] += e->vel[0];
    e->off[1] += e->vel[1];
    e->off[2] += e->vel[2];
    e->vel[0] += e->acc[0];
    e->vel[1] += e->acc[1];
    e->vel[2] += e->acc[2];
    build_render_work_matrix_from_short_angles_and_position_candidate(e);
    left = e->timer - 1;
    e->timer = left;
    if ((s16)left < 0) {
        e->opacity -= e->fade;
        if (e->opacity < 0.0f) {
            e->opacity = 0.0f;
            e->state = 2;
            e->visible = 0;
        }
    }
}

/* Releases an effect's matrix records and returns its slot to the pool. */
// src: DECOMPME 27Fn0.c func_01F6E490_hospital_b_02 (decomp.me/scratch/27Fn0)
void release_room_gated_effect_resources_slot(Obj250L *p) {
    release_render_work_child_matrix_records_candidate(p);
    func_00620530(p);
}

/* Releases an effect's matrix records and returns its slot to the pool. */
// src: DECOMPME 27Fn0.c func_01F6E490_hospital_b_02 (decomp.me/scratch/27Fn0)
void func_00547DE0(Obj250L *p) {
    release_render_work_child_matrix_records_candidate(p);
    func_00620530(p);
}

/* Releases an effect's matrix records and returns its slot to the pool. */
// src: DECOMPME 27Fn0.c func_01F6E490_hospital_b_02 (decomp.me/scratch/27Fn0)
void release_room_gated_effect_slot(Obj250L *p) {
    release_render_work_child_matrix_records_candidate(p);
    func_00620530(p);
}

/* Releases an effect's matrix records and returns its slot to the pool. */
// src: DECOMPME 27Fn0.c func_01F6E490_hospital_b_02 (decomp.me/scratch/27Fn0)
void release_room_gated_slot(Obj250L *p) {
    release_render_work_child_matrix_records_candidate(p);
    func_00620530(p);
}

/* Releases an effect's matrix records and returns its slot to the pool. */
// src: DECOMPME 27Fn0.c func_01F6E490_hospital_b_02 (decomp.me/scratch/27Fn0)
void func_0055F840(Obj250L *p) {
    release_render_work_child_matrix_records_candidate(p);
    func_00620530(p);
}

/* A spawned spark effect: copies its start position and gives it a random spin and drift. */
typedef struct {
    u8 pad0[1];
    s8 active;          /* 0x01 */
    u8 pad2[6];
    s8 unk8;            /* 0x08 */
    s8 unk9;            /* 0x09 */
    u8 padA[2];
    s16 unkC;           /* 0x0C */
    u8 padE[0x38 - 0xE];
    Vec3 pos;           /* 0x38 */
    Vec3 prev;          /* 0x44 */
    u8 pad50[0x98 - 0x50];
    s16 spin1;          /* 0x98 */
    s16 spin0;          /* 0x9A */
    s16 spin2;          /* 0x9C */
    u8 pad9E[0xC0 - 0x9E];
    f32 velX;           /* 0xC0 */
    f32 velY;           /* 0xC4 */
    f32 velZ;           /* 0xC8 */
    f32 unkCC;          /* 0xCC */
    f32 unkD0;          /* 0xD0 */
    f32 unkD4;          /* 0xD4 */
    Vec3 start;         /* 0xD8 */
    u8 padE4[0xF0 - 0xE4];
    f32 unkF0;          /* 0xF0 */
} SparkFx;

extern f32 D_00239D20;
extern f32 D_00239D24;
u16 func_001ADEF0(s32 n);

#ifdef NON_MATCHING /* the compiler drops the whole 'rand() & 0' call and stores zero; the original keeps the call and 'and v0,v0,zero' (2 instructions, then the rest of the function shifts) */
void func_0055F890(SparkFx *p) {
    p->active = 1;
    p->unk8 = 1;
    p->unk9 = 0;
    p->pos = p->start;
    p->prev = p->pos;
    p->spin0 = func_001ADEF0(1) & 0x7FFF;
    p->spin1 = func_001ADEF0(1) & 0x7FFF;
    p->spin2 = func_001ADEF0(1) & 0;
    p->velX = (f32)(func_001ADEF0(1) & 7) - 3.5f;
    p->velY = 5.0f;
    p->velZ = (f32)(func_001ADEF0(1) & 0xF) / 10.0f;
    p->velZ = 0.0f;
    p->unkCC = 0.0f;
    p->unkD0 = D_00239D20;
    p->unkD4 = 0.0f;
    p->unkC = 5;
    p->unkF0 = D_00239D24;
}
#endif

/* Releases an effect's matrix records and returns its slot to the pool. */
// src: DECOMPME 27Fn0.c func_01F6E490_hospital_b_02 (decomp.me/scratch/27Fn0)
void release_room_gated_effect_resources_and_pool_slot_candidate_0055FAF0(Obj250L *p) {
    release_render_work_child_matrix_records_candidate(p);
    func_00620530(p);
}

/* Releases an effect's matrix records and returns its slot to the pool. */
// src: DECOMPME 27Fn0.c func_01F6E490_hospital_b_02 (decomp.me/scratch/27Fn0)
void release_room_gated_effect_resources_and_pool_slot_candidate_005B92F0(Obj250L *p) {
    release_render_work_child_matrix_records_candidate(p);
    func_00620530(p);
}

/* In step 1 counts its timer down; when it runs out, spawns the surface 0x81 effect 120 units ahead of the thing and
   moves on to step 2. */
void func_0055F130(LandingFx *t) {
    f32 off[3];
    f32 out[3];
    f32 at[3];
    f32 size[3];
    s16 timer;

    switch (t->step) {
    case 0:
        return;
    case 1:
        timer = t->timer - 1;
        t->timer = timer;
        if (timer <= 0) {
            *(Vec3 *)at = *(Vec3 *)t->pos;
            off[0] = 0;
            off[1] = 0;
            off[2] = 120.0f;
            Thing_RotateVector(t, off, out);
            at[0] += out[0];
            at[2] += out[2];
            at[1] = -800.0f;
            size[0] = 1.0f;
            size[1] = 1.0f;
            size[2] = 1.0f;
            t->step++;
            spawn_surface81_effect_at_query_height_with_optional_scale_candidate(at, size, 6);
        }
        return;
    case 2:
        break;
    }
}
/* An item spot: height bounds, the character it is for, the item and the message. */
typedef struct {
    u8 unk0[0x20];
    s32 top;            /* 0x20 */
    s32 bottom;         /* 0x24 */
    u8 unk28[0xC];
    DrawObjFull *who;   /* 0x34 */
    u8 unk38[8];
    s32 item;           /* 0x40 */
    u8 unk44[6];
    u16 msg;            /* 0x4A */
} ItemSpotActor;

extern f32 D_006E76E0[];

s32 test_resource_contact_actor_selector_and_expected_boolean_candidate(ItemSpotActor *z, DrawObjFull *o);
s32 Item_CanTake(u8 who, u8 item);
void request_mode0_spk_text_with_explicit_lifetime_priority_and_zero_delay(u16 msg, s32 a, s32 b);

/* Sets the pending pick-up and its height band on the character in an item spot. */
void publish_actor_resource_contact_candidate_and_height_band_candidate(ItemSpotActor *a);
#ifdef NON_MATCHING   /* 4 words in the prologue: the original tests a0 for NULL and copies it to s1 after loading a->who; this copies first and tests s1 */
void publish_actor_resource_contact_candidate_and_height_band_candidate(ItemSpotActor *a) {
    DrawObjFull *o;
    s32 i;
    f32 h;

    if (a == NULL) {
        return;
    }
    o = a->who;
    if (!test_resource_contact_actor_selector_and_expected_boolean_candidate(a, o)) {
        if (a->msg != 0xFFFF) {
            request_mode0_spk_text_with_explicit_lifetime_priority_and_zero_delay(a->msg, 0x3C, 3);
        }
        return;
    }
    o->unkC78 = 1;
    o->unkC7A = a->item;
    h = 0.5f * (f32)(a->bottom + a->top) - o->unk38[1];
    for (i = 0; i < 4; i++) {
        if (h < D_006E76E0[i]) {
            break;
        }
    }
    o->unkC79 = i;
    if (!Item_CanTake(o->kind, a->item)) {
        o->unkC78 = 3;
    }
}
#endif

#include "game.h"
#include "item.h"

ItemObj *ItemObj_Alloc(s32 n);
s16 func_00342450(s16 id);
void func_00341EB0(void *o);
void activate_delayed_resource_instance_only_at_exact_zero_counter_candidate(void *o);

/* Starts an item thing for model id with a delayed update, its animation frame halved at the game's slow speed. */
ItemObj *allocate_resource_instance_with_delayed_update_callback_candidate(s32 id, s32 frame) {
    ItemObj *o;

    if ((o = ItemObj_Alloc(1)) == NULL) {
        return NULL;
    }
    o->active = 1;
    o->unk2 = 8;
    o->id = id;
    o->unk4 = 0;
    o->draw = func_00341EB0;
    o->unk238 = 0xFF;
    o->update = activate_delayed_resource_instance_only_at_exact_zero_counter_candidate;
    o->model = func_00342450(id);
    o->unk1 = 0;
    o->frame = *(u8 *)0x30659C != 0 ? (s16)frame / 2 : (s16)frame;
    o->pos[2] = 0.0f;
    o->pos[1] = 0.0f;
    o->pos[0] = 0.0f;
    o->rot[2] = 0;
    o->rot[1] = 0;
    o->rot[0] = 0;
    o->scale[2] = 1.0f;
    o->scale[1] = 1.0f;
    o->scale[0] = 1.0f;
    flmatInit(o->mat);
    return o;
}

void rotate_vector_by_low16_turn_angle_about_y_candidate(f32 *v, s32 ang);

/* Places an effect at an actor's position, or at one of its model's joints, plus the offset turned by the actor's heading and raised by 3. */
void offset_effect_position_from_actor_or_model_node_candidate(f32 *out, DrawObjFull *actor, s32 node, f32 x, f32 z);
#ifdef NON_MATCHING   /* 5 words: the joint index (node & 0xFF) is kept in a0 instead of a1, so the two andi, the compare, and the joint address loads differ in register only */
void offset_effect_position_from_actor_or_model_node_candidate(f32 *out, DrawObjFull *actor, s32 node, f32 x, f32 z) {
    Vec3 off = {0};
    u8 n;

    if (x != 0.0f || z != 0.0f) {
        off.x = x;
        off.y = 0.0f;
        off.z = z;
        rotate_vector_by_low16_turn_angle_about_y_candidate(&off.x, actor->unk92);
    }
    n = node & 0xFF;
    if (n != 0xFF) {
        u8 *joints = (u8 *)actor->model + n * 4;
        out[0] = off.x + (*(Mat44 **)(joints + 0x820))->m[3][0];
        out[2] = off.z + (*(Mat44 **)(joints + 0x820))->m[3][2];
    } else {
        out[0] = actor->unk38[0] + off.x;
        out[2] = actor->unk38[2] + off.z;
    }
    out[1] += 3.0f;
}
#endif
typedef struct {
    s16 yaw[4];
} YawQuad;
typedef struct {
    u8 flag[4];
} FlagQuad;
typedef struct {
    Vec3 v[4];
} PosTab4;
typedef struct {
    Vec3 v[2];
} PosTab2;

extern PosTab2 D_006D5330;
extern PosTab4 D_006D5350;
extern YawQuad D_0023A7A8;
extern FlagQuad D_0023A7B0;

void Job_Clear(void *j);
void create_pose_shot(s32 a, f32 *m, Vec3 *pos, s32 b);
void spawn_yaw_pair_and_surface_adjusted_effect3e_candidate(Vec3 *pos, s32 yaw, s32 arg);

/* Places the job's first pose shot and its four optional effects from fixed tables, then clears the job. */
void func_00544960(s32 *j) {
    FlagQuad flag;
    YawQuad yaw;
    f32 m[16];
    PosTab2 b;
    PosTab4 a;
    s32 i;

    b = D_006D5330;
    a = D_006D5350;
    yaw = D_0023A7A8;
    flag = D_0023A7B0;

    if (j[0x60 / 4] != 0xFF) {
        flmatInit(m);
        create_pose_shot(0, m, &b.v[j[0x60 / 4]], 1);
    }
    for (i = 1; i < 5; i++) {
        s32 n = j[0x60 / 4 + i];
        if (n != 0xFF) {
            spawn_yaw_pair_and_surface_adjusted_effect3e_candidate(&a.v[n], yaw.yaw[n], flag.flag[n]);
        }
    }
    Job_Clear(j);
}

typedef struct {
    s32 keys;           /* 0x0 */
    s16 unk4;           /* 0x4 */
    s16 type;           /* 0x6 */
} PieceChannel;

typedef struct {
    u8 unk0[4];
    s32 count;          /* 0x4 */
    s32 channel[1];     /* 0x8 */
} PieceChannelList;

typedef struct {
    u8 unk0[0x808];
    u8 *lists;          /* 0x808 */
} PieceSetA;

typedef struct {
    u8 unk0[4];
    s32 channelBase;    /* 0x4 */
} PieceSetB;

typedef struct {
    u8 unk0[0x18];
    u8 *a;              /* 0x18 */
    u8 *b;              /* 0x1C */
} PieceSets;

typedef struct {
    u8 unk0[0x10];
    s16 frame;          /* 0x10 */
    u8 unk12[0x1E2];
    PieceSets *sets;    /* 0x1F4 */
} PieceOwner;

typedef struct {
    u8 unk0[1];
    u8 row;             /* 0x1 */
    u16 block;          /* 0x2 */
    u8 unk4[0x4C];
    f32 scale[1];       /* 0x50 */
} PieceState;

f32 Key_Interpolate(void *, s16, s16, void *);

/* Samples each type-11 channel of a piece and stores one minus its value over 16, times scale. */
void sample_and_scale_piece_type_eleven_channels_by_supplied_float(PieceOwner *o, PieceState *st, f32 scale);
#ifdef NON_MATCHING   /* 5 words differ: the pointers and counters sit in different saved registers (sets, a, b swap s3/s4 and the loop counter and row offset swap s1/s2) */
void sample_and_scale_piece_type_eleven_channels_by_supplied_float(PieceOwner *o, PieceState *st, f32 scale) {
    PieceSets *sets = o->sets;
    u8 *b = sets->b;
    PieceSetA *a = (PieceSetA *)sets->a;
    u32 i = 0;
    s32 off = *(s16 *)((u8 *)a + (st->block << 5) + st->row * 2 + 0x1024) * 0x98;

    for (; i <((PieceChannelList *)(a->lists + off))->count; i++) {
        PieceChannelList *l = (PieceChannelList *)(a->lists + off);
        PieceChannel *c = (PieceChannel *)(b + ((PieceSetB *)b)->channelBase + l->channel[i] * 8);
        void *keys = b + c->keys;
        if (c->type == 11) {
            f32 *out = &st->scale[i];
            *out = 1.0f - Key_Interpolate(keys, o->frame, c->unk4, c) / 16.0f;
            *out = *out * scale;
        }
    }
}
#endif

extern u8 D_0048BF7D[];
extern u8 D_0071A05A[];
extern u8 D_0071A05E[];
s32 get_first_room_owner(u16 room);
u8 ItemObj_FindNearestPickup(f32 *pos, u8 *out);
void activate_actor_animation_track_banks(Thing *t);
s32 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(Thing *t, s32 motion, f32 start);
void set_variant_f_action_state_and_initialize_counters_candidate(Thing *t, s32 act, s32 step);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 n);

/* Idle action: step 0 starts the idle motion; step 1 waits for the room owner and the actor's row flag, then goes for the nearest pickup. */
void variant_f_visible_idle_wait_for_resource_then_reentry_seek_candidate(Thing *t) {
    u8 pick;
    u8 owner;

    t->unk54A |= 1;
    t->unk32 = 0;
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(t, 0, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        owner = D_0048BF7D[0];
        if (owner == get_first_room_owner(t->scenario) && D_0071A05E[t->set * 0x60] != 0) {
            pick = ItemObj_FindNearestPickup(t->pos, t->unkC44);
            if (pick != 0) {
                t->unkC2B = 6;
                D_0071A05A[t->set * 0x60] = 6;
                conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
                set_variant_f_action_state_and_initialize_counters_candidate(t, 5, 5);
                t->act[3] = pick;
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}
/* A confirmation task: the step, and the messages for its two exits. */
typedef struct {
    u8 unk0[4];
    s8 step;            /* 0x04 */
    u8 unk5[0x64 - 5];
    s32 msg;            /* 0x64 */
    u16 msgNo;          /* 0x68 */
    u16 unk6A;
    u16 msgYes;         /* 0x6C */
} ConfirmJob;

extern DrawObjFull D_00476DD0[];
void set_callback_cancel_phase(void *j, s32 a, s32 b);
void Char_Recover(void *o, s32 a, s32 b);
void Job_Clear(void *j);
void publish_actor_pending_interaction_code_candidate(void *o, u8 code);
void initialize_confirmation_selection_and_register_draw_callback_candidate(void *j, s8 side, s32 b);
s8 tick_confirmation_input_and_route_parent_task_phase_candidate(void *j, s8 yes, s8 no);
void display_indexed_task_message_and_two_confirmation_strings_candidate(s32 msg, u16 color);
void request_mode0_spk_text_with_explicit_lifetime_priority_one(s32 a, s32 d);

/* Runs a yes/no confirmation task for the lead player, ending it when the player's status flag clears. */
void tick_work_player_flag_gated_confirmation_then_numeric_action_and_message_candidate(ConfirmJob *j);
#ifdef NON_MATCHING   /* 2 words extra: the switch compares go out with nops in the branch delay slots, where the original fills them with the constants 2 and 3 shared with the call arguments */
void tick_work_player_flag_gated_confirmation_then_numeric_action_and_message_candidate(ConfirmJob *j) {
    DrawObjFull *o = &D_00476DD0[D_0048BF60.unk1D];

    set_callback_cancel_phase(j, 3, 0);
    if (!(o->unkBA0 & 2)) {
        request_mode0_spk_text_with_explicit_lifetime_priority_one(j->msgYes, 0x3C);
        j->step = 3;
    }
    switch (j->step) {
    case 0:
        initialize_confirmation_selection_and_register_draw_callback_candidate(j, 1, 3);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->msg, 1);
        publish_actor_pending_interaction_code_candidate(o, 5);
        o->unkAD4 = 2;
        j->step++;
        return;
    case 1:
        tick_confirmation_input_and_route_parent_task_phase_candidate(j, 2, 3);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->msg, 1);
        return;
    case 2:
        Char_Recover(o, 3, 3);
        request_mode0_spk_text_with_explicit_lifetime_priority_one(j->msgNo, 0x3C);
    case 3:
        Job_Clear(j);
        publish_actor_pending_interaction_code_candidate(o, 0);
        return;
    }
}
#endif

extern u8 *D_006D4F00[];
extern s8 D_0023A790[8];
u16 func_001ADEF0(s32 n);
Obj250L *create_child_render_work_and_optional_parent_matrix_candidate(void *m, f32 *ofs, s32 mask, s32 id, s32 variant, s32 flags, void *update);
void func_00542D00(void);

/* Starts a particle at an object's joint, coloured by a random pick from a table. */
Obj250L *spawn_random_policy_joint_particle_with_mode_delay_and_parent_floor_candidate(DrawObjFull *parent, s32 kind, u8 flags) {
    f32 ofs[3] = {0.0f, 0.0f, 0.0f};
    Obj250L *fx;
    u8 colour;
    s32 i = kind & 0xFF;

    colour = D_006D4F00[i][func_001ADEF0(1) & 0xF];
    if (flags & 0x80) {
        colour += 5;
    }
    fx = create_child_render_work_and_optional_parent_matrix_candidate(NULL, ofs, 0, 0xB9, 0, 0x1A193, func_00542D00);
    if (fx != NULL) {
        fx->kind = 0xB;
        fx->unk4 = 0x80;
        fx->unk5 = kind;
        fx->unk1 = 0;
        fx->unkE8 = 5.0f + parent->unk38[1];
        fx->unk32[0] = colour;
        fx->unkC = D_0023A790[i] + (func_001ADEF0(1) & 0xF);
        fx->target = parent;
        fx->owner = parent;
        fx->unk9C = func_001ADEF0(1);
    }
    return fx;
}

extern s8 D_006D8190[];
extern u8 func_00343030[];
void dispatch_room_gated_effect_and_initialize_owner_node_matrix_candidate(void *t);
Obj250L *create_render_work_for_resolved_resource_candidate(s16 id);
void select_render_work_resource_variant_candidate(Obj250L *p, u16 id, s16 variant);
void resolve_global_scene_track_header_and_relative_group_pointer(Obj250L *p, void **out, u16 n);
void initialize_render_work_child_matrix_records_candidate(Obj250L *p, void *def, void *parts, s32 mask);

/* Starts the type 0x10 effect that follows an owner, when the current room allows it. */
void allocate_room_gated_owner_effect_type10_variant_candidate(void *owner, s32 mode) {
    Obj250L *fx;
    void *out[2];
    f32 gate = D_006D8190[*(u16 *)0x3065AC];

    if (!(mode & 0x40) && !(*(s32 *)0x48ADD0 & 0x40000) && gate != 0.0f && owner != NULL) {
        if ((fx = create_render_work_for_resolved_resource_candidate(0x23)) != NULL) {
            if (mode & 0x80) {
                fx->unk5 = 0;
                mode = (u8)((mode == 0x81) ? 5 : 8);
            } else {
                fx->unk5 = 1;
                mode = (u8)((mode == 0x41) ? 5 : 8);
            }
            fx->kind = 0x10;
            fx->unk1 = 0;
            fx->update = dispatch_room_gated_effect_and_initialize_owner_node_matrix_candidate;
            fx->draw = func_00343030;
            fx->unk4 = mode;
            fx->mtx = &fx->unk50;
            fx->flags = 0x1A593;
            fx->target = owner;
            select_render_work_resource_variant_candidate(fx, 0x23, 0);
            resolve_global_scene_track_header_and_relative_group_pointer(fx, out, fx->unk206);
            initialize_render_work_child_matrix_records_candidate(fx, out[0], out[1], -1);
        }
    }
}

extern f32 D_3967D8[][15];
void request_spatial_actor_sound_bank12(Thing *t, s32 sound, s32 a);
void choose_variant_f_target_action_or_turn_from_relationship_candidate(Thing *t);

/* Wait action: step 0 loads the route point of the pickup, step 1 follows a change of the nearest pickup and plays a sound at frame 14, step 2 counts down and then turns or heads for the pickup. */
void variant_f_wait_resource_selection_change_and_emit_frame14_event_candidate(Thing *t) {
    u8 pick;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(t, 0, 0.0f);
        activate_actor_animation_track_banks(t);
        t->unkC38 = t->act[3];
        *(Vec3 *)t->unkC44 = *(Vec3 *)D_3967D8[t->unkC38];
        break;
    case 1:
        pick = ItemObj_FindNearestPickup(t->pos, t->unkC44);
        if (t->unkC38 != pick) {
            t->act[2]++;
            t->unkC38 = pick;
        }
        if (t->layers[0].unk0 == 14.0f) {
            request_spatial_actor_sound_bank12(t, 9, 0);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 2:
        if (--t->unkE < 0) {
            if (t->unkC38 == 0) {
                choose_variant_f_target_action_or_turn_from_relationship_candidate(t);
            } else {
                set_variant_f_action_state_and_initialize_counters_candidate(t, 1, 7);
                t->act[3] = t->unkC38;
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* A motion variant table: a base index, a variant count, the entries, and a per-id start index. */
typedef struct {
    u8 base;                /* 0x00 */
    u8 count;               /* 0x01 */
    u8 pad2[2];
    u16 entry[0x7D0];       /* 0x04 */
    u16 start[0x8000];      /* 0xFA4 */
} MotionVariantTable;

/* Returns the first nonzero entry of an actor's motion variant list, or the entry read last. */
#ifdef NON_MATCHING /* same 87 instructions, but the compiler orders the blocks differently: the original tests the actor state with two beq/beqz to the table path and one jump to the variant loop; here it branches the other way and the code is laid out in the opposite order */
u16 lookup_first_nonzero_actor_motion_variant_descriptor_entry_candidate(u8 *actor, MotionVariantTable *t, s32 id) {
    u8 i;
    u8 n;
    s32 k;
    u16 v;

    if (actor[2] != 1 && actor[2] != 0) {
        id &= 0xFFFF;
        n = t->count;
        k = (id / 100) * 200 + (id % 100) * n;
        v = 0;
        for (i = 0; i < n; i++) {
            v = t->entry[i - t->base + k];
            if (v != 0) {
                break;
            }
        }
        return v;
    }
    n = t->count;
    if (n == 1 || t->base != 0) {
        id &= 0xFFFF;
        return t->entry[(id / 100) * 200 + (id % 100) * n - t->base];
    }
    k = t->start[(id & 0xFFFF) & 0x7FFF];
    v = 0;
    for (i = 0; i < n; i++) {
        v = t->entry[i + k];
        if (v != 0) {
            break;
        }
    }
    return v;
}
#endif

/* Four angles copied as one value. */
typedef struct {
    s16 x, y, z, w;
} Rot4;

/* The members of a variant-F actor that its per-frame update reads and writes. */
typedef struct {
    u8 pad0[8];
    u8 action;          /* 0x008 */
    u8 pad9[0x24 - 9];
    void *target;       /* 0x024 */
    u8 pad28[0x32 - 0x28];
    s8 unk32;           /* 0x032 */
    u8 pad33[0x38 - 0x33];
    Vec3 pos;           /* 0x038 */
    Vec3 prevPos;       /* 0x044 */
    u8 pad50[0x90 - 0x50];
    Rot4 rot;           /* 0x090 */
    u8 pad98[0xA0 - 0x98];
    Rot4 prevRot;       /* 0x0A0 */
    u8 padA8[0xC0 - 0xA8];
    u8 rootMove[0xC];   /* 0x0C0 */
    u8 padCC[0x13F - 0xCC];
    u8 unk13F;          /* 0x13F */
    u8 pad140[0x54A - 0x140];
    u16 unk54A;         /* 0x54A */
    u8 pad54C[0xBA5 - 0x54C];
    u8 unkBA5;          /* 0xBA5 */
    u8 padBA6[0xBD4 - 0xBA6];
    f32 targetDist;     /* 0xBD4 */
    s16 targetAngle;    /* 0xBD8 */
    u8 padBDA[0xC36 - 0xBDA];
    s8 unkC36;          /* 0xC36 */
    u8 padC37[0xC82 - 0xC37];
    u8 unkC82;          /* 0xC82 */
    u8 padC83[0xC94 - 0xC83];
    s32 flags;          /* 0xC94 */
} VariantFActor;

extern void (*D_006D80E0[])(VariantFActor *);
s16 Thing_GetTargetAngle(VariantFActor *a, void *target);
f32 Thing_UpdateTargetDistance(VariantFActor *a, void *target);
s32 apply_variant_f_damage_and_choose_terminal_state_candidate(struct VarFDamage *a);
void func_005B7E40(VariantFActor *a);
void adjust_variant_f_surface81_height_in_scenario1c_rooms1d21_candidate(VariantFActor *a);
void hide_variant_f_actor_on_scenario1c_room21_phase6_candidate(VariantFActor *a);
void apply_variant_f_action_scaled_rotation_root_translation_candidate(VariantFActor *a);
s32 is_session_submode_1_or_2(void);
void *memset(void *p, s32 c, u32 n);

/* Per-frame update: saves the previous pose, refreshes the target distance and angle, applies damage, runs the action's handler and the root motion, then flushes the changed record. */
void tick_variant_f_actor_dispatch_and_root_motion_candidate(VariantFActor *a);
#ifdef NON_MATCHING   /* 1 word: the original sets v1 to 1 after the last call (addiu v1,zero,1); every other instruction matches */
void tick_variant_f_actor_dispatch_and_root_motion_candidate(VariantFActor *a) {
    s32 r;
    void *target;

    a->prevPos = a->pos;
    a->prevRot = a->rot;
    a->unk54A = 0x14;
    a->unkBA5 = 0;
    a->unkC82 = 0;
    a->unk32 = 0;
    a->unkC36 = 0;
    a->flags &= ~0x100;
    a->flags |= 0x201;
    target = a->target;
    if (target != NULL) {
        a->targetDist = Thing_UpdateTargetDistance(a, target);
        a->targetAngle = Thing_GetTargetAngle(a, target);
    }
    if (a->unk13F != 0) {
        r = apply_variant_f_damage_and_choose_terminal_state_candidate((struct VarFDamage *)a) & 0xFF;
        if (r != 0) {
            if (r == 1) {
                func_005B7E40(a);
            }
            conditionally_encode_actor_action_and_flush_changed_record_candidate((Thing *)a, 2);
        }
    }
    adjust_variant_f_surface81_height_in_scenario1c_rooms1d21_candidate(a);
    hide_variant_f_actor_on_scenario1c_room21_phase6_candidate(a);
    D_006D80E0[a->action](a);
    if (a->unkC82 == 0) {
        apply_variant_f_action_scaled_rotation_root_translation_candidate(a);
    } else {
        memset(a->rootMove, 0, 0xC);
    }
    conditionally_encode_actor_action_and_flush_changed_record_candidate((Thing *)a, a->unkC36);
    is_session_submode_1_or_2();
}
#endif

extern u8 D_006D5B20[];
extern u8 D_006D5A98[];
extern f32 D_006D5AB0[][3];
extern u8 D_363950[];
extern u8 D_341EB0[];
extern u8 integrate_type7_local_displacement_apply_two_contact_queries_and_throttle_sound[];
void flmatGetTrans(f32 *out, f32 *m);
void flmatSetTrans(f32 x, f32 y, f32 z, f32 *m);
void func_003404F0(f32 *out, f32 *a, f32 *b);
s16 func_3426E0(s16 id);
s32 calculate_turn16_xz_bearing_transformed(f32 *m);

/* Makes a type 7 flying effect at the position of a matrix, turned to face its bearing. */
void construct_type7_local_flight_effect_from_mapped_style_and_matrix_y_axis_bearing(void *owner, f32 *m, s32 style);
void construct_type7_local_flight_effect_from_mapped_style_and_matrix_y_axis_bearing(void *owner, f32 *m, s32 style) {
    f32 pos[3];
    f32 rot[3];
    Obj250L *p;
    u8 idx = D_006D5B20[style];
    u8 *res;
    s32 i;

    if (idx != 0xFF) {
        i = idx & 0xFF;
        res = &D_006D5A98[i];
        if ((p = create_render_work_for_resolved_resource_candidate(*res)) != NULL) {
            p->unk0 = 1;
            p->unk2 = 6;
            p->unkC = 0;
            p->unkE = 0;
            p->unk10 = 0;
            p->unk30 = 0;
            p->id = *res;
            p->unk23A = func_3426E0(p->id);
            p->unk1F4 = D_363950;
            p->kind = 7;
            p->update = integrate_type7_local_displacement_apply_two_contact_queries_and_throttle_sound;
            p->unk4 = idx;
            p->draw = D_341EB0;
            p->target = owner;
            flmatInit((f32 *)&p->unk50);
            flmatGetTrans(pos, m);
            flvecApplyMat33(rot, D_006D5AB0[i], m);
            func_003404F0(pos, pos, rot);
            func_00340210(0, 0x10000 - calculate_turn16_xz_bearing_transformed(m), 0, (f32 *)&p->unk50);
            flmatSetTrans(pos[0], pos[1], pos[2], (f32 *)&p->unk50);
            p->mtx = &p->unk50;
            p->flags = 0x8193;
            p->unk5 = 0;
        }
    }
}

/* The choice menu's work block: step (0x04), cursor (0x0C), the three confirmation flags (0x60, 0x6C, 0x70), notification id (0x64) and message base (0x68). */
typedef struct {
    u8 pad0[4];
    s8 step;            /* 0x04 */
    u8 pad5[7];
    s16 cursor;         /* 0x0C */
    u8 padE[0x60 - 0xE];
    u32 flagA;          /* 0x60 */
    u8 notice;          /* 0x64 */
    u8 pad65[3];
    s32 msg;            /* 0x68 */
    u32 flagB;          /* 0x6C */
    u32 flagC;          /* 0x70 */
} ChoiceWork;

extern Vec3 D_006D5380;
extern s32 D_003063E0[];
extern s32 D_0048C020[];
extern u8 D_0048C019[];
extern u32 D_48ADD0[];
extern u32 D_48AD90[];
extern u8 D_003AEF55[];
extern s16 D_003AEF56[];
extern u8 D_3AEF84[];
extern u8 D_4778A4[];
s32 test_selected_player_BA0_mask20000(Vec3 *p);
void DemoCameraRequest(s32 id, s32 bank);
void EvFlag_PutAsOurs(s32 id, s32 on);
void patch_selected_color_markup(s32 msg, s16 cursor, s32 a);
void display_indexed_task_message_without_extra_parameter_candidate(s32 msg, u16 color);
void publish_selected_notification_ID_duration_and_active_record_candidate(u8 n, u16 v);
void request_mode0_spk_text_with_explicit_lifetime_priority_one(s32 a, s32 d);
void request_bank2_sound_remapped(Vec3 *pos, s32 a);

/* Three-choice menu tick: step 0 opens it, step 1 moves the cursor and confirms or cancels, step 2 picks the reply by the choice and the flags set, then step 3 closes it. */
void tick_work_three_choice_flag_dependent_confirmation_and_spatial_sound_candidate(ChoiceWork *w);
#ifdef NON_MATCHING   /* 4 extra instructions and different registers: the work pointer lands in s1 instead of s3, the step-3 store of the first check keeps a second 'li v1,3', and the flag-reply branches in step 2 are laid out differently */
void tick_work_three_choice_flag_dependent_confirmation_and_spatial_sound_candidate(ChoiceWork *w) {
    Vec3 pos;
    s32 reply;
    u32 a;
    u32 b;
    u32 c;

    pos = D_006D5380;
    if (test_selected_player_BA0_mask20000(&D_006D5380) != 0) {
        w->step = 3;
    } else {
        D_0048C019[0] = 3;
    }
    switch (w->step) {
    case 0:
        w->step++;
        publish_actor_pending_interaction_code_candidate(&D_00476DD0[D_0048BF7D[0]], 5);
        D_4778A4[D_0048BF7D[0] * 0x10E0] = 2;
        publish_selected_notification_ID_duration_and_active_record_candidate(w->notice, 0xFFFF);
        w->cursor = 2;
        patch_selected_color_markup(w->msg, w->cursor, 3);
        display_indexed_task_message_without_extra_parameter_candidate(w->msg, 1);
        return;
    case 1:
        if (D_003063E0[0] & 0xC) {
            DemoCameraRequest(0xB, 0);
            if (D_003063E0[0] & 4) {
                w->cursor = w->cursor == 0 ? 2 : w->cursor - 1;
            } else {
                w->cursor = w->cursor == 2 ? 0 : w->cursor + 1;
            }
        } else if (D_0048C020[0] & 0x20) {
            DemoCameraRequest(0xC, 0);
            if (w->cursor == 2) {
                w->step = 3;
            } else {
                w->step = 2;
            }
        } else if (D_0048C020[0] & 0x10) {
            w->step = 3;
        }
        patch_selected_color_markup(w->msg, w->cursor, 3);
        display_indexed_task_message_without_extra_parameter_candidate(w->msg, 1);
        return;
    case 2:
        reply = 0;
        a = D_48ADD0[w->flagA >> 5] & (1 << (w->flagA & 0x1F));
        b = D_48AC10[w->flagB >> 5] & (1 << (w->flagB & 0x1F));
        c = D_48AC10[(w->flagB + 1) >> 5] & (1 << ((w->flagB + 1) & 0x1F));
        if (w->cursor == 0) {
            if (a != 0) {
                reply = 1;
            } else if (c != 0) {
                reply = 2;
            } else if (b == 0) {
                reply = 3;
                request_bank2_sound_remapped(&pos, 0x7D);
            } else {
                EvFlag_PutAsOurs(w->flagA, 1);
            }
        }
        if (w->cursor == 1) {
            if (a != 0) {
                reply = 1;
                if ((D_48AD90[w->flagC >> 5] & (1 << (w->flagC & 0x1F))) == 0) {
                    reply = 2;
                    if (c == 0) {
                        reply = 3;
                        request_bank2_sound_remapped(&pos, 0x7D);
                        EvFlag_PutAsOurs(w->flagC, 1);
                    }
                }
            } else {
                reply = 2;
                if (c == 0) {
                    reply = 3;
                    request_bank2_sound_remapped(&pos, 0x7D);
                }
            }
        }
        if (reply != 0) {
            request_mode0_spk_text_with_explicit_lifetime_priority_one((w->msg + reply) & 0xFFFF, 0x3C);
        }
    case 3:
        if (w->notice != 0xFF) {
            if (D_003AEF55[0] == w->notice) {
                D_003AEF56[0] = 0;
                D_3AEF84[D_003AEF55[0] * 0x198] = 0;
            }
        }
        publish_actor_pending_interaction_code_candidate(&D_00476DD0[D_0048BF7D[0]], 0);
        Job_Clear(w);
        return;
    }
}
#endif
typedef struct {
    u8 *obj;
    u8 pad[0x3C - 4];
} ItemObjRef;

extern ItemObjRef D_003967EC[];
extern u8 D_006E5940[][0x44];
extern f32 D_00239E94;
extern f32 D_00239CDC;
void flvecApplyMat33(f32 *out, f32 *v, f32 *m);
void flmatInit(f32 *m);
void flmatRotY33(f32 *m, f32 a);
void flmatRotX33(f32 *m, f32 a);
void flmatMul33_2(f32 *a, f32 *b);
void flmatCopy(f32 *dst, f32 *src);

/* Places an effect at its weapon's muzzle: the offset and matrix follow the holder's weapon. */
void func_00542290(Obj250L *p) {
    u8 *holder = p->target;
    u8 *item = D_003967EC[holder[0xC7C]].obj;
    Vec3 pos;
    f32 m[16];

    flvecApplyMat33((f32 *)&pos, (f32 *)(D_006E5940[*(u16 *)(holder + 0xCA8)] + 0x38), (f32 *)(item + 0x1C0));
    pos.x += *(f32 *)(item + 0x200);
    pos.y += *(f32 *)(item + 0x204);
    pos.z += *(f32 *)(item + 0x208);
    flmatInit(m);
    flmatRotY33(m, D_00239E94);
    flmatRotX33(m, D_00239CDC);
    flmatMul33_2(m, (f32 *)(item + 0x1C0));
    flmatCopy((f32 *)&p->unk50, m);
    *(Vec3 *)p->ofs = pos;
}
#include "item.h"
#include "model.h"
#include "motionm.h"

extern RoomObjModel D_0039A3D0;
extern void *D_006D5C30[];
ItemInfo *ItemSlot_GetInfo(u8 i);
s16 func_00342450(s16 id);

/* Points an item's thing at an item id: its update function and its bone matrices from the room's model. */
void rebind_resource_instance_content_and_indexed_blocks_candidate(ItemObj *o, u16 id) {
    s32 i;

    if (o != NULL) {
        o->id = id;
        o->update = D_006D5C30[ItemSlot_GetInfo(o->index)->unk14];
        o->model = func_00342450(id);
        if (o->model >= 0) {
            o->unk1 = 1;
            for (i = 0; i < D_0039A3D0.count[o->model]; i++) {
                o->partOn[i] = 1;
                o->parts[i] = D_0039A3D0.world[o->model][i];
            }
        } else {
            o->unk1 = 0;
        }
    }
}
extern u8 D_006D4D00[][2];
extern u8 D_006DE480[];
extern u8 D_343030[];
extern u8 tick_actor_owned_effect_channel_parent_state_latch_and_five_tick_mirror_spawn_candidate[];

/* Creates an effect owned by an actor, picked by its mode and variant, at a position and optional matrix. */
void create_actor_owned_effect_channel_from_mode_variant_pair_candidate(void *owner, f32 *m, f32 *ofs, s32 mode, u64 sel);
#ifdef NON_MATCHING   /* the 31-bit index of the 64-bit selector is spilled to the stack and the matrix-copy tail is scheduled differently (about 86 of 92 words differ, 4 extra words) */
void create_actor_owned_effect_channel_from_mode_variant_pair_candidate(void *owner, f32 *m, f32 *ofs, s32 mode, u64 sel) {
    s32 def[2];
    union { u64 v; struct { u64 idx : 31; u64 rest : 33; } b; } u;
    u64 idx;
    s32 k;
    u8 id;
    Obj250L *p;

    u.v = sel;
    idx = u.b.idx;
    k = mode + (s32)idx;
    id = D_006D4D00[k][0];
    p = create_render_work_for_resolved_resource_candidate(id);

    if (p != NULL) {
        p->kind = 9;
        p->unk5 = (sel & (s32)0x80000000) != 0;
        select_render_work_resource_variant_candidate(p, id, D_006D4D00[k][1]);
        resolve_global_scene_track_header_and_relative_group_pointer(p, def, p->unk206);
        p->update = tick_actor_owned_effect_channel_parent_state_latch_and_five_tick_mirror_spawn_candidate;
        p->unk4 = mode;
        p->draw = D_343030;
        p->unkC = idx;
        *(Vec3 *)p->ofs = *(Vec3 *)ofs;
        p->mtx = NULL;
        if (m != NULL) {
            flmatCopy((f32 *)&p->unk50, m);
            p->mtx = &p->unk50;
        }
        p->target = owner;
        p->flags = 0x1A193;
        initialize_render_work_child_matrix_records_candidate(p, def[0], def[1], D_006DE480[id]);
    }
}
#endif

typedef struct {
    u8 pad0[5];
    u8 phase;           /* 0x005 */
    u8 pad6[0x18 - 6];
    s16 rot[3];         /* 0x018 */
    u8 pad1E[2];
    f32 pos[3];         /* 0x020 */
    u8 pad2C[4];
    f32 mtx[16];        /* 0x030 */
    s32 **model[1];     /* 0x070 */
    u8 pad74[0x1150 - 0x74];
    u8 track[0x2C];     /* 0x1150 */
    u32 motion;         /* 0x117C */
    u8 pad1180[0x118C - 0x1180];
    u32 flags;          /* 0x118C */
} TimelineObj;

extern u16 D_48C074[];
void initialize_scalar_frame_record_bind(f32 frame, s32 *model, void *track, u16 id, u32 sub);
s8 tick_track_frame(f32 step, s32 *model, void *track);
void evaluate_timeline_pose_as_single_key_or_quadratic_position_and_degree_angles(TimelineObj *o);
void add_matrix_translation_xyz(f32 x, f32 y, f32 z, f32 *m);
void rebuild_node_matrices_unit_scale(s32 *model, f32 *m);

/* Starts the requested motion on its timeline, updates the pose and rebuilds the model's node matrices. */
void bind_requested_timeline_motion_update_pose_and_rebuild_model_node_tree(TimelineObj *o);
#ifdef NON_MATCHING   /* all instructions match except register choice: 10 words, the motion value, the divisor and the model pointer sit in other temporaries (t0/a2/v0 against a2/v1/v1) in the first and last blocks */
void bind_requested_timeline_motion_update_pose_and_rebuild_model_node_tree(TimelineObj *o) {
    s32 ***mp = o->model;

    if (o->flags & 1) {
        u32 m = o->motion;

        initialize_scalar_frame_record_bind(0.0f, **mp, o->track, D_48C074[(m / 100) * 200 + m % 100], m % 100);
        o->phase = 0;
    }
    o->flags ^= 2;
    evaluate_timeline_pose_as_single_key_or_quadratic_position_and_degree_angles(o);
    flmatInit(o->mtx);
    func_00340210(o->rot[0], o->rot[1], o->rot[2], o->mtx);
    add_matrix_translation_xyz(o->pos[0], o->pos[1], o->pos[2], o->mtx);
    if (o->flags & 4) {
        o->flags ^= 4;
    }
    switch (o->phase) {
    case 0:
        if (o->flags & 1) {
            o->flags ^= 1;
            o->phase = 1;
        }
        break;
    case 1:
        if (tick_track_frame(0.5f, **mp, o->track) == 1) {
            o->phase = 0;
        }
        break;
    }
    rebuild_node_matrices_unit_scale(**mp, o->mtx);
}
#endif

/* One child task of the curve controller: the model slot it drives (0x06), its stage (0x08) and its delay (0x12). */
typedef struct {
    u8 pad0[6];
    s8 slot;            /* 0x06 */
    u8 pad7;
    s8 stage;           /* 0x08 */
    u8 pad9[9];
    s16 delay;          /* 0x12 */
} CurveChild;

/* The controller's work block: flag id, first slot id, render-mask index, cancel bit, children and counts. */
typedef struct {
    u8 pad0[4];
    s32 flagId;         /* 0x04 */
    s32 baseSlot;       /* 0x08 */
    s32 maskIndex;      /* 0x0C */
    u32 cancelBit;      /* 0x10 */
    CurveChild *child[2]; /* 0x14 */
    u8 count;           /* 0x1C */
    u8 done;            /* 0x1D */
} CurveState;

/* The controller: its step (0x04), a countdown (0x09) and the work block at 0x60. */
typedef struct {
    u8 pad0[3];
    s8 mode;            /* 0x03 */
    s8 step;            /* 0x04 */
    u8 pad5[4];
    s8 timer;           /* 0x09 */
    u8 padA[0x60 - 0xA];
    CurveState s;       /* 0x60 */
    u8 pad80[0x100 - 0x80];
    u8 player;          /* 0x100 */
} CurveCtl;

extern u8 D_0030659C[];
extern u32 D_48AC10[];
void task_bind_scene_matrix_run_two_horizontal_curves_and_notify_parent_candidate(void *t);
void *create_callback_task(void *owner, void *fn);
s32 resolve_resource_byte_id_table32(u8 id);
void PlayerFlag_Put(s32 id, s32 on, u8 player);
void set_indexed_upper_scene_render_mask_bit_candidate(s32 index);
void clear_indexed_upper_scene_render_mask_bit_candidate(s32 index);

/* Runs the two scene-curve child tasks: starts them, shows the proxy while they finish, and releases them when cancelled. */
void coordinate_two_scene_curve_children_proxy_visibility_completion_counts_and_cancel_flag_candidate(CurveCtl *c) {
    s16 i;
    s16 delay;
    CurveChild *k;
    CurveState *s = &c->s;

    switch (c->step) {
    case 0:
        c->step = 1;
        s->count = 0;
        s->done = 0;
        delay = D_0030659C[0] != 0 ? 0x78 : 0xF0;
        for (i = 0; i < 2; i++) {
            if ((k = create_callback_task(c, task_bind_scene_matrix_run_two_horizontal_curves_and_notify_parent_candidate)) != NULL) {
                k->slot = resolve_resource_byte_id_table32((s->baseSlot + i) & 0xFF);
                k->delay = delay;
                s->child[i] = k;
                s->count++;
            } else {
                s->child[i] = NULL;
            }
        }
        PlayerFlag_Put(s->flagId, 1, c->player);
        c->mode = 6;
        return;
    case 1:
        if (s->done == s->count) {
            c->step = 2;
            set_indexed_upper_scene_render_mask_bit_candidate(s->maskIndex);
            for (i = 0; i < 2; i++) {
                if (s->child[i] == NULL) {
                    s->done++;
                }
            }
        }
        break;
    case 2:
        if (s->done == s->count * 2) {
            c->step = 3;
            clear_indexed_upper_scene_render_mask_bit_candidate(s->maskIndex);
            for (i = 0; i < 2; i++) {
                if (s->child[i] == NULL) {
                    s->done++;
                }
            }
        }
        break;
    case 3:
        if (s->done >= s->count * 3) {
            c->step = 4;
            c->timer = D_0030659C[0] != 0 ? 0x258 : 0x4B0;
        }
        break;
    case 4:
        if (c->timer == 0) {
            c->step = 5;
        }
        c->timer--;
        break;
    case 5:
        PlayerFlag_Put(s->flagId, 0, c->player);
        Job_Clear(c);
        return;
    case 6:
        clear_indexed_upper_scene_render_mask_bit_candidate(s->maskIndex);
        PlayerFlag_Put(s->flagId, 0, c->player);
        Job_Clear(c);
        return;
    }
    if (D_48AC10[s->cancelBit >> 5] & (1 << (s->cancelBit & 0x1F))) {
        clear_indexed_upper_scene_render_mask_bit_candidate(s->maskIndex);
        PlayerFlag_Put(s->flagId, 0, c->player);
        for (i = 0; i < 2; i++) {
            if (s->child[i] != NULL) {
                s->child[i]->stage = 0x63;
                s->child[i] = NULL;
            }
        }
        Job_Clear(c);
    }
}

typedef struct {
    u16 room;           /* 0x00 */
    u8 proxyId;         /* 0x02 */
    u8 pad3[3];
} RoomProxyEntry;

typedef struct {
    u8 pad0[0x38];
    Vec3 pos;           /* 0x38 */
    u8 pad44[0xABC - 0x44];
    f32 retX;           /* 0xABC */
    f32 retY;           /* 0xAC0 */
    f32 retZ;           /* 0xAC4 */
    s32 retYaw;         /* 0xAC8 */
    f32 retScale;       /* 0xACC */
    u8 padAD0[0xAEA - 0xAD0];
    s16 unkAEA;         /* 0xAEA */
    u8 padAEC[0xBA0 - 0xAEC];
    s32 flagsBA0;       /* 0xBA0 */
    s32 flagsBA4;       /* 0xBA4 */
    u8 padBA8[0x10E0 - 0xBA8];
} ProxyChar;

typedef struct {
    u8 pad0[0x5C];
    f32 x;              /* 0x5C */
    f32 y;              /* 0x60 */
    f32 z;              /* 0x64 */
    s32 yaw;            /* 0x68 */
    u8 pad6C[4];
    s32 scale;          /* 0x70 */
} ProxyZone;

typedef struct {
    u8 pad0[4];
    s8 step;            /* 0x04 */
    u8 pad5[7];
    s16 index;          /* 0x0C */
} ProxyTick;

extern RoomProxyEntry D_006D5390[];
extern u16 D_003065AC[];
s32 Zone_Contains(void *zone, f32 *pos);
ProxyZone *find_linked_interaction_proxy_kind_one_by_id_candidate(u8 id);
void func_00829640(f32 *out, void *ch);
void set_actor_xyz_and_clear_delta(void *ch, f32 *pos);
void tick_alternate_work_six_room_proxy_return_pose_and_actor_completion_candidate(ProxyTick *w);
#ifdef NON_MATCHING   /* 5 words: the three float loads of the proxy position (0x5C/0x60/0x64) are issued in an order and registers that differ, then the three stores follow */
void tick_alternate_work_six_room_proxy_return_pose_and_actor_completion_candidate(ProxyTick *w) {
    ProxyChar *ch = &D_00476DD0[D_0048BF7D[0]];
    s32 i;
    ProxyZone *z;
    f32 pos[3];

    if (ch->flagsBA0 & 0x20000) {
        w->step = 2;
    }
    ch->flagsBA4 |= 0x04000000;
    switch (w->step) {
    case 0:
        for (i = 0; i < 6; i++) {
            if (D_003065AC[0] == D_006D5390[i].room) {
                break;
            }
        }
        w->step = 1;
        w->index = i;
        z = find_linked_interaction_proxy_kind_one_by_id_candidate(D_006D5390[w->index].proxyId);
        ch->unkAEA = 60;
        ch->retYaw = z->yaw;
        ch->retX = z->x;
        ch->retY = z->y;
        ch->retZ = z->z;
        ch->retScale = (f32)(u32)z->scale;
        ch->unkAEA = 0;
        publish_actor_pending_interaction_code_candidate(ch, 0x1D);
        break;
    case 1:
        if (Zone_Contains(find_linked_interaction_proxy_kind_one_by_id_candidate(D_006D5390[w->index].proxyId), &ch->pos.x) != 0) {
            func_00829640(pos, ch);
            publish_actor_pending_interaction_code_candidate(ch, 0x27);
            set_actor_xyz_and_clear_delta(ch, pos);
            w->step = 2;
    case 2:
            Job_Clear(w);
        }
        break;
    }
}
#endif

typedef struct PickPlayer {
    s8 active;
    s8 visible;
    u8 pad2[0x24 - 2];
    struct PickPlayer *target;
    u8 pad28[0x38 - 0x28];
    f32 pos[3];
    u8 pad44[0x1E2 - 0x44];
    u16 room;
    u8 pad1E4[0xBA0 - 0x1E4];
    s32 status;
    u8 padBA4[0xBF8 - 0xBA4];
    s16 aimWeight[10];
    u8 padC0C[0xC25 - 0xC0C];
    s8 unkC25;
    s8 unkC26;
    u8 padC27[0x10E0 - 0xC27];
} PickPlayer;

extern s8 D_0023BE14;
s32 Char_IsOutOfGame(PickPlayer *p, s32 a);
f32 flvecCalcDistance(const f32 *a, const f32 *b);
/* Picks the nearest visible player in the same room whose status has bit 2 as the aim target and returns 1, or 0 if none. */
u8 select_nearest_same_room_flagged_actor_priority_target_candidate(PickPlayer *t) {
    u8 found = 0;
    s8 i;
    s8 best = -1;
    f32 bestDist = 10000;
    PickPlayer *p = (PickPlayer *)D_00476DD0;

    for (i = 0; i < D_0023BE14; i++, p++) {
        if (p->active != 0 && p->visible != 0 && Char_IsOutOfGame(p, 0) == 0 && p->room == t->room && (p->status & 2)) {
            f32 d = flvecCalcDistance(t->pos, p->pos);
            if (d < bestDist) {
                bestDist = d;
                best = i;
            }
        }
    }
    if (best >= 0) {
        t->target = &((PickPlayer *)D_00476DD0)[best];
        t->unkC25 = 0;
        t->unkC26 = best;
        t->aimWeight[best] = 0x1FFF;
        found = 1;
    }
    return found;
}

extern Vec3 D_006D7D98;
extern f32 D_00239CCC;
void func_00340310(s32 x, s32 y, s32 z, f32 *m);
void update_sampled_effect_fade_out(void *e);
void *create_child_render_work_with_default_callback_tail_adapter_candidate(void *m, Vec3 *ofs, s32 mask, s16 id, s32 variant, s32 flags);
/* Spawns two effects at a rotated offset and a third one on the floor beneath it, with an optional sound. */
void spawn_yaw_pair_and_surface_adjusted_effect3e_candidate(Vec3 *pos, s32 yaw, s32 arg) {
    Mat44 m;
    Vec3 ofs;
    u8 kind;
    Obj250L *fx;

    ofs = D_006D7D98;
    flmatInit((f32 *)&m);
    func_00340310(0, (s16)yaw, 0, (f32 *)&m);
    create_child_render_work_with_default_callback_tail_adapter_candidate(&m, pos, -1, 0x3C, 0, 0x1A193);
    create_child_render_work_with_default_callback_tail_adapter_candidate(&m, pos, -1, 0x3D, 0, 0x1A193);
    flvecApplyMat33_2((f32 *)&ofs, (f32 *)&m);
    ofs.x += pos->x;
    ofs.y = pos->y;
    ofs.z += pos->z;
    ofs.y = 1.0f + Coll_GetFloorHeight((f32 *)&ofs, &kind, 0xFF);
    fx = create_child_render_work_and_optional_parent_matrix_candidate(&m, (f32 *)&ofs, -1, 0x3E, 0, 0x1A193, update_sampled_effect_fade_out);
    if (fx != NULL) {
        fx->unkC = 10;
        fx->unk12 = 0x384;
        fx->unkF0 = D_00239CCC;
    }
    if (arg != -1)
        request_bank2_sound_remapped((Vec3 *)pos, arg);
}

typedef struct {
    u8 pad0[0xBA5];
    s8 unkBA5;
    u8 padBA6[0xBB5 - 0xBA6];
    u8 slot;
    u8 padBB6[0xC2B - 0xBB6];
    s8 unkC2B;
    u8 padC2C[2];
    s16 unkC2E;
    u8 padC30[0xCCC - 0xC30];
    u8 color[3];
} HiddenRestoreView;

typedef struct {
    u8 unk0;
    u8 unk1;
    u16 yaw;
    s32 pos[3];
} SpawnRecord;

extern u8 D_0071A000[][0x60];
f32 read_category_resource_float_at_bba_index(DrawObjFull *o);
SpawnRecord *lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(u16 a, u16 b, u16 slot);
/* Keeps the actor hidden and restores its health; after its countdown it moves to the room's spawn point (or 400 units above its floor) and re-enters its action. */
void variant_f_hidden_restore_and_delayed_room_spawn_reposition_candidate(DrawObjFull *o) {
    HiddenRestoreView *v = (HiddenRestoreView *)o;
    SpawnRecord *record;
    f32 f;

    o->unk54A |= 1;
    v->unkBA5 = 1;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->visible = 0;
        v->color[0] = v->color[1] = v->color[2] = 0xFF;
        o->unk544 = o->unk546;
        f = read_category_resource_float_at_bba_index(o);
        o->unkB4[2] = f;
        o->unkB4[1] = f;
        o->unkB4[0] = f;
        v->unkC2E = 0;
        D_0071A000[o->unkB98][0x75] = 0;
        break;
    case 1:
        if (--o->unkE < 0) {
            record = lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(D_003065AC[0], D_003065AC[1], v->slot);
            if (record != NULL) {
                o->unk38[0] = record->pos[0];
                o->unk38[1] = record->pos[1];
                o->unk38[2] = record->pos[2];
                o->unk92 = record->yaw;
            } else {
                o->unk38[1] = 400.0f + o->unk170;
            }
            v->unkC2B = 0xA;
            D_0071A000[o->unkB98][0x5A] = 0xA;
            conditionally_encode_actor_action_and_flush_changed_record_candidate((Thing *)o, 0x32);
            set_variant_f_action_state_and_initialize_counters_candidate((Thing *)o, 5, 9);
        }
        break;
    }
}

typedef struct {
    u8 pad0[0x12];
    s16 total;          /* 0x012 */
    u8 pad14[0xBE8 - 0x14];
    u8 unkBE8;
} FadeView;

extern u8 D_0023BF7C;
void spawn_linked_effects_72_73_74(DrawObjFull *o);
/* Fades the actor out over a counted delay (opacity and vertical scale shrink with the frames left), then ends the fade and enters its next action. */
void variant_f_counted_opacity_vertical_scale_fade_candidate(DrawObjFull *o) {
    HiddenRestoreView *v = (HiddenRestoreView *)o;
    FadeView *w = (FadeView *)o;
    f32 f;
    s32 n;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        v->color[0] = v->color[1] = v->color[2] = 0xFF;
        f = read_category_resource_float_at_bba_index(o);
        o->unkB4[2] = f;
        o->unkB4[1] = f;
        o->unkB4[0] = f;
        o->unkE = w->total = 0x3C / D_0023BF7C;
        o->unk544 = 0;
        if (w->unkBE8 == 2) {
            spawn_linked_effects_72_73_74(o);
            request_spatial_actor_sound_bank12((Thing *)o, 0xC, 0);
        }
        break;
    case 1:
        if (--o->unkE <= 0) {
            v->unkC2B = 9;
            D_0071A000[o->unkB98][0x5A] = 9;
            conditionally_encode_actor_action_and_flush_changed_record_candidate((Thing *)o, 0x32);
            set_variant_f_action_state_and_initialize_counters_candidate((Thing *)o, 5, 8);
        } else {
            n = o->unkE * 0xFF / w->total;
            v->color[0] = v->color[1] = v->color[2] = n;
            o->unkB4[1] = (f32)o->unkE / (f32)w->total;
        }
        break;
    }
    tick_actor_animation_tracks_candidate((Thing *)o, 0.0f);
}

typedef struct VarFDamage {
    u8 pad0[8];
    u8 state;           /* 0x008 */
    u8 step;            /* 0x009 */
    u8 sub[2];          /* 0x00A */
    u8 pad0C[0x115 - 0xC];
    u8 flags;           /* 0x115 */
    u8 pad116[0x11C - 0x116];
    void *held;         /* 0x11C */
    u8 pad120[0x138 - 0x120];
    s32 hp;             /* 0x138 */
    u8 pad13C[0x140 - 0x13C];
    u8 sex;             /* 0x140 */
    u8 variant;         /* 0x141 */
    u8 pad142[0xB98 - 0x142];
    u8 character;       /* 0xB98 */
    u8 padB99[0xBE8 - 0xB99];
    u8 savedState;      /* 0xBE8 */
    u8 savedStep;       /* 0xBE9 */
} VarFDamage;

extern void (*D_006F74F0[])(VarFDamage *, s32);

void *Thing_GetHeldObject();
s64 apply_actor_damage_and_classify_authorized_death_or_accumulated_response_candidate(void *o, void *src, s32 dmg);
s32 apply_variant_f_damage_and_choose_terminal_state_candidate(struct VarFDamage *o) {
    void *held = Thing_GetHeldObject();

    o->held = held;
    if (o->hp <= 0) {
        return 0;
    }
    D_006F74F0[o->variant](o, 0x37);
    request_spatial_actor_sound_bank12((Thing *)o, 6, 0);
    if (o->hp > 0) {
        clear_class_zero_actor_d2c_word_candidate(held);
    }
    if ((s8)apply_actor_damage_and_classify_authorized_death_or_accumulated_response_candidate(o, held, 0x3E8) == 1) {
        D_0071A000[o->character][0x75] = 1;
    } else {
        return 0;
    }
    o->savedState = o->state;
    o->savedStep = o->step;
    if (o->state == 2) {
        o->flags |= 1;
        o->state = 4;
        o->step = 2;
    } else if (o->state == 4) {
        return 0;
    } else if (o->state == 5 && o->step == 4) {
        o->state = 4;
        o->step = 4;
    } else {
        o->state = 4;
        if (o->sex == 2) {
            o->step = 0;
        } else {
            o->step = 1;
        }
    }
    o->sub[0] = 0;
    o->sub[1] = 0;
    return 1;
}

typedef struct {
    u8 pad0[0x1E2];
    u16 room;           /* 0x1E2 */
    u8 pad1E4[0xC37 - 0x1E4];
    u8 burstFlags;      /* 0xC37 */
    u8 padC38[0xD33 - 0xC38];
    s8 flagD33;         /* 0xD33 */
} BurstOwner;

/* Runs an effect's owner-driven bursts: a single burst every 15 to 30 frames, and six or ten joint bursts each frame; ends the effect when the owner is gone or in another room. */
void tick_owner_effect_flags_for_periodic_single_and_six_or_ten_joint_bursts_candidate(Obj250L *p) {
    BurstOwner *o = p->target;
    s32 i;
    s32 left;

    if (o == NULL || D_003065AC[0] != o->room) {
        if (o != NULL) {
            o->flagD33 = 0;
        }
        release_render_work_child_matrix_records_candidate(p);
        func_00620530(p);
        return;
    }
    if (o->burstFlags & 1) {
        left = p->unkC - 1;
        p->unkC = left;
        if ((s16)left < 0) {
            spawn_random_policy_joint_particle_with_mode_delay_and_parent_floor_candidate((DrawObjFull *)o, 0, 0);
            p->unkC = (func_001ADEF0(1) & 0xF) + 0xF;
        }
    }
    if (o->burstFlags & 2) {
        for (i = 0; i < 6; i++) {
            spawn_random_policy_joint_particle_with_mode_delay_and_parent_floor_candidate((DrawObjFull *)o, 1, i);
        }
    } else if (o->burstFlags & 4) {
        for (i = 0; i < 6; i++) {
            spawn_random_policy_joint_particle_with_mode_delay_and_parent_floor_candidate((DrawObjFull *)o, 1, i | 0x80);
        }
    }
    if (o->burstFlags & 8) {
        for (i = 0; i < 10; i++) {
            spawn_random_policy_joint_particle_with_mode_delay_and_parent_floor_candidate((DrawObjFull *)o, 2, i);
        }
    } else if (o->burstFlags & 0x10) {
        for (i = 0; i < 10; i++) {
            spawn_random_policy_joint_particle_with_mode_delay_and_parent_floor_candidate((DrawObjFull *)o, 2, i | 0x80);
        }
    }
}
