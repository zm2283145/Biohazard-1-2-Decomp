/* BOTH GAMES | engine > models and animation > skeleton.c */
/* Skeletons. */
#include "system.h"
#include "model.h"
#include "ps2mem.h"
#include "vu0.h"

/* A copy of a decoded motion (tmp->data, data->size bytes) in movable memory; its handle. */
typedef struct {
    u8 unk0[0x18];
    u32 size; /* 0x18 */
} MotionData;

typedef struct {
    u8 unk0[0x14];
    MotionData *data; /* 0x14 */
} MotionTmp;

s32 flPS2GetSystemMemoryHandle(u32 size, s32 unused);
void flCalcTransSISub(FlBone *b, f32 *parent, f32 sx, f32 sy, f32 sz);
void flPS2_Mem_move64(u128 *src, u128 *dst, s32 n); /* copies n matrices (assembly) */
s32 build_bone_list(FlBone **bones, s32 skel, s32 a, s32 mode);
s32 flGetHierarchy3(FlBone *bones, s32 skel, s32 a, s32 mode);
extern f32 flPS2INITMATRIX[4][4];

#define BONE_MATRICES PS2_SPR(0x70003700) /* the skinning matrices, one for each bone, in the scratchpad */

/* A built skeleton and its bones, as BoneDef and SkelHeader in capcom/model_2.h; that header and model.h share an
   include guard, so the two are repeated here. */
typedef struct {
    s16 id;
    u16 layer;          /* 0x02: the motion layer that moves it */
    u8 pad04[2];
    s16 child;          /* 0x06: -1: none */
    s16 next;           /* 0x08: the next sibling; -1: none */
    s16 unkA;
    u8 pad0C[4];
    f32 v[3][4];        /* 0x10: scale, rotation, translation */
} SkelFileBone;         /* 0x40 */

typedef struct {
    s16 unk0;
    s16 n;              /* 0x02: bones */
    s32 headerSize;     /* 0x04 */
    s32 block;          /* 0x08 */
    s32 size;           /* 0x0C: bytes */
    SkelFileBone bones[1];
} SkelFile;

s32 flInitPostureHierarchySISub(FlBone *b, f32 sx, f32 sy, f32 sz, f32 *parent);
s32 flInitPostureHierarchyMAYASub(FlBone *b, f32 sx, f32 sy, f32 sz, f32 *parent);
s32 flGetHierarchyData2(FlBone *b, u8 *skel, s32 i);
void link_bone_list(FlBone **bones, FlBone *b, FlBone *parent);
s32 flInitPostureHierarchySI(FlBone *b);
s32 flInitPostureHierarchyMAYA(FlBone *b);
void flGetHierarchy3_sub(FlBone *bones, FlBone *b, FlBone *parent);
s32 flGetMatrixSI(f32 *m, f32 *v, f32 sx, f32 sy, f32 sz);
s32 flGetMatrixWithoutScale(f32 *m, f32 *v);
s32 flGetMatrixMAYA(f32 *m, f32 *v, f32 sx, f32 sy, f32 sz);

#define MOTION_KIND 0xF000
#define MOTION_FLOAT 0x1000         /* the channels give the values as they are */
#define MOTION_FIXED 0x2000         /* fixed point: angles in 16384ths of a turn, the rest in 16ths */

/* A bone's ten pose values (FlBone.cur): scale, rotation and translation. */
#define POSE_ROTATION_X 3
#define POSE_ROTATION_Y 4
#define POSE_ROTATION_Z 5
#define POSE_VALUES 10

/* A bone's track in a motion: its channels (which of the bone's 10 values each animates). */
typedef struct {
    u16 flags; /* 0x0: kind in the top nibble (0x1000 plain, 0x2000 fixed point) */
    s16 nchannels; /* 0x2 */
    s32 channels; /* 0x4: offset in the motion */
} MotionTrack;

typedef struct {
    u8 unk0;
    u8 value; /* 0x1: which of the bone's values */
    u8 unk2[6];
} MotionChannel; /* 0x8 */

extern u8 *gMotionBase; /* the motion being played: the offsets in its tracks count from here */
extern f32 gFixedAngleToRadian; /* 2 pi / 16384: fixed-point motion angles to radians */
f32 flFCVGetValue2(f32 frame, MotionChannel *c, u16 *state);

