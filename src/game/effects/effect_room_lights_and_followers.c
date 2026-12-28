/* BOTH GAMES | game > effects > effect_room_lights_and_followers.c */
/* Effects: the lights of a room and their keyframes, effects that show only in some rooms, and effects that follow
   something or wait before they start. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "enemy.h"
#include "effect.h"
#include "item.h"
#include "options.h"
#include "room.h"
#include "savedtarget.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"
#include "vu0.h"
#include "talkcond.h"
#include "job.h"
#include "effect_pool.h"

extern u8 Effect_DrawQueuedPart[];
Obj250L *Effect_AllocForId(s16 id);
s32 func_005445D0(const f32 *pos);
void Effect_FindDefinition(s32 unused, void **out, s32 n);
void Effect_InitParts();
void Effect_UpdateStandard(Obj250L *p);
extern void (*jtbl_006D81B8[])(Thing *t);
extern void (*jtbl_006D5BE8[])(Thing *t);

typedef struct {
    u8 kind;            /* 0x00 */
    u8 flags;           /* 0x01: 1 ..., 2 ..., 4 ..., 8 a blink, 0x10 its own matrix */
    u8 mtx;             /* 0x02: the room matrix it follows */
    u8 unk3;            /* 0x03 */
    u8 unk4;
    u8 blink[2];        /* 0x05 */
    u8 unk7;            /* 0x07 */
    u16 unk8;           /* 0x08 */
    u16 unkA;           /* 0x0A */
    u8 unkC[0x1C - 0xC];
    s32 unk1C;          /* 0x1C */
    f32 unk20[2];       /* 0x20 */
    f32 range[2];       /* 0x28: (flag 0x20) its fade by distance (camera_halfspace_ramp) */
} RoomLight;            /* 0x30 */

/* A part of a light, a group of parts and a key of one of its channels (a value and its frame). */
typedef struct {
    s16 a;
    s16 b;
    s32 c;
} LightPart;

typedef struct {
    s32 first;
    s32 n;
} LightGroup;

typedef struct {
    s16 a;
    s16 b;              /* 0x2: (the last of a run) its frames */
} LightKey;

typedef struct {
    u8 unk0[8];
    LightGroup *groups; /* 0x08 */
    LightPart *parts;   /* 0x0C */
    LightKey *keys;     /* 0x10 */
    u8 unk14[0x18 - 0x14];
    s32 unk18;          /* 0x18 */
} LightDef;

/* A light effect as instantiate_scene_render_program_work sets it up (an Obj250L). */
typedef struct {
    s8 active;          /* 0x000 */
    s8 visible;         /* 0x001 */
    u8 unk2[2];
    u8 unk4;
    u8 index;           /* 0x005: its number among the room's lights */
    u8 unk6[2];
    u8 state;           /* 0x008 */
    u8 step;            /* 0x009 */
    u8 unkA[2];
    s16 timer;          /* 0x00C: the blink's */
    s16 period;         /* 0x00E */
    s16 blinkA;         /* 0x010 */
    s16 blinkB;         /* 0x012 */
    void *update;       /* 0x014 */
    void *draw;         /* 0x018 */
    u8 unk1C[0x24 - 0x1C];
    RoomLight *light;   /* 0x024 */
    u8 unk28[0x30 - 0x28];
    u8 mtxId;           /* 0x030 */
    u8 unk31;
    u8 group;           /* 0x032: its group in def + 1 (0: none) */
    u8 unk33[5];
    f32 pos[3];         /* 0x038 */
    f32 ofs[3];         /* 0x044 */
    Mat44 own;          /* 0x050 */
    s16 rot[3];         /* 0x090 */
    u8 unk96[0xB4 - 0x96];
    f32 scale[3];       /* 0x0B4 */
    f32 unkC0[3];       /* 0x0C0 */
    u8 unkCC[0xF0 - 0xCC];
    s16 frames[0x12];   /* 0x0F0: per channel (Effect_StepKeyedChannel) */
    u8 unk114[0x130 - 0x114];
    f32 stepA;          /* 0x130 */
    f32 stepB;          /* 0x134 */
    u8 countA;          /* 0x138 */
    u8 countB;          /* 0x139 */
    s8 blink;           /* 0x13A */
    u8 unk13B[0x18C - 0x13B];
    s32 delay;          /* 0x18C */
    u8 unk190[0x198 - 0x190];
    f32 unk198;         /* 0x198 */
    f32 unk19C;         /* 0x19C */
    u8 unk1A0[0x1F0 - 0x1A0];
    Mat44 *mtx;         /* 0x1F0 */
    LightDef *def;      /* 0x1F4 */
    s32 unk1F8;         /* 0x1F8 */
    u8 unk1FC[4];
    u32 flags;          /* 0x200 */
    u8 unk204[4];
    f32 col[4];         /* 0x208 */
    f32 unk218;         /* 0x218 */
    f32 unk21C;         /* 0x21C */
    f32 unk220;         /* 0x220 */
    f32 unk224;         /* 0x224 */
    f32 unk228;         /* 0x228 */
    f32 unk22C;         /* 0x22C */
    f32 unk230;         /* 0x230 */
    s32 unk234;         /* 0x234 */
    s16 kind;           /* 0x238 */
    s16 unk23A;         /* 0x23A: 1 ..., 0x10 its own matrix at the camera */
    s16 unk23C;         /* 0x23C */
    s16 unk23E;         /* 0x23E */
} LightFx;

