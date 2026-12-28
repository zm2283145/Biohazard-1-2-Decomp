/* BOTH GAMES | game > not sorted yet > not_sorted_yet_31.c */
/* GAME.BIN (File 1): per-frame effect tasks. */

#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "effect.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "model.h"

/* A falling-pose effect (a body part or an item that tumbles forward and lands). */
typedef struct FallingPose {
    u8 pad00;
    s8 visible;             /* 0x001 */
    u8 pad02[0x8 - 0x2];
    u8 step;                /* 0x008 */
    u8 pad09[0x28 - 0x9];
    s32 owner;              /* 0x028: the actor it came from */
    u8 pad2C[0x38 - 0x2C];
    f32 pos[3];             /* 0x038 */
    u8 pad44[0x90 - 0x44];
    s16 angle[3];           /* 0x090 */
    u8 pad96[0xC4 - 0x96];
    f32 fallSpeed;          /* 0x0C4 */
    u8 padC8[0xD0 - 0xC8];
    f32 gravity;            /* 0x0D0 */
    u8 padD4[0x115 - 0xD4];
    u8 flags115;            /* 0x115 */
    u8 pad116[0x170 - 0x116];
    f32 floorY;             /* 0x170 */
} FallingPose;

extern f32 D_00239D50;          /* the fall acceleration */
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void attach_contact_descriptor_from_three_banks_to_owner_packet(void *o, s32 a, s32 b);
void request_actor_bone_offset_child_resource64_with_callback580230_candidate(void *o);
void Eff_SpawnBoneFollow65(void *o);
void clear_pose_work_active_and_render_flags_then_return_pool_record(void *o);
void request_spatial_actor_sound_bank12(s32 owner, s32 sound, s32 a);
/* match: the original leaves two pointers in a1 and a2 when it calls flmatInit, so this file declares it with more
   arguments, and so keeps its own declarations of the maths functions instead of including vu0.h. */
void flmatInit();
void flvecRotY(void *lpvec, f32 y);

#ifdef VERSION_F2
s8 D_006D56A0[12][4] = {
    { 6, -1, 3, 1 },
    { 11, -1, 26, 1 },
    { 12, -1, 27, 1 },
    { 13, -1, 28, 1 },
    { 14, -1, 38, 1 },
    { 16, -1, 39, 1 },
    { 17, -1, 80, 1 },
    { 18, -1, 82, 1 },
    { 19, -1, 95, 1 },
    { 21, -1, -80, 1 },
    { 22, -1, 36, 1 },
    { 0, 0, 0, 0 },
};
#else
Vec3 D_006D5490 = {
    0.0f, 7.5f, -7.5f,
};

s8 D_006D56A0[19][5] = {
    { 0, -1, 3, 1, 0 },
    { -1, -1, -1, 1, 0 },
    { -1, -1, -1, 1, 0 },
    { -1, -1, -1, 1, 0 },
    { 4, -1, 13, 1, 0 },
    { 5, -1, 26, 1, 0 },
    { 6, -1, 27, 1, 0 },
    { 7, -1, 28, 1, 0 },
    { 8, -1, 38, 1, 0 },
    { 10, -1, 39, 1, 0 },
    { 10, -1, 39, 1, 0 },
    { 11, -1, 80, 1, 0 },
    { 12, -1, 82, 1, 0 },
    { 13, -1, 95, 1, 0 },
    { 0, 0, 100, -1, 2 },
    { 2, 0, 101, -1, 3 },
    { 2, 0, 13, -1, 4 },
    { 2, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0 },
};

char D_0070BBD0[16] = "NUMBER %d";

char D_0070BBE0[32] = "POS = %f, %f, %f";
#endif

#ifdef VERSION_F2
Vec3 D_006D5490 = {
    0.0f, 7.5f, -7.5f,
};
#endif

#ifdef VERSION_F1
/* Per-frame task of a falling pose effect: the first step starts the fall (speed -2, the floor height under it);
   the second moves it forward by 1.5 times its facing and drops it by the fall speed, and when it reaches the floor
   it lands, marks itself done, frees its pose and plays its owner's landing sound.
   File 1 only. */
