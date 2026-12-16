/* FILE 1 ONLY | game > not sorted yet > not_sorted_yet_29_f1.c */
/* Not sorted yet. */

#include "common.h"
#include "object.h"
#include "game.h"
#include "job.h"
#include "item.h"
#include "message.h"
#include "gamedecl.h"
#include "savedtarget.h"
#include "thing.h"
#include "ver.h"
#include "effect.h"
#include "vu0.h"
#include "model_slot_curve.h"

void EvFlag_PutAsOurs(s32 id, s32 on);
void PlayerFlag_Put(s32 id, s32 on, u8 player);
void Job_Clear(void *j);
void publish_actor_pending_interaction_code_candidate(void *o, u8 code);

extern s16 D_00472F90[0x80][0x18];  /* the scenario's halfword table: [row][column] */
extern u8 D_00470090[];

/* The room-counter burst task: its job (a counter falls from above 0x50 to 0; bursts and sounds mark the way). */
typedef struct {
    s32 args[5];        /* [0] the event flag, [1] the counter last seen, [3] row, [4] column */
    u8 unk14[0x29 - 0x14];
    s8 unk29;
} BurstTail;

typedef struct {
    u8 unk0[4];
    s8 step;            /* 0x04 */
    u8 unk5;
    s8 count;           /* 0x06 */
    s8 warned;          /* 0x07: the sound for the last stretch was played */
    u8 unk8[0x1A - 8];
    s16 last;           /* 0x1A: the counter at the last burst */
    u8 unk1C[0x60 - 0x1C];
    BurstTail t;
} BurstJob;

extern Vec3 D_006D5D90;
void spawn_table_counted_directional_type19_effect_burst_candidate(f32 *pos, s32 yaw, s32 n);

/* Counts a room counter down to zero: a burst of effects at each drop and an event flag at 0x50 and at 0. */
typedef struct {
    s32 flag;           /* the event flag */
    s32 seen;           /* the counter last seen */
    s32 unk8;
    s32 row;
    s32 col;
    u8 unk14[0x29 - 0x14];
    s8 unk29;
} BurstArgs;

typedef struct {
    u8 unk0[4];
    s8 step;            /* 0x04 */
    u8 unk5;
    s8 count;           /* 0x06 */
    s8 warned;          /* 0x07: the sound for the last stretch was played */
    u8 unk8[0x1A - 8];
    s16 last;           /* 0x1A: the counter at the last burst */
    u8 unk1C[0x60 - 0x1C];
    BurstArgs a;        /* 0x60 */
} BurstJob_11F0;

extern Vec3 D_006D5DA0;
void spawn_effect62_at_position_with_flag80_candidate(f32 *pos);
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
void *memset(void *p, s32 c, u32 n);

/* A collision proxy of class zero: what it does to the actor that touched it (a pending interaction, or a timed task). */
typedef struct {
    u8 pad0[0x2 - 0x0];
    u8 unk2;                /* 0x2 */
    u8 player;              /* 0x3 */
    u8 pad4[0x92 - 0x4];
    s16 yaw;                /* 0x92 */
    u8 pad94[0xAB9 - 0x94];
    s8 unkAB9;              /* 0xAB9 */
    u8 padABA[0xABB - 0xABA];
    s8 unkABB;              /* 0xABB */
    Vec3 target;            /* 0xABC */
    s32 unkAC8;             /* 0xAC8 */
    u8 padACC[0xB99 - 0xACC];
    u8 unkB99;              /* 0xB99 */
} ProxyActor;

typedef struct {
    u8 pad0[0x34 - 0x0];
    void * actor;           /* 0x34 */
    u8 pad38[0x44 - 0x38];
    s32 matrix;             /* 0x44 */
    s32 yaw;                /* 0x48 */
    s32 kind;               /* 0x4C */
    s32 mode1;              /* 0x50 */
    s32 id1;                /* 0x54 */
    s32 mode2;              /* 0x58 */
    s32 id2;                /* 0x5C */
    u8 pad60[0x78 - 0x60];
    s32 pose;               /* 0x78 */
} ProxyCmd;

extern Vec3 D_006D7810[];
extern Vec3 D_006D7840;
extern Vec3 D_006D7860;
extern Vec3 D_006D7880[];
extern Vec3 D_006D78B0;
extern Vec3 D_006D78C0;
extern Vec3 D_006D7600[];
extern Vec3 D_006D6D90;
extern void (*D_006D67AC[])(Job *j);
extern void (*D_006D67B0[])(Job *j);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void install_callback_record_in_mode_selected_bank_without_clearing_payload_candidate(u8 slot, u8 kind, void (*fn)(Job *j), u8 player);

