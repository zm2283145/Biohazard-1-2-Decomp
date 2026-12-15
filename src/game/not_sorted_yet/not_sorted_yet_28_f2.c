/* FILE 2 ONLY | game > not sorted yet > not_sorted_yet_28_f2.c */
/* Not sorted yet. */

#include "common.h"
#include "object.h"
#include "model.h"
#include "effect.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"
#include "options.h"
#include "job.h"
#include "actor_f2.h"
#include "motion.h"
#include "motionm.h"
#include "talkcond.h"
#include "zone.h"
#include "vu0.h"
#include "task.h"
#include "ver.h"
#include "actord.h"
#include "enemy.h"
#include "gamecond.h"

void func_003404F0(f32 *out, f32 *a, f32 *b);

/* A thing that moves by a velocity and an acceleration and spins. */
typedef struct {
    u8 pad0[8];
    u8 act[4];          /* 0x08 */
    s16 unkC;           /* 0x0C */
    s16 timer;          /* 0x0E */
    u8 pad10[0x38 - 0x10];
    f32 pos[3];         /* 0x38 */
    u8 pad44[0x90 - 0x44];
    s16 rot[3];         /* 0x90 */
    u8 pad96[2];
    s16 rotVel[3];      /* 0x98 */
    u8 pad9E[0xCC - 0x9E];
    f32 accel[3];       /* 0xCC */
    u8 padD8[0xD18 - 0xD8];
    f32 velocity[3];    /* 0xD18 */
} TurnView;

void func_005B8020(TurnView *t);
void func_005B9AF0(TurnView *t, s32 act, s32 step);
s8 tick_actor_animation_tracks_candidate(TurnView *t, f32 speed);
void func_005B9FC0(TurnView *t, s32 a, f32 b);
void activate_actor_animation_track_banks(TurnView *t);
void func_005BA1A0(f32 *v, f32 a, f32 b, f32 c);
extern f32 D_00239D7C;

f32 Thing_UpdateTargetDistance(Thing *t, void *target);
s16 Thing_GetTargetAngle(Thing *t, void *target);
extern void (*D_00715C60[])(Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);

extern u8 D_0023BF7C;

void func_00551560(Thing *t);
void func_00551360(Thing *t);
s32 get_first_room_owner(u16 room);

Obj250L *create_child_render_work_and_optional_parent_matrix_candidate(Mat44 *m, f32 *ofs, s32 mask, s32 id,
    s32 variant, s32 flags, void *update);
Obj250L *func_005B2910(s32 id, Mat44 *m, f32 *ofs, s16 life);
void set_render_work_and_children_three_float_parameter_override_candidate(Obj250L *fx, f32 a, f32 b, f32 c);

extern u32 D_00718828[];
void func_00590010(Job *j, Thing *t);

/* A task that plays a sound once triggered, with an event flag bit that ends it. */
typedef struct {
    s8 active;          /* 0x000 */
    s8 visible;         /* 0x001 */
    u8 pad2[6];
    u8 state;           /* 0x008 */
    u8 pad9[3];
    s16 flag;           /* 0x00C: the event flag bit that ends it */
    s16 wait;           /* 0x00E */
    u8 pad10[0x38 - 0x10];
    f32 pos[3];         /* 0x038 */
    u8 pad44[0x115 - 0x44];
    u8 flags;           /* 0x115 */
    u8 trigger;         /* 0x116 */
} FlagSoundFx;

extern u32 D_0048AD90[];
void clear_pose_work_active_and_render_flags_then_return_pool_record(void *w);

Obj250L *create_child_render_work_with_default_callback_tail_adapter_candidate(Mat44 *m, f32 *ofs, s32 mask, s32 id,
    s32 variant, s32 flags);
Obj250L *create_render_work_for_resolved_resource_candidate(s32 id);
void update_sampled_effect(Obj250L *e);
void func_00563A60(Obj250L *e);
void func_00341EB0(void *e);
extern u8 D_0071F5AD[];
extern u8 D_0071F5C7[];
extern u8 D_0071F5D2[];

/* A task that falls to the floor. */
typedef struct {
    s8 active;          /* 0x000 */
    s8 visible;         /* 0x001 */
    u8 pad2[6];
    u8 state;           /* 0x008 */
    u8 pad9[0x28 - 9];
    Thing *owner;       /* 0x028 */
    u8 pad2C[0x38 - 0x2C];
    f32 pos[3];         /* 0x038 */
    u8 pad44[0x115 - 0x44];
    u8 flags;           /* 0x115 */
    u8 pad116[0x170 - 0x116];
    f32 floor;          /* 0x170 */
} FallTask;

void func_005B3640(FallTask *t);
void request_spatial_actor_sound_bank12(Thing *t, s32 id, s32 a);
void Job_Clear(Job *job);
void func_0059D490(void *o, u8 model);
void func_005A7D80(void *task);
s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(Thing *t);
void update_effect_with_random_yaw(Obj250L *e);

/* A callback task that follows an owner thing. */
typedef struct {
    u8 pad0[8];
    u8 state;           /* 0x08 */
    u8 pad9[0x28 - 9];
    Thing *owner;       /* 0x28 */
} OwnerTask;

extern s8 D_3134E4[];
extern u8 D_003AEF75[];

/* A task that plays a sound when triggered. */
typedef struct {
    s8 active;          /* 0x000 */
    s8 visible;         /* 0x001 */
    u8 pad2[6];
    u8 state;           /* 0x008 */
    u8 pad9[3];
    s16 timer;          /* 0x00C */
    u8 padE[0x38 - 0xE];
    f32 pos[3];         /* 0x038 */
    u8 pad44[0x115 - 0x44];
    u8 flags;           /* 0x115 */
    u8 trigger;         /* 0x116 */
} SoundFx;

void finish_pose_request_clear_two_session_flags_and_recycle_candidate(Job *j, void *a);

s32 Char_TakeMotionChange(DrawObjFull *o);
s32 Char_DropHeldItems(DrawObjFull *o, s32 a);
void Char_SaveStart(DrawObjFull *o);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);

s32 Char_FindItemSlot(DrawObjFull *obj, u16 a);

/* The hit a character has to answer. */
typedef struct {
    u8 pad0[0x13D];
    u8 reaction;        /* 0x13D: the action 3 step it answers with */
    u8 pad13E[2];
    u8 unk140;          /* 0x140 */
    u8 pad141[2];
    u8 flags;           /* 0x143 */
} HitView;

