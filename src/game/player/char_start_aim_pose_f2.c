// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > char_start_aim_pose_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* How File 2 starts the pose of the aim. */

#include "common.h"
#include "char_start_aim_pose_f2.h"
#include "enums/condition.h"

/* Starts the motions of the other end of the aim on both layers.
   File 2 only. */
static inline void StartAimTracks(DrawObjFull *o, u16 id, u8 cond) {
    void *set;
    s32 frame1;
    s32 frame0;
    MotRef *ref;
    s8 setId;

    ref = &D_006F2780[D_006F2250[id & 0xFFF][cond]];
    setId = (((u8 *)ref)[0] & 0xF0) >> 4;
    if (setId == 0xF) {
        ref = &D_006F2780[(u16)ref->v[3] + o->character];
        setId = (((u8 *)ref)[0] & 0xF0) >> 4;
    }
    frame1 = (s16)((u16)ref->v[2] & 0xFFF);
    frame0 = (s16)((u16)ref->v[3] & 0xFFF);
    set = Char_GetMotionSet(o, setId);
    Actor_StartTrackOfBank(0.0f, o, set, (s16)frame1, 1, 1);
    Actor_StartTrackOfBank(0.0f, o, set, (s16)frame0, 0, 1);
}

/* Starts the motion of the other end of the aim on the upper layer.
   File 2 only. */
static inline void StartAimTrack(DrawObjFull *o, u16 id, u8 cond) {
    MotRef *ref;
    s8 setId;

    ref = &D_006F2780[D_006F2250[id & 0xFFF][cond]];
    setId = (((u8 *)ref)[0] & 0xF0) >> 4;
    if (setId == 0xF) {
        ref = &D_006F2780[(u16)ref->v[3] + o->character];
        setId = (((u8 *)ref)[0] & 0xF0) >> 4;
    }
    Actor_StartTrackOfBank(0.0f, o, Char_GetMotionSet(o, setId), (s16)((u16)ref->v[2] & 0xFFF), 1, 1);
}

/* Starts the pose of the aim, on both layers, by how far up or down it is; step 1 is firing.
   File 2 only. */
void Char_StartAimPose(DrawObjFull *o, u8 step) {
    ModelMotionData *m;
    f32 k;
    MotionTrack *t;
    u16 i;
    u8 down;
    u16 kind;
    u16 id;
    u8 cond;
    s32 pick;

    cond = o->condition;
    pick = random_number(1) % 3;
    if (o->status & 8) {
        cond = 3;
    }
    if (o->status & 0x60) {
        cond = CONDITION_FINE;
    }
    kind = D_006E5945[(u16)o->weaponKind].kind;
    m = (ModelMotionData *)o->model;
    if (o->aimWait != 0) {
        o->aimBlendSpeed = 1.0f / (f32)o->aimWait;
        o->aimBlend = 0.0f;
        save_motion_layer_pose(*m->blocks, 0);
        save_motion_layer_pose(*m->blocks, 1);
    }
    switch (step) {
    case 0:
        Char_StartMotion(o, D_00732854[kind][0], 0.0f, 0.0f);
        break;
    case 1:
        switch (kind) {
        case 8:
            Char_StartMotion(o, D_007329F2[pick][0], 0.0f, 0.0f);
            break;
        default:
            Char_StartMotion(o, D_0073285C[kind][0], 0.0f, 0.0f);
            break;
        }
        break;
    }
    down = 0;
    for (i = 0; i < (u8)o->layerCount; i++) {
        *(Vec3 *)&o->unk4F0[0xC] = *(Vec3 *)o->rootMove;
        t = &o->motionTracks[i];
        t->event |= 8;
        t->unk18 = 2;
        *(f32 *)&t->unk10 = 0.0f;
        t->weight = (f32)o->aimPitch / 8192.0f;
        if (t->weight < 0.0f) {
            t->weight *= -1.0f;
            down = 1;
        }
        k = t->weight > 1.0f ? 1.0f : t->weight;
        t->weight = 1.0f - k;
    }
    switch (step) {
    case 0:
        id = D_006F17B0[kind][down ? 3 : 1];
        break;
    case 1:
        switch (kind) {
        case 8:
            id = ((u16 *)D_007329F0)[pick * 3 + (down ? 2 : 0)];
            break;
        default:
            id = D_006F17B0[kind][down ? 7 : 5];
            break;
        }
        break;
    }
    StartAimTracks(o, id, cond);
    Actor_BlendTracks(o, 1, o->motionTracks[1].weight, 1.0f - o->motionTracks[1].weight);
    Actor_BlendTracks(o, 0, o->motionTracks[0].weight, 1.0f - o->motionTracks[0].weight);
    if (o->aimWait != 0) {
        o->aimWait--;
        o->aimBlend += o->aimBlendSpeed;
        blend_layer_motion(*m->blocks, 0, o->aimBlend);
        blend_layer_motion(*m->blocks, 1, o->aimBlend);
        if (o->aimWait == 0) {
            o->aimBlend = 0.0f;
            o->aimBlendSpeed = 0.0f;
        }
    }
}

/* Starts the pose of the aim on the upper body alone, while the legs walk.
   File 2 only. */
void Char_StartAimPoseWhileWalking(DrawObjFull *o, u8 step) {
    f32 k;
    MotionTrack *t;
    u16 i;
    u8 down;
    u16 kind;
    u16 id;
    u8 cond;
    s32 pick;
    MotRef copy;

    cond = o->condition;
    pick = random_number(1) % 3;
    if (o->status & 8) {
        cond = 3;
    }
    if (o->status & 0x60) {
        cond = CONDITION_FINE;
    }
    kind = D_006E5945[(u16)o->weaponKind].kind;
    switch (step) {
    case 0:
    case 2:
        copy = *Char_GetMotionRef(o, D_00732854[kind][0]);
        Char_ApplyMotionRefToLayers(o, &copy, 0.0f, 0.0f, 1);
        break;
    case 1:
        switch (kind) {
        case 8:
            copy = *Char_GetMotionRef(o, D_007329F2[pick][0]);
            break;
        default:
            copy = *Char_GetMotionRef(o, D_0073285C[kind][0]);
            break;
        }
        Char_ApplyMotionRefToLayers(o, &copy, 0.0f, 0.0f, 1);
        break;
    }
    down = 0;
    for (i = 1; i < (u8)o->layerCount; i++) {
        *(Vec3 *)&o->unk4F0[0xC] = *(Vec3 *)o->rootMove;
        t = &o->motionTracks[i];
        t->event |= 8;
        t->unk18 = 2;
        *(f32 *)&t->unk10 = 0.0f;
        t->weight = (f32)o->aimPitch / 8192.0f;
        if (t->weight < 0.0f) {
            t->weight *= -1.0f;
            down = 1;
        }
        k = t->weight > 1.0f ? 1.0f : t->weight;
        t->weight = 1.0f - k;
    }
    switch (step) {
    case 0:
    case 2:
        id = D_006F17B0[kind][down ? 3 : 1];
        break;
    case 1:
        switch (kind) {
        case 8:
            id = ((u16 *)D_007329F0)[pick * 3 + (down ? 2 : 0)];
            break;
        default:
            id = D_006F17B0[kind][down ? 7 : 5];
            break;
        }
        break;
    }
    StartAimTrack(o, id, cond);
    Actor_BlendTracks(o, 1, o->motionTracks[1].weight, 1.0f - o->motionTracks[1].weight);
}
