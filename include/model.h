#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > model.h */
#ifndef MODEL_H
#define MODEL_H

#include "common.h"

/* A loaded model: 16 slots of 0x1468 bytes (the characters' are gCharacterModelSlots[4]), each with a
   0x1300-byte buffer after them. */
typedef struct {
    u32 *blocks;          /* 0x000: nblocks blocks (-> unk820) */
    u32 *unk4;          /* 0x004: (-> unkA20) */
    u16 ids[0x400];     /* 0x008: nids entries of gMaterialInUse / gMaterials */
    u8 *buf;            /* 0x808: nparts entries of 0x98 bytes (word 0: a packet group) */
    s32 motionHandle;         /* 0x80C: a memory handle */
    u16 unk810;
    u16 nparts;         /* 0x812 */
    u16 nids;           /* 0x814 */
    u16 nblocks;        /* 0x816 */
    u8 *unk818;         /* -> unkC20 */
    u8 unk81C;          /* 0x81C: 1: unk4's blocks are shared */
    u8 unk81D[3];
    u8 blockTable[0x200];
    u8 unkA20[0x200];
    u8 unkC20[0x1460 - 0xC20];
    u8 *unk1460;        /* 0x1460: (characters) their D_0023BCD0 block */
    u8 *unk1464;        /* 0x1464: unk1460 + 0x74 */
} Slot1468;

/* The room's object model (D_0039A3D0): a model slot's header, then for each of its skeleton roots
   (objects) the world and bind-pose matrices of up to 6 bones. */
typedef struct {
    u8 slot[0x820];         /* 0x00000: as Slot1468 */
    Mat44 world[0x60][6];   /* 0x00820 */
    Mat44 pose[0x60][6];    /* 0x09820 */
    s16 nroots;             /* 0x12820 */
    u8 unk12822[2];
    u16 rootId[0x60];       /* 0x12824 */
    s16 count[0x60];        /* 0x128E4 */
    u8 unk129A4[0xC];
} RoomObjModel;             /* 0x129B0 */

/* Materials: 0x258 of them (gMaterials; gMaterialInUse says which are in use), a model's listed in
   Slot1468.ids. Colours as in the model file, in another order. */
typedef struct {
    s32 unk0;
    f32 col2[4];        /* 0x04: the file's second colour */
    f32 col3[4];        /* 0x14: its third */
    f32 col1[4];        /* 0x24: its first */
    s32 unk34[4];
    s32 tex;            /* 0x44: texture handle (0: none) */
    s32 power;          /* 0x48 */
} Material;             /* 0x4C */

/* A bone of a model's skeleton (0x190-byte blocks, Slot1468.unk0's entries). */
typedef struct FlBone {
    f32 world[4][4];    /* 0x000: (BONE_POS reads its translation) */
    f32 local[4][4];    /* 0x040: from its rotation and translation */
    f32 pose[4][4];     /* 0x080: the bind pose, from the root */
    u8 desc[2];
    s16 nbones;         /* 0x0C2: in the skeleton */
    s16 id;             /* 0x0C4 */
    u16 layer;          /* 0x0C6: its motion layer */
    struct FlBone *parent;  /* 0x0C8 */
    struct FlBone *next;    /* 0x0CC: the next sibling */
    struct FlBone *child;   /* 0x0D0: the first child */
    s32 motion;         /* 0x0D4: its motion's handle (0: none) */
    s32 track;          /* 0x0D8: its track in the motion (an offset) */
    f32 bind[3][3];     /* 0x0DC: scale, rotation, translation from the file */
    u8 unk100[4];
    f32 cur[3][3];      /* 0x104: the same, as posed */
    u8 unk128[4];
    f32 savedScale[3];  /* 0x12C: cur[0] as save_layer_pose kept it; blend_layer_pose blends back towards these */
    f32 savedAxisX[3];  /* 0x138: local[0] (the X axis) */
    f32 savedPos[3];    /* 0x144: local[3] (the translation) */
    f32 savedAxisY[3];  /* 0x150: local[1] (the Y axis) */
    u16 lastKey[12];    /* 0x15C: per motion channel: the key flFCVGetValue2 found last */
    s32 modelDataId;         /* 0x174 */
    s32 cnsFunc;
    s32 cnsData;
    s16 nextIdx;        /* 0x180: -1: none */
    s16 childIdx;       /* 0x182 */
    u8 unk184[0x190 - 0x184];
} FlBone;

