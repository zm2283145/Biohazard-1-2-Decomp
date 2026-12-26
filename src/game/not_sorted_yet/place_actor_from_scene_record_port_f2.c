/* FILE 2 ONLY | game > not sorted yet > place_actor_from_scene_record_port_f2.c */
#define UPSTREAM_F2_PORT 1
/* Not sorted yet. */

#include "common.h"
#include "world_state.h"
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
#include "model_slot_curve.h"
#include "collection_f2.h"
#include "crow_actions.h"
#include "inventory_screens_f2.h"
#include "game_effects_decls.h"
#include "shared_decls.h"
#include "game_not_sorted_yet_types.h"
#include "game_types.h"
#include "actor_step.h"
#include "game_setup.h"
#include "alpha_hunter_actions.h"
#include "place_actor_from_scene_record_decls.h"

void Job_Clear(void *j);
void Actor_QueueReaction(void *o, u8 code);

extern s16 gRoomCounters[0x80][0x18];  /* the scenario's halfword table: [row][column] */
extern u8 D_00470090[];

/* The room-counter burst task: its job (a counter falls from above 0x50 to 0; bursts and sounds mark the way). */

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

void spawn_table_counted_directional_type19_effect_burst_candidate(f32 *pos, s32 yaw, s32 n);

/* Counts a room counter down to zero: a burst of effects at each drop and an event flag at 0x50 and at 0. */


/* A cutscene's scene record (a linked list) and the actor that is placed from the last one of a category. */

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

/* A model of the room's list as the lift moves it: its base height and its height now. */
u8 Char_IsOutOfGame(DrawObjFull *o, s32 a);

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

/* The part of the scene tables (D_00470090) that holds the counters' target values. */
void Zombie_SetWait(Thing *t);

s32 build_up_alignment_quaternion_for_one_or_two_modes_candidate(u8 *a, u8 *b, s8 mode);
s32 GiantSpider_ApplyMovement(u8 *o);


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
void bind_model_slot_to_external_pose_and_copy_current_pose(s32 slot, void *pose);
void unbind_model_slot_and_clear_external_pose_pointer(u8 n);

/* Returns a pointer to the pose stored in slot slot of a pose table.
   File 2 only. */
static inline PoseMat *PoseAt(PoseTab *tab, u8 slot) {
    return &tab->pose[slot];
}


u8 *find_linked_interaction_proxy_kind_one_by_id_candidate(u8 id);
void dispatch_linked_collision_proxy_callback_from_type_high_bit_candidate(u8 *proxy);
void Effect_SpawnThreeAtSpot(Vec3 *pos, s32 yaw, s32 arg);
extern u8 *D_0070E2A4[];

/* draft, same behaviour: registers match; the original tests value <= 0x50 once in the delay slot of the first branch,
   the draft tests it again (186 against 181 instructions) */
#ifdef NON_MATCHING

#ifdef VERSION_F1
/* A job that watches one of the room's counters. Each time it drops it makes a burst of effects and a sound; at 80
   or below it warns once and sets event flag 16; at 0 it sets event flag 17, makes a bigger burst and ends.
   File 1 only. */
#if 0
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
#endif

/* The same job as Job_WatchRoomCounterWithBurstsA with another set of effects, sounds and event flags (0x105 at 80,
   0x104 at 0). A draft: 5 instructions more than the original.
   File 1 only. */
/* same behaviour, 167 against 162 instructions: the original fills five branch delay slots (the switch compares, the
   effect call's pointer argument) that ours leaves as nops
   File 1 only. */
#ifdef NON_MATCHING
#ifdef VERSION_F1
#if 0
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
#endif

#ifdef VERSION_F1
/* Follows one counter of the room: starts two child tasks, wakes them whenever the counter changes (the second one
   also sounds 0x8C), and when they are done sets its event flag and ends.
   File 1 only. */
#if 0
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
#endif

void ModelSlot_LowerByKeys(void *t);
void *Effect_Spawn(void *m, void *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);
void Effect_UpdateSimple(Obj250L *e);
extern f32 D_00239D64;
extern f32 D_00239D7C;
extern u8 D_006D5F00[];
extern u8 D_006D5F0C[];

/* Starts a child that lowers a room model. With scenario flag 0x10000000 (counter slot 0xB) or 0x40000000 (slot
   0xC) set, it wakes the child as kind 0x7D or 0x7F one time in 16, and moves on either way; then on flag 0x20000000
   or 0x80000000 spawns a tinted effect 0x61 at one of two spots; when the child is done it sets its event flag and
   ends.
   File 1 only. */
