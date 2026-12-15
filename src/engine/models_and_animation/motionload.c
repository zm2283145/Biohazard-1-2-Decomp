/* BOTH GAMES | engine > models and animation > motionload.c */
/* Loading motion files: a list of 20 groups {count, offset of count motion offsets}; each motion
   is decoded (plCreateMotionSetFromAAN) into a memory handle the first time and its offset slot is replaced
   by {-1, handle}. */
#include "common.h"
#include "sce.h"
#include "options.h"
#include "game.h"
#include "motion.h"
#include "object.h"
#include "model.h"
#include "vu0.h"

extern char D_00238490[];
#ifdef VERSION_F2   /* File 2's name */
#define D_48C070 D_0048C070
#endif
extern u8 D_48C070[];

typedef struct {
    u32 count;
    s32 offs;           /* 0x04: offset of count motion offsets (-1: none) */
} MotionGroup;

typedef struct {
    u8 unk0[0x14];
    void *data;         /* 0x14 */
    u8 unk18[0x20 - 0x18];
} MotionTmp;

extern u8 *D_003065DC[];     /* (one pointer; an array so it is not gp-addressed) */
typedef struct {
    u16 index;
    u16 anim;
} MotionBase;
extern MotionBase D_00218E40[];
s32 flCreateMotionSetHandle(MotionTmp *tmp);
void convert_raw_curve_set(MotionTmp *tmp, u8 *work, s32 *src);
s32 flReleaseMotionSetHandle(s32 handle);
void plCreateMotionSetFromAAN(MotionTmp *tmp, u8 *work, s32 *src);

void construct_sparse_motion_rows(u8 *base, MotionSet *set, MotionGroup *g, s32 size, u8 mode);

extern MotionSet D_004B9AF0;
extern MotionSet D_0048D990;
extern MotionSet D_0048CD00;
extern char D_00238400[];
extern char D_00238430[];
extern char D_00238460[];
void decode_roster_into_grid8(u16 *file, MotionSet *set, s32 size, s32 stride, s32 base);
extern MotionSet D_004B7BA0;
void load_common_player_motion_once(void);
extern char D_00238350[];   /* "data\\rom\\motion\\player\\pc_000.bin" */
void release_motion_family0(void);
void clear_two_shared_motion_bank_cursors(void);
s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 unused);
void load_scenario_motion_table(u8 room);
extern char D_00238380[];   /* "data\\rom\\motion\\player\\pc_%03d.bin" */
extern char D_002383B0[];   /* "data\\rom\\motion\\player\\pl%02d_pc_%03d.bin" */
extern DrawObjFull D_00476DD0[];
extern MotionSet D_004A8180[8];
extern char D_002383E0[];   /* "data\\rom\\motion\\rn%02d_tbl.bin" */
extern MotionSet D_004948D0;
void cmdring_push_byte(s32 a);
void clear_enemy_sound_state(void);
s32 load_enemy_sounds_step(u8 *types);
void rpc_call_sync_3arg(void *a, void *b, s32 c);
extern Mat44 D_00470BB0[];
extern Mat44 D_00474DC0[];
s32 plCreateInitMotionSetFromAHI(void *hdr, void *out, void *motion, s32 root);
s32 flCreateInitMotionSetHandle(u32 *hdr);
void handle_table64_add(s32 handle);
s32 get_skeleton_bone_count(s32 h);
u8 *take_stack_block_190(void);
s32 build_bone_list_maya(FlBone **bones, s32 skel);
void precompute_rooted_skeleton_matrices(Slot1468 *m, void *motion, Mat44 *world, Mat44 *pose);
void load_model_records_single(Slot1468 *m, void *motion);
void precompute_root_matrix_caches(Slot1468 *m, void *motion);
void build_root_palette_index_lists(Slot1468 *m, void *motion, s32 kind);
extern RoomObjModel D_0039A3D0;
s32 plAHIGetModelNum(void *p);
s32 plAHIGetTreeNum(void *f);
s32 plAHIGetTreeRootModel(void *f, u32 n);
s32 flReleaseInitMotionSetHandle(s32 handle);
void handle_table64_remove(s32 handle);
s32 build_bone_run_maya(FlBone *bones, s32 skel);
void flCalcTransSI(FlBone *b, f32 *parent);