/* flCreateInitMotionSetHandle: Capcom's low-level library, create set up motion set handle.
   A skeleton (see chunk.c: hdr's word 2 points at it, word 3 is its size) copied to memory of its
   own: the handle.
   Both games. */
// src: MH1 0x00173A80
s32 flCreateInitMotionSetHandle(u32 *hdr) {
    SkelFile *skel = (SkelFile *)hdr[2];
    s32 h = flPS2GetSystemMemoryHandle(skel->size, 4);
    u8 *dst = (u8 *)flPS2GetSystemBuffAdrs(h);
    u32 i;
    u8 *src = (u8 *)skel;

    for (i = 0; i < skel->size; i++) {
        *dst++ = *src++;
    }
    return h;
}

/* flCreateMotionSetHandle: Capcom's low-level library, create motion set handle.
   Copies a motion's data block into new memory and returns its handle.
   Both games. */
// src: PAL-SERVER 0x00188A30 GUESS (confidence: medium)
s32 flCreateMotionSetHandle(MotionTmp *tmp) {
    MotionData *d = tmp->data;
    s32 h = flPS2GetSystemMemoryHandle(d->size, 4);
    u32 *dst = (u32 *)flPS2GetSystemBuffAdrs(h);
    u32 i;
    u32 *src = (u32 *)d;

    for (i = 0; i < d->size >> 2; i++) {
        *dst++ = *src++;
    }
    return h;
}

/* flReleaseInitMotionSetHandle: Capcom's low-level library, release set up motion set handle.
   Frees the memory block behind an initial motion set handle.
   Both games. */
// src: MH1-SYM 0x00173B90
s32 flReleaseInitMotionSetHandle(s32 handle) {
    flPS2ReleaseSystemMemory(handle);
    return 1;
}

/* flReleaseMotionSetHandle: Capcom's low-level library, release motion set handle.
   Frees the memory block behind a motion set handle.
   Both games. */
// src: MH1-SYM 0x00173BB0
s32 flReleaseMotionSetHandle(s32 handle) {
    flPS2ReleaseSystemMemory(handle);
    return 1;
}

/* Puts each bone's skinning matrix (its bind pose's inverse times its world matrix) into the scratchpad, where the
   VU1 headers read them.
   Both games. */
/* match: the walk through the tree is written with goto; a loop with the same steps compiles two instructions longer.
   */
void flSetSkinTrans(FlBone *b) {
    FlBone *root = b;

top:
    flmatMul((f32 *)BONE_MATRICES + b->id * 16, b->pose[0], b->world[0]);
    if (b->child != NULL) {
        b = b->child;
        goto top;
    }
    if (b->next != NULL) {
        b = b->next;
        goto top;
    }
    while (b != root) {
        if (b->next != NULL) {
            b = b->next;
            goto top;
        }
        b = b->parent;
    }
}

/* match: the same walk as flSetSkinTrans. */
/* Each bone's skinning matrix (its bind pose's inverse times its world matrix) into out, by its
   number, for the tree from root.
   Both games. */
// src: MH1 0x00173FB0
void flSetSkinTransMatrixList(f32 *out, FlBone *b) {
    FlBone *root = b;

top:
    flmatMul(out + b->id * 16, b->pose[0], b->world[0]);
    if (b->child != NULL) {
        b = b->child;
        goto top;
    }
    if (b->next != NULL) {
        b = b->next;
        goto top;
    }
    while (b != root) {
        if (b->next != NULL) {
            b = b->next;
            goto top;
        }
        b = b->parent;
    }
}

/* flSetMatrixList: Capcom's low-level library, set matrix list.
   The matrices a part uses (list: a count, then their numbers) into the scratchpad's area.
   Both games. */
void flSetMatrixList(s16 *list, f32 *mats) {
    s32 i = 0;
    s32 n = list[0];
    s16 *p = list + 1;

    for (; i < n; p++, i++) {
        flPS2_Mem_move64((u128 *)(mats + *p * 16), (u128 *)((u8 *)BONE_MATRICES + i * 64), 1);
    }
}

/* A skeleton handle's bone count.
   Both games. */
// src: PAL-SERVER 0x00189530 GUESS (confidence: medium)
s32 get_skeleton_bone_count(s32 h) {
    SkelFile *s = (SkelFile *)flPS2GetSystemBuffAdrs(h);

    if (s != NULL) {
        return s->n;
    }
    return 0;
}

