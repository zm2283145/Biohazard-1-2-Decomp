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

/* Where the scratch area for models starts in the work memory. */
#ifdef VERSION_F1_PAL
#define MODEL_WORK 0x3FF000
#else
#define MODEL_WORK 0x2FF000
#endif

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

extern u8 *gOptionsWorkMemory[];     /* (one pointer; an array so it is not gp-addressed) */
typedef struct {
    u16 index;
    u16 anim;
} MotionBase;
extern MotionBase D_00218E40[];
s32 flCreateMotionSetHandle(MotionTmp *tmp);
void convert_raw_curve_set(MotionTmp *tmp, u8 *work, s32 *src);
s32 flReleaseMotionSetHandle(s32 handle);
void plCreateMotionSetFromAAN(MotionTmp *tmp, u8 *work, s32 *src);

void decode_motion_groups_20(u8 *base, MotionSet *set, MotionGroup *g, s32 size, u8 mode);

extern MotionSet D_004B9AF0;
extern MotionSet D_0048D990;
extern MotionSet D_0048CD00;
void decode_motion_file_8_groups(u16 *file, MotionSet *set, s32 size, s32 stride, s32 base);
extern MotionSet D_004B7BA0;
void load_common_player_motion_once(void);
extern char D_00238350[];   /* "data\\rom\\motion\\player\\pc_000.bin" */
void release_motion_family0(void);
void clear_two_shared_motion_bank_cursors(void);
s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 unused);
void load_scenario_motion_table(u8 room);
extern char D_00238380[];   /* "data\\rom\\motion\\player\\pc_%03d.bin" */
extern char D_002383B0[];   /* "data\\rom\\motion\\player\\pl%02d_pc_%03d.bin" */
extern DrawObjFull gPlayers[];
extern MotionSet gCharacterMotionSets[8];
extern char D_002383E0[];   /* "data\\rom\\motion\\rn%02d_tbl.bin" */
extern MotionSet D_004948D0;
void cmdring_push_byte(s32 a);
void clear_enemy_sound_state(void);
s32 load_enemy_sounds_step(u8 *types);
s32 install_merged_sound_bank_and_wait(u8 *data, u8 *work, u32 slot);
extern Mat44 D_00470BB0[];
extern Mat44 D_00474DC0[];
s32 plCreateInitMotionSetFromAHI(void *hdr, void *out, void *motion, s32 root);
s32 flCreateInitMotionSetHandle(u32 *hdr);
void add_memory_handle_in_use(s32 handle);
s32 get_skeleton_bone_count(s32 h);
u8 *take_node_block(void);
s32 build_bone_list_maya(FlBone **bones, s32 skel);
void load_door_skeleton_matrices(Slot1468 *m, void *motion, Mat44 *world, Mat44 *pose);
void load_effects_bone_matrices(Slot1468 *m, void *motion);
void load_object_model_skeletons(Slot1468 *m, void *motion);
void load_body_part_bone_ids(Slot1468 *m, void *motion, s32 kind);
extern RoomObjModel D_0039A3D0;
s32 plAHIGetModelNum(void *p);
s32 plAHIGetTreeNum(void *f);
s32 plAHIGetTreeRootModel(void *f, u32 n);
s32 flReleaseInitMotionSetHandle(s32 handle);
void remove_memory_handle_in_use(s32 handle);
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
/* Per-door results of load_door_skeleton_matrices, inside the room work area. */
typedef struct {
    u8 unk0[3];
    u8 nroots;                /* 0x003 */
    u8 count[0x2B1C];         /* 0x004: numbered bones per door */
    u8 firstBone[0x18];       /* 0x2B20 */
    u8 scale[0x18];           /* 0x2B38 */
    f32 pos[8][3];            /* 0x2B50 */
} DoorWork;
extern DoorWork D_00470090;

#ifndef VERSION_F2
MotionBase D_00218E40[4] = {
    { 0, 5 },
    { 0, 1000 },
    { 0, 5 },
    { 0, 0 },
};

char D_00238350[48] = {
    "\144\141\164\141\134\162\157\155\134\155\157\164\151\157\156\134\160\154\141\171"
    "\145\162\134\160\143\137\060\060\060\056\142\151\156"
};

char D_00238380[48] = {
    "\144\141\164\141\134\162\157\155\134\155\157\164\151\157\156\134\160\154\141\171"
    "\145\162\134\160\143\137\045\060\063\144\056\142\151\156"
};