/* A model part (Slot1468.buf, 0x98 bytes each). */
typedef struct {
    s32 group;          /* 0x00: its packet group (-1: none) */
    s32 nmats;          /* 0x04 */
    s32 mats[0x20];     /* 0x08: indices into the model's material ids */
    u8 lit;             /* 0x88: it has a render block (write_part_render_commands) */
    s8 unk89;           /* 0x89: from the block's 0x2C, 0x30, 0x34 */
    s8 unk8A;
    s8 unk8B;
    s8 unk8C;           /* 0x8C: 0x40 >> 16 */
    s8 unk8D;           /* 0x8D */
    u8 unk8E;
    s8 unk8F;           /* 0x8F: 0x3C */
    s8 unk90;           /* 0x90 */
    u8 unk91[0x98 - 0x91];
} ModelPart;

/* A material in a model file (table 9). */
typedef struct {
    f32 col1[4];        /* 0x00 */
    f32 col2[4];        /* 0x10 */
    f32 col3[4];        /* 0x20 */
    f32 power;          /* 0x30 */
    s32 textured;       /* 0x34 */
    u8 unk38[0x100 - 0x38];
    s32 tex;            /* 0x100: the texture (table 10 entry) */
} FileMaterial;

/* The game's work memory: one block taken from the heap when a game starts, cut into slots; its
   first part is handed out as part buffers (count entries of 0x98 bytes). */
typedef struct {
    u32 mark[2];        /* heap mark the block is taken under */
    s16 count;          /* 0x08: entries of 0x98 bytes at unk10 */
    s16 used;           /* 0x0A: entries handed out */
    s16 nbufs;          /* 0x0C: buffers handed out */
    u8 unkE[2];
    u8 *unk10;          /* 0x10: count * 0x98 bytes */
    u32 unk14;          /* 0x14: the slots below, 0x2B680 bytes */
    u8 unk18[4];
    u8 *bufs[100];      /* 0x1C */
    s16 counts[100];    /* 0x1AC: entries in each */
    u8 owner[100];      /* 0x274: who has it + 1 (0: free to reuse) */
    u8 unk2D8[0x33C - 0x2D8];
} GameWork;

extern GameWork gModelPartPool;

/* A part's own placement: its bone and the offset from it. */
typedef struct {
    s32 bone;           /* 0x0: index into the model's bones (Slot1468.unk0) */
    f32 v[3];           /* 0x4 */
} PartXf;

/* Which of a model's parts need special drawing (by character / enemy variant). */
typedef struct {
    s16 alpha;          /* 0x00: these are drawn sorted, with their own matrix (alphaXf) */
    s16 nalpha;         /* 0x02 */
    s16 env;            /* 0x04: these are environment mapped */
    s16 nenv;           /* 0x06 */
    s16 glow;           /* 0x08: these are drawn sorted, glowing (glowXf) */
    s16 nglow;          /* 0x0A */
    PartXf *alphaXf;    /* 0x0C: per alpha part */
    PartXf *glowXf;     /* 0x10: per glow part */
} MotionEntry;          /* 0x14 */

/* One set of pictures a model's materials can be switched to. */
typedef struct {
    u16 id;
    s8 mat;             /* the model's part the materials are taken from */
    s8 n;               /* how many materials */
} PictureSet;

