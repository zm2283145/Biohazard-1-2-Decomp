/* FILE 1 ONLY | game > rooms > rooms_f1.c */
/* Rooms. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "effect.h"
#include "item.h"
#include "savedtarget.h"
#include "vu0.h"

typedef struct {
    u8 pad0[2];
    u8 type; /* 0x02 */
    u8 kind; /* 0x03 */
    u8 pad4[0xAB9 - 4];
    u8 resource; /* 0xAB9 */
    u8 padABA[0xB99 - 0xABA];
    u8 base; /* 0xB99 */
    u8 padB9A;
    u8 variant; /* 0xB9B */
} SlotActorView;

typedef struct {
    u8 pad0;
    u8 unk1; /* 0x01 */
    u8 pad2;
    u8 unk3; /* 0x03 */
    u8 unk4; /* 0x04 */
    u8 pad5;
    u8 model; /* 0x06 */
    u8 program; /* 0x07 */
    u8 cursor; /* 0x08 */
    u8 unk9; /* 0x09 */
    u8 unkA; /* 0x0A */
    u8 pad0B[0x20 - 0x0B];
    u8 pose[0x40]; /* 0x20 */
} SceneSlot;

typedef struct {
    u16 mask;
    u8 pad2[10];
} SlotMask;

extern SlotMask D_48AFB4[];
extern u8 D_470090[];
extern u8 *D_006ED840[];
extern u8 D_006ED780[];

s32 find_first_byte_id(s8 sel);
void bind_model_slot_to_external_pose_and_copy_current_pose(s8 model, void *pose);

/* Claims the scene slot of an actor's model and picks the interaction program the slot plays from its resource. */
void admit_actor_scene_slot_and_choose_interaction_matrix_program_candidate(SlotActorView *o, s8 model);

s32 choose_record_interaction_substate_or_prepare_route_relocation(void);
s32 service_record_route_substates_waits_point_progress_and_pose_transitions(s32 a, s32 b);

extern s16 D_006FD6A0[];

/* The retry timer of a record walking along a route. */
typedef struct {
    u8 pad0[0x12];
    s16 wait; /* 0x12 */
} WaitView;

/* The route node a walking record stands on. */
typedef struct {
    u8 pad0[0x22];
    s8 node; /* 0x22 */
} NodeView;

s8 lookup_direct_or_recursive_route_neighbor_and_edge_candidate(s8 from, s8 to, s8 *next);
s32 test_route_edge_bit_in_node_halfword_offset_six_candidate(u16 row, u8 bit);
s32 test_route_edge_bit_in_node_halfword_offset_zero_candidate(u16 row, u8 bit);
s16 read_record_type_route_wait_parameter_candidate(void *e);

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

/* A job that follows one model and requests sounds from it (step 0 finds the model, 1 watches it, 2 and 3 wait or end). */
typedef struct {
    u8 pad0[4];
    u8 variant;             /* 0x04: which kind of model it looks for */
    u8 pad5[3];
    u8 step;                /* 0x08 */
    u8 pad9[3];
    s16 time;               /* 0x0C: frames until it may request again */
    s16 flip;               /* 0x0E */
    u8 pad10[0x24 - 0x10];
    ListedModel *model;     /* 0x24 */
} ModelSoundJob;

extern ListedModel *D_0023BDDC;
extern s16 D_0023B180[4];       /* per variant: the kind of model it looks for */
/* match: the original copies the four kinds to the stack as one doubleword; the s64 member gives that copy. */
typedef union {
    s16 kind[4];
    s64 all;
} ModelKinds;
extern u16 D_0023B178[4];
extern u16 D_0023B190[4];
extern s16 D_006FD748[];        /* per variant: the yaw it reacts at */
extern f32 D_00239DC0;          /* a small positive number */
extern f32 D_00239DBC;          /* a small negative number */

/* Where the model's sound comes from: its anchor matrix's position moved by the model's own position. */
#define MODEL_SOUND_POS(pos, m) \
    do { \
        flmatGetTrans(pos, (m)->anchor); \
        (pos)[0] += (m)->pos[0]; \
        (pos)[1] += (m)->pos[1]; \
        (pos)[2] += (m)->pos[2]; \
    } while (0)

/* match: reads the first parameter before the small number, as the original does. */
static inline f32 IdF32(f32 v) { return v; }

#ifdef NON_MATCHING   /* same 257 instructions, 69 words differ: the original keeps the actor in s0, the slot in s1 and the model in s2; this build uses s2, s0 and s1 */