char D_002383B0[48] = {
    "\144\141\164\141\134\162\157\155\134\155\157\164\151\157\156\134\160\154\141\171"
    "\145\162\134\160\154\045\060\062\144\137\160\143\137\060\060\060\056\142\151\156"
};

char D_002383E0[32] = {
    "\144\141\164\141\134\162\157\155\134\155\157\164\151\157\156\134\162\156\045\060"
    "\062\144\137\164\142\154\056\142\151\156"
};
#endif

char D_00238400[48] = {
    "\144\141\164\141\134\162\157\155\134\155\157\164\151\157\156\134\144\145\155\157"
    "\134\162\045\060\063\144\134\144\045\060\062\144\056\142\151\156"
};

char D_00238430[48] = {
    "\144\141\164\141\134\162\157\155\134\155\157\164\151\157\156\134\144\145\155\157"
    "\134\162\045\060\063\144\134\144\045\060\062\144\146\141\143\145\056\142\151\156"
};

char D_00238460[48] = {
    "\144\141\164\141\134\162\157\155\134\155\157\164\151\157\156\134\144\145\155\157"
    "\134\162\045\060\063\144\134\150\144\045\060\062\144\056\142\151\156"
};

char D_00238490[48] = {
    "\144\141\164\141\134\162\157\155\134\155\157\164\151\157\156\134\144\145\155\157"
    "\134\162\045\060\063\144\134\142\045\060\062\144\056\142\151\156"
};

#ifdef VERSION_F2
char D_00247680[48] = {
    "\144\141\164\141\134\162\157\155\134\155\157\164\151\157\156\134\160\154\141\171"
    "\145\162\134\163\160\137\045\060\063\144\056\142\151\156"
};

char D_002476B0[48] = {
    "\144\141\164\141\134\162\157\155\134\155\157\164\151\157\156\134\160\154\141\171"
    "\145\162\134\160\143\137\045\060\063\144\056\142\151\156"
};
#endif

/* Reads a roster file's motion groups and builds the table of motion rows in a motion set: up to 20 groups
   {count, offset of count motion offsets}; a motion row is per anims, and a row with any motion takes the next per
   anims. File 1 starts at mode's place in D_00218E40; File 2 fills from the front (mode 0) or from the end, skips a row
   already set and empty groups without using up a group number, and keeps how many anims it used.
   Both games. */
#ifndef VERSION_F2
/* match: the frame's slots follow the declaration order (count highest); `row + k / set->per + index` keeps
   index + row out of the loop's hoisted values */
/* Reads a roster file's motion groups into a motion set, from mode's place in D_00218E40.
   File 1.
   File 1 only. */
void decode_motion_groups_20(u8 *base, MotionSet *set, MotionGroup *g, s32 size, u8 mode) {
    MotionTmp tmp;
    u16 h;
    u32 count;
    s32 *offs;
    u8 *end;
    s32 index;
    u8 used;
    u8 *work;
    s32 row;
    u16 *slot;
    s32 anim;
    s32 *m;
    u16 grp;
    u16 k;
    u16 j;
    u32 old; /* match: kept wider than the slot and cast at the call, as in decode_motion_groups_8 */

    set->loaded = 1;
    end = (u8 *)(g->offs + (u32)base);
    work = (u8 *)(((u32)gOptionsWorkMemory[0] + size + 0x3F) & ~0x3F);
    index = D_00218E40[mode].index;
    anim = D_00218E40[mode].anim;
    grp = 0;
    for (; grp < 20; g++, grp++) {
        if ((u8 *)g >= end) {
            return;
        }
        count = g->count;
        if (count == 0) {
            continue;
        }
        offs = (s32 *)(g->offs + (u32)base);
        row = grp * 100;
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
                    old = *slot;
                    if (old != 0) {
                        flReleaseMotionSetHandle((u16)old);
                    }
                    *slot = h;
                    m[0] = -1;
                    m[1] = h;
                }
                set->index[row + k / set->per + index] = anim;
            }
            if (j == set->per - 1) {
                if (used) {
                    anim += set->per;
                }
            }
        }
    }
}
#else
/* Reads a roster file's motion groups into a motion set, from the front (mode 0) or from the end. Each of up to 20
   groups has a row of 100 index entries; an empty group still takes its row.
   match: no locals for the row's start or the handle's place: the compiler's own temporaries for them get their
   stack slots after mode's (declared locals come before it).
   File 2 only. */
