/* BOTH GAMES | game > not sorted yet > place_actor_from_scene_record.c */
/* Not sorted yet. */

#include "common.h"
#include "object.h"
#include "game.h"
#include "job.h"
#include "zone_interaction.h"
#include "item.h"
#include "message.h"
#include "gamedecl.h"
#include "savedtarget.h"
#include "thing.h"
#include "ver.h"
#include "effect.h"
#include "vu0.h"
#include "options.h"

/* A label the code reads by its absolute address. */
extern u8 D_0048AD9C[];
extern u8 D_0048BF7D[];

void EvFlag_PutAsOurs(s32 id, s32 on);
void PlayerFlag_Put(s32 id, s32 on, u8 player);
void Job_Clear(void *j);
void Actor_QueueReaction(void *o, u8 code);

extern s16 gRoomCounters[0x80][0x18];  /* the scenario's halfword table: [row][column] */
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
void Effect_Spawn62AtPoint(f32 *pos);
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
    u8 padACC[VER(0xB99, 0xB99) - VER(0xACC, 0xACC)];
    u8 unkB99;              /* 0xB99 */
} ProxyActor;

extern Vec3 D_006D7810[];
extern Vec3 D_006D7840;
extern Vec3 D_006D7860;
extern Vec3 D_006D7880[];
extern Vec3 D_006D78B0;
extern Vec3 D_006D78C0;
extern Vec3 D_006D7600[];
extern Vec3 D_006D6D90;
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
            if (is_session_offline() == 1) { \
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
    u8 padAD0[VER(0xB99, 0xBB1) - 0xAD0];
    u8 unkB99;              /* 0xB99 / 0xBB1 */
} PlacedActor;

extern SceneRec *gZoneList;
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
extern DrawObjFull gPlayers[];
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

/* A job that follows a counter of the room table gRoomCounters with two child tasks. */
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
void ModelSlot_TurnYByCurve(void *t);
void Zombie_SetWait();

extern u32 gEventFlags[];
void request_bank1_sound_no_owner(s32 pos, s32 id);
s32 build_up_alignment_quaternion_for_one_or_two_modes_candidate(u8 *a, u8 *b, s8 mode);
s32 GiantSpider_ApplyMovement(u8 *o);

typedef struct {
    f32 m[16];
} PoseMat;