void count_down_effect_callback_delay(Obj250L *e);

extern DrawObjFull D_00476DD0[];
extern u8 D_0048C01D[];

/* What the special item's text task shows and clears. */
typedef struct {
    u8 unk0[0x3C];
    u8 unk3C;
} ItemTextTarget;

typedef struct {
    s32 itemId;
    ItemTextTarget *target;
} ItemTextData;

extern u16 D_00491166[];       /* the facts collected */
extern u8 D_00490109[];        /* how many */
extern char D_00751880[];

void set_callback_cancel_phase(u8 *task, s32 a, s32 b);
void initialize_confirmation_selection_and_register_draw_callback_candidate(Job *task, s32 a);
void tick_confirmation_input_and_route_parent_task_phase_candidate(Job *task, s32 a, s32 b);
void display_two_cached_confirmation_strings(s32 a);
char *get_message_table_entry_text(s32 id);
char *get_interaction_prompt_string(s32 id);
s32 sprintf(char *out, const char *format, ...);
void create_text_message_unless_suppressed(s32 a, s32 x, s32 y, s32 d, s32 e, char *text);
void publish_actor_pending_interaction_code_candidate(DrawObjFull *o, s32 code);
void request_mode2_spk_text_with_explicit_lifetime_priority_and_zero_delay(s32 a, s32 b, s32 c);

void func_005A36D0(Thing *t);
u8 Char_IsFloorKind1Ahead(DrawObjFull *o, f32 *out);
void Coll_PutOnFloor(const f32 *p, f32 *m, s32 want);
extern f32 D_00239CE4;
extern u16 D_0023A8E8[2];
void blend_actor_primary_and_secondary_channel_nodes_candidate(DrawObjFull *o, u16 layer, f32 w, f32 inv);

typedef struct {
    u8 unk0[4];
    s8 unk4;
    u8 unk5[3];
    u8 step;            /* 0x08 */
    u8 unk9[5];
    s16 delay;          /* 0x0E: frames before the item object is made */
    u16 item;           /* 0x10 */
    u8 unk12[0x28 - 0x12];
    DrawObjFull *owner; /* 0x28 */
    s32 obj;            /* 0x2C */
} OwnerItemFx;

extern u8 D_0030659C[];
s32 lookup_resource_compatibility_type_and_extra_halfword_candidate(void *slot, s16 id, s16 *out);
s8 Item_TypeOfId(s16 id);
s32 ItemObj_New(u16 id, s32 a);
void follow_resource_instance_from_normalized_actor_joint_basis_and_scaled_offset_candidate(DrawObjFull *o, void *fx, s32 joint);
void resolve_owner_resource_visual_content_delay_then_create_and_follow_joint_f_candidate(OwnerItemFx *fx);

void dispatch_actor_category_cleanup_candidate(DrawObjFull *o, f32 speed);
s8 advance_and_evaluate_actor_animation_channel_in_bank_candidate(DrawObjFull *o, s32 a, f32 speed, s32 b);

typedef struct {
    u8 unk0[0x1E4];
    f32 pos;            /* 0x1E4: layer 0's frame */
    f32 unk1E8;
    f32 end;            /* 0x1EC: its last frame */
    u8 unk1F0;
    s8 flags;           /* 0x1F1 */
    u16 motion;         /* 0x1F2 */
    u8 unk1F4[0x4EC - 0x1F4];
    f32 move;           /* 0x4EC */
    u8 unk4F0[0xCEC - 0x4F0];
    f32 start;          /* 0xCEC */
} StepView;

/* A callback task that follows an effect. */
typedef struct {
    u8 pad0[4];
    u8 id;              /* 0x04: which effect to follow */
    u8 sound;           /* 0x05: the first of two sounds */
    u8 pad6[2];
    u8 state;           /* 0x08 */
    u8 pad9[0x24 - 9];
    Obj250L *owner;     /* 0x24 */
    u8 pad28[0x70 - 0x28];
    f32 level;          /* 0x70: the height it watches for */
    f32 prevY;          /* 0x74: the effect's height last frame */
} FollowTask;

Obj250L *func_005ABAA0(u8 id);
void func_005BA250(Obj250L *fx);

void func_00628840(void *fx);
extern f32 D_00239CF0;
extern f32 D_00239D80;
extern f32 D_00239CCC;

void func_1B85B0(void *t, s32 id, s32 arg);

extern void (*D_0071A1C8[])(Thing *);
void func_005B29C0(Thing *t, s32 a);

s32 Thing_Notices(Thing *t, void *p, s32 range, s32 b, f32 far);
void func_005B9B90(Thing *t);

s16 func_00603480(void);
extern void (*D_0071ED30[])(ActorD *);
void func_00631CE0(void);
extern void (*D_00726600[])(ActorF2 *);

void send_once_actor_event_from_four_scenario_tables_candidate(ActorF2 *a, s32 mode);
void select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(ActorF2 *a, s32 motion, f32 start,
    f32 blend);

/* File 2 near misses and unmatched drafts that behave like the original (build with -DNON_MATCHING to compile them),
   after those that match. */

extern void (*D_00726820[])(ActorF2 *a);
s32 Thing_PickTarget(ActorF2 *a, s32 range);
void func_00604750(ActorF2 *a, f32 x, f32 y, s32 n, u8 m);
extern void (*jtbl_00726850[])(Thing *t);
extern void (*jtbl_007268B0[])(Thing *t);
extern void (*jtbl_0074EE20[])(Thing *t);
extern void (*jtbl_00750F80[])(Thing *t);
s32 Char_IsOutOfGame(DrawObjFull *t, s32 a);
s32 test_actor_category_two_substate_forty_one_candidate(DrawObjFull *t);

/* Starts a thing's action group: refreshes its distance and direction to its target, runs the action's handler, and
   flags it by whether it still has hp. */
void func_00548740(Thing *t) {
    void *target;

    t->unk54A = 0x17;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC36 = 0;
    target = t->target;
    if (target != NULL) {
        t->unkBD4 = Thing_UpdateTargetDistance(t, target);
        t->unkBD8 = Thing_GetTargetAngle(t, target);
    }
    D_00715C60[t->act[0]](t);
    if (t->hp <= 0) {
        t->unkC94 |= 0x201;
    } else {
        t->unkC94 &= ~0x201;
    }
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->unkC36);
}