void Pose_FallForward(FallingPose *e) {
    f32 rot[16];
    f32 moved[3];
    f32 forward[3];
    u8 kind;

    flmatInit(rot);
    switch (e->step) {
    case 0:
        e->step++;
        e->visible = 1;
        e->fallSpeed = -2.0f;
        e->gravity = D_00239D50;
        e->floorY = Coll_GetFloorHeight(e->pos, &kind, 0xFF);
        attach_contact_descriptor_from_three_banks_to_owner_packet(e, 3, 1);
        request_actor_bone_offset_child_resource64_with_callback580230_candidate(e);
        Eff_SpawnBoneFollow65(e);
        break;
    case 1:
        Mtx_RotAngles(e->angle[0], e->angle[1], e->angle[2], rot);
        forward[0] = 0.0f;
        forward[1] = 0.0f;
        forward[2] = 1.0f;
        flvecApplyMat33(moved, forward, rot);
        e->pos[0] += (f32)(1.5 * moved[0]);
        e->pos[2] += (f32)(1.5 * moved[2]);
        e->pos[1] += e->fallSpeed;
        if (e->pos[1] > e->floorY) {
            e->fallSpeed += e->gravity;
            break;
        }
        e->step++;
        e->pos[1] = e->floorY;
        e->flags115 |= 1;
        clear_pose_work_active_and_render_flags_then_return_pool_record(e);
        request_spatial_actor_sound_bank12(e->owner, 7, 0);
        break;
    }
}

extern f32 D_00710A80[][3];
extern s32 D_0023BF38;
extern s8 D_0023BF40;
extern u32 D_00306500[];
extern u32 D_00306508[];
extern char D_0070BBD0[];
extern char D_0070BBE0[];

s32 is_session_submode_1_or_2(void);
void disabled_positioned_debug_text_sink(s32 x, s32 y, const char *fmt, ...);

/* Debug tool for the crowd: unless the session is in submode 1 or 2, the held pad bits 4/8 and 1/2 move the chosen
   figure's place in D_00710A80 by 10 along x and z, a press of 0x20 picks the next figure, and its number and place
   are printed with the (disabled) debug text.
   match: stands after Pose_FallForward, whose double arithmetic registers soft-float helpers before this function is
   compiled so the last print reloads D_0023BF38 into a2.
   File 1 only. */
void func_00663560(void) {
    u32 pad;

    if (is_session_submode_1_or_2() == 1) {
        return;
    }
    pad = D_00306508[0];
    if (pad & 4) {
        D_00710A80[D_0023BF38][0] += 10.0f;
    }
    if (pad & 8) {
        D_00710A80[D_0023BF38][0] -= 10.0f;
    }
    if (pad & 1) {
        D_00710A80[D_0023BF38][2] += 10.0f;
    }
    if (pad & 2) {
        D_00710A80[D_0023BF38][2] -= 10.0f;
    }
    if (D_00306500[0] == 0x20) {
        D_0023BF38++;
    }
    if (D_0023BF38 >= D_0023BF40) {
        D_0023BF38 = 0;
    }
    disabled_positioned_debug_text_sink(2, 0x2B, D_0070BBD0, D_0023BF38);
    disabled_positioned_debug_text_sink(2, 0x2C, D_0070BBE0, D_00710A80[D_0023BF38][0], D_00710A80[D_0023BF38][1],
                                        D_00710A80[D_0023BF38][2]);
}
#endif

Obj250L *Effect_Spawn(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);

void flmatGetTrans(void *trans, const void *lpmat);
s32 Grid_FirstTriangleHit(f32 *prev, f32 *cur, f32 *a, f32 *b, s32 c, s32 d, u8 *kind);
Obj250L *Effect_SpawnStandard(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags);
void request_actor_bank_twelve_sound_at_explicit_position_when_actor_tags_present(Thing *t, s32 a, f32 *pos);

extern Vec3 D_006D54F8;
void update_camera_adjusted_effect(Obj250L *e);

#ifdef VERSION_F1
/* Starts effect 100 on the effect's target at a fixed offset turned by the target's yaw and carried by one of its
   bones (bone 14, or bone 21 when the target's variant is not 1).
   File 1 only. */
void request_actor_bone_offset_child_resource64_with_callback580230_candidate(void *o) {
    Vec3 off;
    f32 pos[3];
    f32 rot[16];
    Thing *t;
    s32 bone;

    off = D_006D54F8;
    t = ((Obj250L *)o)->target;
    if (t != 0) {
        ThingDef *defs = gThingKinds[t->kind].defs;
        flmatInit(rot, &off, &D_006D54F8);
        Mtx_RotAngles(0, t->rot[1], 0, rot);
        bone = defs[t->def].unk5 != 1 ? 21 : 14;
        flvecApplyMat33((f32 *)&off, (f32 *)&off, *(f32 **)(t->model->blockTable + bone * 4));
        flmatGetTrans(pos, *(f32 **)(t->model->blockTable + bone * 4));
        func_003404F0(pos, pos, (f32 *)&off);
        Effect_Spawn((Mat44 *)rot, pos, 0, 0x64, 0, 0x1A193, update_camera_adjusted_effect);
    }
}