/* A character's body parts (one skeleton root each): for each, its root bone's id and the ids
   (unk174) of the bones it holds; kind 0 into D_00389750, else work memory. */
typedef struct {
    u8 unk0[0x820];
    s16 nroots;         /* 0x820 */
    u8 unk822[2];
    u16 rootId[0x200];  /* 0x824 */
    s16 count[0x200];   /* 0xC24 */
    s16 bones[1][16];   /* 0x1024 */
} BodyParts;

extern u8 D_00389750[];
/* Per-door results of precompute_rooted_skeleton_matrices, inside the room work area. */
typedef struct {
    u8 unk0[3];
    u8 nroots;                /* 0x003 */
    u8 count[0x2B1C];         /* 0x004: numbered bones per door */
    u8 firstBone[0x18];       /* 0x2B20 */
    u8 scale[0x18];           /* 0x2B38 */
    f32 pos[8][3];            /* 0x2B50 */
} DoorWork;
extern DoorWork D_00470090;

#ifdef NON_MATCHING   /* not matching: register use or instruction order differ; same calls, offsets and constants */
/* Reads a roster file's motion groups and builds the table of motion rows in a motion set. */
void construct_sparse_motion_rows(u8 *base, MotionSet *set, MotionGroup *g, s32 size, u8 mode) {
    MotionTmp tmp;
    u16 h;
    u16 *slot;
    u32 count;
    s32 *offs;
    s32 *m;
    u8 *work;
    u8 *end;
    u8 used;
    s32 index;
    s32 row;
    u16 anim;
    u16 grp;
    u16 k;
    u16 j;

    grp = 0;
    set->loaded = 1;
    index = D_00218E40[mode].index;
    anim = D_00218E40[mode].anim;
    end = base + g->offs;
    work = (u8 *)(((u32)D_003065DC[0] + size + 0x3F) & ~0x3F);
    for (; grp < 20; g++, grp++) {
        if ((u8 *)g >= end) {
            return;
        }
        count = g->count;
        if (count == 0) {
            continue;
        }
        row = grp * 100;
        offs = (s32 *)(base + g->offs);
        for (k = 0; k < count; k++) {
            j = k % set->per;
            if (j == 0) {
                used = 0;
            }
            if (offs[k] != -1) {
                m = (s32 *)(base + offs[k]);
                used = 1;
                if (m[0] == -1) {
                    set->anims[anim + j] = m[1];
                } else {
                    convert_raw_curve_set(&tmp, work, m);
                    h = flCreateMotionSetHandle(&tmp);
                    slot = &set->anims[anim + j];
                    if (*slot != 0) {
                        flReleaseMotionSetHandle(*slot);
                    }
                    *slot = h;
                    m[0] = -1;
                    m[1] = h;
                }
                set->index[index + row + k / set->per] = anim;
            }
            if (j == set->per - 1) {
                if (used) {
                }
                anim += set->per;
            }
        }
    }
}
#endif

/* Motion file: {u16 count, u16 per, ...} then the groups at 8. */
// src: PAL-SERVER 0x001D09C0 GUESS (confidence: high)
void decode_roster_into_grid20(u16 *file, MotionSet *set, s32 size, u8 mode) {
    u8 per = file[2];

    set->count = file[0];
    set->per = per;
    construct_sparse_motion_rows((u8 *)file, set, (MotionGroup *)(file + 4), size, mode);
}

/* The player motion file: the player's groups at 8, the shared ones at 0xA8. */
// src: PAL-SERVER 0x001D0A50 GUESS (confidence: high)
#pragma push
#pragma opt_propagation off
void decode_dual_roster_grids20(s32 *file, s32 size, u8 mode) {
    s32 count = file[0];
    s32 per = file[1];
    MotionSet *g;

    g = &D_004B9AF0;
    g->count = (u16)count;
    g->per = (u16)per;
    construct_sparse_motion_rows((u8 *)file, g, (MotionGroup *)(file + 2), size, mode);
    g = &D_004B7BA0;
    g->count = (u16)count;
    g->per = (u16)per;
    construct_sparse_motion_rows((u8 *)file, g, (MotionGroup *)((u8 *)file + 0xA8), size, mode);
}
#pragma pop