void admit_actor_scene_slot_and_choose_interaction_matrix_program_candidate(SlotActorView *o, s8 model) {
    SceneSlot *slot;
    u8 *script;
    u16 scene;
    u8 id;

    id = find_first_byte_id(model);
    scene = *(u16 *)0x3065AC;
    if (D_48AFB4[scene].mask & (1 << id)) {
        return;
    }
    slot = (SceneSlot *)(D_470090 + id * 0x60 + 0x4730);
    if (o->type == 0) {
        if (*(u8 *)0x48BF7D != o->kind) {
            if (slot->unk4 != 0) {
                return;
            }
        }
    } else if (slot->unk4 != 0) {
        return;
    }
    bind_model_slot_to_external_pose_and_copy_current_pose(model, slot->pose);
    slot->model = model;
    slot->unk3 = 1;
    slot->unk4 = 1;
    switch (o->type) {
    case 0:
    case 1:
        switch (o->resource) {
        case 2: slot->program = 0; break;
        case 1: slot->program = 1; break;
        case 6: slot->program = 2; break;
        case 5: slot->program = 3; break;
        case 0x1A: slot->program = 4; break;
        case 0x29: slot->program = 0x16; break;
        case 0x1D: slot->program = 5; break;
        case 0x1E: slot->program = 6; break;
        case 0x20: slot->program = 7; break;
        case 0x1F: slot->program = 8; break;
        case 0x2E: slot->program = 0x23; break;
        case 0x2F: slot->program = 9; break;
        case 0x30: slot->program = 0x17; break;
        }
        script = D_006ED840[slot->program];
        slot->cursor = 0;
        slot->unkA = script[slot->cursor];
        slot->cursor++;
        slot->unk1 = D_006ED780[script[slot->cursor] * 2];
        if (o->variant != 2) {
            slot->unk9 = o->base + script[slot->cursor] * 4;
        } else {
            slot->unk9 = o->base + (script[slot->cursor] * 4 + 2);
        }
        break;
    case 2:
        switch (o->resource) {
        case 2: slot->program = 0xA; break;
        case 1: slot->program = 0xB; break;
        case 6: slot->program = 2; break;
        case 5: slot->program = 3; break;
        case 0x1A: slot->program = 4; break;
        case 0x29: slot->program = 0x16; break;
        case 0x1D: slot->program = 5; break;
        case 0x1E: slot->program = 6; break;
        case 0x20: slot->program = 7; break;
        case 0x1F: slot->program = 8; break;
        }
        script = D_006ED840[slot->program];
        slot->cursor = 0;
        slot->unkA = script[slot->cursor];
        slot->cursor++;
        slot->unk1 = D_006ED780[script[slot->cursor] * 2];
        slot->unk9 = script[slot->cursor] * 4;
        break;
    }
}
#endif

/* (empty) */
void func_00683D40(void) {
}

/* While the gate byte is 0, mode 0 chooses the record's interaction step and mode 1 runs its route step; returns the
   step's result, or 0. */
s32 dispatch_record_pair_query_only_when_gate_byte_zero_candidate(s32 a, s32 b, s32 gate, s32 mode) {
    s32 ret = 0;
    s32 m = mode & 0xFF;

    if (m == 0) {
        if (gate & 0xFF) {
            ret = 0;
        } else {
            ret = choose_record_interaction_substate_or_prepare_route_relocation();
        }
    }
    if (m == 1) {
        if (gate & 0xFF) {
            return ret;
        }
        ret = service_record_route_substates_waits_point_progress_and_pose_transitions(a, b);
        return ret;
    }
    return ret;
}

/* Returns the auxiliary route parameter for a record's type. */
s32 read_record_type_route_auxiliary_parameter_candidate(EnemySet *s) {
    return D_006FD6A0[s->type];
}

/* The gate of a record walking along a route: counts its retry timer down and, when it runs out, answers 1 (go on),
   or -1 and reloads the timer when the next edge is blocked. */
s32 poll_route_edge_gate(NodeView *rec, WaitView *t, s8 to) {
    s32 r = 0;
    s8 next;

    if (lookup_direct_or_recursive_route_neighbor_and_edge_candidate(rec->node, to, &next) < 0) {
        return 0;
    }
    if (--t->wait <= 0) {
        if (next < 0x10 && (test_route_edge_bit_in_node_halfword_offset_six_candidate((u8)rec->node, next) != 0 ||
                            test_route_edge_bit_in_node_halfword_offset_zero_candidate((u8)rec->node, next) != 0)) {
            t->wait = read_record_type_route_wait_parameter_candidate(rec);
            r = -1;
        } else {
            r = 1;
        }
    }
    return r;
}

/* Follows the model of the kind this job's variant names; when its yaw passes the variant's threshold (one way, then
   the other) requests a sound and waits ten frames before it can fire the other way. */
