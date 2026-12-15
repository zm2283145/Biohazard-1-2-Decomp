/* FILE 1 ONLY | game > not sorted yet > not_sorted_yet_27_f1.c */
/* GAME.BIN: File 1's seven copies of one function: each runs release_render_work_child_matrix_records_candidate
   (effects.c)
   and then func_00620530 (pools.c) on the object given, the shape of a matched decomp.me scratch
   (decomp.me/scratch/27Fn0). */

#include "common.h"
#include "object.h"
#include "scene.h"
#include "thing.h"
#include "effect.h"
#include "vu0.h"

typedef struct Obj250L Obj250L;
#include "effect.h"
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

void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
void build_render_work_matrix_from_short_angles_and_position_candidate(SpinFx *e);
u16 random_number(s32 n);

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

#include "game.h"
#include "item.h"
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

extern u8 D_0048BF7D[];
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
u16 random_number(s32 n);
Obj250L *create_child_render_work_and_optional_parent_matrix_candidate(void *m, f32 *ofs, s32 mask, s32 id, s32 variant, s32 flags, void *update);
void func_00542D00(void);

/* Starts a particle at an object's joint, coloured by a random pick from a table. */
Obj250L *spawn_random_policy_joint_particle_with_mode_delay_and_parent_floor_candidate(DrawObjFull *parent, s32 kind, u8 flags) {
    f32 ofs[3] = {0.0f, 0.0f, 0.0f};
    Obj250L *fx;
    u8 colour;
    s32 i = kind & 0xFF;

    colour = D_006D4F00[i][random_number(1) & 0xF];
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
        fx->unkC = D_0023A790[i] + (random_number(1) & 0xF);
        fx->target = parent;
        fx->owner = parent;
        fx->unk9C = random_number(1);
    }
    return fx;
}
Obj250L *create_render_work_for_resolved_resource_candidate(s32 id);
void select_render_work_resource_variant_candidate(Obj250L *p, u16 id, s16 variant);
void resolve_global_scene_track_header_and_relative_group_pointer(Obj250L *p, void **out, u16 n);
void initialize_render_work_child_matrix_records_candidate(Obj250L *p, void *def, void *parts, s32 mask);

extern u8 D_006D5B20[];
extern u8 D_006D5A98[];
extern f32 D_006D5AB0[][3];
extern u8 D_363950[];
extern u8 D_341EB0[];
extern u8 integrate_type7_local_displacement_apply_two_contact_queries_and_throttle_sound[];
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
            flmatSetTrans((f32 *)&p->unk50, pos[0], pos[1], pos[2]);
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
    s32 notice;         /* 0x64 */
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
extern u32 D_48AC10[];
#ifdef NON_MATCHING   /* 4 extra words: delay slot copies left on the fall-through, and the work pointer is in s1, not s3 */

void tick_work_three_choice_flag_dependent_confirmation_and_spatial_sound_candidate(ChoiceWork *w) {
    s32 reply;
    u32 c;
    Vec3 pos;
    u32 a;
    u32 b;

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
            if (a == 0) {
                if (c == 0) {
                    if (b == 0) {
                        reply = 3;
                        request_bank2_sound_remapped(&pos, 0x7D);
                    } else {
                        EvFlag_PutAsOurs(w->flagA, 1);
                    }
                } else {
                    reply = 2;
                }
            } else {
                reply = 1;
            }
        }
        if (w->cursor == 1) {
            if (a == 0) {
                reply = 2;
                if (c == 0) {
                    reply = 3;
                    request_bank2_sound_remapped(&pos, 0x7D);
                }
            } else {
                reply = 1;
                if ((D_48AD90[w->flagC >> 5] & (1 << (w->flagC & 0x1F))) == 0) {
                    reply = 2;
                    if (c == 0) {
                        reply = 3;
                        request_bank2_sound_remapped(&pos, 0x7D);
                        EvFlag_PutAsOurs(w->flagC, 1);
                    }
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
extern u8 D_006D4D00[];           /* pairs: resource id, variant */
extern u8 D_006DE480[];
extern u8 D_343030[];
extern u8 tick_actor_owned_effect_channel_parent_state_latch_and_five_tick_mirror_spawn_candidate[];

/* Creates an effect owned by an actor, picked by its mode and variant, at a position and optional matrix. */
void create_actor_owned_effect_channel_from_mode_variant_pair_candidate(void *owner, f32 *m, f32 *ofs, s32 mode, u32 sel) {
    Obj250L *p;
    s32 id;
    s32 k;
    u32 idx;
    void *second;
    void *first;
    void *def[2];

    idx = sel & 0x7FFFFFFF;
    k = (mode + idx) * 2;
    id = D_006D4D00[k];
    if ((p = create_render_work_for_resolved_resource_candidate(id)) != NULL) {
        p->kind = 9;
        p->unk5 = (sel & 0x80000000) != 0;
        select_render_work_resource_variant_candidate(p, id, D_006D4D00[k + 1]);
        resolve_global_scene_track_header_and_relative_group_pointer(p, def, p->unk206);
        first = def[0];
        second = def[1];
        p->update = tick_actor_owned_effect_channel_parent_state_latch_and_five_tick_mirror_spawn_candidate;
        p->unk4 = mode;
        p->draw = D_343030;
        p->unkC = idx;
        p->ofs[0] = ofs[0];
        p->ofs[1] = ofs[1];
        p->ofs[2] = ofs[2];
        p->mtx = NULL;
        if (m != NULL) {
            flmatCopy((f32 *)&p->unk50, m);
            p->mtx = &p->unk50;
        }
        p->target = owner;
        p->flags = 0x1A193;
        initialize_render_work_child_matrix_records_candidate(p, first, second, D_006DE480[id]);
    }
}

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
    Vec3 retPos;        /* 0xABC */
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
    Vec3 pos;           /* 0x5C */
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
/* Runs a room's transfer spot: records the return pose, then moves the player once they stand in the zone. */
void tick_alternate_work_six_room_proxy_return_pose_and_actor_completion_candidate(ProxyTick *w);
void tick_alternate_work_six_room_proxy_return_pose_and_actor_completion_candidate(ProxyTick *w) {
    ProxyChar *ch = (ProxyChar *)&D_00476DD0[D_0048BF7D[0]];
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
        ch->retPos = z->pos;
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
            p->unkC = (random_number(1) & 0xF) + 0xF;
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