void decode_motion_groups_20(u8 *base, MotionSet *set, MotionGroup *g, s32 size, u8 mode) {
    MotionTmp tmp;
    u16 h;
    u32 count;
    s32 *offs;
    u8 *end;
    u8 used;
    u8 *work;
    s32 anim;
    u16 k;
    s32 j;
    s32 *m;
    s32 at;
    u16 grp;
    s32 o;
    u32 old;

    anim = 5;
    set->loaded = 1;
    grp = 0;
    end = (u8 *)(g->offs + (u32)base);
    work = (u8 *)(((u32)gOptionsWorkMemory[0] + size + 0x3F) & ~0x3F);
    for (; grp < 20; grp++) {
        if ((u8 *)g >= end) {
            break;
        }
        count = g->count;
        if (count == 0) {
            g++;
            continue;
        }
        offs = (s32 *)(g->offs + (u32)base);
        for (k = 0; k < count; k++) {
            j = k % set->per;
            if (j == 0) {
                used = 0;
            }
            o = offs[k];
            if (o != -1) {
                used = 1;
                if (j != 0 || set->index[grp * 100 + k / set->per] == 0) {
                    m = (s32 *)(base + o);
                    if (mode == 0) {
                        at = anim + j;
                    } else {
                        at = 2000 - anim + j;
                    }
                    if (m[0] == -1) {
                        set->anims[at] = m[1];
                    } else {
                        convert_raw_curve_set(&tmp, work, m);
                        h = flCreateMotionSetHandle(&tmp);
                        old = set->anims[at];
                        if (old != 0) {
                            flReleaseMotionSetHandle((u16)old);
                        }
                        set->anims[at] = h;
                        m[0] = -1;
                        m[1] = h;
                    }
                    if (mode == 0) {
                        set->index[grp * 100 + k / set->per] = anim | 0x8000;
                    } else {
                        set->index[grp * 100 + k / set->per] = 2000 - anim;
                    }
                }
            }
            if (j == set->per - 1) {
                if (used) {
                    anim += set->per;
                }
            }
        }
        g++;
    }
    if (mode == 0) {
        set->usedFront = anim - 5;
    } else {
        set->usedBack = anim - 5;
    }
}
#endif


/* Motion file: {u16 count, u16 per, ...} then the groups at 8.
   Both games. */
// src: PAL-SERVER 0x001D09C0 GUESS (confidence: high)
void decode_motion_file_20_groups(u16 *file, MotionSet *set, s32 size, u8 mode) {
    u8 per = file[2];

    set->count = file[0];
    set->per = per;
    decode_motion_groups_20((u8 *)file, set, (MotionGroup *)(file + 4), size, mode);
}

/* The player motion file: the player's groups at 8, the shared ones at 0xA8.
   Both games. */
// src: PAL-SERVER 0x001D0A50 GUESS (confidence: high)
#pragma push
#pragma opt_propagation off
void decode_player_motion_file(s32 *file, s32 size, u8 mode) {
    s32 count = file[0];
    s32 per = file[1];
    MotionSet *g;

    g = &D_004B9AF0;
    g->count = (u16)count;
    g->per = (u16)per;
    decode_motion_groups_20((u8 *)file, g, (MotionGroup *)(file + 2), size, mode);
    g = &D_004B7BA0;
    g->count = (u16)count;
    g->per = (u16)per;
    decode_motion_groups_20((u8 *)file, g, (MotionGroup *)((u8 *)file + 0xA8), size, mode);
}
#pragma pop

/* The player motions (once). */
#ifdef VERSION_F2
extern char D_00247680[];

void f2_func_001B29F0(void);

/* Loads the common player motion file the first time it is needed.
   File 2 only. */
void load_common_player_motion_once(void) {
    char name[0x80];
    u8 *buf;

    if (gGame.playerMotionsLoaded == 0) {
        release_motion_family0();
        buf = gOptionsWorkMemory[0];
        sprintf(name, D_00247680, gOptions.scenario);
        decode_player_motion_file((s32 *)buf, gfx_decode_image_dispatch(name, buf, 0x20001, 0), 0);
        f2_func_001B29F0();
        gGame.playerMotionsLoaded = 1;
    }
}
#else
/* Loads the common player motion file the first time it is needed.
   File 1 only. */