/* The player motions (once). */
#ifdef VERSION_F2
extern char D_00247680[];
void f2_func_001B29F0(void);

/* Loads the common player motion file the first time it is needed. */
void load_common_player_motion_once(void) {
    char name[0x80];
    u8 *buf;

    if (D_0048BF60.unk3F == 0) {
        release_motion_family0();
        buf = D_003065DC[0];
        sprintf(name, D_00247680, D_00306590.scenario);
        decode_dual_roster_grids20((s32 *)buf, gfx_decode_image_dispatch(name, buf, 0x20001, 0), 0);
        f2_func_001B29F0();
        D_0048BF60.unk3F = 1;
    }
}
#else
/* Loads the common player motion file the first time it is needed. */
void load_common_player_motion_once(void) {
    char name[0x80];
    u8 *buf;

    if (D_0048BF60.unk3F == 0) {
        release_motion_family0();
        buf = D_003065DC[0];
        sprintf(name, D_00238350);
        decode_dual_roster_grids20((s32 *)buf, gfx_decode_image_dispatch(name, buf, 0x20001, 0), 0);
        clear_two_shared_motion_bank_cursors();
        D_0048BF60.unk3F = 1;
    }
}
#endif

/* A player motion set: the shared one, then each character's own. */
#ifdef VERSION_F2
extern char D_002476B0[];

/* File 2 loads only the character set's own motions. */
void load_character_motion_banks(u16 id) {
    char name[0x80];
    u8 *buf;

    if (id != 0) {
        buf = D_003065DC[0];
        sprintf(name, D_002476B0, id);
        decode_dual_roster_grids20((s32 *)buf, gfx_decode_image_dispatch(name, buf, 0x20001, 0), 1);
    }
}
#else
/* Loads the motion banks of one character id from its file and installs them in the character's slots. */
void load_character_motion_banks(u16 id) {
    char name[0x80];
    s32 size;
    u8 *buf = (u8 *)D_00306590.unk4C;
    s32 i;
    char *n;
    u8 *kind;
    DrawObjFull *obj;

    sprintf(name, D_00238380, id);
    n = name;
    size = gfx_decode_image_dispatch(n, buf, 0x20001, 0);
    decode_dual_roster_grids20((s32 *)buf, size, 1);
    for (i = 0; i < 8; i++) {
        obj = &D_00476DD0[i];
        if (obj->active != 0) {
            kind = &obj->unkB98;
            sprintf(name, D_002383B0, *kind);
            size = gfx_decode_image_dispatch(n, buf, 0x20001, size);
            decode_roster_into_grid20((u16 *)buf, &D_004A8180[*kind], size, 1);
        }
    }
}
#endif

/* The room's motions. */
void load_scenario_motion_table(u8 room) {
    char name[0x80];
    u8 *buf = D_003065DC[0];

    sprintf(name, D_002383E0, room);
    decode_roster_into_grid20((u16 *)buf, &D_004948D0, gfx_decode_image_dispatch(name, buf, 0x20001, 0), 2);
}

/* Builds a motion set from a raw animation curve file. */
void convert_raw_curve_set(MotionTmp *tmp, u8 *work, s32 *src) {
    plCreateMotionSetFromAAN(tmp, work, src);
}

/* Loads the code of the room's enemy types. */
// src: PAL-SERVER 0x001D3130 GUESS (confidence: medium)
void stream_decode_loop(u8 *types) {
    u8 *buf = (u8 *)D_00306590.unk4C;
    s32 r;

    cmdring_push_byte(0xC);
    clear_enemy_sound_state();
    while (!(r = load_enemy_sounds_step(types))) {
    }
    if (r >= 0) {
        rpc_call_sync_3arg(buf, (u8 *)D_00306590.unk4C + 0x4000, 0xC);
    }
}

/* The skeleton of a motion file's root 0. */
s32 pack_raw_model_forest(void *hdr, void *out, void *motion, s32 root) {
    return plCreateInitMotionSetFromAHI(hdr, out, motion, root);
}