/* Enters action state `state`, remembering the previous one; in action 1 it also picks a random variant and wait. */
void func_00548D70(Thing *t, u8 state) {
    t->unkBE8[0] = t->act[0];
    t->act[0] = state;
    t->act[1] = 0;
    t->act[2] = 0;
    t->act[3] = 0;
    t->unkE = 0;
    *(s16 *)t->unkC = 0;
    if (t->act[0] == 1) {
        t->act[3] = random_number(1) & 3;
        *(s16 *)t->unkC = ((t->act[3] >> 1) & 1) + 1;
        t->unkE = (random_number(1) % 0x3C + 0x3C) / D_0023BF7C;
    }
    t->unkC36 = 0x18;
}

/* Returns 0. */
s32 func_0054D870(void) {
    return 0;
}

/* Returns 0. */
s32 func_0054D880(void) {
    return 0;
}

/* While this machine owns the enemy's room, counts its wait down and then runs func_00551360 and starts a new one of 3
   to 5 seconds. */
void func_005510E0(Thing *t) {
    u8 me;

    t->unk32 = 0xFF;
    func_00551560(t);
    me = D_0048BF60.unk1D;
    if (me == get_first_room_owner(t->scenario) && t->act[1] == 0) {
        if (--*(s16 *)t->unk10 < 0) {
            func_00551360(t);
            *(s16 *)t->unk10 = (random_number(1) % 0x78 + 0xB4) / D_0023BF7C;
            t->unkC36 = 1;
        }
    }
}

/* Drops a task by 51 units a frame, with the effect of func_005B3640 at the start; once it is below the floor, plays
   sound 1 there (moving its owner for the moment) and ends. */
void func_00553FE0(FallTask *t) {
    Thing *owner = t->owner;
    u8 kind;

    switch (t->state) {
    case 0:
        t->state++;
        func_005B3640(t);
    case 1:
        t->pos[1] -= 51.0f;
        t->floor = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
        if (t->pos[1] < t->floor) {
            *(Vec3 *)owner->pos = *(Vec3 *)t->pos;
            request_spatial_actor_sound_bank12(owner, 1, 0);
            *(Vec3 *)owner->pos = *(Vec3 *)owner->prevPos;
            t->state++;
            t->flags |= 1;
            clear_pose_work_active_and_render_flags_then_return_pool_record(t);
        }
        break;
    }
}

/* Plays sound 0x36 when triggered (at most every 15 frames) and ends when its event flag bit is set. */
void func_005540D0(FlagSoundFx *fx) {
    s16 id;
    u32 word;

    switch (fx->state) {
    case 0:
        fx->state++;
        fx->visible = 1;
        fx->wait = 0;
        break;
    }
    if (fx->wait > 0) {
        fx->wait--;
    }
    if (fx->wait <= 0 && fx->trigger != 0) {
        fx->trigger = 0;
        request_bank2_sound_remapped(fx->pos, 0x36);
        fx->wait = 0xF;
    }
    id = fx->flag;
    word = D_0048AD90[id >> 5];
    if (word & (1 << (id & 0x1F))) {
        fx->flags |= 1;
        clear_pose_work_active_and_render_flags_then_return_pool_record(fx);
    }
}

/* Plays sound 0x88 or 0x89, at random, at its position each time it is triggered, and ends when its timer runs out. */
void func_005541A0(SoundFx *fx) {
    switch (fx->state) {
    case 0:
        fx->state++;
        fx->visible = 1;
        break;
    }
    if (fx->trigger != 0) {
        fx->trigger = 0;
        request_bank2_sound_remapped(fx->pos, (random_number(1) & 1) + 0x88);
    }
    if (fx->trigger != 0 || --fx->timer <= 0) {
        fx->flags |= 1;
        clear_pose_work_active_and_render_flags_then_return_pool_record(fx);
    }
}

/* Ends the job. */
void func_0058E210(Job *job) {
    Job_Clear(job);
}

/* Ends the job. */
void func_0058E220(Job *job) {
    Job_Clear(job);
}

/* Task of a special item's text (File 1's update_item_text_task): asks for confirmation with the item's name and
   prompts shown; on yes it notes the item among the facts collected and deactivates it. */
void func_0058F830(Job *task) {
    ItemTextData *d = (ItemTextData *)task->args;
    char text[0x100];
    DrawObjFull *player;
    char *name;

    set_callback_cancel_phase((u8 *)task, 3, 1);
    if (D_0048C01D[0] != 0) {
        task->step = 3;
    }
    task->unk3 = 3;
    player = &D_00476DD0[D_0048BF7D[0]];
    switch (task->step) {
    case 0:
        task->step = 1;
        initialize_confirmation_selection_and_register_draw_callback_candidate(task, 1);
        break;
    case 1:
        tick_confirmation_input_and_route_parent_task_phase_candidate(task, 2, 3);
        display_two_cached_confirmation_strings(1);
        name = get_message_table_entry_text(d->itemId);
        if (name != NULL) {
            sprintf(text, D_00751880, name, get_interaction_prompt_string(0x1D));
        }
        create_text_message_unless_suppressed(0, 0x50, 0x17C, 1, 0x18, text);
        create_text_message_unless_suppressed(0, 0x50, 0x198, 1, 0x18, get_interaction_prompt_string(0x1E));
        publish_actor_pending_interaction_code_candidate(&D_00476DD0[D_0048BF7D[0]], 5);
        D_00476DD0[D_0048BF7D[0]].unkAD4 = 2;
        break;
    case 2:
        D_00491166[D_00490109[0]] = d->itemId;
        D_00490109[0]++;
        d->target->unk3C = 0;
        task->step = 3;
        request_mode2_spk_text_with_explicit_lifetime_priority_and_zero_delay(0x1F, 0x3C, 2);
        break;
    case 3:
        publish_actor_pending_interaction_code_candidate(player, 0);
        Job_Clear(task);
        break;
    }
}

/* Finds the character's job that runs the function at D_00718828, marks it (unk7[0]) and steps it with
   func_00590010. */
void func_00590380(Thing *t) {
    Job *j;
    s32 i;
    u32 fn;

    j = D_00387670[is_idle() == 1 ? t->kind : 0];
    fn = D_00718828[0];
    for (i = 0; i < 10; j++, i++) {
        if (j->active != 0 && (u32)j->fn == fn && t->kind == j->player) {
            j->unk7[0] = 1;
            func_00590010(j, t);
            return;
        }
    }
}

/* Ends the job. */
void func_005905F0(Job *job) {
    Job_Clear(job);
}