void load_common_player_motion_once(void) {
    char name[0x80];
    u8 *buf;

    if (gGame.playerMotionsLoaded == 0) {
        release_motion_family0();
        buf = gOptionsWorkMemory[0];
        sprintf(name, D_00238350);
        decode_player_motion_file((s32 *)buf, gfx_decode_image_dispatch(name, buf, 0x20001, 0), 0);
        clear_two_shared_motion_bank_cursors();
        gGame.playerMotionsLoaded = 1;
    }
}
#endif

/* Loads a player motion set: File 1 the shared one, then each character's own; File 2 only the character set's own. */
#ifdef VERSION_F2
extern char D_002476B0[];

/* File 2 only. */
void load_character_motion_banks(u16 id) {
    char name[0x80];
    u8 *buf;

    if (id != 0) {
        buf = gOptionsWorkMemory[0];
        sprintf(name, D_002476B0, id);
        decode_player_motion_file((s32 *)buf, gfx_decode_image_dispatch(name, buf, 0x20001, 0), 1);
    }
}
#else
/* Loads the motion banks of one character id from its file and installs them in the character's slots.
   File 1 only. */
void load_character_motion_banks(u16 id) {
    char name[0x80];
    s32 size;
    u8 *buf = (u8 *)gOptions.workMemory;
    s32 i;
    char *n;
    u8 *kind;
    DrawObjFull *obj;

    sprintf(name, D_00238380, id);
    n = name;
    size = gfx_decode_image_dispatch(n, buf, 0x20001, 0);
    decode_player_motion_file((s32 *)buf, size, 1);
    for (i = 0; i < 8; i++) {
        obj = &gPlayers[i];
        if (obj->active != 0) {
            kind = &obj->character;
            sprintf(name, D_002383B0, *kind);
            size = gfx_decode_image_dispatch(n, buf, 0x20001, size);
            decode_motion_file_20_groups((u16 *)buf, &gCharacterMotionSets[*kind], size, 1);
        }
    }
}
#endif

/* The room's motions.
   File 1 only. */
void load_scenario_motion_table(u8 room) {
    char name[0x80];
    u8 *buf = gOptionsWorkMemory[0];

    sprintf(name, D_002383E0, room);
    decode_motion_file_20_groups((u16 *)buf, &D_004948D0, gfx_decode_image_dispatch(name, buf, 0x20001, 0), 2);
}

/* Builds a motion set from a raw animation curve file.
   Both games. */
void convert_raw_curve_set(MotionTmp *tmp, u8 *work, s32 *src) {
    plCreateMotionSetFromAAN(tmp, work, src);
}

/* Loads the sounds of the room's enemy types.
   Both games. */
// src: PAL-SERVER 0x001D3130 GUESS (confidence: medium)
void load_enemy_type_sounds(u8 *types) {
    u8 *buf = (u8 *)gOptions.workMemory;
    s32 r;

    cmdring_push_byte(0xC);
    clear_enemy_sound_state();
    while (!(r = load_enemy_sounds_step(types))) {
    }
    if (r >= 0) {
        install_merged_sound_bank_and_wait(buf, (u8 *)gOptions.workMemory + 0x4000, 0xC);
    }
}

/* The skeleton of a motion file's root 0.
   Both games. */
s32 create_init_motion_set(void *hdr, void *out, void *motion, s32 root) {
    return plCreateInitMotionSetFromAHI(hdr, out, motion, root);
}

/* The model's skeleton from its motion file (kept in memory of its own), and a 0x190-byte block
   per bone for it.
   Both games. */
// src: PAL-SERVER 0x001D1D90 GUESS (confidence: high)
void load_model_skeleton(Slot1468 *m, void *motion) {
    u32 hdr[4];
    s32 i;
    u32 *blocks = m->blocks;

    create_init_motion_set(hdr, (void *)(gOptions.workMemory + 0x200000), motion, 0);
    m->motionHandle = flCreateInitMotionSetHandle(hdr);
    add_memory_handle_in_use(m->motionHandle);
    m->nblocks = get_skeleton_bone_count(m->motionHandle);
    for (i = 0; i < m->nblocks; i++) {
        *blocks++ = (u32)take_node_block();
    }
    build_bone_list_maya((FlBone **)m->blocks, m->motionHandle);
}

/* Blocks for the model's second set too.
   Both games. */
// src: PAL-SERVER 0x001D2900 GUESS (confidence: high)
void load_model_skeleton_second_set(Slot1468 *m) {
    s32 i;
    u32 *blocks = m->unk4;

    if (blocks != NULL) {
        for (i = 0; i < m->nblocks; i++) {
            *blocks++ = (u32)take_node_block();
        }
        build_bone_list_maya((FlBone **)m->unk4, m->motionHandle);
    }
}