/* The room's object model in File 2 (D_39B740): a model slot's header, then for each skeleton root (object) the world
   and bind-pose matrices of up to 6 bones, their number, and the picture sets (load_model_picture_sets). */
typedef struct {
    u8 slot[0x820];         /* 0x00000: as Slot1468 */
    Mat44 world[0x60][6];   /* 0x00820 */
    Mat44 pose[0x60][6];    /* 0x09820 */
    s16 nsets;              /* 0x12820 */
    u8 unk12822[2];
    s16 count[0x60];        /* 0x12824: bones in world and pose, per root */
    PictureSet sets[0x60];  /* 0x128E4 */
    s32 mats[0x60][32];     /* 0x12A64 */
} RoomObjModelF2;

extern RoomObjModelF2 D_39B740;

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > model.h */
#ifndef MODEL_H
#define MODEL_H

#include "common.h"

/* A loaded model: 16 slots of 0x1468 bytes (the characters' are gCharacterModelSlots[4]), each with a
   0x1300-byte buffer after them. */
typedef struct {
    u32 *blocks;          /* 0x000: nblocks blocks (-> unk820) */
    u32 *unk4;          /* 0x004: (-> unkA20) */
    u16 ids[0x400];     /* 0x008: nids entries of gMaterialInUse / gMaterials */
    u8 *buf;            /* 0x808: nparts entries of 0x98 bytes (word 0: a packet group) */
    s32 motionHandle;         /* 0x80C: a memory handle */
    u16 unk810;
    u16 nparts;         /* 0x812 */
    u16 nids;           /* 0x814 */
    u16 nblocks;        /* 0x816 */
    u8 *unk818;         /* -> unkC20 */
    u8 unk81C;          /* 0x81C: 1: unk4's blocks are shared */
    u8 unk81D[3];
    u8 blockTable[0x200];
    u8 unkA20[0x200];
    u8 unkC20[0x1460 - 0xC20];
    u8 *unk1460;        /* 0x1460: (characters) their D_0023BCD0 block */
    u8 *unk1464;        /* 0x1464: unk1460 + 0x74 */
} Slot1468;

/* The room's object model (D_0039A3D0): a model slot's header, then for each of its skeleton roots
   (objects) the world and bind-pose matrices of up to 6 bones. */
typedef struct {
    u8 slot[0x820];         /* 0x00000: as Slot1468 */
    Mat44 world[0x60][6];   /* 0x00820 */
    Mat44 pose[0x60][6];    /* 0x09820 */
    s16 nroots;             /* 0x12820 */
    u8 unk12822[2];
    u16 rootId[0x60];       /* 0x12824 */
    s16 count[0x60];        /* 0x128E4 */
    u8 unk129A4[0xC];
} RoomObjModel;             /* 0x129B0 */

/* Materials: 0x258 of them (gMaterials; gMaterialInUse says which are in use), a model's listed in
   Slot1468.ids. Colours as in the model file, in another order. */
typedef struct {
    s32 unk0;
    f32 col2[4];        /* 0x04: the file's second colour */
    f32 col3[4];        /* 0x14: its third */
    f32 col1[4];        /* 0x24: its first */
    s32 unk34[4];
    s32 tex;            /* 0x44: texture handle (0: none) */
    s32 D_0023B790;          /* 0x48 */
} Material;             /* 0x4C */