/* Ends the job in the character's slot 7 when it is of kind 1 (offline each character has its own jobs, online ours are
   the first). */
void func_00590760(Thing *o) {
    Job *j;

    if (is_idle() == 1) {
        j = &D_00387670[o->kind][7];
    } else {
        j = &D_00387670[0][7];
    }
    if (o->kind == j->player && j->active != 0 && j->slot == 7 && j->kind == 1) {
        j->count = 1;
        finish_pose_request_clear_two_session_flags_and_recycle_candidate(j, o);
    }
}

/* Empty function. */
void func_0059BBC0(void) {
}

/* Kills a character: puts it down (action 4), drops what it holds and tells the others. */
void func_0059E380(DrawObjFull *o) {
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unkBA0 |= 0x210000;
        o->unk544 = 0;
        o->unkBA0 |= 0x40;
        Char_DropHeldItems(o, 0);
        o->unk54F = 0xA0;
        o->act[0] = 4;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        serialize_actor_state_message_candidate(o, 1);
        break;
    }
}

/* Passes its arguments on to func_0059D490. */
void func_0059F680(void *o, u8 model) {
    func_0059D490(o, model);
}

/* Runs a step for the actor in action 1, substate 0xBA or action 4, substate 9. */
void func_005A39E0(Thing *t) {
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0xBA:
            func_005A36D0(t);
            break;
        }
        break;
    case 4:
        switch (t->act[1]) {
        case 9:
            func_005A36D0(t);
            break;
        }
        break;
    }
}

/* Turns six of the reactions to a hit into the plain one (0) for a character that carries item 0x1A4, or for everyone
   on difficulty 0 while bit 8 of unkC6 is off; the hit then also loses flag 8 of 0x143. */
void func_005A3A60(HitView *o) {
    if (Char_FindItemSlot((DrawObjFull *)o, 0x1A4) != 0 || (!(D_0048BF60.unkC6 & 8) && D_0048BF60.unkBA == 0)) {
        switch (o->reaction) {
        case 0x45:
        case 0x48:
        case 0x4B:
        case 0x4C:
        case 0x51:
        case 0x54:
            o->reaction = 0;
            o->unk140 = 2;
            o->flags &= 0xF7;
            break;
        }
    }
}

/* Advances the four motion channels of an actor by a speed, blends them and sets its motion flags. */
s32 advance_four_animation_bank_channels_then_blend_and_publish_class_zero_motion_flags_candidate(DrawObjFull *o, f32 speed, f32 w) {
    s32 r;
    dispatch_actor_category_cleanup_candidate(o, speed);
    advance_and_evaluate_actor_animation_channel_in_bank_candidate(o, 1, speed, 1);
    advance_and_evaluate_actor_animation_channel_in_bank_candidate(o, 0, speed, 1);
    advance_and_evaluate_actor_animation_channel_in_bank_candidate(o, 1, speed, 0);
    r = (u8)advance_and_evaluate_actor_animation_channel_in_bank_candidate(o, 0, speed, 0);
    o->unk1F8 = w;
    o->unk218 = w;
    blend_actor_primary_and_secondary_channel_nodes_candidate(o, 1, w, 1.0f - w);
    blend_actor_primary_and_secondary_channel_nodes_candidate(o, 0, o->unk1F8, 1.0f - o->unk1F8);
    if (o->type == 0) {
        if (o->unkCE3 != 0) {
            o->unkCE2 = o->unk1E4 >= o->unkCE3 ? 0x80 : 0;
            if (o->kind == D_0048BF7D[0]) {
                o->unkCE2 |= (o->ctrl.cur & 0xF3F) ? 0x40 : 0;
            }
        } else {
            o->unkCE2 = 0;
        }
    }
    return r;
}

/* The slope of the floor ahead of the actor against its heading: 0xFF with no kind-1 floor ahead, else 2, 0 or 1 by the turn between them. */
u8 classify_actor_yaw_relative_to_queried_surface_up_axis_projection_candidate(DrawObjFull *o) {
    f32 n[4];
    f32 p[4];
    f32 m[16];
    f32 v[3];
    u32 i;
    s32 d;
    u8 r = 0xFF;

    if (Char_IsFloorKind1Ahead(o, p) == 1) {
        Coll_PutOnFloor(p, m, 0xFF);
        v[1] = 1.0f;
        v[0] = 0.0f;
        v[2] = 0.0f;
        flvecApplyMat33(n, v, m);
        if (n[0] == 0.0f) {
            n[0] = D_00239CE4;
        }
        d = (s16)flAbs((s16)(o->unk92 - (s16)flConvertRtoS(flArcTan2(n[0], n[2])))) & 0xFFFF;
        for (i = 0; i < 2; i++) {
            if (d < D_0023A8E8[i]) {
                break;
            }
        }
        switch (i) {
        case 0:
            r = 2;
            break;
        case 1:
            r = 0;
            break;
        case 2:
            r = 1;
            break;
        }
    }
    return r;
}

/* Takes the character's forward step (at most 10) from its motion. Character 0's motion 0x67 moves the root bone, so
   the bone's travel since the last frame is added to the step (kept at 0 to 10) and the bone's z is cleared. */
void Char_TakeStepMove(DrawObjFull *o) {
    StepView *v = (StepView *)o;
    FlBone *root = (FlBone *)o->model->unk828;
    f32 z = root->local[3][2];
    f32 *t = root->local[3];

    if (o->unkB98 != 0) {
        if (!(v->move < 10.0f)) {
            v->move = 10.0f;
        }
        return;
    }
    switch (v->motion) {
    case 0x65:
        break;
    case 0x67:
        if (v->flags & 0x20) {
            break;
        }
        if (!(v->pos <= v->end)) {
            break;
        }
        if (v->pos < 3.0f - (D_00306590.unkC != 0 ? 1 : 2)) {
            v->start = z;
        }
        if (v->flags & 2) {
            break;
        }
        z -= v->start;
        v->start = t[2];
        t[2] = 0.0f;
        v->move += z;
        if (!(v->move < 10.0f)) {
            v->move = 10.0f;
        }
        if (v->move < 0.0f) {
            v->move = 0.0f;
        }
        break;
    }
}

/* Passes its argument on to func_005A7D80. */
void func_005A90B0(void *task) {
    func_005A7D80(task);
}