/* Set a model's motion up by its texture id range: characters (0x1800-, 0x2000-, 0x2100-,
   0x2400-), things 0x2A00-, others the plain way.
   Both games. */
// src: PAL-SERVER 0x001CCD50 GUESS (confidence: high)
void load_model_motion_by_id(s32 id, Slot1468 *m, void *motion) {
    if (id >= 0x2000 && id < 0x2100) {
        load_body_part_bone_ids(m, motion, 0);
        return;
    }
    if (id >= 0x2400 && id < 0x2500) {
        load_body_part_bone_ids(m, motion, 1);
        return;
    }
    if (id >= 0x2A00 && id < 0x3000) {
        load_object_model_skeletons(m, motion);
        return;
    }
    if (id >= 0x1800 && id < 0x2000) {
        load_door_skeleton_matrices(m, motion, D_00470BB0, D_00474DC0);
        return;
    }
    if (id >= 0x2100 && id < 0x2400) {
        load_effects_bone_matrices(m, motion);
        return;
    }
    load_model_skeleton(m, motion);
    if (m->unk4 != NULL && m->unk81C != 1) {
        load_model_skeleton_second_set(m);
    }
}

/* The room objects' bones (a skeleton root each): for each, its root bone's id and the world and
   bind-pose matrices of the bones under it.
   File 1 only. */
#ifdef VERSION_F2
typedef struct {
    u16 id;
    s8 mat;
    s8 n;
} PictureSet;

typedef union {
    Slot1468 slot;
    struct {
        u8 hdr[0x820];
        Mat44 world[0x60][6];   /* 0x00820 */
        Mat44 pose[0x60][6];    /* 0x09820 */
        s16 nsets;              /* 0x12820 */
        u8 unk12822[2];
        s16 count[0x60];        /* 0x12824 */
        PictureSet sets[0x60];  /* 0x128E4 */
        s32 mats[0x60][32];     /* 0x12A64 */
    };
} PictureModel;
extern PictureModel D_39B740;

#pragma push
#pragma optimization_level 4
void load_object_model_skeletons(Slot1468 *m, void *motion) {
    u16 first[97];
    u32 hdr[4];
    f32 ident[4][4];
    u16 k;
    FlBone *b;
    FlBone *buf;
    u16 r;
    s32 nroots;

    m->nblocks = plAHIGetModelNum(motion);
    nroots = plAHIGetTreeNum(motion);
    for (r = 0; r < nroots; r++) {
        first[r] = plAHIGetTreeRootModel(motion, r);
    }
    first[r] = m->nblocks;
    buf = (FlBone *)(gOptions.workMemory + 0x200000);
    flmatInit((f32 *)ident);
    for (r = 0; r < nroots; r++) {
        create_init_motion_set(hdr, buf, motion, r);
        m->motionHandle = flCreateInitMotionSetHandle(hdr);
        add_memory_handle_in_use(m->motionHandle);
        build_bone_run_maya(buf, m->motionHandle);
        flCalcTransSI(buf, (f32 *)ident);
        D_39B740.count[r] = 0;
        b = buf;
        for (k = first[r]; k < first[r + 1]; k++, b++) {
            if (k != first[r]) {
                D_39B740.world[r][D_39B740.count[r]] = *(Mat44 *)b->world;
                D_39B740.pose[r][D_39B740.count[r]] = *(Mat44 *)b->pose;
                D_39B740.count[r]++;
            }
        }
        flReleaseInitMotionSetHandle(m->motionHandle);
        remove_memory_handle_in_use(m->motionHandle);
        m->motionHandle = 0;
    }
}
#pragma pop
#else
void load_object_model_skeletons(Slot1468 *m, void *motion) {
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
    buf = (FlBone *)(gOptions.workMemory + 0x200000);
    flmatInit((f32 *)ident);
    for (r = 0; r < D_0039A3D0.nroots; r++) {
        create_init_motion_set(hdr, buf, motion, r);
        m->motionHandle = flCreateInitMotionSetHandle(hdr);
        add_memory_handle_in_use(m->motionHandle);
        build_bone_run_maya(buf, m->motionHandle);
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
        flReleaseInitMotionSetHandle(m->motionHandle);
        remove_memory_handle_in_use(m->motionHandle);
        m->motionHandle = 0;
    }
}
#endif