#define POSE_MATRIX(i) ((f32 *)(D_00470090 + ((i) << 6) + 0xB20))
#ifdef NON_MATCHING /* draft, same behaviour: the flag blocks and compare chain match with -O3,p, which pads case
   labels the original does not pad; the unpadded 3.0.1b103 gets the labels but copies `forward` another way */
/* match: a macro, not a function: the original writes the flag block out in each case */
/* Sets an event flag (mode 1) or a player flag for the player who touched it (mode 2). */
#define APPLY_PROXY_FLAG(mode, id)                                                                                  \
    do {                                                                                                            \
        switch (mode) {                                                                                             \
        case 1:                                                                                                     \
            EvFlag_PutAsOurs(id, 1);                                                                                \
            break;                                                                                                  \
        case 2:                                                                                                     \
            if (is_idle() == 1) {                                                                                   \
                PlayerFlag_Put(id, 1, a->player);                                                                   \
            } else {                                                                                                \
                PlayerFlag_Put(id, 1, 0);                                                                           \
            }                                                                                                       \
            break;                                                                                                  \
        }                                                                                                           \
    } while (0)
#endif

/* A cutscene's scene record (a linked list) and the actor that is placed from the last one of a category. */
typedef struct SceneRec {
    u8 pad0[0x28 - 0x0];
    struct SceneRec *next;  /* 0x28 */
    u8 pad2C[0x30 - 0x2C];
    u8 type;                /* 0x30 */
    u8 pad31[0x40 - 0x31];
    s32 category;           /* 0x40 */
    u8 pad44[0x4C - 0x44];
    Vec3 pos;               /* 0x4C */
    s32 yaw;                /* 0x58 */
    u8 pad5C[0x6C - 0x5C];
    u32 kind;               /* 0x6C */
    u32 timer;              /* 0x70 */
    u8 pad74[0x78 - 0x74];
    s32 pose;               /* 0x78 */
    u8 pad7C[0x86 - 0x7C];
    u16 flag;               /* 0x86 */
} SceneRec;

typedef struct {
    u8 pad0[0x38 - 0x0];
    Vec3 pos;               /* 0x38 */
    u8 pad44[0x92 - 0x44];
    s16 yaw;                /* 0x92 */
    u8 pad94[0xAB8 - 0x94];
    s8 placed;              /* 0xAB8 */
    u8 action;              /* 0xAB9 */
    u8 padABA[0xABB - 0xABA];
    s8 unkABB;              /* 0xABB */
    Vec3 target;            /* 0xABC */
    s32 unkAC8;             /* 0xAC8 */
    f32 unkACC;             /* 0xACC */
    u8 padAD0[0xB99 - 0xAD0];
    u8 unkB99;              /* 0xB99 */
} PlacedActor;

extern SceneRec *D_0023BD90;
extern u8 D_006D6D70[];
extern Vec3 D_006D7720[];
extern Vec3 D_006D7780[];

/* A model in the room's list of models: whether it is in use, which kind it is and where, and the parameters its sound
   jobs watch. */
typedef struct ListedModel {
    s8 active;              /* 0x000 */
    u8 pad1[0x1C - 1];
    struct ListedModel *next;   /* 0x01C */
    u8 pad20[0x30 - 0x20];
    u8 kind;                /* 0x030 */
    u8 pad31[0x38 - 0x31];
    f32 pos[3];             /* 0x038 */
    u8 pad44[0x92 - 0x44];
    s16 yaw;                /* 0x092 */
    u8 pad94[0x1F0 - 0x94];
    f32 *anchor;            /* 0x1F0: the matrix its sound comes from */
    u8 pad1F4[0x214 - 0x1F4];
    f32 param[3];           /* 0x214 */
} ListedModel;

extern ListedModel *D_0023BDDC;

/* The puzzle lift job: raises or lowers the room's models (up when args[2] is set) by `offset`. */
typedef struct {
    u8 pad0[3];
    u8 type;                /* 0x03 */
    s8 step;                /* 0x04: 0 start, 1 move, 2 finish, 0x63 resume */
    s8 savedStep;           /* 0x05 */
    u8 pad6[0xC - 6];
    s16 offset;             /* 0x0C: how far the models are lifted */
    s16 timer;              /* 0x0E */
    u8 pad10[0x60 - 0x10];
    s32 args[3];            /* 0x60: its time, its event flag and the direction */
} LiftJob;