/* World matrices of the tree from b at scale 1, under parent.
   Both games. */
void flCalcTransSI(FlBone *b, f32 *parent) {
    flCalcTransSISub(b, parent, 1.0f, 1.0f, 1.0f);
}

/* Each bone's world matrix: its scale, the inverse of the parents' scale, its local translation,
   times its parent's.
   Both games. */
void flCalcTransSISub(FlBone *b, f32 *parent, f32 sx, f32 sy, f32 sz) {
    f32 t[4][4];
    f32 x = b->cur[0][0];
    f32 y = b->cur[0][1];
    f32 z = b->cur[0][2];

    flmatMakeScale((f32 *)b->world, x, y, z);
    flmatInit((f32 *)t);
    t[0][0] = 1.0f / sx;
    t[1][1] = 1.0f / sy;
    t[2][2] = 1.0f / sz;
    t[3][0] = b->local[3][0];
    t[3][1] = b->local[3][1];
    t[3][2] = b->local[3][2];
    flmatMul33_2((f32 *)b->world, (f32 *)b->local);
    flmatMul2((f32 *)b->world, (f32 *)t);
    flmatMul2((f32 *)b->world, parent);
    if (b->child != NULL) {
        flCalcTransSISub(b->child, (f32 *)b->world, x, y, z);
    }
    if (b->next != NULL) {
        flCalcTransSISub(b->next, parent, sx, sy, sz);
    }
}

/* The same into a run of bones.
   Both games. */
s32 build_bone_run_maya(FlBone *bones, s32 skel) {
    return flGetHierarchy3(bones, skel, 0, 1);
}

/* flGetHierarchy3: Capcom's low-level library, get hierarchy 3.
   build_bone_list for a run of bones.
   Both games. */
s32 flGetHierarchy3(FlBone *bones, s32 skel, s32 unused, s32 mode) {
    s16 n;
    u8 *s;
    s32 i;

    s = (u8 *)flPS2GetSystemBuffAdrs(skel);
    n = ((SkelFile *)s)->n;
    for (i = 0; i < n; i++) {
        bones[i].nbones = n;
        bones[i].nextIdx = -1;
        bones[i].childIdx = -1;
        bones[i].next = NULL;
        bones[i].child = NULL;
        bones[i].motion = 0;
        bones[i].track = 0;
        bones[i].cnsFunc = 0;
        bones[i].cnsData = 0;
        flmatInit((f32 *)bones[i].local);
    }
    for (i = 0; i < n; i++) {
        flGetHierarchyData2(&bones[i], s, i);
    }
    flGetHierarchy3_sub(bones, bones, NULL);
    switch (mode) {
    case 0:
        flInitPostureHierarchySI(bones);
        break;
    case 1:
        flInitPostureHierarchyMAYA(bones);
        break;
    }
    return 1;
}

/* link_bone_list for a run of bones.
   Both games. */
// src: MH1 0x00174940
void flGetHierarchy3_sub(FlBone *bones, FlBone *b, FlBone *parent) {
    if (parent != NULL) {
        b->parent = parent;
    }
    if (b->childIdx != -1) {
        b->child = &bones[b->childIdx];
        flGetHierarchy3_sub(bones, b->child, b);
    }
    if (b->nextIdx != -1) {
        b->next = &bones[b->nextIdx];
        flGetHierarchy3_sub(bones, b->next, parent);
    }
}

/* Set the skeleton's bones up in blocks.
   Both games. */
s32 build_bone_list_maya(FlBone **bones, s32 skel) {
    return build_bone_list(bones, skel, 0, 1);
}

/* The bones from a skeleton handle: cleared, read from the skeleton, linked, and posed (mode 0 or
   1) from the root.
   Both games. */
s32 build_bone_list(FlBone **bones, s32 skel, s32 unused, s32 mode) {
    s16 n;
    u8 *s;
    s32 i;

    s = (u8 *)flPS2GetSystemBuffAdrs(skel);
    n = ((SkelFile *)s)->n;
    for (i = 0; i < n; i++) {
        bones[i]->nbones = n;
        bones[i]->nextIdx = -1;
        bones[i]->childIdx = -1;
        bones[i]->next = NULL;
        bones[i]->child = NULL;
        bones[i]->motion = 0;
        bones[i]->track = 0;
        bones[i]->cnsFunc = 0;
        bones[i]->cnsData = 0;
        flmatInit((f32 *)bones[i]->local);
    }
    for (i = 0; i < n; i++) {
        flGetHierarchyData2(bones[i], s, i);
    }
    link_bone_list(bones, bones[0], NULL);
    switch (mode) {
    case 0:
        flInitPostureHierarchySI(bones[0]);
        break;
    case 1:
        flInitPostureHierarchyMAYA(bones[0]);
        break;
    }
    return 1;
}