/* The model's skeleton from its motion file (kept in memory of its own), and a 0x190-byte block
   per bone for it. */
// src: PAL-SERVER 0x001D1D90 GUESS (confidence: high)
void load_model_archive(Slot1468 *m, void *motion) {
    u32 hdr[4];
    s32 i;
    u32 *blocks = m->unk0;

    pack_raw_model_forest(hdr, (void *)(D_00306590.unk4C + 0x200000), motion, 0);
    m->unk80C = flCreateInitMotionSetHandle(hdr);
    handle_table64_add(m->unk80C);
    m->nblocks = get_skeleton_bone_count(m->unk80C);
    for (i = 0; i < m->nblocks; i++) {
        *blocks++ = (u32)take_stack_block_190();
    }
    build_bone_list_maya((FlBone **)m->unk0, m->unk80C);
}

/* Blocks for the model's second set too. */
// src: PAL-SERVER 0x001D2900 GUESS (confidence: high)
void finalize_model_archive(Slot1468 *m) {
    s32 i;
    u32 *blocks = m->unk4;

    if (blocks != NULL) {
        for (i = 0; i < m->nblocks; i++) {
            *blocks++ = (u32)take_stack_block_190();
        }
        build_bone_list_maya((FlBone **)m->unk4, m->unk80C);
    }
}

/* Set a model's motion up by its texture id range: characters (0x1800-, 0x2000-, 0x2100-,
   0x2400-), things 0x2A00-, others the plain way. */
// src: PAL-SERVER 0x001CCD50 GUESS (confidence: high)
void model_load_dispatch_by_id(s32 id, Slot1468 *m, void *motion) {
    if (id >= 0x2000 && id < 0x2100) {
        build_root_palette_index_lists(m, motion, 0);
        return;
    }
    if (id >= 0x2400 && id < 0x2500) {
        build_root_palette_index_lists(m, motion, 1);
        return;
    }
    if (id >= 0x2A00 && id < 0x3000) {
        precompute_root_matrix_caches(m, motion);
        return;
    }
    if (id >= 0x1800 && id < 0x2000) {
        precompute_rooted_skeleton_matrices(m, motion, D_00470BB0, D_00474DC0);
        return;
    }
    if (id >= 0x2100 && id < 0x2400) {
        load_model_records_single(m, motion);
        return;
    }
    load_model_archive(m, motion);
    if (m->unk4 != NULL && m->unk81C != 1) {
        finalize_model_archive(m);
    }
}

/* NOT USED BY FILE 2: its own is not finished yet. */
/* The room objects' bones (a skeleton root each): for each, its root bone's id and the world and
   bind-pose matrices of the bones under it. */
void precompute_root_matrix_caches(Slot1468 *m, void *motion) {
    u16 first[0x61];
    u32 hdr[4];
    f32 ident[4][4];
    u16 k;
    FlBone *b;
    FlBone *buf;
    u16 r;

    m->nblocks = plAHIGetModelNum(motion);
    D_0039A3D0.nroots = plAHIGetTreeNum(motion);
    for (r = 0; r < D_0039A3D0.nroots; r++) {
        first[r] = plAHIGetTreeRootModel(motion, r);
    }
    first[r] = m->nblocks;
    buf = (FlBone *)(D_00306590.unk4C + 0x200000);
    flmatInit((f32 *)ident);
    for (r = 0; r < D_0039A3D0.nroots; r++) {
        pack_raw_model_forest(hdr, buf, motion, r);
        m->unk80C = flCreateInitMotionSetHandle(hdr);
        handle_table64_add(m->unk80C);
        build_bone_run_maya(buf, m->unk80C);
        flCalcTransSI(buf, (f32 *)ident);
        D_0039A3D0.count[r] = 0;
        b = buf;
        for (k = first[r]; k < first[r + 1]; k++, b++) {
            if (k == first[r]) {
                D_0039A3D0.rootId[r] = b->layer;
            } else {
                D_0039A3D0.world[r][D_0039A3D0.count[r]] = *(Mat44 *)b->world;
                D_0039A3D0.pose[r][D_0039A3D0.count[r]] = *(Mat44 *)b->pose;
                D_0039A3D0.count[r]++;
            }
        }
        flReleaseInitMotionSetHandle(m->unk80C);
        handle_table64_remove(m->unk80C);
        m->unk80C = 0;
    }
}