/* A model of the room's list as the lift moves it: its base height and its height now. */
typedef struct LiftedModel {
    s8 active;              /* 0x00 */
    s8 visible;             /* 0x01 */
    u8 pad2[3];
    u8 kind;                /* 0x05 */
    u8 pad6[0x1C - 6];
    struct LiftedModel *next;   /* 0x1C */
    u8 pad20[0x3C - 0x20];
    f32 y;                  /* 0x3C */
    u8 pad40[0xC4 - 0x40];
    f32 baseY;              /* 0xC4 */
} LiftedModel;
extern u32 D_0023BE14;          /* how many players */
extern DrawObjFull D_00476DD0[];
s32 Char_IsOutOfGame(DrawObjFull *o, s32 a);

/* Moves every visible model of the room's list (except kind 0x1A) to its base height plus the lift's offset. */
#define LIFT_LIST_MODELS(job) \
    do { \
        LiftedModel *m_; \
        m_ = (LiftedModel *)D_0023BDDC; \
        while (m_ != NULL) { \
            if (m_->kind == 0x1A) { \
                m_ = m_->next; \
                continue; \
            } \
            if (m_->active != 0 && m_->visible != 0) { \
                m_->y = m_->baseY + (job)->offset; \
            } \
            m_ = m_->next; \
        } \
    } while (0)

/* The counter job's own data. */
typedef struct {
    s32 flag;               /* 0x00: the event flag it sets at the end */
    s32 last;               /* 0x04: the counter's value when it last looked */
    s32 firstResource;      /* 0x08: the resource of the first child */
    s32 row;                /* 0x0C: the counter's room */
    s32 col;                /* 0x10: and its slot */
    u8 pad14[4];
    void *child[2];         /* 0x18 */
    u8 pad20[8];
    u8 children;            /* 0x28: how many it started */
    u8 started;             /* 0x29 */
} CounterData;

/* A job that follows a counter of the room table D_00472F90 with two child tasks. */
typedef struct {
    u8 pad0[4];
    s8 step;                /* 0x04: 0 start, 1 follow the counter, 2 wait for the children */
    u8 pad5;
    s8 busy;                /* 0x06 */
    u8 pad7[0x60 - 7];
    CounterData d;          /* 0x60 */
} CounterJob;

/* A child task of the counter job. */
typedef struct {
    u8 pad0[4];
    u8 kind;                /* 0x04 */
    u8 pad5;
    u8 resource;            /* 0x06 */
    u8 pad7[0x10 - 7];
    s16 wake;               /* 0x10 */
} CounterChild;

typedef struct { u8 v[2]; } ChildKinds;
extern ChildKinds D_0023A824;   /* the kind of each child */

/* The part of the scene tables (D_00470090) that holds the counters' target values. */
typedef struct {
    u8 pad0[0x2F00];
    s16 target[0x80][0x18];     /* 0x2F00: per room and counter, the value the room's file expects */
} CounterTargets;
u8 resolve_resource_byte_id_table32(u8 id);
void func_006782F0(Thing *t);

extern u32 D_0048AD90[];
void request_bank1_sound_no_owner(s32 pos, s32 id);
s32 build_up_alignment_quaternion_for_one_or_two_modes_candidate(u8 *a, u8 *b, s8 mode);
s32 consume_actor_6d_alignment_local_and_world_deltas_and_commit_matrix_candidate_0069FC90(u8 *o);

typedef struct {
    f32 m[16];
} PoseMat;

/* The model slots' external poses (D_470090). */
typedef struct {
    u8 pad0[0xB20];
    PoseMat pose[1];
} PoseTab;

/* One key of a curve: the value at a frame. */
typedef struct {
    f32 value;
    s32 frame;
} CurveKey;

/* A task that moves a model slot along a curve. */
typedef struct {
    u8 pad0[4];
    u8 unk4;
    u8 pad5;
    u8 slot; /* 0x06 */
    u8 pad7;
    u8 state; /* 0x08 */
    u8 pad9[3];
    s16 frame; /* 0x0C */
    s16 key;   /* 0x0E */
    u8 pad10[0x30 - 0x10];
    PoseMat pose; /* 0x30 */
} CurveTask;

extern PoseTab D_470090;
extern CurveKey *D_0023B338;
extern u8 D_0030659C[];
void bind_model_slot_to_external_pose_and_copy_current_pose(s32 slot, void *pose);
void unbind_model_slot_and_clear_external_pose_pointer(u8 n);

static inline PoseMat *PoseAt(PoseTab *tab, u8 slot) {
    return &tab->pose[slot];
}

typedef struct {
    s32 id;
    s32 flag;
} CategorySixWork;