void resolve_owner_resource_visual_content_delay_then_create_and_follow_joint_f_candidate(OwnerItemFx *fx) {
    DrawObjFull *owner = fx->owner;
    s16 id;
    u32 flags;
    s16 extra;

    switch (fx->step) {
    case 0:
        fx->step++;
        id = lookup_resource_compatibility_type_and_extra_halfword_candidate(&D_003967D0[owner->unkC7C], 0xC, &extra);
        if (id <= 0) {
            fx->step = 0xFF;
            return;
        }
        fx->item = id;
        flags = D_00716980[Item_TypeOfId(id)].flags;
        if (flags & 0x400) {
            fx->delay = D_0030659C[0] != 0 ? 3 : 6;
            fx->unk4 = 0;
        } else if (flags & 0x800) {
            fx->delay = D_0030659C[0] != 0 ? 0xD : 0x1A;
            fx->unk4 = 1;
        } else {
            fx->step = 0xFF;
            return;
        }
    case 1:
        if (--fx->delay < 0) {
            fx->step++;
            fx->obj = ItemObj_New(fx->item, 0);
    case 2:
            follow_resource_instance_from_normalized_actor_joint_basis_and_scaled_offset_candidate(owner, fx, 0xF);
        }
    }
}

/* Follows effect `id`; when the effect's height first drops to the watched level, plays one of two sounds at its
   position. */
void func_005AB090(FollowTask *t) {
    Obj250L *fx;
    Vec3 at;

    switch (t->state) {
    case 0:
        fx = func_005ABAA0(t->id);
        t->owner = fx;
        t->prevY = fx->pos.y;
        t->state++;
    case 1:
        fx = t->owner;
        flmatGetTrans((f32 *)&at, (f32 *)fx->mtx);
        at.x += fx->pos.x;
        at.y += fx->pos.y;
        at.z += fx->pos.z;
        if (fx->pos.y <= t->level && t->prevY > t->level) {
            request_bank2_sound_remapped((f32 *)&at, t->sound + (random_number(1) & 1));
        }
        t->prevY = fx->pos.y;
        break;
    default:
        func_005436F0(t);
        break;
    }
}

/* Follows effect `id`; plays one of two sounds when the halfword at 0xF6 of the effect equals the watched number. */
void func_005AB650(FollowTask *t) {
    Vec3 at;

    switch (t->state) {
    case 0:
        t->owner = func_005ABAA0(t->id);
        t->state++;
    case 1:
        if (FIELD(t->owner, s16, 0xF6) == (u32)t->level) {
            /* @bug: `at` is never set, so the sound plays wherever the stack says. */
            request_bank2_sound_remapped((f32 *)&at, t->sound + (random_number(1) & 1));
        }
        break;
    default:
        func_005436F0(t);
        break;
    }
}

/* Takes one off the counter of the owner's kind and, once that runs out, ends the task on the next frame; ends it at
   once when the owner is gone or dead, or D_003AEF75 is set. */
void func_005ABAE0(OwnerTask *t) {
    Thing *owner = t->owner;
    s8 *counter;

    if (owner == NULL || owner->hp <= 0 || D_003AEF75[0] != 0) {
        t->state = 0xFF;
    }
    switch (t->state) {
    case 0:
        counter = &D_3134E4[owner->kind];
        if (--*counter < 0) {
            t->state++;
        }
        break;
    default:
        func_005436F0(t);
        break;
    }
}

/* Starts effect 0x41 at bone bone's position (and o's height), scaled by scale unless that is 1. */
void func_005B0640(Thing *o, s32 bone, f32 scale) {
    f32 at[3];
    Obj250L *fx;
    Slot1468 *model = o->model;

    at[0] = ((FlBone **)model->unk820)[bone]->world[3][0];
    at[1] = o->pos[1];
    at[2] = ((FlBone **)model->unk820)[bone]->world[3][2];
    fx = create_child_render_work_and_optional_parent_matrix_candidate(NULL, at, -1, 0x41, 0, 0x1A193,
        update_effect_with_random_yaw);
    if (fx != NULL && scale != 1.0f) {
        fx->unkB4[2] = scale;
        fx->unkB4[1] = scale;
        fx->unkB4[0] = scale;
    }
}

/* Puts effect 0x89 2 units above the floor of kind 0x81 found from 300 above pos, when there is one. */
void spawn_surface_effect89(f32 *pos) {
    Vec3 p;
    u8 kind;
    Obj250L *fx;

    p = *(Vec3 *)pos;
    p.y += 300.0f;
    p.y = Coll_GetFloorHeight((f32 *)&p, &kind, 0x81);
    if (kind == 0x81) {
        p.y += 2.0f;
        fx = create_child_render_work_and_optional_parent_matrix_candidate(NULL, (f32 *)&p, 0xFF, 0x89, 0, 0x1A193,
            update_effect_with_random_yaw);
        if (fx != NULL) {
            fx->unk23E = 0x80;
            func_005BA250(fx);
        }
    }
}

/* Puts effect 0x1E for 300 frames 3 units above the floor of kind 0x81 found from 200 above pos, when there is one and
   the character is at or below it. */
void func_005B1E80(DrawObjFull *t, f32 *pos) {
    Vec3 p;
    u8 kind;
    Obj250L *fx;

    p = *(Vec3 *)pos;
    p.y += 200.0f;
    p.y = Coll_GetFloorHeight((f32 *)&p, &kind, 0x81);
    if (kind == 0x81 && t->unk38[1] <= p.y) {
        p.y += 3.0f;
        fx = create_child_render_work_and_optional_parent_matrix_candidate(NULL, (f32 *)&p, 0xFF, 0x1E, 0, 0x1A193,
            func_00628840);
        if (fx != NULL) {
            set_render_work_and_children_three_float_parameter_override_candidate(fx, D_00239CF0, 0.0f, 0.0f);
            fx->scale = D_00239D80;
            fx->unk23E |= 0x100;
            fx->unkC = 0;
            fx->unk12 = 0x12C;
            fx->unkF0 = D_00239CCC;
        }
    }
}

/* Starts effect id as func_005B2910 does, scaled by scale unless that is 1 and tinted by tint when given: three values,
   then a size that is used unless it is 1. */
void func_005B2850(s32 id, Mat44 *m, f32 *ofs, s16 life, f32 scale, f32 *tint) {
    Obj250L *fx;

    fx = func_005B2910(id, m, ofs, life);
    if (fx != NULL) {
        if (scale != 1.0f) {
            fx->unkB4[2] = scale;
            fx->unkB4[1] = scale;
            fx->unkB4[0] = scale;
            fx->unk23E = 4;
        }
        if (tint != NULL) {
            set_render_work_and_children_three_float_parameter_override_candidate(fx, tint[0], tint[1], tint[2]);
            if (tint[3] != 1.0f) {
                fx->unk23E |= 0x100;
                fx->scale = tint[3];
            }
        }
    }
}