/* The model slots' external poses (D_470090). */
typedef struct {
    u8 pad0[VER(0xB20, 0xB20)];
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
extern u8 gOptionsHalfRate[];
void bind_model_slot_to_external_pose_and_copy_current_pose(s32 slot, void *pose);
void unbind_model_slot_and_clear_external_pose_pointer(u8 n);

/* File 1 only. */
static inline PoseMat *PoseAt(PoseTab *tab, u8 slot) {
    return &tab->pose[slot];
}

typedef struct {
    s32 id;
    s32 flag;
} CategorySixWork;

void close_status_menu(void);
u8 *find_linked_interaction_proxy_kind_one_by_id_candidate(u8 id);
void dispatch_linked_collision_proxy_callback_from_type_high_bit_candidate(u8 *proxy);
extern Vec3 D_00708320[];
extern s16 D_00708390[];
extern s32 D_007083B0[];
void Effect_SpawnThreeAtSpot(Vec3 *pos, s32 yaw, s32 arg);
extern u8 *D_0070E2A4[];
extern u8 D_0023B370[2];

#ifdef NON_MATCHING /* draft, same behaviour: registers match; the original tests value <= 0x50 once in the delay slot of the first branch, the draft tests it again (186 against 181 instructions) */

#ifdef VERSION_F1
/* A job that watches one of the room's counters. Each time it drops it makes a burst of effects and a sound; at 80
   or below it warns once and sets event flag 16; at 0 it sets event flag 17, makes a bigger burst and ends.
   File 1 only. */
void Job_WatchRoomCounterWithBurstsA(BurstJob_11F0 *j) {
    Vec3 pos = D_006D5D90;
    BurstArgs *a = &j->a;
    s16 value;

    switch (j->step) {
    case 0:
        j->step++;
        a->unk29 = 0;
        a->seen = gRoomCounters[a->row][a->col];
        j->count = 0x22;
        j->last = gRoomCounters[a->row][a->col];
        return;
    case 1:
        value = gRoomCounters[a->row][a->col];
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
        value = gRoomCounters[a->row][a->col];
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
#endif

/* The same job as Job_WatchRoomCounterWithBurstsA with another set of effects, sounds and event flags (0x105 at 80,
   0x104 at 0). A draft: 5 instructions more than the original.
   File 1 only. */
#ifdef NON_MATCHING /* same behaviour, 167 against 162 instructions: the original fills five branch delay slots (the switch compares, the effect call's pointer argument) that ours leaves as nops */
#ifdef VERSION_F1
void Job_WatchRoomCounterWithBurstsB(BurstJob *j) {
    BurstTail *a = &j->t;
    Vec3 pos = D_006D5DA0;
    s16 value;

    switch (j->step) {
    case 0:
        j->step++;
        a->unk29 = 0;
        a->args[1] = gRoomCounters[a->args[3]][a->args[4]];
        j->count = 0x22;
        j->last = gRoomCounters[a->args[3]][a->args[4]];
        return;
    case 1:
        value = gRoomCounters[a->args[3]][a->args[4]];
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
            Effect_Spawn62AtPoint(&pos.x);
            j->last = value;
        }
        return;
    case 2:
        value = gRoomCounters[a->args[3]][a->args[4]];
        if (value <= 0) {
            a->args[0] = 0x104;
            EvFlag_PutAsOurs(a->args[0], 1);
            j->step++;
            request_bank2_sound_remapped(0, 0x64);
            spawn_table_counted_directional_type19_effect_burst_candidate(&pos.x, 0, 4);
            return;
        }
        if (value < j->last) {
            Effect_Spawn62AtPoint(&pos.x);
            j->last = value;
        }
        return;
    case 3:
        Job_Clear(j);
        return;
    }
}
#endif
#endif

#ifdef VERSION_F1
/* Follows one counter of the room: starts two child tasks, wakes them whenever the counter changes (the second one
   also sounds 0x8C), and when they are done sets its event flag and ends.
   File 1 only. */
void Job_FollowRoomCounterWithTwoTasks(CounterJob *job) {
    ChildKinds kinds = D_0023A824;
    s16 i;
    CounterChild *child;
    CounterData *d = &job->d;

    switch (job->step) {
    case 0:
        job->step++;
        d->children = 0;
        d->started = 0;
        d->last = gRoomCounters[d->row][d->col];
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
        if (gRoomCounters[d->row][d->col] <= 0) {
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
        d->last = gRoomCounters[d->row][d->col];
        break;
    case 2:
        if (job->busy == 0) {
            EvFlag_PutAsOurs(d->flag, 1);
            Job_Clear(job);
        }
        break;
    }
}

void animate_y_translation_child_and_set_selector_scenario_flag_candidate(void *t);
void *Effect_Spawn(void *m, void *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);
void Effect_SetTint(void *p, f32 r, f32 g, f32 b);
void Effect_UpdateSimple(void *e);
extern f32 D_00239D64;
extern f32 D_00239CF0;
extern f32 D_00239D7C;
extern u8 D_006D5F00[];
extern u8 D_006D5F0C[];

/* Starts a child that lowers a room model. With scenario flag 0x10000000 (counter slot 0xB) or 0x40000000 (slot
   0xC) set, it wakes the child as kind 0x7D or 0x7F one time in 16, and moves on either way; then on flag 0x20000000
   or 0x80000000 spawns a tinted effect 0x61 at one of two spots; when the child is done it sets its event flag and
   ends.
   File 1 only. */
void Job_DropRoomModelByChance(CounterJob *job) {
    CounterData *d = &job->d;
    CounterChild *child;
    void *e;
    s16 r;

    switch (job->step) {
    case 0:
        job->step++;
        d->children = 0;
        d->started = 0;
        d->last = gRoomCounters[d->row][d->col];
        if ((child = create_callback_task(job, animate_y_translation_child_and_set_selector_scenario_flag_candidate)) != NULL) {
            child->resource = resolve_resource_byte_id_table32(d->firstResource);
            d->child[0] = child;
            d->children++;
        }
        break;
    case 1:
        if (((Job *)job)->args[4] == 0xB) {
            if (*(u32 *)D_0048AD9C & 0x10000000) {
                r = random_number(1) % 16;
                if (r == 1) {
                    job->step++;
                    child = d->child[0];
                    child->wake = 1;
                    child->kind = 0x7D;
                } else {
                    job->step++;
                }
                break;
            }
        }
        if (((Job *)job)->args[4] == 0xC) {
            if (*(u32 *)D_0048AD9C & 0x40000000) {
                r = random_number(1) % 16;
                if (r == 1) {
                    job->step++;
                    child = d->child[0];
                    child->wake = 1;
                    child->kind = 0x7F;
                } else {
                    job->step++;
                }
            }
        }
        break;
    case 2:
        if (*(u32 *)D_0048AD9C & 0x20000000) {
            job->step++;
            e = Effect_Spawn(NULL, D_006D5F00, 2, 0x61, 0, 0x1A1D3, Effect_UpdateSimple);
            if (e != NULL) {
                Effect_SetTint(e, D_00239D64, D_00239CF0, D_00239D7C);
            }
        } else if (*(u32 *)D_0048AD9C & 0x80000000) {
            job->step++;
            e = Effect_Spawn(NULL, D_006D5F0C, 2, 0x61, 0, 0x1A1D3, Effect_UpdateSimple);
            if (e != NULL) {
                Effect_SetTint(e, D_00239D64, D_00239CF0, D_00239D7C);
            }
        }
        break;
    case 3:
        if (job->busy == 0) {
            EvFlag_PutAsOurs(d->flag, 1);
            Job_Clear(job);
        }
        break;
    }
}
#endif
#ifdef NON_MATCHING /* draft, same behaviour: the flag blocks and compare chain match with -O3,p, which pads case
   labels the original does not pad; the unpadded 3.0.1b103 gets the labels but copies `forward` another way */

#ifdef VERSION_F1
/* Starts what a zone of a given kind asks of the character that steps into it: kinds 3 and 4 start a timed job;
   kinds 2, 13, 14, 26, 27, 31, 33 and 34 aim the character at the zone (some also set flags); every kind but 3 and
   4 then queues the kind as the character's reaction.
   File 1 only. */
void Zone_StartInteractionForCharacter(ProxyCmd *c) {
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
    if (is_session_offline() == 1) {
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
        memset(&gJobs[who][slot], 0, 0x110);
        install_callback_record_in_mode_selected_bank_without_clearing_payload_candidate(slot, 4, D_006D67B0[0], a->player);
        gJobs[who][slot].args[0] = c->mode1;
        gJobs[who][slot].args[1] = (s32)c;
        return;
    case 4:
        slot = c->id1;
        memset(&gJobs[who][slot], 0, 0x110);
        install_callback_record_in_mode_selected_bank_without_clearing_payload_candidate(slot, 3, gZoneInteractionJob[0], a->player);
        gJobs[who][slot].args[0] = c->mode1;
        gJobs[who][slot].args[1] = (s32)c;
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
    Actor_QueueReaction(a, (u8)c->kind);
}
#endif
#endif

#ifdef VERSION_F1
/* Puts the character in action 7, step 1 when its door id is 16 or more and step 0 otherwise.
   File 1 only. */
void Char_StartAction7ByDoorId(Thing *t) {
    t->act[0] = 7;
    if ((u8)t->doorId >= 0x10) {
        t->act[1] = 1;
    } else {
        t->act[1] = 0;
    }
}

/* When the flag is 0, puts the zombie in action 3, step 2 and makes it wait.
   File 1 only. */
void Zombie_StartAction3IfFlagZero(Thing *t, s32 flag) {
    switch ((u8)flag) {
    case 0:
        t->act[0] = 3;
        t->act[1] = 2;
        t->act[2] = 0;
        t->act[3] = 0;
        Zombie_SetWait(t);
        break;
    }
}

/* Rebuilds the giant spider's up-direction alignment and applies its movement; in action 1, step 7 it first copies
   its position into its matrix.
   File 1 only. */
void GiantSpider_AlignAndMove(Thing *t) {
    if (t->act[0] == 1 && t->act[1] == 7) {
        t->mtx[12] = t->pos[0];
        t->mtx[13] = t->pos[1];
        t->mtx[14] = t->pos[2];
    }
    build_up_alignment_quaternion_for_one_or_two_modes_candidate((u8 *)t + 0xD18, (u8 *)t + 0xD00, FIELD(t, s8, 0xBA3));
    GiantSpider_ApplyMovement((u8 *)t);
}

/* Puts the giant spider in action 1, step 8.
   File 1 only. */
void GiantSpider_StartAction1Step8(Thing *t) {
    t->act[0] = 1;
    t->act[1] = 8;
    t->act[2] = 0;
    t->act[3] = 0;
}
#endif

#ifdef VERSION_F1
/* A zone record of kind 0: a spot on one of the room's models. */
typedef struct ModelZone {
    u8 pad0[0x28 - 0x0];
    struct ModelZone *next; /* 0x28 */
    u8 pad2C[0x30 - 0x2C];
    u8 type;                /* 0x30 */
    u8 pad31[0x40 - 0x31];
    s32 category;           /* 0x40 */
    u8 pad44[0x4C - 0x44];
    s32 pose;               /* 0x4C */
    s32 spot;               /* 0x50 */
    u8 pad54[0x58 - 0x54];
    s32 yaw;                /* 0x58 */
    u8 pad5C[0x60 - 0x5C];
    s32 kind;               /* 0x60 */
} ModelZone;

extern u16 D_0048AFB4[][6];
static inline s32 IsFlagged(u16 set, s32 mask) {
    return set & mask;
}
extern u8 D_0023A8F0[];
extern Vec3 D_006D7630[];

/* Places a character on the last kind-0 zone of a category: on its room model's pose, moved by the zone's spot
   offset, facing the zone's way. The zone's own kind picks the action (and a wait of 168 for kinds 1 and 3, or for
   kind 0 once the room's switch for the category is done or in mode 5).
   File 1 only. */
void Actor_PlaceAtModelZone(PlacedActor *o, s32 category, s32 mode) {
    ModelZone *rec;
    ModelZone *last;
    f32 dir[3];

    if (gFreeZoneCount == 0x80) {
        return;
    }
    rec = (ModelZone *)gZoneList;
    last = NULL;
    while (rec != NULL) {
        if (rec->type != 0) {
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
    flmatGetTrans(&o->pos.x, POSE_MATRIX(last->pose));
    o->unkABB = last->pose;
    switch (last->kind) {
    case 0:
        if (IsFlagged(D_0048AFB4[gOptions.room][0], 1 << last->category)) {
            o->unkACC = 168.0f;
            o->action = D_0023A8F0[last->spot] + 0x1F;
        } else if ((u8)mode == 5) {
            o->unkACC = 168.0f;
            o->action = D_0023A8F0[last->spot] + 0x1F;
        } else {
            o->action = D_0023A8F0[last->spot] + 1;
        }
        break;
    case 1:
        if ((u8)mode == 5) {
            o->unkACC = 168.0f;
            o->action = 0x2F;
        } else {
            o->unkACC = 168.0f;
            o->action = 0x1A;
        }
        break;
    case 2:
        break;
    case 3:
        if ((u8)mode == 5) {
            o->unkACC = 168.0f;
            o->action = 0x30;
        } else {
            o->unkACC = 168.0f;
            o->action = 0x29;
        }
        break;
    }
    if (o->action == 0x1A || o->action == 0x29) {
        flvecApplyMat33(dir, &D_006D7630[last->spot].x, POSE_MATRIX(last->pose));
    } else {
        flvecApplyMat33(dir, &D_006D7600[last->spot].x, POSE_MATRIX(last->pose));
    }
    func_003404F0(&o->pos.x, &o->pos.x, dir);
    o->yaw = o->unkAC8 = last->yaw;
    o->target = o->pos;
    o->placed = 1;
}
#endif

/* Places a character where the last kind-1 zone of a category says (position, facing, action and timer by the
   zone's own kind) and sets the zone's event flag; zone kind 6 also queues reaction 11.
   Both games. */
void Actor_PlaceFromScenarioRecord(PlacedActor *o, s32 category) {
    SceneRec *rec;
    SceneRec *last;
    f32 mat[16];
    f32 dir[3];

    if (gFreeZoneCount == 0x80) {
        return;
    }
    rec = gZoneList;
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
    case VER(3, 4):   /* File 2 pairs kinds 2 and 4, and 3 and 5 */
        o->yaw = o->unkAC8 = last->yaw;
        func_00340310(0, o->yaw, 0, mat);
        flvecApplyMat33(dir, &D_006D7780[o->unkB99].x, mat);
        func_003404F0(&o->pos.x, &last->pos.x, dir);
        o->target = o->pos;
        o->unkACC = last->timer;
        break;
    case VER(4, 3):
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
        Actor_QueueReaction(o, 0xB);
        return;
    }
    o->placed = 1;
}

#pragma push
#pragma opt_loop_invariants off
/* A task that slides one room model along its x axis by a fixed curve (as many steps a frame as the half-rate
   option asks for), then gives its pose back.
   File 1 only. */
#ifdef VERSION_F1
/* match: the original reads the step limit again on every pass, so loop-invariant motion is off. */
void Task_SlideRoomModelAlongX(CurveTask *task) {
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
        for (i = 0; i < gOptionsHalfRate[0] + 1; i++) {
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
        Task_Free(task);
        break;
    }
}
#endif
#pragma pop

extern CurveKey *D_0023B33C;

#pragma push
#pragma opt_loop_invariants off
/* A task that slides one room model along its y axis by a fixed curve (D_0023B33C, as many steps a frame as the
   half-rate option asks for), with sound 0xB2 when it starts, then gives its pose back.
   File 1 only. */
#ifdef VERSION_F1
/* match: as in Task_SlideRoomModelAlongX, the step limit is read again on every pass. */
void Task_SlideRoomModelAlongY(CurveTask *task) {
    PoseTab *poses = &D_470090;
    CurveKey *k;
    s8 i;
    f32 y;

    switch (task->state) {
    case 0:
        task->state++;
        task->frame = 0;
        task->key = 0;
        task->unk4 = 3;
        request_bank2_sound_remapped(NULL, 0xB2);
        task->pose = poses->pose[task->slot];
        bind_model_slot_to_external_pose_and_copy_current_pose(task->slot, &task->pose);
        break;
    case 1:
        for (i = 0; i < gOptionsHalfRate[0] + 1; i++) {
            k = &D_0023B33C[task->key];
            y = (k[1].value - k[0].value) * (f32)(task->frame - k[0].frame) / (f32)(k[1].frame - k[0].frame);
            y += k[0].value;
            task->frame++;
            if (k[1].frame <= task->frame) {
                k++;
                task->key++;
            }
            if (k[1].frame < 0) {
                task->state++;
            }
            task->pose.m[12] = PoseAt(poses, task->slot)->m[12];
            {
                f32 *m = PoseAt(poses, task->slot)->m;

                task->pose.m[13] = m[13] + y;
            }
            task->pose.m[14] = PoseAt(poses, task->slot)->m[14];
            task->pose.m[15] = PoseAt(poses, task->slot)->m[15];
        }
        break;
    case 2:
        unbind_model_slot_and_clear_external_pose_pointer(task->slot);
        poses->pose[task->slot] = task->pose;
        Task_Free(task);
        break;
    }
}
#endif
#pragma pop

/* Runs the lift of a puzzle room while a player is in room 62: it raises or lowers the room's models, and when its
   time is up sets its event flag and ends. A draft: the same instructions, other registers.
   File 1 only. */
#ifdef NON_MATCHING /* REG-ONLY, 17 words off: same 193 instructions; in the group loop the original keeps the group counter in a2, the constant 5 in a1 and the model offset in a0, mine uses t0, a0 and a1 */
#ifdef VERSION_F1
void Job_MoveRoomLift(LiftJob *job) {
    s32 *args = job->args;
    u8 *scene = D_00470090;
    s32 i;
    s32 occupied = 0;
    s32 j;
    s32 g;

    for (i = 0; i < D_0023BE14; i++) {
        if (gPlayers[i].room == 0x3E && (Char_IsOutOfGame(&gPlayers[i], 0) & 0xFF) == 0) {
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
#endif

#ifdef VERSION_F1
/* Starts the link between this actor and the player: closes the status menu, plays sound 184, stores the actor and
   the player in the zone of kind 1 with id 0, sets a player flag and runs the zone's function.
   File 1 only. */
void Zone_StartKind1ForPlayer(Thing *t) {
    u8 *proxy;
    CategorySixWork *w = (CategorySixWork *)((u8 *)t + 0x60);

    close_status_menu();
    request_bank2_sound_remapped(NULL, 0xB8);
    proxy = find_linked_interaction_proxy_kind_one_by_id_candidate(0);
    *(s32 *)(proxy + 0x44) = w->id;
    *(s32 *)(proxy + 0x48) = *(u8 *)D_0048BF7D + 1;
    *(DrawObjFull **)(proxy + 0x34) = &gPlayers[*(u8 *)D_0048BF7D];
    proxy[0x3E] = proxy[0x31];
    PlayerFlag_Put(w->flag, 1, t->parts[12]);
    dispatch_linked_collision_proxy_callback_from_type_high_bit_candidate(proxy);
}

/* Spawns the three-part effect at a table spot for each of the job's five numbers that is set (1 based), then ends
   the job.
   File 1 only. */
void Job_SpawnEffectTripleList(s32 *j) {
    s32 i;
    s32 n;
    s32 k;

    for (i = 0; i < 5; i++) {
        n = j[0x60 / 4 + i];
        if (n != 0) {
            k = n - 1;
            Effect_SpawnThreeAtSpot(&D_00708320[k], D_00708390[k], D_007083B0[k]);
        }
    }
    Job_Clear(j);
}

typedef struct CodeLockTask {
    u8 unk0[4];
    s8 step;            /* 0x04 */
    u8 unk5[7];
    s16 timer;          /* 0x0C */
    u8 unkE[4];
    s16 cursor;         /* 0x12 */
    s16 digits[4];      /* 0x14 */
    u8 unk1C[0x44];
    s32 flag;           /* 0x60 */
    s32 solved;         /* 0x64 */
    s32 unk68;
    s32 camera;         /* 0x6C */
    s32 text;           /* 0x70 */
} CodeLockTask;

extern u8 gRoomCamerasCurrent[];
extern u32 D_0048AD90[];
extern u32 D_0048AC14[];
extern u8 D_0048C019[];
extern u8 D_00708220[][4];
s32 test_selected_control_lock_byte_or_player_BA0_mask80000_candidate(void);
void RoomCamera_ReleaseForced(void);
void publish_selected_notification_ID_duration_and_active_record_candidate(u8 id, u16 duration);
void initialize_confirmation_selection_and_register_draw_callback_candidate(void *task, s8 side);
void display_indexed_task_message_and_two_confirmation_strings_candidate(s32 message, u16 color);
void display_indexed_task_message_without_extra_parameter_candidate(s32 index, s32 a);
void display_at_most_two_resource_pointer_lines_at_coordinates_candidate(void *lines, s32 a, s32 b, s32 x, s32 y);
s8 tick_confirmation_input_and_route_parent_task_phase_candidate(void *task, s32 yes, s32 no);
void TimedText_ShowMode0(u16 id, s32 frames);
void Job_ReleaseCameraAndPlayerFlag(void *task);
void CodeEntry_EditDigitsAndWriteGlyphs(struct CodeLockTask *task, s32 max, s32 cancelStep, s32 msg);
s32 CodeEntry_DigitsMatch(u8 *task, u8 *code);
void CodeEntry_WriteGlyphs(Thing *t);
/* Runs the four-digit code lock of camera 9: asks first, lets the player enter the digits (with a hint when event
   flag 7 is set), then compares them with one of four codes chosen by room flags. The right code sets its event flag
   and flag 0x97; a wrong one, a refusal or the player being busy ends the task.
   File 1 only. */
void Task_RunCodeEntryWithHint(CodeLockTask *task) {
    s32 sel;

    if ((gPlayers[gGamePlayerNo[0]].status & 0x20000) ||
        test_selected_control_lock_byte_or_player_BA0_mask80000_candidate()) {
        task->step = 7;
        if (gRoomCamerasCurrent[0] == 9) {
            RoomCamera_ReleaseForced();
        }
    }
    switch (task->step) {
    case 0:
        task->step++;
        Actor_QueueReaction(&gPlayers[gGamePlayerNo[0]], 5);
        task->camera = 9;
        publish_selected_notification_ID_duration_and_active_record_candidate(task->camera, 0xFFFF);
        initialize_confirmation_selection_and_register_draw_callback_candidate(task, 1);
        task->cursor = task->digits[0] = task->digits[1] = task->digits[2] = task->digits[3] = 0;
        CodeEntry_WriteGlyphs((Thing *)task);
        display_indexed_task_message_and_two_confirmation_strings_candidate(task->text, 1);
        break;
    case 1:
        if (D_0048AD90[0] & 0x80) {
            if (tick_confirmation_input_and_route_parent_task_phase_candidate(task, 3, 7) == 3) {
                display_indexed_task_message_without_extra_parameter_candidate(task->text, 1);
                display_at_most_two_resource_pointer_lines_at_coordinates_candidate(D_0070E2A4, 1, 1, 0x50, 0x198);
            } else {
                display_indexed_task_message_and_two_confirmation_strings_candidate(task->text, 1);
            }
        } else {
            tick_confirmation_input_and_route_parent_task_phase_candidate(task, 2, 7);
            display_indexed_task_message_and_two_confirmation_strings_candidate(task->text, 1);
        }
        break;
    case 2:
        task->text = 0xDF;
        TimedText_ShowMode0(task->text, 0x3C);
        Job_ReleaseCameraAndPlayerFlag(task);
        break;
    case 3:
        task->text = 0x74;
        CodeEntry_EditDigitsAndWriteGlyphs(task, 9, 7, task->text);
        break;
    case 4:
        D_0048C019[0] = 3;
        sel = 0;
        if (D_0048AC14[0] & 0x80) {
            sel = 1;
        }
        if (D_0048AC14[0] & 0x100) {
            sel = 2;
        }
        if (D_0048AC14[0] & 0x200) {
            sel = 3;
        }
        if (CodeEntry_DigitsMatch((u8 *)task, D_00708220[sel]) == 1) {
            EvFlag_PutAsOurs(task->solved, 1);
            EvFlag_PutAsOurs(0x97, 1);
            RoomCamera_ReleaseForced();
            task->step = 5;
            task->timer = 0x78;
            request_bank2_sound_remapped(NULL, 0x4F);
            request_bank2_sound_remapped(NULL, 0xB3);
            task->text = 0x75;
            TimedText_ShowMode0(task->text, 0x3C);
        } else {
            task->step = 6;
            task->text = 0xE1;
            TimedText_ShowMode0(task->text, 0x3C);
        }
        break;
    case 5:
        D_0048C019[0] = 3;
        Job_ReleaseCameraAndPlayerFlag(task);
        break;
    case 6:
    case 7:
        Job_ReleaseCameraAndPlayerFlag(task);
        break;
    }
}

/* Tells whether four code digits match the four digits entered in the task.
   File 1 only. */
s32 CodeEntry_DigitsMatch(u8 *task, u8 *code) {
    if (code[0] == task[0x14] && code[1] == task[0x16] && code[2] == task[0x18] && code[3] == task[0x1A]) {
        return 1;
    }
    return 0;
}

extern u32 D_003063F8[]; /* the buttons pressed this frame */
extern u32 gMenuPad[];   /* the buttons pressed, with repeat */
extern u32 D_0048C020[]; /* the confirm and cancel buttons */
void play_bank_sound_default(s32 id, s32 bank);

/* One frame of entering the code: a click on any arrow key; up and down turn the selected digit (0 to max, wrapping
   round), left and right move the selection (0 to 3, stopping at the ends), the confirm button goes on to the next step
   and the cancel button goes to cancelStep. Then it writes the digits and shows message msg.
   File 1 only. */
void CodeEntry_EditDigitsAndWriteGlyphs(struct CodeLockTask *task, s32 max, s32 cancelStep, s32 msg) {
    if (D_003063F8[0] & 0xF) {
        play_bank_sound_default(0xB, 0);
    }
    if (D_003063F8[0] & 1) {
        task->digits[task->cursor] = ((s16)max <= task->digits[task->cursor]) ? 0 : task->digits[task->cursor] + 1;
    } else if (D_003063F8[0] & 2) {
        task->digits[task->cursor] = (0 >= task->digits[task->cursor]) ? (s16)max : task->digits[task->cursor] - 1;
    } else if (gMenuPad[0] & 4) {
        task->cursor = (0 >= task->cursor) ? 0 : task->cursor - 1;
    } else if (gMenuPad[0] & 8) {
        task->cursor = (task->cursor >= 3) ? 3 : task->cursor + 1;
    } else if (D_0048C020[0] & 0x20) {
        task->step++;
        play_bank_sound_default(0xC, 0);
        return;
    } else if (D_0048C020[0] & 0x10) {
        task->step = cancelStep;
    }
    CodeEntry_WriteGlyphs((Thing *)task);
    display_indexed_task_message_without_extra_parameter_candidate(msg, 1);
    display_at_most_two_resource_pointer_lines_at_coordinates_candidate(D_0070E2A4, 1, 1, 0x50, 0x198);
}

/* Fills the four entries of the code menu's table: a mark that shows which digit is selected and the glyph of each
   digit.
   File 1 only. */
void CodeEntry_WriteGlyphs(Thing *t) {
    s32 i;
    u8 *tbl;
    u8 *e;
    s32 mark;
    u16 base;
    u16 g;

    tbl = D_0070E2A4[0];
    for (i = 0; i < 4; i++) {
        mark = 0x37;
        if (i == t->timer3) {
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

/* A job that waits for event flag 15 (bit 0x8000 of word 0), plays sound 56 once and ends.
   File 1 only. */
void Job_PlaySoundWhenFlagSet(Job *j) {
    switch (j->step) {
    case 0:
        if (gEventFlags[0] & 0x8000) {
            request_bank1_sound_no_owner(0, 0x38);
            j->step = 1;
        }
        break;
    case 1:
        Job_Clear(j);
        break;
    }
}
#endif

/* A room's entry in D_007082F0: the room and the interaction proxy (kind 1) to walk out by. */
typedef struct {
    u16 room;
    u8 proxy;
    u8 pad3;
    u16 pad4;
} ReturnRoute;

typedef struct {
    f32 v[3];
} RouteSpot;

/* The part of an interaction proxy this job reads: its zone first, then where to stand. */
typedef struct {
    u8 zone[0x5C];
    RouteSpot standPos;     /* 0x5C */
    s32 standHeading;       /* 0x68 */
    u8 pad6C[4];
    u32 walkOn;             /* 0x70 */
} RouteProxy;

extern ReturnRoute D_007082F0[7];
extern u16 D_003065AC[];
s32 Zone_Contains(void *z, f32 *p);
void func_829640(f32 *out, DrawObjFull *o); /* copy_actor_destination_xyz, in SINGLE.BIN */
void set_actor_xyz_and_clear_delta(DrawObjFull *o, f32 *pos);

#ifdef VERSION_F1
/* Job: walks our player out of this room. Step 0 looks the room up in D_007082F0 and has the player walk to its
   interaction proxy (stand spot, heading and walk-on from the proxy; reaction 0x1D). Step 1 waits until the player
   is inside the proxy's zone, then puts the player at their destination node (reaction 0x27) and ends. A busy
   player (status 0x20000) ends it at once; each frame sets flag 0x4000000.
   File 1 only. */
void Job_WalkPlayerOutOfRoom(Job *j) {
    DrawObjFull *p = &gPlayers[gGame.playerNo];
    RouteProxy *e;
    s32 i;
    f32 dest[3];

    if (p->status & 0x20000) {
        j->step = 2;
    }
    p->flags |= 0x4000000;
    switch (j->step) {
    case 0:
        for (i = 0; i < 7; i++) {
            if (D_003065AC[0] == D_007082F0[i].room) {
                break;
            }
        }
        j->step = 1;
        j->unkC = i;
        e = (RouteProxy *)find_linked_interaction_proxy_kind_one_by_id_candidate(D_007082F0[j->unkC].proxy);
        p->unkAEA = 0x3C;
        p->standHeading = e->standHeading;
        *(RouteSpot *)p->standPos = e->standPos;
        p->walkOn = e->walkOn;
        p->unkAEA = 0;
        Actor_QueueReaction(p, 0x1D);
        break;
    case 1:
        e = (RouteProxy *)find_linked_interaction_proxy_kind_one_by_id_candidate(D_007082F0[j->unkC].proxy);
        if (!Zone_Contains(e, p->pos)) {
            break;
        }
        func_829640(dest, p);
        Actor_QueueReaction(p, 0x27);
        set_actor_xyz_and_clear_delta(p, dest);
        j->step = 2;
        /* fall through */
    case 2:
        Job_Clear(j);
        break;
    }
}
#endif