/* Plays the effect's start sound once, then casts a segment 30 units down from the given position; on the first hit
   it marks the effect and starts the splash effect where the segment ended.
   File 1 only. */
void func_00547E10(Obj250L *e, f32 *pos) {
    s32 kind;
    Thing *actor = *(Thing **)e->unk28;
    Vec3 trans;
    Vec3 normal;
    Vec3 to;
    Vec3 from;
    Vec3 hit;

    if (e->timer2 == 0) {
        request_actor_bank_twelve_sound_at_explicit_position_when_actor_tags_present(actor, e->timer3, pos);
    }
    if (e->act[3] == 0) {
        flmatGetTrans(&trans.x, (f32 *)&e->mtxCopy);
        to = *(Vec3 *)pos;
        from = *(Vec3 *)pos;
        to.y -= 30.0f;
        if (Grid_FirstTriangleHit(&from.x, &to.x, &trans.x, &normal.x, 0, 0, (u8 *)&kind) != 0) {
            e->act[3] = 1;
            hit.x = pos[0];
            hit.y = 3.0f + trans.y;
            hit.z = pos[2];
            Effect_SpawnStandard(NULL, &hit.x, 0xFFFF, 0x6A, 0, 0x1A193);
            e->act[2] = 1;
        }
    }
}
#endif

/* A pose effect that copies the position and matrix of a linked item thing each frame. */
typedef struct LinkedPose {
    s8 pad00;
    s8 visible;             /* 0x001 */
    u8 pad02;
    u8 item;               /* 0x003: the linked item's slot */
    u8 pad04[4];
    u8 step;                /* 0x008 */
    u8 pad09[0x12 - 0x9];
    s16 done;               /* 0x012 */
    u8 pad14[0x28 - 0x14];
    u8 *owner;              /* 0x028 */
    u8 pad2C[0x38 - 0x2C];
    Vec3 pos;               /* 0x038 */
    u8 pad44[0x50 - 0x44];
    Mat44 mat;              /* 0x050 */
    u8 pad90[0x115 - 0x90];
    u8 flags115;            /* 0x115 */
    u8 pad116[0x13F - 0x116];
    u8 stop;                /* 0x13F */
} LinkedPose;

typedef struct {
    u8 pad[0x1C0];
    Mat44 mat;              /* 0x1C0 */
    Vec3 muzzle;            /* 0x200 */
} LinkedItemThing;

typedef struct {
    LinkedItemThing *thing;
    u8 pad[0x3C - 4];
} LinkedItemRef;

extern LinkedItemRef D_3967EC[];

#ifdef VERSION_F1
/* Per-frame task: copies the held item's muzzle position and matrix each frame until the item is gone or its
   owner's flag 1 is set, then marks the effect done and clears that flag.
   File 1 only. */
void Effect_FollowHeldItemMuzzle(LinkedPose *e) {
    u8 *owner = e->owner;
    LinkedItemThing *t;

    switch (e->step) {
    case 0:
        e->step++;
        e->visible = 0;
    case 1:
        if (e->stop != 0 || (t = D_3967EC[e->item].thing) == 0 || (owner[0x115] & 1)) {
            e->step++;
            e->flags115 |= 1;
            e->done = 1;
            owner[0x115] &= 0xFE;
            return;
        }
        e->pos = t->muzzle;
        e->mat = D_3967EC[e->item].thing->mat;
        break;
    }
}
#endif

s32 Eff_SampleChildTrack(Obj250L *e, void *part, s32 id, s32 flags);

#ifdef VERSION_F1
/* Refreshes the matrix an effect follows from a bone of its target, samples each of its parts into the part flags,
   then steps its two render counters by 2. Returns -1 when the effect is hidden, 1 when the countdown wraps and 0
   otherwise.
   File 1 only. */