/* Builds, for each body part of a character, its root bone id and the list of bone ids it holds. */
void build_root_palette_index_lists(Slot1468 *m, void *motion, s32 kind) {
    u16 k;
    FlBone *b;
    FlBone *buf;
    u16 r;
    u16 *rootStart;
    u16 *rootId;
    BodyParts *bp;
    u16 first[0x208];
    s16 *boneCount;
    u32 hdr[4];

    if (kind == 0) {
        bp = (BodyParts *)D_00389750;
    } else {
        bp = (BodyParts *)((u32)D_003065DC[0] + 0x2FF000);
    }
    m->nblocks = plAHIGetModelNum(motion);
    bp->nroots = plAHIGetTreeNum(motion);
    for (r = 0; r < bp->nroots; r++) {
        first[r] = plAHIGetTreeRootModel(motion, r);
    }
    first[r] = m->nblocks;
    buf = (FlBone *)((u32)D_003065DC[0] + 0x200000);
    for (r = 0; r < bp->nroots; r++) {
        pack_raw_model_forest(hdr, buf, motion, r);
        m->unk80C = flCreateInitMotionSetHandle(hdr);
        handle_table64_add(m->unk80C);
        build_bone_run_maya(buf, m->unk80C);
        boneCount = &bp->count[r];
        rootStart = &first[r];
        rootId = &bp->rootId[r];
        *boneCount = 0;
        /* match: the upper bound is addressed from first[1] by a byte offset. */
        for (k = *rootStart, b = buf; k < *(u16 *)((u8 *)&first[1] + (r << 1)); k++, b++) {
            if (k == *rootStart) {
                *rootId = b->layer;
            } else if (b->unk174 >= 0) {
                bp->bones[r][*boneCount] = b->unk174;
                (*boneCount)++;
            }
        }
        flReleaseInitMotionSetHandle(m->unk80C);
        handle_table64_remove(m->unk80C);
        m->unk80C = 0;
    }
}

/* The room's door models (textures 0x1800-0x1FFF): for each skeleton root (door), its first
   bone, a number from the first unnumbered bone's scale, its position, and the world and pose
   matrices of its numbered bones (unk174) into world/pose. */
#ifdef NON_MATCHING /* 48 words off: r, k, b and the saved pointers sit in each other's registers */
void precompute_rooted_skeleton_matrices(Slot1468 *m, void *motion, Mat44 *world, Mat44 *pose) {
    u16 first[0x20];
    Mat44 *poseOut = pose;
    u32 hdr[4];
    f32 ident[4][4];
    u16 r;
    FlBone *buf;
    FlBone *b;
    u16 k;
    u16 j;
    u16 *start;
    u8 *count;
    u16 *end;
    f32 *pos;
    Mat44 *worldOut = world;

    m->nblocks = plAHIGetModelNum(motion);
    D_00470090.nroots = plAHIGetTreeNum(motion);
    for (r = 0; r < D_00470090.nroots; r++) {
        first[r] = plAHIGetTreeRootModel(motion, r);
        D_00470090.firstBone[r] = first[r] - r * 2;
    }
    first[r] = m->nblocks;
    buf = (FlBone *)(D_00306590.unk4C + 0x200000);
    flmatInit((f32 *)ident);
    for (r = 0; r < D_00470090.nroots; r++) {
        pack_raw_model_forest(hdr, buf, motion, r);
        m->unk80C = flCreateInitMotionSetHandle(hdr);
        handle_table64_add(m->unk80C);
        build_bone_run_maya(buf, m->unk80C);
        end = (u16 *)((u8 *)&first[1] + (r << 1));
        for (b = buf + 1, j = first[r] + 1; j < *end; j++, b++) {
            if (b->unk174 < 0) {
                D_00470090.scale[r] = (u32)b->bind[0][0];
                break;
            }
        }
        flCalcTransSI(buf, (f32 *)ident);
        start = &first[r];
        count = &D_00470090.count[r];
        pos = (f32 *)D_00470090.pos[r];
        *count = 0;
        for (k = *start, b = buf; k < *end; k++, b++) {
            if (k == *start) {
                flmatGetTrans(pos, b);
            }
            if (b->unk174 >= 0) {
                worldOut[b->unk174] = *(Mat44 *)b->world;
                poseOut[b->unk174] = *(Mat44 *)b->pose;
                (*count)++;
            }
        }
        flReleaseInitMotionSetHandle(m->unk80C);
        handle_table64_remove(m->unk80C);
        m->unk80C = 0;
    }
}
#endif