/* match: Japan's compiler keeps pointers to a tree's entries; PAL File 2's works them out from the tree's number. */
#ifdef VERSION_F2_PAL
#define BONE_COUNT bp->count[r]
#define ROOT_START first[r]
#define ROOT_ID bp->rootId[r]
#define ROOT_END first[r + 1]
#else
#define BONE_COUNT (*boneCount)
#define ROOT_START (*rootStart)
#define ROOT_ID (*rootId)
#define ROOT_END (*(u16 *)((u8 *)&first[1] + (r << 1)))
#endif

/* Builds, for each body part of a character, its root bone id and the list of bone ids it holds.
   Both games. */
void load_body_part_bone_ids(Slot1468 *m, void *motion, s32 kind) {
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
        bp = (BodyParts *)((u32)gOptionsWorkMemory[0] + MODEL_WORK);
    }
    m->nblocks = plAHIGetModelNum(motion);
    bp->nroots = plAHIGetTreeNum(motion);
    for (r = 0; r < bp->nroots; r++) {
        first[r] = plAHIGetTreeRootModel(motion, r);
    }
    first[r] = m->nblocks;
    buf = (FlBone *)((u32)gOptionsWorkMemory[0] + 0x200000);
    for (r = 0; r < bp->nroots; r++) {
        create_init_motion_set(hdr, buf, motion, r);
        m->motionHandle = flCreateInitMotionSetHandle(hdr);
        add_memory_handle_in_use(m->motionHandle);
        build_bone_run_maya(buf, m->motionHandle);
#ifndef VERSION_F2_PAL
        boneCount = &bp->count[r];
        rootStart = &first[r];
        rootId = &bp->rootId[r];
#endif
        BONE_COUNT = 0;
        /* match: the upper bound is addressed from first[1] by a byte offset. */
        for (k = ROOT_START, b = buf; k < ROOT_END; k++, b++) {
            if (k == ROOT_START) {
                ROOT_ID = b->layer;
            } else if (b->modelDataId >= 0) {
                bp->bones[r][BONE_COUNT] = b->modelDataId;
                BONE_COUNT++;
            }
        }
        flReleaseInitMotionSetHandle(m->motionHandle);
        remove_memory_handle_in_use(m->motionHandle);
        m->motionHandle = 0;
    }
}

/* The room's door models (textures 0x1800-0x1FFF): for each skeleton root (door), its first
   bone, a number from the first unnumbered bone's scale, its position, and the world and pose
   matrices of its numbered bones (unk174) into world/pose.
   Both games. */
/* match: (1) level 4, where the optimiser's passes run twice: r's index copy is then kept across the calls.
   (2) The second bone loop starts from `first[r]` and tests against `*start`. With &first[r] worked out twice in
   that block, the compiler works the address out again after flCalcTransSI; with `k = *start` it reuses the address
   from the first bone loop's read of first[r] and keeps it in a saved register across the call (22 words differ).
   (3) The order count, zero, b, start, pos before the loop. (4) Both upper bounds are addressed from first[1] by a
   byte offset, as in load_body_part_bone_ids; worldOut and poseOut are set after flmatInit (their 16-byte slots). */
#pragma push
/* match: level 4 keeps r's index copy across the calls. */
#pragma optimization_level 4
/* match: PAL File 2 reuses the variables of the first search in the second loop; the others have their own. */
#ifdef VERSION_F2_PAL
#define NEXT_BONE b
#define BONE_NO j
#else
#define NEXT_BONE c
#define BONE_NO k
#endif

/* The room's door models: per skeleton root its first bone, scale number, position and matrices.
   Both games. */