void func_006AE930(void);
u8 *find_linked_interaction_proxy_kind_one_by_id_candidate(u8 id);
void dispatch_linked_collision_proxy_callback_from_type_high_bit_candidate(u8 *proxy);
extern Vec3 D_00708320[];
extern s16 D_00708390[];
extern s32 D_007083B0[];
void spawn_yaw_pair_and_surface_adjusted_effect3e_candidate(Vec3 *pos, s32 yaw, s32 arg);
extern u8 *D_0070E2A4[];
extern u8 D_0023B370[2];

#ifdef NON_MATCHING /* draft, same behaviour: registers match; the original tests value <= 0x50 once in the delay slot of the first branch, the draft tests it again (186 against 181 instructions) */

void emit_position_bursts_when_room_counter_crosses_eighty_and_zero_candidate(BurstJob_11F0 *j) {
    Vec3 pos = D_006D5D90;
    BurstArgs *a = &j->a;
    s16 value;

    switch (j->step) {
    case 0:
        j->step++;
        a->unk29 = 0;
        a->seen = D_00472F90[a->row][a->col];
        j->count = 0x22;
        j->last = D_00472F90[a->row][a->col];
        return;
    case 1:
        value = D_00472F90[a->row][a->col];
        if (value <= 0) {
            a->flag = 0x11;
            EvFlag_PutAsOurs(a->flag, 1);
            j->step++;
            j->step++;
            request_bank2_sound_remapped(0, 5);
            request_bank2_sound_remapped(0, 0x93);
            spawn_table_counted_directional_type19_effect_burst_candidate(&pos.x, 0, 2);
            return;
        }
        if (value <= 0x50) {
            if (j->warned == 0) {
                j->warned = 1;
                request_bank2_sound_remapped(0, 6);
                request_bank2_sound_remapped(0, 0x93);
            }
            a->flag = 0x10;
            EvFlag_PutAsOurs(a->flag, 1);
            j->step++;
            spawn_table_counted_directional_type19_effect_burst_candidate(&pos.x, 0, 1);
            j->last = value;
            return;
        }
        if (value < j->last) {
            spawn_table_counted_directional_type19_effect_burst_candidate(&pos.x, 0, 0);
            j->last = value;
            request_bank2_sound_remapped(0, 0x93);
        }
        return;
    case 2:
        value = D_00472F90[a->row][a->col];
        if (value <= 0) {
            a->flag = 0x11;
            EvFlag_PutAsOurs(a->flag, 1);
            j->step++;
            request_bank2_sound_remapped(0, 5);
            request_bank2_sound_remapped(0, 0x93);
            spawn_table_counted_directional_type19_effect_burst_candidate(&pos.x, 0, 2);
            return;
        }
        if (value < j->last) {
            spawn_table_counted_directional_type19_effect_burst_candidate(&pos.x, 0, 0);
            j->last = value;
            request_bank2_sound_remapped(0, 0x93);
        }
        return;
    case 3:
        Job_Clear(j);
        return;
    }
}
#endif

/* The same counter task with the other set of effects, sounds and event flags. */
#ifdef NON_MATCHING /* same behaviour, 167 against 162 instructions: the original fills five branch delay slots (the switch compares, the effect call's pointer argument) that ours leaves as nops */
void emit_alternate_position_bursts_on_room_counter_thresholds_candidate(BurstJob *j) {
    BurstTail *a = &j->t;
    Vec3 pos = D_006D5DA0;
    s16 value;

    switch (j->step) {
    case 0:
        j->step++;
        a->unk29 = 0;
        a->args[1] = D_00472F90[a->args[3]][a->args[4]];
        j->count = 0x22;
        j->last = D_00472F90[a->args[3]][a->args[4]];
        return;
    case 1:
        value = D_00472F90[a->args[3]][a->args[4]];
        if (value <= 0) {
            a->args[0] = 0x104;
            EvFlag_PutAsOurs(a->args[0], 1);
            request_bank2_sound_remapped(0, 0x64);
            j->step++;
            j->step++;
            spawn_table_counted_directional_type19_effect_burst_candidate(&pos.x, 0, 4);
            return;
        }
        if (value <= 0x50) {
            if (j->warned == 0) {
                j->warned = 1;
                request_bank2_sound_remapped(0, 0x63);
            }
            a->args[0] = 0x105;
            EvFlag_PutAsOurs(a->args[0], 1);
            j->step++;
            spawn_table_counted_directional_type19_effect_burst_candidate(&pos.x, 0, 3);
            j->last = value;
            return;
        }
        if (value < j->last) {
            spawn_effect62_at_position_with_flag80_candidate(&pos.x);
            j->last = value;
        }
        return;
    case 2:
        value = D_00472F90[a->args[3]][a->args[4]];
        if (value <= 0) {
            a->args[0] = 0x104;
            EvFlag_PutAsOurs(a->args[0], 1);
            j->step++;
            request_bank2_sound_remapped(0, 0x64);
            spawn_table_counted_directional_type19_effect_burst_candidate(&pos.x, 0, 4);
            return;
        }
        if (value < j->last) {
            spawn_effect62_at_position_with_flag80_candidate(&pos.x);
            j->last = value;
        }
        return;
    case 3:
        Job_Clear(j);
        return;
    }
}
#endif