/* Models 0x2100-0x23FF: the world matrices of root 0's numbered bones (unk174) into
   Options.unk68. */
// src: PAL-SERVER 0x001D2170 GUESS (confidence: high)
void load_model_records_single(Slot1468 *m, void *motion) {
    u32 hdr[4];
    f32 ident[4][4];
    s32 i;
    s32 n;
    FlBone *b;
    Mat44 *out;

    out = (Mat44 *)D_00306590.unk68;
    n = plAHIGetModelNum(motion);
    b = (FlBone *)(D_00306590.unk4C + 0x200000);

    flmatInit((f32 *)ident);
    pack_raw_model_forest(hdr, b, motion, 0);
    m->unk80C = flCreateInitMotionSetHandle(hdr);
    handle_table64_add(m->unk80C);
    build_bone_run_maya(b, m->unk80C);
    flCalcTransSI(b, (f32 *)ident);
    for (i = 0; i < n; i++, b++) {
        if (b->unk174 >= 0) {
            out[b->unk174] = *(Mat44 *)b->world;
        }
    }
    flReleaseInitMotionSetHandle(m->unk80C);
    handle_table64_remove(m->unk80C);
    m->unk80C = 0;
}

/* Another motion file layout: up to 8 groups {count, offset of count motion offsets}; group k's
   motions go to anims[base + k * stride + i]. */
// src: PAL-SERVER 0x001D0510 GUESS (confidence: medium)
void decode_member_grid_8row(u8 *file, MotionSet *set, s32 stride, MotionGroup *g, s32 size, s32 base) {
    MotionTmp tmp;
    s32 *offs;
    u8 *end;
    u16 h;
    u8 *work;
    u32 count;
    s32 row;
    u16 *slot;
    s32 *m;
    u16 k;
    u16 i;
    u32 old; /* match: kept wider than the slot and cast at the call, as the original masks it there */

    end = (u8 *)(g->offs + (u32)file);
    work = (u8 *)(((u32)D_003065DC[0] + size + 0x3F) & ~0x3F);
    for (k = 0; k < 8; k++, g++) {
        if ((u8 *)g >= end) {
            return;
        }
        count = g->count;
        if (count == 0) {
            continue;
        }
        offs = (s32 *)(g->offs + (u32)file);
        row = k * stride;
        for (i = 0; i < count; i++) {
            if (offs[i] == -1) {
                continue;
            }
            m = (s32 *)(file + offs[i]);
            if (m[0] == -1) {
                set->anims[i + row + base] = m[1];
            } else {
                convert_raw_curve_set(&tmp, work, m);
                h = flCreateMotionSetHandle(&tmp);
                slot = &set->anims[i + row + base];
                old = *slot;
                if (old != 0) {
                    flReleaseMotionSetHandle((u16)old);
                }
                *slot = h;
                m[0] = -1;
                m[1] = h;
            }
        }
    }
}

/* That file: {u16 count, u16 per, ...}, the groups at 8. */
// src: PAL-SERVER 0x001D09E0 GUESS (confidence: high)
void decode_roster_into_grid8(u16 *file, MotionSet *set, s32 size, s32 stride, s32 base) {
    u8 per = file[2];
    u8 count = file[0];

    set->count = count;
    set->per = per;
    set->loaded = 0;
    decode_member_grid_8row((u8 *)file, set, stride, (MotionGroup *)(file + 4), size, base);
}