s32 Effect_UpdateOnJoint(Obj250L *e) {
    f32 **nodes;
    f32 *node;
    u8 *base;
    s32 i;

    if (e->visible == 0) {
        return -1;
    }
    nodes = (f32 **)((u8 *)((DrawObjFull *)e->target)->model + 0x820);
    if (e->unk4 != 3) {
        flmatCopy((f32 *)&e->mtxCopy, nodes[e->unk5]);
    } else {
        flmatInit((f32 *)&e->mtxCopy);
        node = nodes[e->unk5];
        *(Vec3 *)e->ofs = *(Vec3 *)&node[0xC];
    }
    base = (u8 *)e + 0x114;
    for (i = 0; i < e->nparts; i++) {
        e->unkF4[i] = Eff_SampleChildTrack(e, *(void **)(base + i * 4 + 0x20), *(s16 *)(base + i * 2), e->unk23E);
    }
    e->timer2 += 2;
    e->timer1 -= 2;
    if (e->timer1 < 0) {
        e->timer1 = 0x3B;
        e->timer2 = 0x1E;
        return 1;
    }
    return 0;
}
#endif

extern u16 gOptionsRoom[];
s32 Char_CheckZonesAndIdle(DrawObjFull *o);
s32 apply_ordered_action_two_control_resource_target_and_repeat_timing_policy(DrawObjFull *o);

#ifdef VERSION_F1
/* Tells whether the character's action may move on: in step 2 or 5 a press of control 0x20 picks the next step (3
   or 6 inside the motion's frame window, 10 or 11 outside it); otherwise it may break off when it is idle in a
   zone, or when a control in mask 0x440 is pressed and its policy allows it.
   File 1 only. */
s32 Char_PickFollowUpOrInterrupt(DrawObjFull *o) {
    if (o->type == 0) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    switch (o->act[2]) {
    case 2:
        if (o->unkBCA[3] == 1 && (o->ctrl.pressed & 0x20)) {
            if (!(o->unk1E4 < 14.0f) && o->unk1E4 <= 26.0f) {
                o->act[2] = 3;
                return 1;
            }
            o->act[2] = 10;
            return 1;
        }
        break;
    case 5:
        if (o->ctrl.pressed & 0x20) {
            if (!(o->unk1E4 < 12.0f) && o->unk1E4 <= 24.0f) {
                o->act[2] = 6;
                return 1;
            }
            o->act[2] = 11;
            return 1;
        }
        break;
    }
    if (o->motionPassed & 0x80) {
        if (!(o->ctrl.cur & 0x440)) {
            return 0;
        }
        if (apply_ordered_action_two_control_resource_target_and_repeat_timing_policy(o)) {
            return 1;
        }
    }
    return 0;
}
#endif

/* A 4x4 matrix as 16 words. */
typedef struct AnchorMtx {
    s32 w[16];
} AnchorMtx;

/* The model bank of a source actor. */
typedef struct AnchorSrcBank {
    u8 pad00[0x870];
    AnchorMtx *mtx;         /* 0x870: the pose matrix */
} AnchorSrcBank;

/* The model bank of an owner: one destination matrix pointer per job slot. */
typedef struct AnchorBank {
    u8 pad00[0x81C];
    AnchorMtx *dst[1];      /* 0x81C: indexed by the job's slot */
} AnchorBank;

/* The actor whose pose is copied. */
typedef struct AnchorSrc {
    u8 pad00[0x34];
    AnchorSrcBank *bank;    /* 0x034 */
    u8 pad38[0x92 - 0x38];
    u16 yaw;                /* 0x092 */
    u8 pad94[0xB4 - 0x94];
    f32 push[3];            /* 0x0B4 */
} AnchorSrc;

typedef struct AnchorOwner {
    u8 pad00[0x24];
    AnchorSrc *src;         /* 0x024 */
    u8 pad28[0x34 - 0x28];
    AnchorBank *bank;       /* 0x034 */
    u8 pad38[0xF4 - 0x38];
    s8 flagsF4[4];          /* 0x0F4: File 1 uses only [3]; File 2 one per job slot */
    u8 padF8[0x1E4 - 0xF8];
    f32 frame;              /* 0x1E4 */
    u8 pad1E8[0x1F2 - 0x1E8];
    u16 state;              /* 0x1F2 */
    u8 pad1F4[VER(0xD32, 0xD4A) - 0x1F4];
    s8 done;                /* 0xD32 / 0xD4A */
} AnchorOwner;