/* Starts effect id at ofs from matrix m, or at the origin, after `life` frames when that is not 0; returns it. */
Obj250L *func_005B2910(s32 id, Mat44 *m, f32 *ofs, s16 life) {
    f32 zero[3] = {0.0f, 0.0f, 0.0f};
    Obj250L *fx;

    if (ofs == NULL) {
        ofs = zero;
    }
    fx = create_child_render_work_and_optional_parent_matrix_candidate(m, ofs, D_006DE480[id], id, 0, 0x1A193,
        life != 0 ? (void *)count_down_effect_callback_delay : (void *)update_effect_with_random_yaw);
    if (fx != NULL) {
        fx->unkC = life;
    }
    return fx;
}

/* Starts effect 0x6D at pos, and a second effect made from resource 0x75 (kind 0x35) with a random wait of up to 9. */
void f2_func_005B3980(f32 *pos) {
    Obj250L *fx;

    create_child_render_work_and_optional_parent_matrix_candidate(NULL, pos, D_0071F5AD[0], 0x6D, 0, 0x1A193,
        update_sampled_effect);
    if ((fx = create_render_work_for_resolved_resource_candidate(0x75)) != NULL) {
        fx->unk0 = 1;
        fx->unk1 = 0;
        fx->update = func_00563A60;
        fx->draw = func_00341EB0;
        fx->kind = 0x35;
        fx->pos = *(Vec3 *)pos;
        fx->unkC = fx->unkE = random_number(1) % 10;
    }
}

/* Starts three effects around pos: one 30 above it (0x87) and two at it (0x92), the last held for 3 frames. */
void func_005B3E80(f32 *pos) {
    Vec3 high;
    Obj250L *fx;

    high = *(Vec3 *)pos;
    high.y += 30.0f;
    create_child_render_work_with_default_callback_tail_adapter_candidate(NULL, (f32 *)&high, D_0071F5C7[0], 0x87, 0,
        0x1A193);
    create_child_render_work_with_default_callback_tail_adapter_candidate(NULL, pos, D_0071F5D2[0], 0x92, 0, 0x1A193);
    fx = create_child_render_work_with_default_callback_tail_adapter_candidate(NULL, pos, D_0071F5D2[0], 0x92, 0,
        0x1A193);
    if (fx != NULL) {
        fx->unkC = 3;
    }
}

/* Motion events of things of kind 0x29: the sounds, footsteps and attacks of each motion as its listed frames pass;
   variant 1 (0xBD2) has sounds of its own and no footsteps. */