void load_door_skeleton_matrices(Slot1468 *m, void *motion, Mat44 *world, Mat44 *pose) {
    u16 first[32];
    FlBone *buf;
    u32 hdr[4];
    f32 ident[4][4];
    u16 r;
    Mat44 *poseOut;
    u16 k;
    u16 j;
    FlBone *b;
#ifndef VERSION_F2_PAL
    FlBone *c;
#endif
    u16 *start;
    u8 *count;
    f32 *pos;
    Mat44 *worldOut;

    m->nblocks = plAHIGetModelNum(motion);
    D_00470090.nroots = plAHIGetTreeNum(motion);
#ifdef VERSION_F2_PAL
    for (r = 0; r < D_00470090.nroots; r++) {
        first[r] = plAHIGetTreeRootModel(motion, r);
        D_00470090.firstBone[r] = first[r] - r * 2;
    }
    first[r] = m->nblocks;
#else
    for (k = 0; k < D_00470090.nroots; k++) {
        first[k] = plAHIGetTreeRootModel(motion, k);
        D_00470090.firstBone[k] = first[k] - k * 2;
    }
    first[k] = m->nblocks;
#endif
    buf = (FlBone *)(gOptions.workMemory + 0x200000);
    flmatInit((f32 *)ident);
    worldOut = world;
    poseOut = pose;
    for (r = 0; r < D_00470090.nroots; r++) {
        create_init_motion_set(hdr, buf, motion, r);
        m->motionHandle = flCreateInitMotionSetHandle(hdr);
        add_memory_handle_in_use(m->motionHandle);
        build_bone_run_maya(buf, m->motionHandle);
        for (NEXT_BONE = buf + 1, j = first[r] + 1; j < ROOT_END; j++, NEXT_BONE++) {
            if (NEXT_BONE->modelDataId < 0) {
                D_00470090.scale[r] = (u32)NEXT_BONE->bind[0][0];
                break;
            }
        }
        flCalcTransSI(buf, (f32 *)ident);
#ifdef VERSION_F2_PAL
        D_00470090.count[r] = 0;
#else
        count = &D_00470090.count[r];
        *count = 0;
#endif
        b = buf;
        start = &first[r];
#ifndef VERSION_F2_PAL
        pos = (f32 *)D_00470090.pos[r];
#endif
        for (BONE_NO = first[r]; BONE_NO < ROOT_END; BONE_NO++, b++) {
            if (BONE_NO == *start) {
#ifdef VERSION_F2_PAL
                flmatGetTrans((f32 *)D_00470090.pos[r], b);
#else
                flmatGetTrans(pos, b);
#endif
            }
            if (b->modelDataId >= 0) {
                worldOut[b->modelDataId] = *(Mat44 *)b->world;
                /* @bug: the world matrix again, not b->pose: both outputs get the same 0x40 bytes */
                poseOut[b->modelDataId] = *(Mat44 *)b->world;
#ifdef VERSION_F2_PAL
                D_00470090.count[r]++;
#else
                (*count)++;
#endif
            }
        }
        flReleaseInitMotionSetHandle(m->motionHandle);
        remove_memory_handle_in_use(m->motionHandle);
        m->motionHandle = 0;
    }
}
#pragma pop

/* Models 0x2100-0x23FF: the world matrices of root 0's numbered bones (unk174) into
   Options.unk68.
   Both games. */
// src: PAL-SERVER 0x001D2170 GUESS (confidence: high)
void load_effects_bone_matrices(Slot1468 *m, void *motion) {
    u32 hdr[4];
    f32 ident[4][4];
    s32 i;
    s32 n;
    FlBone *b;
    Mat44 *out;

    out = (Mat44 *)gOptions.unk68;
    n = plAHIGetModelNum(motion);
    b = (FlBone *)(gOptions.workMemory + 0x200000);

    flmatInit((f32 *)ident);
    create_init_motion_set(hdr, b, motion, 0);
    m->motionHandle = flCreateInitMotionSetHandle(hdr);
    add_memory_handle_in_use(m->motionHandle);
    build_bone_run_maya(b, m->motionHandle);
    flCalcTransSI(b, (f32 *)ident);
    for (i = 0; i < n; i++, b++) {
        if (b->modelDataId >= 0) {
            out[b->modelDataId] = *(Mat44 *)b->world;
        }
    }
    flReleaseInitMotionSetHandle(m->motionHandle);
    remove_memory_handle_in_use(m->motionHandle);
    m->motionHandle = 0;
}

/* Another motion file layout: up to 8 groups {count, offset of count motion offsets}; group k's
   motions go to anims[base + k * stride + i].
   Both games. */