/* A bone of a model's skeleton (0x190-byte blocks, Slot1468.unk0's entries). */
typedef struct FlBone {
    f32 world[4][4];    /* 0x000: (BONE_POS reads its translation) */
    f32 local[4][4];    /* 0x040: from its rotation and translation */
    f32 pose[4][4];     /* 0x080: the bind pose, from the root */
    u8 desc[2];
    s16 nbones;         /* 0x0C2: in the skeleton */
    s16 id;             /* 0x0C4 */
    u16 layer;          /* 0x0C6: its motion layer */
    struct FlBone *parent;  /* 0x0C8 */
    struct FlBone *next;    /* 0x0CC: the next sibling */
    struct FlBone *child;   /* 0x0D0: the first child */
    s32 motion;         /* 0x0D4: its motion's handle (0: none) */
    s32 track;          /* 0x0D8: its track in the motion (an offset) */
    f32 bind[3][3];     /* 0x0DC: scale, rotation, translation from the file */
    u8 unk100[4];
    f32 cur[3][3];      /* 0x104: the same, as posed */
    u8 unk128[4];
    f32 savedScale[3];  /* 0x12C: cur[0] as save_layer_pose kept it; blend_layer_pose blends back towards these */
    f32 savedAxisX[3];  /* 0x138: local[0] (the X axis) */
    f32 savedPos[3];    /* 0x144: local[3] (the translation) */
    f32 savedAxisY[3];  /* 0x150: local[1] (the Y axis) */
    u16 lastKey[12];    /* 0x15C: per motion channel: the key flFCVGetValue2 found last */
    s32 modelDataId;         /* 0x174 */
    s32 cnsFunc;
    s32 cnsData;
    s16 nextIdx;        /* 0x180: -1: none */
    s16 childIdx;       /* 0x182 */
    u8 unk184[0x190 - 0x184];
} FlBone;

/* A model part (Slot1468.buf, 0x98 bytes each). */
typedef struct {
    s32 group;          /* 0x00: its packet group (-1: none) */
    s32 nmats;          /* 0x04 */
    s32 mats[0x20];     /* 0x08: indices into the model's material ids */
    u8 lit;             /* 0x88: it has a render block (write_part_render_commands) */
    s8 unk89;           /* 0x89: from the block's 0x2C, 0x30, 0x34 */
    s8 unk8A;
    s8 unk8B;
    s8 unk8C;           /* 0x8C: 0x40 >> 16 */
    s8 unk8D;           /* 0x8D */
    u8 unk8E;
    s8 unk8F;           /* 0x8F: 0x3C */
    s8 unk90;           /* 0x90 */
    u8 unk91[0x98 - 0x91];
} ModelPart;

/* A material in a model file (table 9). */
typedef struct {
    f32 col1[4];        /* 0x00 */
    f32 col2[4];        /* 0x10 */
    f32 col3[4];        /* 0x20 */
    f32 D_0023B790;          /* 0x30 */
    s32 textured;       /* 0x34 */
    u8 unk38[0x100 - 0x38];
    s32 tex;            /* 0x100: the texture (table 10 entry) */
} FileMaterial;

/* The game's work memory: one block taken from the heap when a game starts, cut into slots; its
   first part is handed out as part buffers (count entries of 0x98 bytes). */
typedef struct {
    u32 mark[2];        /* heap mark the block is taken under */
    s16 count;          /* 0x08: entries of 0x98 bytes at unk10 */
    s16 used;           /* 0x0A: entries handed out */
    s16 nbufs;          /* 0x0C: buffers handed out */
    u8 unkE[2];
    u8 *unk10;          /* 0x10: count * 0x98 bytes */
    u32 unk14;          /* 0x14: the slots below, 0x2B680 bytes */
    u8 unk18[4];
    u8 *bufs[100];      /* 0x1C */
    s16 counts[100];    /* 0x1AC: entries in each */
    u8 owner[100];      /* 0x274: who has it + 1 (0: free to reuse) */
    u8 unk2D8[0x33C - 0x2D8];
} GameWork;

extern GameWork gModelPartPool;

/* A part's own placement: its bone and the offset from it. */
typedef struct {
    s32 bone;           /* 0x0: index into the model's bones (Slot1468.unk0) */
    f32 v[3];           /* 0x4 */
} PartXf;