typedef struct AnchorJob {
    u8 pad00[3];
    u8 slot;                /* 0x03 */
    u8 unk04;               /* 0x04: File 2 picks the owner's flag by its low two bits */
    u8 pad05[3];
    u8 step;                /* 0x08 */
    u8 pad09[0x24 - 0x9];
    AnchorSrc *src;         /* 0x24 */
    AnchorOwner *owner;     /* 0x28 */
} AnchorJob;

extern Vec3 D_006D5490;
extern f32 kTwoPi;      /* 2 pi */
void flmatScale33(void *lpmat, f32 scale);

/* Copies the source character's matrix into the owner's two matrix slots, scaling the first by a factor that
   follows the owner's motion frame (motions 0x15E and 0x15F), then moves the second by the source's push turned to
   its facing.
   File 2 sets the owner flag of its own job slot.
   Both games. */
void Task_CopyMatricesScaledByFrame(AnchorJob *job) {
    Vec3 off = D_006D5490;
    AnchorOwner *o = job->owner;
    AnchorSrc *src = job->src;
    f32 scale = 1.0f;
    f32 *m;
    u16 state;
    f32 frame;

    if (o->state != 0x15E && o->state != 0x15F) {
        job->step = 0xFF;
    }
    switch (job->step) {
    case 0:
        job->step++;
        o->flagsF4[VER(3, job->unk04 & 3)] = 1;
        src = o->src;
        job->src = src;
    case 1:
        *o->bank->dst[job->slot + 1] = *src->bank->mtx;
        state = o->state;
        frame = o->frame;
        if (state == 0x15E && frame < 24.0f) {
            if (frame < 18.0f) {
                job->step = 0xFF;
                return;
            }
            if (frame <= 22.0f) {
                scale = 0.375f * (frame - 18.0f);
            } else {
                scale = 1.5f + -0.25f * (frame - 22.0f);
            }
        } else if (state == 0x15F && !(frame <= 4.0f)) {
            if (frame <= 6.0f) {
                scale = 1.0f + 0.25f * (frame - 4.0f);
            } else if (frame <= 10.0f) {
                scale = 1.5f + -0.375f * (frame - 6.0f);
            } else {
                job->step = 0xFF;
                return;
            }
        }
        if (scale != 1.0f) {
            flmatScale33((f32 *)o->bank->dst[job->slot + 1], scale);
        }
        *o->bank->dst[job->slot] = *src->bank->mtx;
        flvecRotY(&off.x, kTwoPi * (f32)(s32)src->yaw / 65536.0f);
        m = (f32 *)o->bank->dst[job->slot];
        m[12] += off.x * src->push[0];
        m = (f32 *)o->bank->dst[job->slot];
        m[13] += off.y * src->push[1];
        m = (f32 *)o->bank->dst[job->slot];
        m[14] += off.z * src->push[2];
        if (o->done != 0) {
            job->step = 0xFF;
        }
        break;
    default:
        o->done = 1;
        o->flagsF4[VER(3, job->unk04 & 3)] = 0;
        Task_Free(job);
        break;
    }
}

#include "shot.h"

typedef struct {
    s16 v[4];
} Rot4;

Shot *Shot_Alloc(s32 last);
void Shot_Update(Shot *s);
extern s8 D_006D56A0[][VER(5, 4)];   /* File 2 rows are 4 bytes */
extern s8 D_006D56A1[][VER(5, 4)];
#ifdef VERSION_F2
extern u8 D_006D56A2[][4];
#else
extern s8 D_006D56A2[][5];
#endif
extern u16 gOptionsRoom[];
extern s16 gFreeShotCount;
#ifdef VERSION_F2
#define D_00341EB0 func_00341EB0   /* the in-game draw routine; File 2 names it by its File 1 address */
#endif
extern u8 D_00341EB0[];

/* Creates a shot for a character in the current room: it flies from the given matrix, position and angles for 180
   frames. `item` picks the shot's kind and sound; `weapon` is stored in it. Does nothing when the character is in
   another room or no shot is free.
   Both games. */