/* Follows one counter of a room: starts two child tasks, wakes them when the counter changes (the second also sounds
   0x8C), and when they are done sets its event flag and ends. */
void track_room_counter_in_two_callback604b30_children_candidate(CounterJob *job) {
    ChildKinds kinds = D_0023A824;
    s16 i;
    CounterChild *child;
    CounterData *d = &job->d;

    switch (job->step) {
    case 0:
        job->step++;
        d->children = 0;
        d->started = 0;
        d->last = D_00472F90[d->row][d->col];
        for (i = 0; i < 2; i++) {
            if ((child = create_callback_task(job, ModelSlot_TurnYByCurve)) != NULL) {
                child->resource = resolve_resource_byte_id_table32(d->firstResource + i);
                child->kind = kinds.v[i];
                d->child[i] = child;
                d->children++;
            }
        }
        break;
    case 1:
        if (D_00472F90[d->row][d->col] <= 0) {
            job->step++;
            break;
        }
        for (i = 0; i < 2; i++) {
            if (d->last != ((CounterTargets *)D_00470090)->target[d->row][d->col]) {
                ((CounterChild *)d->child[i])->wake = 1;
                if (i == 1) {
                    request_bank2_sound_remapped(NULL, 0x8C);
                }
            }
        }
        d->last = D_00472F90[d->row][d->col];
        break;
    case 2:
        if (job->busy == 0) {
            EvFlag_PutAsOurs(d->flag, 1);
            Job_Clear(job);
        }
        break;
    }
}
#ifdef NON_MATCHING /* draft, same behaviour: the flag blocks and compare chain match with -O3,p, which pads case
   labels the original does not pad; the unpadded 3.0.1b103 gets the labels but copies `forward` another way */

/* Runs a class-zero collision proxy on its actor: kinds 3 and 4 start a timed task; 2 14 13 26 27 31 33 and 34 aim
   the actor at the proxy and (for some) set flags; all but 3 and 4 then publish the kind as the actor's pending
   interaction. */