/* Link bone b (and, through it, its children and siblings) to its parent.
   Both games. */
void link_bone_list(FlBone **bones, FlBone *b, FlBone *parent) {
    if (parent != NULL) {
        b->parent = parent;
    }
    if (b->childIdx != -1) {
        b->child = bones[b->childIdx];
        link_bone_list(bones, b->child, b);
    }
    if (b->nextIdx != -1) {
        b->next = bones[b->nextIdx];
        link_bone_list(bones, b->next, parent);
    }
}

/* Pose the tree from b at scale 1 (the two ways).
   Both games. */
// src: MH1-SYM 0x00174A00
s32 flInitPostureHierarchySI(FlBone *b) {
    return flInitPostureHierarchySISub(b, 1.0f, 1.0f, 1.0f, (f32 *)flPS2INITMATRIX);
}

/* The bind pose of the tree from b: each bone's matrix (scale from the parents' scales) times its
   parent's.
   Both games. */
s32 flInitPostureHierarchySISub(FlBone *b, f32 sx, f32 sy, f32 sz, f32 *parent) {
    f32 m[4][4];
    s32 i;

    for (i = 0; i < POSE_VALUES; i++) {
        (&b->cur[0][0])[i] = (&b->bind[0][0])[i];
    }
    flGetMatrixSI((f32 *)b->local, (f32 *)b->cur, sx, sy, sz);
    flmatMul((f32 *)m, (f32 *)b->local, parent);
    flmatInvert((f32 *)b->pose, (f32 *)m);
    if (b->child != NULL) {
        flInitPostureHierarchySISub(b->child, sx * b->cur[0][0], sy * b->cur[0][1], sz * b->cur[0][2], (f32 *)m);
    }
    if (b->next != NULL) {
        flInitPostureHierarchySISub(b->next, sx, sy, sz, parent);
    }
    return 1;
}

/* Sets up a bone tree's rest pose with unit scale, for skeletons in Maya format.
   Both games. */
// src: MH1-SYM 0x00174B40
s32 flInitPostureHierarchyMAYA(FlBone *b) {
    return flInitPostureHierarchyMAYASub(b, 1.0f, 1.0f, 1.0f, (f32 *)flPS2INITMATRIX);
}

/* The same with the local matrix only rotation and translation (the scale applied separately).
   Both games. */
s32 flInitPostureHierarchyMAYASub(FlBone *b, f32 sx, f32 sy, f32 sz, f32 *parent) {
    f32 m[4][4];
    f32 t[4][4];
    s32 i;

    for (i = 0; i < POSE_VALUES; i++) {
        (&b->cur[0][0])[i] = (&b->bind[0][0])[i];
    }
    flGetMatrixWithoutScale((f32 *)b->local, (f32 *)b->cur);
    flGetMatrixMAYA((f32 *)t, (f32 *)b->cur, sx, sy, sz);
    flmatMul((f32 *)m, (f32 *)t, parent);
    flmatInvert((f32 *)b->pose, (f32 *)m);
    if (b->child != NULL) {
        flInitPostureHierarchyMAYASub(b->child, sx * b->cur[0][0], sy * b->cur[0][1], sz * b->cur[0][2], (f32 *)m);
    }
    if (b->next != NULL) {
        flInitPostureHierarchyMAYASub(b->next, sx, sy, sz, parent);
    }
    return 1;
}

/* flGetMatrixWithoutScale: Capcom's low-level library, get matrix without scale.
   Rotation (v[3..5]) and translation (v[6..8]).
   Both games. */
// src: MH1 0x00174C90
s32 flGetMatrixWithoutScale(f32 *m, f32 *v) {
    flmatInit(m);
    flmatRotXYZ33(m, v[3], v[4], v[5]);
    m[12] = v[6];
    m[13] = v[7];
    m[14] = v[8];
    return 1;
}

/* Scale (v[0..2] times s), rotation, then translation, the parents' scale taken back out.
   Both games. */