void MotionEvents_005B4070(MotionActor *t, f32 speed) {
    if (t->unkBD2 != 1) {
        switch ((u16)t->layers[0].frame) {
        case 0x64:
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x5A, t, 0x35, 1, speed);
            break;
        case 0x6E:
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x20, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x36, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x5A, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x94, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            break;
        case 0x6F:
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x3A, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x5E, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x78, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            break;
        case 0x70:
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xE, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x24, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            break;
        case 0x73:
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xC, t, 2, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x20, t, 2, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x78, t, 2, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x94, t, 2, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            break;
        case 0x7B:
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(8, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x28, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x4A, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x6A, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            break;
        case 0x82:
            if (t->unk8 == 7 || t->unk8 == 8) {
                crossing_gated_collision_flag_and_descriptor_update_candidate(0x14, t, 0, 0x3D, speed);
            } else {
                crossing_gated_collision_flag_and_descriptor_update_candidate(0x14, t, 0, 0x2B, speed);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x4A, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x6E, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x16, t, 0x33, 1, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 6, 0, speed);
            break;
        case 0x83:
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x44, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x98, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xE8, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x110, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            break;
        case 0x89:
            crossing_gated_collision_flag_and_descriptor_update_candidate(0, t, 0, 0xA0, speed);
            break;
        case 0x8A:
            crossing_gated_collision_flag_and_descriptor_update_candidate(0, t, 2, 0, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 0x1B, 0, speed);
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xF8, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            break;
        case 0xC8:
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x22, t, 0, 0xA1, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 7, 0, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x14, t, 0x33, 1, speed);
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x24, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x72, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x82, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            break;
        case 0xC9:
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, t, 0x37, 0, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x3C, t, 0, 0xA3, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3A, t, 7, 0, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x8A, t, 0x33, 0, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x88, t, 0, 0xA4, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x86, t, 7, 0, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x82, t, 0x34, 0, speed);
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(8, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x2C, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x74, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x10A, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x122, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            break;
        case 0xCA:
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x84, t, 0x37, 0, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xA0, t, 0, 0xA2, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x8E, t, 7, 0, speed);
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x30, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xA0, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x114, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            break;
        case 0xCC:
            crossing_gated_collision_flag_and_descriptor_update_candidate(0, t, 0, 0xB1, speed);
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xE, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x1A, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x4C, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x5A, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            break;
        case 0xD2:
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x12, t, 0, 0xAE, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x34, t, 0, 0xC8, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x38, t, 0, 0xAF, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xE, t, 0x33, 1, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 7, 0, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x3C, t, 0x33, 1, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3C, t, 7, 0, speed);
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x1E, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x46, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xA0, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            break;
        case 0xD3:
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x94, t, 0, 0xB4, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xB4, t, 0, 0xB5, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xD4, t, 0, 0xB4, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xF6, t, 0, 0xB5, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x92, t, 0, 0xB6, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xBA, t, 0, 0xB7, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xD2, t, 0, 0xB6, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xF6, t, 0, 0xB6, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xAC, t, 2, 0, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xCC, t, 2, 0, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xEC, t, 2, 0, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x10E, t, 2, 0, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x44, t, 0x37, 0, speed);
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x196, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x1DE, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x92, t, 7, 0, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0xB4, t, 7, 0, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0xDA, t, 7, 0, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0xF8, t, 7, 0, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x126, t, 7, 0, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x92, t, 0x33, 1, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xB6, t, 0x33, 1, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xD6, t, 0x33, 1, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xFA, t, 0x33, 1, speed);
            break;
        case 0xD4:
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x44, t, 0, 0xA6, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x40, t, 7, 0, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x2A, t, 0x33, 1, speed);
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x36, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xAE, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            break;
        case 0xCB:
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x12, t, 0, 0xA5, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x16, t, 0x33, 1, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, t, 7, 0, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x24, t, 0, 1, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x44, t, 0, 1, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xA0, t, 0, 1, speed);
            break;
        case 0x14A:
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0xE, t, 0x32, 0, speed);
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x114, t, 4, 0, speed)) {
                func_1B85B0(t, 0, 2);
            }
            break;
        case 0x14B:
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x18, t, 0x30, 1, speed);
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x28, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            break;
        }
    } else {
        switch ((u16)t->layers[0].frame) {
        case 0x64:
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x5A, t, 0x35, 1, speed);
            break;
        case 0x6E:
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x20, t, 0x10, 1, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x54, t, 0x10, 1, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x92, t, 0x10, 1, speed);
            break;
        case 0x6F:
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x36, t, 0x10, 1, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x58, t, 0x10, 1, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x76, t, 0x10, 1, speed);
            break;
        case 0x73:
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xC, t, 0x12, 1, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x20, t, 0x12, 1, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x78, t, 0x12, 1, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x94, t, 0x12, 1, speed);
            break;
        case 0x82:
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x14, t, 0, 0x2B, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x4A, t, 0x10, 1, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x6E, t, 0x10, 1, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x16, t, 0x33, 1, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 0x16, 0, speed);
            break;
        case 0xCC:
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xE, t, 0x10, 1, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x1A, t, 0x10, 1, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x4C, t, 0x10, 1, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x5A, t, 0x10, 1, speed);
            break;
        case 0xD2:
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x12, t, 0, 0xAE, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x34, t, 0, 0xC8, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x38, t, 0, 0xAF, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xE, t, 0x33, 1, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 0x17, 0, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x3C, t, 0x33, 1, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3C, t, 0x17, 0, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x1E, t, 0x10, 1, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x46, t, 0x10, 1, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xA8, t, 0x10, 1, speed);
            break;
        case 0xD3:
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x94, t, 0, 0xB4, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xB4, t, 0, 0xB5, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xD4, t, 0, 0xB4, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xF6, t, 0, 0xB5, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x92, t, 0, 0xB6, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xBA, t, 0, 0xB7, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xD2, t, 0, 0xB6, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xF6, t, 0, 0xB6, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xAC, t, 2, 0, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xCC, t, 2, 0, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xEC, t, 2, 0, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x10E, t, 2, 0, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x44, t, 0x37, 0, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x196, t, 0x10, 1, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x1DE, t, 0x10, 1, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x92, t, 0x17, 0, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0xB4, t, 0x17, 0, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0xDA, t, 0x17, 0, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0xF8, t, 0x17, 0, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x126, t, 0x17, 0, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x92, t, 0x33, 1, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xB6, t, 0x33, 1, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xD6, t, 0x33, 1, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xFA, t, 0x33, 1, speed);
            break;
        case 0xD4:
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x44, t, 0, 0xA6, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x2A, t, 0x33, 1, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x36, t, 0x10, 1, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x40, t, 0x17, 0, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xAE, t, 0x10, 1, speed);
            break;
        case 0xCB:
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x12, t, 0, 0xA5, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x16, t, 0x33, 1, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, t, 0x17, 0, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x24, t, 0x10, 1, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x44, t, 0x10, 1, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xA0, t, 0x10, 1, speed);
            break;
        case 0x14A:
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0xE, t, 0x32, 0, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x114, t, 0x14, 0, speed);
            break;
        case 0x14B:
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x18, t, 0x30, 1, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x28, t, 0x10, 1, speed);
            break;
        }
    }
}

/* Runs the handler for the actor's current substate when it has a target. */
void func_005B78E0(Thing *t) {
    if (t->target != NULL) {
        D_0071A1C8[t->act[1]](t);
    }
}

/* Moves a thing by its velocity and acceleration and spins it about X; when its time is up, stops it, starts
   motion 0xC and goes to the next step. */
void func_005B7EA0(TurnView *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    func_003404F0(t->pos, t->pos, t->velocity);
    func_003404F0(t->velocity, t->velocity, t->accel);
    func_005B8020(t);
    t->rot[0] = t->rot[0] + t->rotVel[0];
    if (--t->timer <= 0) {
        t->act[2]++;
        t->rot[0] = 0;
        func_005BA1A0(t->accel, 0.0f, D_00239D7C, 0.0f);
        func_005BA1A0(t->velocity, 0.0f, 0.0f, 0.0f);
        func_005B9FC0(t, 0xC, 0.0f);
        activate_actor_animation_track_banks(t);
    }
}

/* Moves a thing by its velocity and acceleration and, when its motion ends, turns it round, starts motion 7 and
   sends it to action 1, substate 8. */
void func_005B7F70(TurnView *t) {
    func_003404F0(t->pos, t->pos, t->velocity);
    func_003404F0(t->velocity, t->velocity, t->accel);
    func_005B8020(t);
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        t->rot[1] = t->rot[1] + 0x8000;
        func_005B9FC0(t, 7, 20.0f);
        activate_actor_animation_track_banks(t);
        func_005B9AF0(t, 1, 8);
    }
}

/* When the actor's timer is set and it has fallen to its resting height, runs its landing step and clears the
   timer. */
void func_005B8F80(Thing *t) {
    /* match: the test reads through an integer address, so the store does not share its base register. */
    if (*(s16 *)((s32)t + 0xC) != 0 && t->pos[1] <= FIELD(t, f32, 0xD40)) {
        func_005B29C0(t, 0);
        FIELD(t, s16, 0xC) = 0;
    }
}

/* Picks the next action of an enemy that has a target: action 1, substate 0xA, while its countdown runs; substate 8
   when its interest is under 250, the target's status rules it out or it does not notice it within 800 units; otherwise
   action 2, substate 0 ten times out of sixteen, else 1. */
void func_005B99D0(Thing *t) {
    DrawObjFull *target = t->target;

    if (target != NULL) {
        t->unkBE8[0] = t->act[0];
        t->unkBE8[1] = t->act[1];
        t->act[2] = 0;
        t->act[3] = 0;
        if (t->unk12 != 0) {
            t->act[0] = 1;
            t->act[1] = 0xA;
        } else {
            if (t->unkBF8[(u8)t->unkC25][t->unkC26] < 250 || (target->unkBA0 & 0x8DC8)) {
                t->act[0] = 1;
                t->act[1] = 8;
            } else if (Thing_Notices(t, target, 0x10000, 10, 800.0f) == 0) {
                t->act[0] = 1;
                t->act[1] = 8;
            } else if ((random_number(1) & 0xF) < 10) {
                t->act[0] = 2;
                t->act[1] = 0;
            } else {
                t->act[0] = 2;
                t->act[1] = 1;
            }
        }
        func_005B9B90(t);
        t->unkC36 = 1;
    }
}