extern f32 D_00239D44;
void Effect_StepKeyedChannel(LightFx *p, LightDef *d, s32 ch, s32 n, s32 k);
f32 Key_Interpolate(LightKey *keys, s32 frame, s32 n);

#ifndef VERSION_F2
void Effect_InitSpark();
void Effect_PlaceOnOwnerJoint();
void Effect_ReleaseCopyB();
void Effect_ReleaseCopyC();
void Effect_UpdateDriftingFragment();
void Effect_UpdateSimple(Obj250L *e);
#endif

#ifndef VERSION_F2
void (*jtbl_006D5BE8[3])(Enemy *t) = {
    (void (*)(Enemy *t))Effect_InitSpark,
    (void (*)(Enemy *t))Effect_UpdateDriftingFragment,
    (void (*)(Enemy *t))Effect_ReleaseCopyB,
};

s8 D_006D8190[40] = {
    0,  0, 0, 0, 0,  0,  0, 0,  0,  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3,
    20, 0, 0, 0, 10, 30, 0, 30, 40, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

void (*jtbl_006D81B8[3])(Enemy *t) = {
    (void (*)(Enemy *t))Effect_PlaceOnOwnerJoint,
    (void (*)(Enemy *t))Effect_UpdateParts,
    (void (*)(Enemy *t))Effect_ReleaseCopyC,
};

s32 D_006D81E0[16] = {
    51, (s32)Effect_UpdateSimple, 52, (s32)Effect_UpdateSimple,
    54, (s32)Effect_UpdateSimple, 55, (s32)Effect_UpdateSimple,
    56, (s32)Effect_UpdateSimple, 57, (s32)Effect_UpdateSimple,
    46, (s32)Effect_UpdateSimple, 0,  0,
};
#endif

#ifndef VERSION_F2
u8 gEffectMasks[16] = {
    0, 0, 0, 0, 0, 255, 0, 255, 0, 0, 1, 1,
    1, 3, 1, 0,
};
#endif

/* A key's value. match: the inline makes Key_Interpolate read the later key's value before the earlier one's.
   Both games. */
static inline s16 key_value(LightKey *k) {
    return k->a;
}

extern s8 D_006D8190[];
extern u16 gOptionsRoom[];
extern u32 gGlobalFlags[];
extern s32 D_006D81E0[];
extern void *D_006D81E4[];
Obj250L *Effect_Spawn();
void Effect_UpdateSimple(Obj250L *e);

void Effect_PushPartTowardCamera(Obj250L *e, f32 s, void *part);
s32 Effect_Free(Obj250L *p);
void Effect_ReleaseParts(Obj250L *e);
s32 Effect_SamplePartPose(Obj250L *e, void *part, s32 id);

/* The parent actor an effect follows: its anchor position at 0x1F0. */
typedef struct {
    u8 pad0[0x1F0];
    f32 anchor[3];
} AnchorView;

/* The members of a following effect that effect.h does not name yet. */
typedef struct {
    u8 pad0[0x28];
    AnchorView *parent;
} FollowView;
void Effect_UpdateWithSound(Obj250L *e, void *parent);

/* An effect's partIds and parts as one table. */
typedef struct {
    s16 ids[16];
    void *parts[16];
} EffectPartTab;

/* In scenario 0x18, inside a sound area whose id's high byte is 0x43 or 0x44, creates effect 0x22 at a point and starts
   its parts.
   File 1 only. */
void Effect_SpawnInZone(const f32 *at) {
    Obj250L *e;
    void *table[2];
    void *def;
    void *parts;

    if (gOptions.scenario == 0x18 && (u32)(((func_005445D0(at) & 0xFFFF) >> 8) - 0x43) < 2) {
        if ((e = Effect_AllocForId(0x22)) != NULL) {
            Effect_SelectVariant(e, 0x22, 0);
            Effect_FindDefinition((s32)e, table, (u16)e->unk206);
            def = table[0];
            parts = table[1];
            e->update = Effect_UpdateStandard;
            e->kind = 0xC;
            e->draw = Effect_DrawQueuedPart;
            e->ofs[0] = at[0];
            e->ofs[1] = at[1];
            e->ofs[2] = at[2];
            e->mtx = NULL;
            e->flags = 0x1A393;
            Effect_InitParts(e, def, parts, 0);
            e->unk1FF = 1;
        }
    }
}

/* Runs the step of a drifting spark: start, fly or end.
   File 1 only. */
void Effect_RunSparkStep(Thing *t) {
    jtbl_006D5BE8[t->act[0]](t);
}

/* Steps channel ch of light effect p along its n keys from k (Key_Interpolate reads the value at
   the channel's frame): scale, alpha, colour, turn, place and the rest.
   Both games. */
void Effect_StepKeyedChannel(LightFx *p, LightDef *d, s32 ch, s32 n, s32 k) {
    f32 f = Key_Interpolate(&d->keys[k], p->frames[ch], n);
    LightKey *key;

    switch (ch) {
    case 0:
        p->scale[0] = f / 16.0f;
        break;
    case 1:
        p->scale[1] = f / 16.0f;
        break;
    case 2:
        p->scale[2] = f / 16.0f;
        break;
    case 3:
        p->col[3] = f / 255.0f;
        break;
    case 15:
        p->col[0] = f / 255.0f;
        break;
    case 16:
        p->col[1] = f / 255.0f;
        break;
    case 17:
        p->col[2] = f / 255.0f;
        break;
    case 4:
        if (f < 0.0f) {
            f += 360.0f;
        }
        p->rot[0] = (u32)(0.5f + 65536.0f * f / 360.0f);
        break;
    case 5:
        if (f < 0.0f) {
            f += 360.0f;
        }
        p->rot[1] = (u32)(0.5f + 65536.0f * f / 360.0f);
        break;
    case 6:
        if (f < 0.0f) {
            f += 360.0f;
        }
        p->rot[2] = (u32)(0.5f + 65536.0f * f / 360.0f);
        break;
    case 7:
        p->pos[0] = p->ofs[0] + f / 16.0f;
        break;
    case 8:
        p->pos[1] = p->ofs[1] + f / 16.0f;
        break;
    case 9:
        p->pos[2] = p->ofs[2] + f / 16.0f;
        break;
    case 10:
        p->unk218 = f / 16.0f;
        break;
    case 11:
        p->unk21C = f / 16.0f;
        break;
    case 12:
        p->unk220 = f / 16.0f;
        break;
    case 13:
        p->unk224 = f / 16.0f;
        break;
    case 14:
        p->unk230 = D_00239D44 * (f / 16.0f);
        break;
    default:
        return;
    }
    p->frames[ch]++;
    if (n != 0) {
        n--;
    }
    key = &(&d->keys[k])[n];
    if (key->b <= p->frames[ch]) {
        p->frames[ch] = 0;
    }
}

/* The value at frame of n keys (each a value and the frame it is reached at), in a straight
   line between them.
   Both games. */
f32 Key_Interpolate(LightKey *keys, s32 frame, s32 n) {
    s32 i;
    LightKey *lo;
    LightKey *hi;

    for (i = 0; i < n; i++) {
        if (keys[i].b > frame) {
            break;
        }
    }
    if (i == n) {
        return keys[i - 1].a;
    }
    if (i == 0) {
        return keys[0].a;
    }
    lo = &keys[i - 1];
    hi = &keys[i];
    return lo->a + (f32)(key_value(hi) - key_value(lo)) * ((f32)(frame - lo->b) / (f32)(hi->b - lo->b));
}

/* Runs the step of an effect that shows only in some rooms: start, run or end.
   File 1 only. */
void Effect_RunOwnerEffectStep(Thing *t) {
    jtbl_006D81B8[t->act[0]](t);
}

/* Shows the effect in scenario 0x23 while the global flag 0x40000 is clear and the room has a listed height, hides
   it otherwise; returns that height.
   File 1 only. */
f32 Effect_ShowIfRoomAllows(Obj250L *e) {
    f32 h = D_006D8190[gOptionsRoom[0]];

    if (gOptionsScenario[0] != 0x23 || (gGlobalFlags[0] & 0x40000) || h == 0.0f) {
        e->visible = 0;
        e->act[0] = 2;
    } else {
        e->visible = 1;
        e->act[0] = 1;
    }
    return h;
}

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_f2.c. */
/* Makes the effect that the surface effect table gives for the kind, on the owner's matrix when there is one; the
   owner owns it.
   File 1 only. */
Obj250L *Effect_SpawnSurfaceEffect(DrawObjFull *owner, s32 kind, f32 *ofs) {
    Obj250L *p;
    Mat44 *m;
    s32 id;
    void *update;

    id = D_006D81E0[kind * 2];
    m = NULL;
    update = D_006D81E4[kind * 2];
    if (owner != NULL) {
        m = (Mat44 *)owner->unk50;
    }
    p = Effect_Spawn(m, ofs, gEffectMasks[id], id, 0, 0x1A193, update);
    if (p != NULL) {
        p->unk4 = kind;
        p->mtxCopy.m[3][2] = 0.0f;
        p->mtxCopy.m[3][1] = 0.0f;
        p->mtxCopy.m[3][0] = 0.0f;
        p->mtxCopy.m[3][3] = 1.0f;
        p->unk23E = 0;
        p->owner = owner;
        Effect_SetDefaultTint(p);
    }
    return p;
}

/* Sets a new effect's model and resets its three scale values, its colour and its two float parameters to 1.
   File 1 only. */
void Effect_ResetScaleAndColour(Obj250L *e, s16 model) {
    e->unk23A = model;
    e->velocity[2] = 1.0f;
    e->velocity[1] = 1.0f;
    e->velocity[0] = 1.0f;
    FIELD(e, f32, 0x214) = 1.0f;
    FIELD(e, f32, 0x210) = 1.0f;
    FIELD(e, f32, 0x20C) = 1.0f;
    FIELD(e, f32, 0x208) = 1.0f;
    FIELD(e, f32, 0x224) = 1.0f;
    FIELD(e, f32, 0x220) = 1.0f;
}

/* NOT USED BY FILE 2: its own is in game/effects/effect_random_angle_and_follow_f2.c. */
/* An effect that stays hidden for its delay, then each frame samples its parts' transforms and moves the changed
   ones toward the camera, until its lifetime runs out.
   File 1 only. */
void Effect_UpdateDelayed(Obj250L *e) {
    EffectPartTab *tab;
    u8 changed;
    void *part;
    s32 frames;
    s32 i;

    if (e->act[0] == 0) {
        frames = e->timer0 - 1;
        e->timer0 = frames;
        if ((s16)frames > 0) {
            e->visible = 0;
            return;
        }
        e->act[0]++;
        e->visible = 1;
    }
    e->timer1 -= 2;
    tab = (EffectPartTab *)e->partIds;
    if (e->timer1 < 0) {
        Effect_ReleaseParts(e);
        Effect_Free(e);
        return;
    }
    for (i = 0; i < e->nparts; i++) {
        part = tab->parts[i];
        changed = Effect_SamplePartPose(e, part, tab->ids[i]);
        e->unkF4[i] = changed;
        if (changed) {
            Effect_PushPartTowardCamera(e, e->unkF0, part);
        }
    }
    e->timer2 += 2;
}

/* NOT USED BY FILE 2: its own is in game/effects/effect_random_angle_and_follow_f2.c. */
/* Follows the follow point of the effect's parent actor; on its first run sets its start mode by the target's
   type, or releases the effect when it has no parent.
   File 1 only. */
void Effect_FollowParentAndPlaySound(Obj250L *e) {
    FollowView *v = (FollowView *)e;
    AnchorView *parent = v->parent;

    if (e->act[3] == 0) {
        if (parent != NULL) {
            e->act[3] = 1;
            if (((DrawObjFull *)e->target)->type == 0) {
                e->unk4 = 1;
                e->unk23C = 4;
            } else {
                e->unk4 = 3;
                e->unk23C = 7;
            }
            e->timer3 = 0x18;
            e->timer1 -= 2;
            e->timer2 += 2;
        } else {
            Effect_ReleaseParts(e);
            Effect_Free(e);
            return;
        }
    }
    *(Vec3 *)e->ofs = *(Vec3 *)parent->anchor;
    Effect_UpdateWithSound(e, parent);
}

/* Counts down an effect's delay and, when it ends, starts its random-yaw update.
   Both games. */
void Effect_WaitThenStart(Obj250L *e) {
    /* match: the s16 temporary gives the original's sign re-extension of the decremented halfword */
    s16 t = e->timer0 - 1;

    e->timer0 = t;
    if (t < 0) {
        e->timer0 = 0;
        e->update = Effect_UpdateSimple;
        Effect_UpdateSimple(e);
    }
}