// src: MH1 0x00174CF0
s32 flGetMatrixSI(f32 *m, f32 *v, f32 sx, f32 sy, f32 sz) {
    f32 r[4][4];
    f32 t[4][4];

    flmatMakeScale(m, v[0] * sx, v[1] * sy, v[2] * sz);
    flmatInit((f32 *)r);
    flmatRotXYZ33((f32 *)r, v[3], v[4], v[5]);
    flmatInit((f32 *)t);
    t[0][0] = 1.0f / sx;
    t[1][1] = 1.0f / sy;
    t[2][2] = 1.0f / sz;
    t[3][0] = v[6];
    t[3][1] = v[7];
    t[3][2] = v[8];
    flmatMul2(m, (f32 *)r);
    flmatMul2(m, (f32 *)t);
    return 1;
}

/* The same without the parents' scale on this bone's own.
   Both games. */
// src: MH1 0x00174DE0
s32 flGetMatrixMAYA(f32 *m, f32 *v, f32 sx, f32 sy, f32 sz) {
    f32 r[4][4];
    f32 t[4][4];

    flmatMakeScale(m, v[0], v[1], v[2]);
    flmatInit((f32 *)r);
    flmatRotXYZ33((f32 *)r, v[3], v[4], v[5]);
    flmatInit((f32 *)t);
    t[0][0] = 1.0f / sx;
    t[1][1] = 1.0f / sy;
    t[2][2] = 1.0f / sz;
    t[3][0] = v[6];
    t[3][1] = v[7];
    t[3][2] = v[8];
    flmatMul2(m, (f32 *)r);
    flmatMul2(m, (f32 *)t);
    return 1;
}

/* flGetHierarchyData2: Capcom's low-level library, get hierarchy data 2.
   Bone i of the skeleton: its ids, links and vectors.
   Both games. */
// src: MH1-SYM 0x00174EC0
s32 flGetHierarchyData2(FlBone *b, u8 *skel, s32 i) {
    SkelFileBone *e = ((SkelFile *)skel)->bones;

    e += i;

    b->modelDataId = e->unkA;
    b->id = e->id;
    b->layer = e->layer;
    b->childIdx = e->child;
    b->nextIdx = e->next;
    b->cur[0][0] = b->bind[0][0] = e->v[0][0];
    b->cur[0][1] = b->bind[0][1] = e->v[0][1];
    b->cur[0][2] = b->bind[0][2] = e->v[0][2];
    b->cur[1][0] = b->bind[1][0] = e->v[1][0];
    b->cur[1][1] = b->bind[1][1] = e->v[1][1];
    b->cur[1][2] = b->bind[1][2] = e->v[1][2];
    b->cur[2][0] = b->bind[2][0] = e->v[2][0];
    b->cur[2][1] = b->bind[2][1] = e->v[2][1];
    b->cur[2][2] = b->bind[2][2] = e->v[2][2];
    b->track = 0;
    b->motion = 0;
    return 1;
}

/* Evaluates track at frame into cur (fixed-point tracks: angles to radians, the rest / 16).
   Both games. */
s32 flGetFcurveValue(MotionTrack *t, f32 *bind, f32 *cur, f32 frame, u16 *state) {
    if (t != NULL) {
        switch (t->flags & MOTION_KIND) {
        case MOTION_FLOAT: {
            s32 i;
            MotionChannel *c;
            u8 k;

            c = (MotionChannel *)(t->channels + (u32)gMotionBase);
            for (i = 0; i < t->nchannels; i++, c++) {
                k = c->value;
                cur[k] = flFCVGetValue2(frame, c, &state[k]);
            }
            break;
        }
        case MOTION_FIXED: {
            u16 k;
            f32 *p;
            MotionChannel *c;
            s32 i;

            c = (MotionChannel *)(t->channels + (u32)gMotionBase);
            for (i = 0; i < t->nchannels; i++, c++) {
                k = c->value;
                p = &cur[k];
                *p = flFCVGetValue2(frame, c, &state[k]);
                switch (k) {
                case POSE_ROTATION_X:
                case POSE_ROTATION_Y:
                case POSE_ROTATION_Z:
                    *p *= gFixedAngleToRadian;
                    break;
                default:
                    *p /= 16.0f;
                    break;
                }
            }
            break;
        }
        }
    }
    return 1;
}