void collision_proxy_dispatch_class_zero_pending_interaction_or_task_mode_candidate(ProxyCmd *c) {
    f32 spE0[3];
    f32 spD0[3];
    f32 spC0[3];
    f32 spB0[3];
    f32 mat[16];
    Vec3 forward = D_006D6D90;
    ProxyActor *a = c->actor;
    s32 who;
    s32 slot;
    s32 pose;

    if (a->unk2 != 0) {
        return;
    }
    who = 0;
    if (is_idle() == 1) {
        who = a->player;
    }
    func_00340310(0, c->yaw, 0, mat);
    flmatGetTrans(spC0, POSE_MATRIX(c->pose));
    switch (c->kind) {
    case 2:
        a->unkAC8 = c->yaw;
        a->unkABB = c->pose;
        flvecApplyMat33(spE0, &D_006D7810[a->unkB99].x, mat);
        func_003404F0(spB0, spC0, spE0);
        flvecNormalize(spE0);
        func_00340310(0, a->yaw, 0, mat);
        flvecApplyMat33(spD0, &forward.x, mat);
        if (flvecInnerProduct(spE0, spD0) <= 0.0f) {
            flvecCopy(&a->target.x, spB0);
            break;
        }
        return;
    case 3:
        slot = c->id1;
        memset(&D_00387670[who][slot], 0, 0x110);
        install_callback_record_in_mode_selected_bank_without_clearing_payload_candidate(slot, 4, D_006D67B0[0], a->player);
        D_00387670[who][slot].args[0] = c->mode1;
        D_00387670[who][slot].args[1] = (s32)c;
        return;
    case 4:
        slot = c->id1;
        memset(&D_00387670[who][slot], 0, 0x110);
        install_callback_record_in_mode_selected_bank_without_clearing_payload_candidate(slot, 3, D_006D67AC[0], a->player);
        D_00387670[who][slot].args[0] = c->mode1;
        D_00387670[who][slot].args[1] = (s32)c;
        return;
    case 14:
        a->unkAC8 = c->yaw;
        a->unkABB = c->pose;
        a->unkAB9 = 0x13;
        flvecApplyMat33(spE0, &D_006D7840.x, mat);
        func_003404F0(&a->target.x, spC0, spE0);
        APPLY_PROXY_FLAG(c->mode1, c->id1);
        APPLY_PROXY_FLAG(c->mode2, c->id2);
        break;
    case 13:
        a->unkAC8 = c->yaw;
        a->unkABB = c->pose;
        a->unkAB9 = 0x13;
        flvecApplyMat33(spE0, &D_006D7860.x, mat);
        func_003404F0(&a->target.x, spC0, spE0);
        APPLY_PROXY_FLAG(c->mode1, c->id1);
        APPLY_PROXY_FLAG(c->mode2, c->id2);
        break;
    case 15:
    case 16:
    case 1:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
        break;
    case 26:
    case 27:
        a->unkAC8 = c->yaw;
        a->unkABB = c->pose;
        pose = a->unkB99 + (c->kind - 0x1A) * 2;
        flvecApplyMat33(spE0, &D_006D7880[pose].x, POSE_MATRIX(c->pose));
        func_003404F0(&a->target.x, spC0, spE0);
        break;
    case 31:
        a->unkAC8 = c->yaw;
        a->unkABB = c->pose;
        flvecApplyMat33(spE0, &D_006D78B0.x, POSE_MATRIX(c->pose));
        func_003404F0(&a->target.x, spC0, spE0);
        break;
    case 33:
        a->unkAC8 = c->yaw;
        a->unkABB = c->pose;
        a->unkAB9 = 0x2E;
        flmatGetTrans(spC0, POSE_MATRIX(c->pose));
        flvecApplyMat33(spE0, &D_006D7600[c->matrix].x, POSE_MATRIX(c->pose));
        func_003404F0(&a->target.x, spC0, spE0);
        APPLY_PROXY_FLAG(c->mode1, c->id1);
        APPLY_PROXY_FLAG(c->mode2, c->id2);
        break;
    case 34:
        a->unkAC8 = c->yaw;
        a->unkABB = c->pose;
        flvecApplyMat33(spE0, &D_006D78C0.x, POSE_MATRIX(c->pose));
        func_003404F0(spB0, spC0, spE0);
        flvecNormalize(spE0);
        func_00340310(0, a->yaw, 0, mat);
        flvecApplyMat33(spD0, &forward.x, mat);
        if (flvecInnerProduct(spE0, spD0) <= 0.0f) {
            flvecCopy(&a->target.x, spB0);
            APPLY_PROXY_FLAG(c->mode1, c->id1);
            APPLY_PROXY_FLAG(c->mode2, c->id2);
            break;
        }
        return;
    default:
        return;
    }
    publish_actor_pending_interaction_code_candidate(a, (u8)c->kind);
}
#endif

/* Puts the actor in action 7, substate 1 or 0 depending on a threshold in its field at 0xAD0. */
void set_actor_primary_seven_and_substate(Thing *t) {
    t->act[0] = 7;
    if (FIELD(t, u8, 0xAD0) >= 0x10) {
        t->act[1] = 1;
    } else {
        t->act[1] = 0;
    }
}

/* Puts the actor in action 3, substate 2, when the flag is 0. */
void conditionally_enter_actor_primary_three(Thing *t, s32 flag) {
    switch ((u8)flag) {
    case 0:
        t->act[0] = 3;
        t->act[1] = 2;
        t->act[2] = 0;
        t->act[3] = 0;
        func_006782F0(t);
        break;
    }
}

/* Copies the actor's position into its matrix when it is in action 1, substate 7, and rebuilds its up-direction
   alignment. */
void refresh_actor_6d_alignment_quaternion_and_commit_movement_candidate(Thing *t) {
    if (t->act[0] == 1 && t->act[1] == 7) {
        t->mtx[12] = t->pos[0];
        t->mtx[13] = t->pos[1];
        t->mtx[14] = t->pos[2];
    }
    build_up_alignment_quaternion_for_one_or_two_modes_candidate((u8 *)t + 0xD18, (u8 *)t + 0xD00, FIELD(t, s8, 0xBA3));
    consume_actor_6d_alignment_local_and_world_deltas_and_commit_matrix_candidate_0069FC90((u8 *)t);
}

/* Puts the actor in action 1, substate 8. */
void select_actor_6d_primary_one_secondary(Thing *t) {
    t->act[0] = 1;
    t->act[1] = 8;
    t->act[2] = 0;
    t->act[3] = 0;
}

/* Places an actor where the last scene record of a category says (position, facing, action and timer by the record's
   kind) and sets the record's event flag; kind 6 also publishes interaction 0xB. */