#if 0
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
        if ((child = create_callback_task(job,
            ModelSlot_LowerByKeys)) != NULL) {
            child->resource = resolve_resource_byte_id_table32(d->firstResource);
            d->child[0] = child;
            d->children++;
        }
        break;
    case 1:
        if (((Job *)job)->args[4] == 0xB) {
            if (D_0048AC10.flags[0x63] & 0x10000000) {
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
            if (D_0048AC10.flags[0x63] & 0x40000000) {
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
        if (D_0048AC10.flags[0x63] & 0x20000000) {
            job->step++;
            e = Effect_Spawn(NULL, D_006D5F00, 2, 0x61, 0, 0x1A1D3, Effect_UpdateSimple);
            if (e != NULL) {
                Effect_SetTint(e, D_00239D64, D_00239CF0, D_00239D7C);
            }
        } else if (D_0048AC10.flags[0x63] & 0x80000000) {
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
#endif

#ifdef VERSION_F1
/* Puts the character in action 7, step 1 when its door id is 16 or more and step 0 otherwise.
   File 1 only. */
#if 0
void Char_StartAction7ByDoorId(Thing *t) {
    t->act[0] = 7;
    if ((u8)t->doorId >= 0x10) {
        t->act[1] = 1;
    } else {
        t->act[1] = 0;
    }
}
#endif

/* When the flag is 0, puts the zombie in action 3, step 2 and makes it wait.
   File 1 only. */
#if 0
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
#endif

/* Rebuilds the giant spider's up-direction alignment and applies its movement; in action 1, step 7 it first copies
   its position into its matrix.
   File 1 only. */
#if 0
void GiantSpider_AlignAndMove(Thing *t) {
    if (t->act[0] == 1 && t->act[1] == 7) {
        t->mtx[12] = t->pos[0];
        t->mtx[13] = t->pos[1];
        t->mtx[14] = t->pos[2];
    }
    build_up_alignment_quaternion_for_one_or_two_modes_candidate((u8 *)t + 0xD18, (u8 *)t + 0xD00, FIELD(t, s8, 0xBA3));
    GiantSpider_ApplyMovement((u8 *)t);
}
#endif

/* Puts the giant spider in action 1, step 8.
   File 1 only. */
#if 0
void GiantSpider_StartAction1Step8(Thing *t) {
    t->act[0] = 1;
    t->act[1] = 8;
    t->act[2] = 0;
    t->act[3] = 0;
}
#endif
#endif

/* Places a character where the last kind-1 zone of a category says (position, facing, action and timer by the
   zone's own kind) and sets the zone's event flag; zone kind 6 also queues reaction 11.
   Both games. */
#if 0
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
        func_00340310(0, o->yaw, 0, (Mat44 *)mat);
        flvecApplyMat33(dir, &D_006D7720[o->unkB99].x, mat);
        func_003404F0(&o->pos.x, &last->pos.x, dir);
        o->target = o->pos;
        o->unkACC = 0.0f;
        o->unkABB = last->pose;
        break;
    case 2:
    case VER(3, 4):   /* File 2 pairs kinds 2 and 4, and 3 and 5 */
        o->yaw = o->unkAC8 = last->yaw;
        func_00340310(0, o->yaw, 0, (Mat44 *)mat);
        flvecApplyMat33(dir, &D_006D7780[o->unkB99].x, mat);
        func_003404F0(&o->pos.x, &last->pos.x, dir);
        o->target = o->pos;
        o->unkACC = last->timer;
        break;
    case VER(4, 3):
    case 5:
        o->yaw = o->unkAC8 = last->yaw;
        func_00340310(0, o->yaw, 0, (Mat44 *)mat);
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
#endif

/* As Actor_PlaceFromScenarioRecord, for a switch: a player takes its stand and motion by the kind of the zone; NPCs and
   enemies are put on the spot of a zone of kind 0 or 7.
   Runs when dispatch_interaction_update_mode_zero_through_five_adapter_candidate and route_encoded_interaction_id_to_kind0_or_kind1_actor_placement call it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese.
   File 2 only. */
void Actor_PlaceAtSwitch(s32 category, PlacedActor *o) {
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
    switch (((u8 *)o)[2]) {
    case 0:
        o->action = D_006D6D70[last->kind];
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
            func_00340310(0, o->yaw, 0, (Mat44 *)mat);
            flvecApplyMat33(dir, &D_006D7720[o->unkB99].x, mat);
            func_003404F0(&o->pos.x, &last->pos.x, dir);
            o->target = o->pos;
            o->unkACC = 0.0f;
            o->unkABB = last->pose;
            break;
        case 2:
        case 4:
            o->yaw = o->unkAC8 = last->yaw;
            func_00340310(0, o->yaw, 0, (Mat44 *)mat);
            flvecApplyMat33(dir, &D_006D7780[o->unkB99].x, mat);
            func_003404F0(&o->pos.x, &last->pos.x, dir);
            o->target = o->pos;
            o->unkACC = last->timer;
            break;
        case 3:
        case 5:
            o->yaw = o->unkAC8 = last->yaw;
            func_00340310(0, o->yaw, 0, (Mat44 *)mat);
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
        break;
    case 1:
        switch (last->kind) {
        case 0:
        case 7:
            o->yaw = o->unkAC8 = last->yaw;
            o->target = last->pos;
            o->pos = o->target;
            break;
        }
        break;
    case 2:
        switch (last->kind) {
        case 0:
        case 7:
            o->yaw = o->unkAC8 = last->yaw;
            o->target = last->pos;
            o->pos = o->target;
            break;
        }
        break;
    }
    o->placed = 1;
}

#pragma push
#pragma opt_loop_invariants off
/* A task that slides one room model along its x axis by a fixed curve (as many steps a frame as the half-rate
   option asks for), then gives its pose back.
   File 1 only. */
#ifdef VERSION_F1
/* Written this way so it rebuilds the original exactly; the game plays the same. match: the original reads the step
   limit again on every pass, so loop-invariant motion is off.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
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
#endif
#pragma pop

extern CurveKey *D_0023B33C;

#pragma push
#pragma opt_loop_invariants off
/* A task that slides one room model along its y axis by a fixed curve (D_0023B33C, as many steps a frame as the
   half-rate option asks for), with sound 0xB2 when it starts, then gives its pose back.
   File 1 only. */
#ifdef VERSION_F1
/* Written this way so it rebuilds the original exactly; the game plays the same. match: as in
   Task_SlideRoomModelAlongX, the step limit is read again on every pass.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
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
#endif
#pragma pop

/* Runs the lift of a puzzle room while a player is in room 62: it raises or lowers the room's models, and when its
   time is up sets its event flag and ends. A draft: the same instructions, other registers.
   File 1 only. */
/* REG-ONLY, 17 words off: same 193 instructions; in the group loop the original keeps the group counter in a2, the
   constant 5 in a1 and the model offset in a0, mine uses t0, a0 and a1
   File 1 only. */
#ifdef NON_MATCHING
#ifdef VERSION_F1
#if 0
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
                    ((f32 *)(scene + (model << 6) + 0xB20))[13] = ((f32 *)(scene + (model << 6) + 0x4D30))[13]
                            + job->offset;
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
#endif

#ifdef VERSION_F1
/* Starts the link between this actor and the player: closes the status menu, plays sound 184, stores the actor and
   the player in the zone of kind 1 with id 0, sets a player flag and runs the zone's function.
   File 1 only. */
#if 0
void Zone_StartKind1ForPlayer(Thing *t) {
    u8 *proxy;
    CategorySixWork *w = (CategorySixWork *)((u8 *)t + 0x60);

    close_status_menu();
    request_bank2_sound_remapped(NULL, 0xB8);
    proxy = find_linked_interaction_proxy_kind_one_by_id_candidate(0);
    *(s32 *)(proxy + 0x44) = w->id;
    *(s32 *)(proxy + 0x48) = *(u8 *)0x48BF7D + 1;
    *(DrawObjFull **)(proxy + 0x34) = &gPlayers[*(u8 *)0x48BF7D];
    proxy[0x3E] = proxy[0x31];
    PlayerFlag_Put(w->flag, 1, t->parts[12]);
    dispatch_linked_collision_proxy_callback_from_type_high_bit_candidate(proxy);
}
#endif

/* Spawns the three-part effect at a table spot for each of the job's five numbers that is set (1 based), then ends
   the job.
   File 1 only. */
#if 0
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
#endif

/* Tells whether four code digits match the four digits entered in the task.
   File 1 only. */
#if 0
s32 CodeEntry_DigitsMatch(u8 *task, u8 *code) {
    if (code[0] == task[0x14] && code[1] == task[0x16] && code[2] == task[0x18] && code[3] == task[0x1A]) {
        return 1;
    }
    return 0;
}
#endif

/* Fills the four entries of the code menu's table: a mark that shows which digit is selected and the glyph of each
   digit.
   File 1 only. */
#if 0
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
#endif

/* A job that waits for event flag 15 (bit 0x8000 of word 0), plays sound 56 once and ends.
   File 1 only. */
#if 0
void Job_PlaySoundWhenFlagSet(Job *j) {
    switch (j->step) {
    case 0:
        if (D_0048AC10.flagBanks[6][0] & 0x8000) {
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
#endif

/* A room's entry in D_007082F0: the room and the interaction proxy (kind 1) to walk out by. */
typedef struct {
    u16 room;
    u8 proxy;
    u8 pad3;
    u16 pad4;
} ReturnRoute;


/* The part of an interaction proxy this job reads: its zone first, then where to stand. */
typedef struct {
    u8 zone[0x5C];
    RouteSpot standPos;     /* 0x5C */
    s32 standHeading;       /* 0x68 */
    u8 pad6C[4];
    u32 walkOn;             /* 0x70 */
} RouteProxy;

extern ReturnRoute D_007082F0[7];
s32 Zone_Contains(void *z, f32 *p);
void set_actor_xyz_and_clear_delta(DrawObjFull *o, f32 *pos);

#ifdef VERSION_F1
/* Job: walks our player out of this room. Step 0 looks the room up in D_007082F0 and has the player walk to its
   interaction proxy (stand spot, heading and walk-on from the proxy; reaction 0x1D). Step 1 waits until the player
   is inside the proxy's zone, then puts the player at their destination node (reaction 0x27) and ends. A busy
   player (status 0x20000) ends it at once; each frame sets flag 0x4000000.
   File 1 only. */
#if 0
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
#endif