void task_request_model_yaw_threshold_sound_with_cooldown_candidate(ModelSoundJob *job) {
    ListedModel *m;
    f32 pos[3];
    s32 crossed;
    s32 yaw;

    switch (job->step) {
    case 0:
        for (m = D_0023BDDC; m != NULL; m = m->next) {
            if (m->active != 0 && m->kind == D_0023B178[job->variant]) {
                break;
            }
        }
        if (m == NULL) {
            job->step = 2;
            return;
        }
        job->model = m;
        job->time = 0;
        job->flip = 0;
        job->step++;
        /* fall through */
    case 1:
        m = job->model;
        yaw = m->yaw;
        crossed = 0;
        if (job->flip == 0) {
            if (D_006FD748[job->variant] < yaw) {
                crossed = 1;
            }
        } else {
            if (yaw < D_006FD748[job->variant * 3]) {
                crossed = 1;
            }
        }
        if (crossed) {
            MODEL_SOUND_POS(pos, m);
            request_bank2_sound_remapped(pos, 0x40);
            job->time = 10;
            job->flip ^= 1;
            job->step = 2;
        }
        break;
    case 2:
        if (job->time == 0) {
            job->step = 1;
        } else {
            job->time--;
        }
        break;
    case 3:
        func_005436F0(job);
        break;
    }
}

/* Follows the first model of kind 0x10: every 0x14 frames that its first parameter is not positive, requests sound 0x44
   where its anchor matrix and its own position put it. Ends at once when the room has no such model. */
void task_request_model_type10_sound_when_parameter_nonpositive_candidate(ModelSoundJob *job) {
    ListedModel *m;
    f32 pos[3];

    switch (job->step) {
    case 0:
        for (m = D_0023BDDC; m != NULL; m = m->next) {
            if (m->active != 0 && m->kind == 0x10) {
                break;
            }
        }
        if (m == NULL) {
            job->step = 2;
            return;
        }
        job->model = m;
        job->time = 8;
        job->step++;
        /* fall through */
    case 1:
        m = job->model;
        flmatGetTrans(pos, m->anchor);
        pos[0] += m->pos[0];
        pos[1] += m->pos[1];
        pos[2] += m->pos[2];
        if (job->time == 0) {
            if (m->param[0] <= 0.0f) {
                request_bank2_sound_remapped(pos, 0x44);
                job->time = 0x14;
            }
        } else {
            job->time--;
        }
        break;
    case 2:
        func_005436F0(job);
        break;
    }
}

/* Follows the model of the kind this job's variant names and requests one of two sounds from it when either of its
   second and third parameters is at or below the small positive number; a start in one room turns variant 1 into 2. */
void task_request_variant_model_sound_below_parameter_epsilon_candidate(ModelSoundJob *job) {
    ModelKinds kinds = *(ModelKinds *)D_0023B180;
    ListedModel *m;
    f32 pos[3];

    switch (job->step) {
    case 0:
        if (D_003065AA[0] == 0x23 && D_003065AA[1] == 0x11 && job->variant == 1) {
            job->variant = 2;
        }
        for (m = D_0023BDDC; m != NULL; m = m->next) {
            if (m->active != 0 && m->kind == kinds.kind[job->variant]) {
                break;
            }
        }
        if (m == NULL) {
            job->step = 2;
            return;
        }
        job->model = m;
        job->time = 8;
        job->step++;
        /* fall through */
    case 1:
        m = job->model;
        MODEL_SOUND_POS(pos, m);
        if (job->time == 0) {
            if (IdF32(m->param[1]) <= D_00239DC0 || m->param[2] <= D_00239DC0) {
                request_bank2_sound_remapped(pos, 0x39 + (random_number(1) & 1));
                job->time = 4;
            }
        } else {
            job->time--;
        }
        break;
    case 2:
        func_005436F0(job);
        break;
    }
}

/* Follows the model of the kind this job's variant names and requests one of two sounds from it: for variant 0 when its
   third parameter sits between the small negative number and minus a half, otherwise when its height falls below -799. */
void task_request_variant_model_height_or_parameter_sound_candidate(ModelSoundJob *job) {
    ListedModel *m;
    f32 pos[3];

    switch (job->step) {
    case 0:
        for (m = D_0023BDDC; m != NULL; m = m->next) {
            if (m->active != 0 && m->kind == D_0023B190[job->variant]) {
                break;
            }
        }
        if (m == NULL) {
            job->step = 2;
            return;
        }
        job->model = m;
        job->time = 0;
        job->step++;
        /* fall through */
    case 1:
        m = job->model;
        MODEL_SOUND_POS(pos, m);
        if (job->time == 0) {
            if (job->variant != 0) {
                if (pos[1] < (f32)-799) {
                    if (random_number(1) & 1) {
                        request_bank2_sound_remapped(pos, 0x2E);
                    } else {
                        request_bank2_sound_remapped(pos, 0x2F);
                    }
                    job->time = 0x1E;
                }
            } else if (m->param[2] < -0.5f && !(m->param[2] <= D_00239DBC)) {
                if (random_number(1) & 1) {
                    request_bank2_sound_remapped(pos, 0x2E);
                } else {
                    request_bank2_sound_remapped(pos, 0x2F);
                }
                job->time = 10;
            }
        } else {
            job->time--;
        }
        break;
    case 2:
        func_005436F0(job);
        break;
    }
}