void place_actor_from_last_matching_category_one_scene_record_candidate(PlacedActor *o, s32 category) {
    SceneRec *rec;
    SceneRec *last;
    f32 mat[16];
    f32 dir[3];

    if (D_0023BD88 == 0x80) {
        return;
    }
    rec = D_0023BD90;
    last = NULL;
    while (rec != NULL) {
        if (rec->type != 1) {
            rec = rec->next;
            continue;
        }
        if (rec->category != (u8)category) {
            rec = rec->next;
            continue;
        }
        last = rec;
        rec = rec->next;
    }
    if (last == NULL) {
        return;
    }
    o->action = D_006D6D70[last->kind];
    if (last->flag != 0xFFFF) {
        EvFlag_PutAsOurs(last->flag, 1);
        o->action = 0x31;
    }
    switch (last->kind) {
    case 0:
    case 7:
        o->yaw = o->unkAC8 = last->yaw;
        o->target = last->pos;
        o->pos = o->target;
        o->unkACC = last->timer;
        break;
    case 1:
        o->yaw = o->unkAC8 = last->yaw - 0x8000;
        func_00340310(0, o->yaw, 0, mat);
        flvecApplyMat33(dir, &D_006D7720[o->unkB99].x, mat);
        func_003404F0(&o->pos.x, &last->pos.x, dir);
        o->target = o->pos;
        o->unkACC = 0.0f;
        o->unkABB = last->pose;
        break;
    case 2:
    case 3:
        o->yaw = o->unkAC8 = last->yaw;
        func_00340310(0, o->yaw, 0, mat);
        flvecApplyMat33(dir, &D_006D7780[o->unkB99].x, mat);
        func_003404F0(&o->pos.x, &last->pos.x, dir);
        o->target = o->pos;
        o->unkACC = last->timer;
        break;
    case 4:
    case 5:
        o->yaw = o->unkAC8 = last->yaw;
        func_00340310(0, o->yaw, 0, mat);
        flvecApplyMat33(dir, &D_006D7780[o->unkB99].x, mat);
        func_003404F0(&o->pos.x, &last->pos.x, dir);
        o->target = o->pos;
        o->unkACC = last->timer;
        break;
    case 6:
        o->yaw = o->unkAC8 = last->yaw;
        o->target = last->pos;
        o->pos = o->target;
        publish_actor_pending_interaction_code_candidate(o, 0xB);
        return;
    }
    o->placed = 1;
}

/* Task that slides a model slot along its x axis by a fixed curve, as many steps a frame as the difficulty setting
   asks for, then gives the pose back. */
/* match: the original reads the step limit again on every pass, so loop-invariant motion is off. */
#pragma push
#pragma opt_loop_invariants off
void tick_slot_x_curve(CurveTask *task) {
    PoseTab *poses = &D_470090;
    CurveKey *k;
    s8 i;
    f32 x;

    switch (task->state) {
    case 0:
        task->state++;
        task->frame = 0;
        task->key = 0;
        task->unk4 = 3;
        task->pose = poses->pose[task->slot];
        bind_model_slot_to_external_pose_and_copy_current_pose(task->slot, &task->pose);
        break;
    case 1:
        for (i = 0; i < D_0030659C[0] + 1; i++) {
            k = &D_0023B338[task->key];
            x = (k[1].value - k[0].value) * (f32)(task->frame - k[0].frame) / (f32)(k[1].frame - k[0].frame);
            x += k[0].value;
            task->frame++;
            if (k[1].frame <= task->frame) {
                k++;
                task->key++;
            }
            if (k[1].frame < 0) {
                task->state++;
            }
            {
                f32 *m = PoseAt(poses, task->slot)->m;

                task->pose.m[12] = m[12] + x;
            }
            task->pose.m[13] = PoseAt(poses, task->slot)->m[13];
            task->pose.m[14] = PoseAt(poses, task->slot)->m[14];
            task->pose.m[15] = PoseAt(poses, task->slot)->m[15];
        }
        break;
    case 2:
        unbind_model_slot_and_clear_external_pose_pointer(task->slot);
        poses->pose[task->slot] = task->pose;
        func_005436F0(task);
        break;
    }
}
#pragma pop

/* Runs the lift of a puzzle room while a player is in room 0x3E: it raises or lowers the room's models, and when its
   time is up sets its event flag and ends. */