/* Loads the demo characters' three motion files: room's and a's set, its second, and the third. */
void load_demo_motion_triple(s32 room, s32 a) {
    char name[0x80];
    u8 *buf;
    s32 n;
    char *path;

    D_0048BF60.unk3F = 0;
    buf = D_003065DC[0];
    sprintf(name, D_00238400, room, a);
    path = name;
    n = gfx_decode_image_dispatch(path, buf, 1, 0);
    if (n > 0) {
        decode_roster_into_grid8((u16 *)buf, &D_0048D990, n, 0xC8, 0);
    }
    sprintf(name, D_00238430, room, a);
    n = gfx_decode_image_dispatch(path, buf, 1, 0);
    if (n > 0) {
        decode_roster_into_grid8((u16 *)buf, &D_0048CD00, n, 0xC8, 0);
    }
    sprintf(name, D_00238460, room, a);
    n = gfx_decode_image_dispatch(path, buf, 1, 0);
    if (n > 0) {
        decode_roster_into_grid8((u16 *)buf, &D_004B9AF0, n, 0xC8, 0);
    }
}

/* Empty function. */
void func_001D5100(void) {
}

/* Empty function. */
void func_001D50F0(void) {
}

/* Reads the file D_00238490 names for (a, b) into the work buffer and decodes it into D_48C070. */
void load_demo_bg_motion(s32 a, s32 b) {
    char name[0x80];
    u8 *buf = (u8 *)D_003065DC[0];
    s32 n;

    sprintf(name, D_00238490, a, b);
    n = gfx_decode_image_dispatch(name, buf, 1, 0);
    if (n > 0) {
        decode_roster_into_grid8((u16 *)buf, (MotionSet *)D_48C070, n, 0xC8, 0);
    }
}

#ifdef VERSION_F2
/* One set of pictures a model's materials can be switched to. */
typedef struct {
    u16 id;
    s8 mat;             /* the model's part the materials are taken from */
    s8 n;               /* how many materials */
} PictureSet;

/* A model with up to 0x60 picture sets, and the materials built for each. */
typedef struct {
    Slot1468 slot;
    u8 unk1468[0x12820 - 0x1468];
    s16 nsets;              /* 0x12820 */
    u8 unk12822[0x128E4 - 0x12822];
    PictureSet sets[0x60];  /* 0x128E4 */
    s32 mats[0x60][32];     /* 0x12A64 */
} PictureModel;

extern PictureModel D_39B740;
extern Material D_004BEEF0[];
u16 slot_alloc_bitmap600(void);

/* Reads the model's picture sets from data (a count, then from 0x10 one 8-byte record a set: id, part, number of
   materials, offset of the colours): makes a copy of each listed material with the set's two colours. */
#ifdef NON_MATCHING
/* 84 words differ: the original keeps data on the stack and &D_39B740 in a saved register. */
void func_001DA1F0(u8 *data) {
    u8 *rec;
    f32 *col;
    Material *m;
    s32 i;
    s32 j;

    D_39B740.nsets = *(u32 *)data;
    rec = data + 0x10;
    for (i = 0; i < D_39B740.nsets; rec += 8, i++) {
        D_39B740.sets[i].id = *(s16 *)rec;
        D_39B740.sets[i].mat = rec[2];
        D_39B740.sets[i].n = rec[3];
        if (D_39B740.sets[i].n != 0) {
            col = (f32 *)(data + *(s32 *)(rec + 4));
            for (j = 0; j < D_39B740.sets[i].n; j++, col += 8) {
                D_39B740.mats[i][j] = slot_alloc_bitmap600();
                m = &D_004BEEF0[D_39B740.mats[i][j]];
                *m = D_004BEEF0[D_39B740.slot.ids[*(s32 *)(D_39B740.slot.buf + D_39B740.sets[i].mat * 0x98 + j * 4 + 8)]];
                m->col1[0] = col[0];
                m->col1[1] = col[1];
                m->col1[2] = col[2];
                m->col1[3] = col[3];
                m->col2[0] = col[4];
                m->col2[1] = col[5];
                m->col2[2] = col[6];
                m->col2[3] = col[7];
            }
        }
    }
}
#endif
#endif