/* Reads the enemy's step when it has a target and is in action 1; nothing uses it.
   match: volatile keeps the unused load; an empty switch or if on the step compiles to nothing. */
static void func_005B9B60(Thing *t) {
    if (t->target != NULL) {
        if (t->act[0] == 1) {
            *(volatile u8 *)&t->act[2];
        }
    }
}

/* Sets the actor's timer from its action: the preset wait in action 1 step 0, or a random two to ten seconds scaled by
   the frame rate in step 8. */
void func_005B9B90(Thing *t) {
    u8 phase;

    t->unkE = 0;
    *(s16 *)t->unkC = 0;
    switch (t->act[0]) {
    case 1:
        phase = t->act[1];
        switch (phase) {
        case 0:
            t->unkE = func_00603480();
            break;
        case 8:
            t->unkE = ((random_number(1) & 0xFFFF) % 9 + 2) * 0x3C / D_0023BF7C;
            break;
        }
        break;
    case 2:
        break;
    case 3:
        break;
    case 4:
        break;
    }
    func_005B9B60(t);
}

/* Shows either model part 0 or part 1 by the second motion: part 1 in motions 0x64 to 0x6A, in 0x12C and 0x12D before
   frame 1 and in 0x96 before frame 10; part 0 from those frames on and in every other motion. */
void func_005BA0A0(DrawObjFull *o) {
    switch (o->unk1F2) {
    case 0x96:
        if (o->unk1E4 < 10.0f) {
            o->unkF4[0] = 0;
            o->unkF4[1] = 1;
        } else {
            o->unkF4[0] = 1;
            o->unkF4[1] = 0;
        }
        break;
    case 0x12C:
    case 0x12D:
        if (o->unk1E4 < 1.0f) {
            o->unkF4[0] = 0;
            o->unkF4[1] = 1;
        } else {
            o->unkF4[0] = 1;
            o->unkF4[1] = 0;
        }
        break;
    case 0x64:
    case 0x65:
    case 0x66:
    case 0x67:
    case 0x68:
    case 0x69:
    case 0x6A:
        o->unkF4[0] = 0;
        o->unkF4[1] = 1;
        break;
    default:
        o->unkF4[0] = 1;
        o->unkF4[1] = 0;
        break;
    }
}

/* Runs the actor's per-step handler (the table entry for its second action byte) unless flag 4 of its status is set. */
void func_006200B0(ActorD *a) {
    if (!(a->unkBBC.word & 4)) {
        func_00631CE0();
        D_0071ED30[a->act[1]](a);
    }
}

/* Sends the one-shot actor event 2 when the actor is of type 0 or 8 and has byte 0xBBF set, event 0 otherwise. */
void func_00674F70(ActorF2 *a) {
    if (a->unk4 == 0 || a->unk4 == 8) {
        if (a->unkBBF != 0) {
            send_once_actor_event_from_four_scenario_tables_candidate(a, 2);
            return;
        }
    }
    send_once_actor_event_from_four_scenario_tables_candidate(a, 0);
}

/* Starts the actor going for a target: unless its byte at 0xBB4 is 1 it calls func_00604750 with its values at 0xBE4,
   0xBE8, 0xCA8 and 0xD6D, shows the actor, picks a target within 4000 units and calls the handler its byte at 4
   selects. */
void func_00675690(ActorF2 *a) {
    if (a->unkBB4 != 1) {
        func_00604750(a, a->unkBE4, a->unkBE8, a->unkCA8, a->unkD6D);
    }
    a->visible = 1;
    Thing_PickTarget(a, 0xFA0);
    D_00726820[a->unk4](a);
}

/* Runs the handler for the actor's current phase. */
void func_006757D0(Thing *t) {
    jtbl_00726850[t->act[2]](t);
}

/* Empty function. */
void func_00675C80(void) {
}

/* Empty function. */
void func_00675C90(void) {
}

/* Runs the handler for the actor's current phase. */
void func_00675CA0(Thing *t) {
    jtbl_007268B0[t->act[2]](t);
}

/* Shows the actor and runs its per-state handler, but only for state 0xB or when it has a target. */
void func_006793E0(ActorF2 *a) {
    u8 state;
    void *target = a->target;

    a->visible = 1;
    state = a->act[1];
    if (state == 0xB || target != NULL) {
        D_00726600[state](a);
    }
}

/* Whether a character is still a target: not in status 8 or 0x400, not out of the game, and not in the state
   test_actor_category_two_substate_forty_one_candidate finds. */
u8 func_006B3500(DrawObjFull *t) {
    if ((u32)t->unkBA0 & 0x400) {
        return 0;
    }
    if (Char_IsOutOfGame(t, 0)) {
        return 0;
    }
    if ((u32)t->unkBA0 & 8) {
        return 0;
    }
    return !test_actor_category_two_substate_forty_one_candidate(t);
}

/* Whether this player owns the actor's room, where the session asks for an owner. */
s32 func_006B37F0(Thing *t) {
    return test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t);
}

/* Ends the job. */
void func_006E6F10(Job *job) {
    Job_Clear(job);
}

/* Runs the handler for the actor's type. */
void func_006FA230(Thing *t) {
    jtbl_0074EE20[t->type](t);
}

/* In step 0 advances the step, hides the actor and starts motion 0x66 on all tracks. */
void func_0070A270(ActorF2 *a) {
    switch (a->act[1]) {
    case 0:
        a->act[1]++;
        a->unkCE7 = 0xFF;
        a->visible = 0;
        a->unk54F = 0;
        select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(a, 0x66, 0.0f, 0.0f);
        break;
    }
}

/* Ends the job. */
void func_007120D0(Job *job) {
    Job_Clear(job);
}

/* Ends the job. */
void func_00712780(Job *job) {
    Job_Clear(job);
}

/* Runs the handler for the actor's type. */
void func_00713EC0(Thing *t) {
    jtbl_00750F80[t->type](t);
}

/* Empty function. */
void func_007147F0(void) {
}