#ifdef NON_MATCHING /* REG-ONLY, 17 words off: same 193 instructions; in the group loop the original keeps the group counter in a2, the constant 5 in a1 and the model offset in a0, mine uses t0, a0 and a1 */
void tick_actor_category_five_scene_and_actor_vertical_offset_candidate(LiftJob *job) {
    s32 *args = job->args;
    u8 *scene = D_00470090;
    s32 i;
    s32 occupied = 0;
    s32 j;
    s32 g;

    for (i = 0; i < D_0023BE14; i++) {
        if (D_00476DD0[i].unk1E2 == 0x3E && (Char_IsOutOfGame(&D_00476DD0[i], 0) & 0xFF) == 0) {
            occupied = 1;
        }
    }
    if (!occupied) {
        job->step = 2;
    }
    switch (job->step) {
    case 0:
        job->step++;
        job->savedStep = job->step;
        job->timer = args[0];
        job->type = 0x63;
        if (args[2]) {
            job->offset = -2000;
        } else {
            job->offset = 0;
        }
        LIFT_LIST_MODELS(job);
        break;
    case 1:
        if (args[2]) {
            job->offset += 10;
            if (job->offset >= 0x76C) {
                job->offset = 0x44C;
            }
        } else {
            job->offset -= 10;
            if (job->offset < -0x1067) {
                job->offset = -0xBB8;
            }
        }
        for (g = 0; g < scene[3]; g++) {
            u8 *group = scene + g;
            u8 *first = group + 0x2B20;
            u8 *count = group + 4;

            for (j = 0; j < *count; j++) {
                s32 model = *first + j;

                if (model != 5) {
                    ((f32 *)(scene + (model << 6) + 0xB20))[13] = ((f32 *)(scene + (model << 6) + 0x4D30))[13] + job->offset;
                }
            }
        }
        LIFT_LIST_MODELS(job);
        if (--job->timer > 0) {
            break;
        }
        job->step++;
        /* fall through */
    case 2:
        EvFlag_PutAsOurs(args[1], 1);
        Job_Clear(job);
        break;
    case 0x63:
        job->step = job->savedStep;
        job->type = 0x63;
        break;
    }
}
#endif

/* Starts the category-6 actor's link with the selected player: plays its sound and records the player in the
   linked proxy. */
void start_actor_category_six_selected_player(Thing *t) {
    u8 *proxy;
    CategorySixWork *w = (CategorySixWork *)((u8 *)t + 0x60);

    func_006AE930();
    request_bank2_sound_remapped(NULL, 0xB8);
    proxy = find_linked_interaction_proxy_kind_one_by_id_candidate(0);
    *(s32 *)(proxy + 0x44) = w->id;
    *(s32 *)(proxy + 0x48) = *(u8 *)0x48BF7D + 1;
    *(DrawObjFull **)(proxy + 0x34) = &D_00476DD0[*(u8 *)0x48BF7D];
    proxy[0x3E] = proxy[0x31];
    PlayerFlag_Put(w->flag, 1, t->parts[12]);
    dispatch_linked_collision_proxy_callback_from_type_high_bit_candidate(proxy);
}

/* Spawns the effect for each of the five optional slot indices (1-based) a job carries, then clears the job. */
void emit_actor_category_seven_five_optional(s32 *j) {
    s32 i;
    s32 n;
    s32 k;

    for (i = 0; i < 5; i++) {
        n = j[0x60 / 4 + i];
        if (n != 0) {
            k = n - 1;
            spawn_yaw_pair_and_surface_adjusted_effect3e_candidate(&D_00708320[k], D_00708390[k], D_007083B0[k]);
        }
    }
    Job_Clear(j);
}

/* Tells whether four code digits match the four digits stored in the task. */
s32 compare_four_task_digit_bytes_against(u8 *task, u8 *code) {
    if (code[0] == task[0x14] && code[1] == task[0x16] && code[2] == task[0x18] && code[3] == task[0x1A]) {
        return 1;
    }
    return 0;
}

/* Builds the four entries of the code menu's table: a mark that shows the selected one and a glyph for each digit. */
void write_four_digit_template_glyphs(Thing *t) {
    s32 i;
    u8 *tbl;
    u8 *e;
    s32 mark;
    u16 base;
    u16 g;

    tbl = D_0070E2A4[0];
    for (i = 0; i < 4; i++) {
        mark = 0x37;
        if (i == t->unk12) {
            mark = 0x31;
        }
        e = tbl + i * 6;
        e[8] = mark;
        base = (u16)(D_0023B370[0] << 8) | D_0023B370[1];
        g = base + ((u8 *)t + i * 2)[0x14];
        e[0xA] = g >> 8;
        e[0xB] = g;
    }
}

/* Job step: waits for scene flag 0x8000, plays sound 0x38 once and ends the job. */
void wait_actor_category_twenty_scene_flag(Job *j) {
    switch (j->step) {
    case 0:
        if (D_0048AD90[0] & 0x8000) {
            request_bank1_sound_no_owner(0, 0x38);
            j->step = 1;
        }
        break;
    case 1:
        Job_Clear(j);
        break;
    }
}