/* Which of a model's parts need special drawing (by character / enemy variant). */
typedef struct {
    s16 alpha;          /* 0x00: these are drawn sorted, with their own matrix (alphaXf) */
    s16 nalpha;         /* 0x02 */
    s16 env;            /* 0x04: these are environment mapped */
    s16 nenv;           /* 0x06 */
    s16 glow;           /* 0x08: these are drawn sorted, glowing (glowXf) */
    s16 nglow;          /* 0x0A */
    PartXf *alphaXf;    /* 0x0C: per alpha part */
    PartXf *glowXf;     /* 0x10: per glow part */
} MotionEntry;          /* 0x14 */

/* One set of pictures a model's materials can be switched to. */
typedef struct {
    u16 id;
    s8 mat;             /* the model's part the materials are taken from */
    s8 n;               /* how many materials */
} PictureSet;

/* The room's object model in File 2 (D_39B740): a model slot's header, then for each skeleton root (object) the world
   and bind-pose matrices of up to 6 bones, their number, and the picture sets (load_model_picture_sets). */
typedef struct {
    u8 slot[0x820];         /* 0x00000: as Slot1468 */
    Mat44 world[0x60][6];   /* 0x00820 */
    Mat44 pose[0x60][6];    /* 0x09820 */
    s16 nsets;              /* 0x12820 */
    u8 unk12822[2];
    s16 count[0x60];        /* 0x12824: bones in world and pose, per root */
    PictureSet sets[0x60];  /* 0x128E4 */
    s32 mats[0x60][32];     /* 0x12A64 */
} RoomObjModelF2;

extern RoomObjModelF2 D_39B740;

#endif

#else
#ifndef MODEL_H
#define MODEL_H

#include "common.h"

/* A loaded model: 16 slots of 0x1468 bytes (the characters' are gCharacterModelSlots[4]), each with a
   0x1300-byte buffer after them. */
typedef struct {
    u32 *blocks;          /* 0x000: nblocks blocks (-> unk820) */
    u32 *unk4;          /* 0x004: (-> unkA20) */
    u16 ids[0x400];     /* 0x008: nids entries of gMaterialInUse / gMaterials */
    u8 *buf;            /* 0x808: nparts entries of 0x98 bytes (word 0: a packet group) */
    s32 motionHandle;         /* 0x80C: a memory handle */
    u16 unk810;
    u16 nparts;         /* 0x812 */
    u16 nids;           /* 0x814 */
    u16 nblocks;        /* 0x816 */
    u8 *unk818;         /* -> unkC20 */
    u8 unk81C;          /* 0x81C: 1: unk4's blocks are shared */
    u8 unk81D[3];
    u8 blockTable[0x200];
    u8 unkA20[0x200];
    u8 unkC20[0x1460 - 0xC20];
    u8 *unk1460;        /* 0x1460: (characters) their D_0023BCD0 block */
    u8 *unk1464;        /* 0x1464: unk1460 + 0x74 */
} Slot1468;

/* The room's object model (D_0039A3D0): a model slot's header, then for each of its skeleton roots
   (objects) the world and bind-pose matrices of up to 6 bones. */
typedef struct {
    u8 slot[0x820];         /* 0x00000: as Slot1468 */
    Mat44 world[0x60][6];   /* 0x00820 */
    Mat44 pose[0x60][6];    /* 0x09820 */
    s16 nroots;             /* 0x12820 */
    u8 unk12822[2];
    u16 rootId[0x60];       /* 0x12824 */
    s16 count[0x60];        /* 0x128E4 */
    u8 unk129A4[0xC];
} RoomObjModel;             /* 0x129B0 */

/* Materials: 0x258 of them (gMaterials; gMaterialInUse says which are in use), a model's listed in
   Slot1468.ids. Colours as in the model file, in another order. */
typedef struct {
    s32 unk0;
    f32 col2[4];        /* 0x04: the file's second colour */
    f32 col3[4];        /* 0x14: its third */
    f32 col1[4];        /* 0x24: its first */
    s32 unk34[4];
    s32 tex;            /* 0x44: texture handle (0: none) */
    s32 power;          /* 0x48 */
} Material;             /* 0x4C */

