/* BOTH GAMES | game > effects > effect_sample_part_channel11.c */
/* Effects: releasing them, starting a spinning particle, placing one at a character and the effect that follows its
   owner in some rooms. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"
#include "effect_pool.h"

/* A spinning particle, as its start sets it up (an Obj250L). */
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

/* One channel of a piece: where its keys are, how many and what it drives. */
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

extern f32 D_00239D20;
extern f32 D_00239DA4;
extern u16 gOptionsRoom[];        /* the room */
extern u32 gGlobalFlags[];        /* flags */
extern s8 D_006D8190[];         /* per room: the height of the effect that follows its owner (0: none) */
extern u8 Effect_DrawQueuedPart[];

f32 Key_Interpolate(void *keys, s16 frame, s16 n, void *channel);
void build_render_work_matrix_from_short_angles_and_position_candidate(SpinFx *e);
Obj250L *Effect_AllocForId(s16 id);
void Effect_RunOwnerEffectStep(void *t);
s32 Effect_Free(Obj250L *p);
void Effect_InitParts();
void Effect_ReleaseParts(Obj250L *p);
void Effect_FindDefinition(Obj250L *p, void **out, u16 n);
void Vec3_RotateAroundY(f32 *v, s32 ang);

/* Sets up a spinning particle: random spin speeds, a delay of 5, and a random drift direction and push.
   File 2 drifts only for modes below 5.
   Both games. */
void Effect_InitSpinningParticle(SpinFx *e) {
    f32 t;

    e->visible = 1;
    e->state = 1;
    e->flag9 = 0;
    build_render_work_matrix_from_short_angles_and_position_candidate(e);
    e->base = e->pos;
    if (e->kind < 2) {
        e->rotVel[1] = random_number(1);
    } else {
        e->rotVel[1] = 0;
    }
    e->rotVel[0] = random_number(1);
    e->rotVel[2] = random_number(1);
    e->timer = 5;
    e->fade = D_00239DA4;
    e->acc[0] = 0.0f;
    e->acc[1] = D_00239D20;
    e->acc[2] = 0;
    e->vel[1] = 5.0f;
    if (e->variant == 0) {
        e->vel[0] = 5.0f;
        e->vel[2] = 0.0f;
        if (random_number(1) & 1) {
            e->acc[0] = -e->acc[0];
            e->vel[0] = -e->vel[0];
        }
#ifdef VERSION_F2
    } else if (e->mode < 5) { /* File 2: modes below 5 */
#else
    } else if (e->mode != 5) {
#endif
        t = random_number(1) & 3;
        e->vel[2] = -3.0f - t;
        t -= 1.5f; /* match: one variable carries the value through all three steps */
        e->vel[1] += t;
        t /= 10.0f;
        e->vel[0] = t;
    }
}

#ifdef VERSION_F1

/* Releases an effect's matrix records and returns its slot to the pool. The game has three identical copies of this
   function (Effect_Release, Effect_ReleaseCopyB, Effect_ReleaseCopyC), each its own address, so the three stay apart.
   File 1 only. */
// src: DECOMPME 27Fn0.c func_01F6E490_hospital_b_02 (decomp.me/scratch/27Fn0)
void Effect_Release(Obj250L *p) {
    Effect_ReleaseParts(p);
    Effect_Free(p);
}

/* Releases an effect's matrix records and returns its slot to the pool. The game has three identical copies of this
   function (Effect_Release, Effect_ReleaseCopyB, Effect_ReleaseCopyC), each its own address, so the three stay apart.
   File 1 only. */
// src: DECOMPME 27Fn0.c func_01F6E490_hospital_b_02 (decomp.me/scratch/27Fn0)
void Effect_ReleaseCopyB(Obj250L *p) {
    Effect_ReleaseParts(p);
    Effect_Free(p);
}

/* Releases an effect's matrix records and returns its slot to the pool. The game has three identical copies of this
   function (Effect_Release, Effect_ReleaseCopyB, Effect_ReleaseCopyC), each its own address, so the three stay apart.
   File 1 only. */
// src: DECOMPME 27Fn0.c func_01F6E490_hospital_b_02 (decomp.me/scratch/27Fn0)
void Effect_ReleaseCopyC(Obj250L *p) {
    Effect_ReleaseParts(p);
    Effect_Free(p);
}
#endif

/* Works out a point: the actor's position, or one of its model's joints, plus the offset turned by the actor's heading,
   and raised by 3. Places nothing.
   File 1 only. */

/* Samples each type-11 channel of a piece and stores one minus its value over 16, times scale.
   Both games. */
void Effect_SamplePartChannel11(PieceOwner *o, PieceState *st, f32 scale) {
    PieceSets *sets = o->sets;
    u8 *b = sets->b;
    PieceSetA *a = (PieceSetA *)sets->a;
    u32 i = 0;
    s32 off = ((s16 (*)[16])((u8 *)a + 0x1024))[st->block][st->row] * 0x98;

    for (; i < ((PieceChannelList *)(off + (s32)a->lists))->count; i++) {
        PieceChannelList *l = (PieceChannelList *)(off + (s32)a->lists);
        PieceChannel *c;
        void *keys;
        c = (PieceChannel *)(b + ((PieceSetB *)b)->channelBase);
        c += l->channel[i];
        keys = b + c->keys;
        if (c->type == 11) {
            f32 *out = &st->scale[i];
            *out = 1.0f - Key_Interpolate(keys, o->frame, c->unk4, c) / 16.0f;
            *out = *out * scale;
        }
    }
}


#ifdef VERSION_F2
void func_005BD7D0(void *fx);
#endif

/* Starts effect 0x23 on an owner, unless global flag 0x40000 is set or the current room has no height for it.
   File 2 asks neither the room gate nor the global flag, and runs its own step (func_005BD7D0).
   Both games. */
void Effect_StartOwnerEffect(void *owner, s32 mode) {
    Obj250L *fx;
    void *out[2];
#ifdef VERSION_F2
    /* File 2 asks neither the room's gate nor the global flag. */
    if (!(mode & 0x40) && owner != NULL) {
#else
    f32 gate = D_006D8190[gOptionsRoom[0]];

    if (!(mode & 0x40) && !(gGlobalFlags[0] & 0x40000) && gate != 0.0f && owner != NULL) {
#endif
        if ((fx = Effect_AllocForId(0x23)) != NULL) {
            if (mode & 0x80) {
                fx->unk5 = 0;
                mode = (u8)((mode == 0x81) ? 5 : 8);
            } else {
                fx->unk5 = 1;
                mode = (u8)((mode == 0x41) ? 5 : 8);
            }
            fx->kind = 0x10;
            fx->visible = 0;
            fx->update = VER_LABEL(Effect_RunOwnerEffectStep, func_005BD7D0);
            fx->draw = Effect_DrawQueuedPart;
            fx->unk4 = mode;
            fx->mtx = &fx->mtxCopy;
            fx->flags = 0x1A593;
            fx->target = owner;
            Effect_SelectVariant(fx, 0x23, 0);
            Effect_FindDefinition(fx, out, fx->unk206);
            Effect_InitParts(fx, out[0], out[1], -1);
        }
    }
}