void Shot_Create(DrawObjFull *owner, f32 *matrix, f32 *pos, s16 *rot, s32 item, s32 weapon) {
    Shot *s;

#ifdef VERSION_F2
    if (owner->room == gOptionsRoom[0] && (u8)item < 11 && (s = Shot_Alloc(1)) != NULL) {
#else
    if (owner->room == gOptionsRoom[0] && (s = Shot_Alloc(1)) != NULL) {
#endif
        s->active = 1;
        s->type = 9;
        s->item = item;
        s->kind = D_006D56A0[(u8)item][0];
#ifndef VERSION_F2
        s->kind += 6;
#endif
        s->weapon = weapon;
        s->unk30 = D_006D56A1[(u8)item][0];
        s->update = Shot_Update;
        s->draw = D_00341EB0;
        s->owner = owner;
        s->owner2 = owner;
        s->unk31 = 0x40 - gFreeShotCount;
        s->life = 0xB4;
        *(Vec3 *)s->pos = *(Vec3 *)pos;
        *(Rot4 *)s->rot = *(Rot4 *)rot;
        s->mtx = *(Mat44 *)matrix;
        s->unkC4 = 0;
        s->unkC0 = 0;
        s->unkC8 = 0;
        attach_contact_descriptor_from_three_banks_to_owner_packet((DrawObjFull *)s, D_006D56A2[(u8)item][0], 1);
    }
}

typedef struct WalkPose {
    u8 pad00;
    s8 visible;             /* 0x001 */
    u8 pad02[0x8 - 0x2];
    u8 step;                /* 0x008 */
    u8 pad09[0xC - 0x9];
    s16 timer;              /* 0x00C */
    u8 pad0E[0x24 - 0xE];
    struct WalkPose *follow; /* 0x024 */
    u8 pad28[0x38 - 0x28];
    f32 pos[3];             /* 0x038 */
    u8 pad44[0x170 - 0x44];
    f32 floorY;             /* 0x170 */
} WalkPose;

extern Vec3 D_006D5638;
extern Vec3 D_006D5648;
Obj250L *construct_secondary_follow_work_with_parent_variant_and_shared_render_callback(void *target, s32 b);
#ifdef VERSION_F1
/* Per-frame task: the first step makes the follower effect (or frees itself when none can be made) and sets its
   timer; then every frame it moves by a fixed offset, drops to the floor, places the follower and counts down.
   File 1 only. */
void Effect_WalkOnFloorWithFollower(WalkPose *e) {
    Vec3 a = D_006D5638;
    Vec3 b = D_006D5648;
    WalkPose *follow = e->follow;
    u8 kind;
    Obj250L *work;

    switch (e->step) {
    case 0:
        e->step++;
        e->visible = 0;
        work = construct_secondary_follow_work_with_parent_variant_and_shared_render_callback(e, 0);
        if (work == NULL) {
            clear_pose_work_active_and_render_flags_then_return_pool_record(e);
            break;
        }
        e->follow = (WalkPose *)work;
        e->timer = 0x4B0;
        break;
    case 1:
        func_003404F0(e->pos, e->pos, &a.x);
        e->pos[1] = e->floorY =Coll_GetFloorHeight(e->pos, &kind, 0xFF);
        func_003404F0(follow->pos, e->pos, &b.x);
        if (--e->timer < 0) {
            e->step++;
        }
        break;
    }
}
#endif

/* The same as Shot_Create but it plays no sound for the new shot.
   Both games. */
void Shot_CreateSilent(DrawObjFull *owner, f32 *matrix, f32 *pos, s16 *rot, s32 item, s32 weapon) {
    Shot *s;

    if (owner->room == gOptionsRoom[0] && VER(1, (u8)item < 11)) {   /* File 2 also checks the item */
        if ((s = Shot_Alloc(1)) != NULL) {
            s->active = 1;
            s->type = 9;
            s->item = item;
            s->kind = D_006D56A0[(u8)item][0];
#ifndef VERSION_F2
            s->kind += 6;   /* File 2 keeps the table's kind */
#endif
            s->weapon = weapon;
            s->unk30 = D_006D56A1[(u8)item][0];
            s->update = Shot_Update;
            s->draw = D_00341EB0;
            s->owner = owner;
            s->owner2 = owner;
            s->unk31 = 0x40 - gFreeShotCount;
            s->life = 180;
            *(Vec3 *)s->pos = *(Vec3 *)pos;
            *(Rot4 *)s->rot = *(Rot4 *)rot;
            s->mtx = *(Mat44 *)matrix;
            s->unkC4 = 0;
            s->unkC0 = 0;
            s->unkC8 = 0;
        }
    }
}

#ifndef VERSION_F2
Vec3 D_006D5638 = { 0.16666667f, 0.0f, 0.7083333f };
Vec3 D_006D5648 = { 450.0f, 100.0f, 100.0f };
#endif