/* A bone of a model's skeleton (0x190-byte blocks, Slot1468.unk0's entries). */
typedef struct FlBone {
    f32 world[4][4];    /* 0x000: (BONE_POS reads its translation) */
    f32 local[4][4];    /* 0x040: from its rotation and translation */
    f32 pose[4][4];     /* 0x080: the bind pose, from the root */
    u8 desc[2];
    s16 nbones;         /* 0x0C2: in the skeleton */
    s16 id;             /* 0x0C4 */
    u16 layer;          /* 0x0C6: its motion layer */
    struct FlBone *parent;  /* 0x0C8 */
    struct FlBone *next;    /* 0x0CC: the next sibling */
    struct FlBone *child;   /* 0x0D0: the first child */
    s32 motion;         /* 0x0D4: its motion's handle (0: none) */
    s32 track;          /* 0x0D8: its track in the motion (an offset) */
    f32 bind[3][3];     /* 0x0DC: scale, rotation, translation from the file */
    u8 unk100[4];
    f32 cur[3][3];      /* 0x104: the same, as posed */
    u8 unk128[4];
    f32 savedScale[3];
    f32 savedAxisX[3];
    f32 savedPos[3];
    f32 savedAxisY[3];
    u16 lastKey[12];    /* 0x15C: per motion channel: the key flFCVGetValue2 found last */
    s32 modelDataId;         /* 0x174 */
    s32 cnsFunc;
    s32 cnsData;
    s16 nextIdx;        /* 0x180: -1: none */
    s16 childIdx;       /* 0x182 */
    u8 unk184[0x190 - 0x184];
} FlBone;

/* A model part (Slot1468.buf, 0x98 bytes each). */
typedef struct {
    s32 group;          /* 0x00: its packet group (-1: none) */
    s32 nmats;          /* 0x04 */
    s32 mats[0x20];     /* 0x08: indices into the model's material ids */
    s8 lit;             /* 0x88: it has a render block (write_part_render_commands) */
    s8 unk89;           /* 0x89: from the block's 0x2C, 0x30, 0x34 */
    s8 unk8A;
    s8 unk8B;
    s8 unk8C;           /* 0x8C: 0x40 >> 16 */
    s8 unk8D;           /* 0x8D */
    u8 unk8E;
    s8 unk8F;           /* 0x8F: 0x3C */
    s8 unk90;           /* 0x90 */
    u8 unk91[0x98 - 0x91];
} ModelPart;

/* A material in a model file (table 9). */
typedef struct {
    f32 col1[4];        /* 0x00 */
    f32 col2[4];        /* 0x10 */
    f32 col3[4];        /* 0x20 */
    f32 power;          /* 0x30 */
    s32 textured;       /* 0x34 */
    u8 unk38[0x100 - 0x38];
    s32 tex;            /* 0x100: the texture (table 10 entry) */
} FileMaterial;

/* The game's work memory: one block taken from the heap when a game starts, cut into slots; its
   first part is handed out as part buffers (count entries of 0x98 bytes). */
typedef struct {
    u32 mark[2];        /* heap mark the block is taken under */
    s16 count;          /* 0x08: entries of 0x98 bytes at unk10 */
    s16 used;           /* 0x0A: entries handed out */
    s16 nbufs;          /* 0x0C: buffers handed out */
    u8 unkE[2];
    u8 *unk10;          /* 0x10: count * 0x98 bytes */
    u32 unk14;          /* 0x14: the slots below, 0x2B680 bytes */
    u8 unk18[4];
    u8 *bufs[100];      /* 0x1C */
    s16 counts[100];    /* 0x1AC: entries in each */
    u8 owner[100];      /* 0x274: who has it + 1 (0: free to reuse) */
    u8 unk2D8[0x33C - 0x2D8];
} GameWork;

extern GameWork gModelPartPool;

#endif

#endif