// src: PAL-SERVER 0x001D0510 GUESS (confidence: medium)
void decode_motion_groups_8(u8 *file, MotionSet *set, s32 stride, MotionGroup *g, s32 size, s32 base) {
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
    work = (u8 *)(((u32)gOptionsWorkMemory[0] + size + 0x3F) & ~0x3F);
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

/* That file: {u16 count, u16 per, ...}, the groups at 8.
   Both games. */
// src: PAL-SERVER 0x001D09E0 GUESS (confidence: high)
void decode_motion_file_8_groups(u16 *file, MotionSet *set, s32 size, s32 stride, s32 base) {
    u8 per = file[2];
    u8 count = file[0];

    set->count = count;
    set->per = per;
    set->loaded = 0;
    decode_motion_groups_8((u8 *)file, set, stride, (MotionGroup *)(file + 4), size, base);
}

/* Loads the demo characters' three motion files: room's and a's set, its second, and the third.
   Both games. */
void load_demo_motions(s32 room, s32 a) {
    char name[0x80];
    u8 *buf;
    s32 n;
    char *path;

    gGame.playerMotionsLoaded = 0;
    buf = gOptionsWorkMemory[0];
    sprintf(name, D_00238400, room, a);
    path = name;
    n = gfx_decode_image_dispatch(path, buf, 1, 0);
    if (n > 0) {
        decode_motion_file_8_groups((u16 *)buf, &D_0048D990, n, 0xC8, 0);
    }
    sprintf(name, D_00238430, room, a);
    n = gfx_decode_image_dispatch(path, buf, 1, 0);
    if (n > 0) {
        decode_motion_file_8_groups((u16 *)buf, &D_0048CD00, n, 0xC8, 0);
    }
    sprintf(name, D_00238460, room, a);
    n = gfx_decode_image_dispatch(path, buf, 1, 0);
    if (n > 0) {
        decode_motion_file_8_groups((u16 *)buf, &D_004B9AF0, n, 0xC8, 0);
    }
}

/* Empty function.
   Both games. */
void func_001D5100(void) {
}

/* Empty function.
   Both games. */
void func_001D50F0(void) {
}

/* Reads the file D_00238490 names for (a, b) into the work buffer and decodes it into D_48C070.
   Both games. */
void load_demo_bg_motion(s32 a, s32 b) {
    char name[0x80];
    u8 *buf = (u8 *)gOptionsWorkMemory[0];
    s32 n;

    sprintf(name, D_00238490, a, b);
    n = gfx_decode_image_dispatch(name, buf, 1, 0);
    if (n > 0) {
        decode_motion_file_8_groups((u16 *)buf, (MotionSet *)D_48C070, n, 0xC8, 0);
    }
}

#ifdef VERSION_F2
extern Material gMaterials[];
u16 take_material_slot(void);

/* Reads the model's picture sets from data (a count, then from 0x10 one 8-byte record a set: id, part, number of
   materials, offset of the colours): makes a copy of each listed material with the set's two colours. The slot's ids
   and buf are read through a Slot1468 pointer to D_39B740 (the original keeps that address in s5).
   File 2 only. */
void load_model_picture_sets(u8 *data) {
    Slot1468 *slot;
    u8 *rec;
    s32 i;
    s32 j;
    f32 *col;
    Material *m;

    D_39B740.nsets = *(u32 *)data;
    rec = data + 0x10;
    slot = (Slot1468 *)&D_39B740;
    for (i = 0; i < D_39B740.nsets; rec += 8, i++) {
        D_39B740.sets[i].id = *(s16 *)rec;
        D_39B740.sets[i].mat = rec[2];
        D_39B740.sets[i].n = rec[3];
        if (D_39B740.sets[i].n != 0) {
            /* match: the colours' address as a (u32) sum, as its neighbours in nbd_loading.c add offsets */
            col = (f32 *)((u32)data + *(s32 *)(rec + 4));
            for (j = 0; j < D_39B740.sets[i].n; j++) {
                D_39B740.mats[i][j] = take_material_slot();
                m = &gMaterials[D_39B740.mats[i][j]];
                *m = gMaterials[slot->ids[*(s32 *)(slot->buf
                        + D_39B740.sets[i].mat * 0x98 + j * 4 + 8)]];
#ifdef VERSION_F2_PAL
                m->col1[0] = *col++;
                m->col1[1] = *col++;
                m->col1[2] = *col++;
                m->col1[3] = *col++;
                m->col2[0] = *col++;
                m->col2[1] = *col++;
                m->col2[2] = *col++;
                m->col2[3] = *col++;
#else
                m->col1[0] = col[0];
                m->col1[1] = col[1];
                m->col1[2] = col[2];
                m->col1[3] = col[3];
                m->col2[0] = col[4];
                m->col2[1] = col[5];
                m->col2[2] = col[6];
                m->col2[3] = col[7];
                col += 8;
#endif
            }
        }
    }
}
#endif
