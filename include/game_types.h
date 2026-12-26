#ifdef UPSTREAM_F2_PORT_2
/* BOTH GAMES | include > game_types.h */
#ifndef GAME_TYPES_H
#define GAME_TYPES_H

#include "common.h"
#include "coll_grid.h"

typedef struct {
    u32 flags;
    u8 unk4;
    u8 cls;         /* 0x5: the weapon's class (Item_SelectUseAction picks the action by it) */
    u8 unk6[62];
} ActionWeaponRow;

typedef struct {
    u8 unk0[0xC];
    u16 nparts;         /* 0xC */
    u8 unkE[4];
    s16 unk12;          /* 0x12 */
} EffectDef;

typedef struct EffectPartTable {
    s16 ids[16];
    void *parts[16];
} EffectPartTable;

typedef struct HitEnemy {
    s8 active;              /* 0x000 */
    s8 visible;             /* 0x001 */
    u8 type;                /* 0x002 */
    u8 pad3;
    u8 unk4;                /* 0x004: 6 and 9 are the two kinds with their own reaction */
    u8 pad5[3];
    u8 act[4];              /* 0x008: action, its step and sub-steps */
    u8 pad0C[0x38 - 0xC];
    f32 pos[3];             /* 0x038 */
    u8 pad44[0x92 - 0x44];
    s16 yaw;                /* 0x092 */
    u8 pad94[0x115 - 0x94];
    u8 flags115;            /* 0x115 */
    u8 pad116[0x11C - 0x116];
    void *held;             /* 0x11C: the object it is holding or held by */
    u8 pad120[0x138 - 0x120];
    s32 unk138;             /* 0x138 */
    u8 pad13C[4];
    u8 unk140;              /* 0x140: how it was hit: 1 or 2 count as a hard hit */
    u8 handler;             /* 0x141: its entry in gHitEffects */
    u8 pad142;
    u8 unk143;              /* 0x143: bit 4 raises the alarm */
#ifdef VERSION_F2
    u8 pad144[0x540 - 0x144];
    s16 hp;                 /* 0x540 */
    u8 pad542[0xB36 - 0x542];
    u8 unkB1E;              /* 0xB36: 1 hit by the held object, 6 hit */
    u8 behind;              /* 0xB37: the held object is behind it */
    u8 padB38[0xB3C - 0xB38];
    struct HitEnemy *unkB24;    /* 0xB3C: the one that hit it */
    u8 padB40[0xBB0 - 0xB40];
    u8 set;                 /* 0xBB0: its entry in gEnemySets */
    u8 padBB1[2];
    u8 unkB9B;              /* 0xBB3 */
    u8 padBB4[2];
    u8 unkB9E;              /* 0xBB6 */
    u8 padBB7[0xBBB - 0xBB7];
    u8 unkBA3;              /* 0xBBB */
    u8 padBBC[0xBFC - 0xBBC];
    u8 lastAct[2];          /* 0xBFC: action and step before this update */
    u8 padBFE[0xD05 - 0xBFE];
    u8 unkCEF;              /* 0xD05 */
    u8 padD06[0xD34 - 0xD06];
    u8 slots[0x10];         /* 0xD34 */
#else
    u8 pad144[0x544 - 0x144];
    s16 hp;                 /* 0x544 */
    u8 pad546[0xB1E - 0x546];
    u8 unkB1E;              /* 0xB1E: 1 hit by the held object, 6 hit */
    u8 behind;              /* 0xB1F: the held object is behind it */
    u8 padB20[0xB24 - 0xB20];
    struct HitEnemy *unkB24;    /* 0xB24: the one that hit it */
    u8 padB28[0xB98 - 0xB28];
    u8 set;                 /* 0xB98: its entry in gEnemySets */
    u8 padB99[2];
    u8 unkB9B;              /* 0xB9B */
    u8 padB9C[2];
    u8 unkB9E;              /* 0xB9E */
    u8 padB9F[0xBA3 - 0xB9F];
    u8 unkBA3;              /* 0xBA3 */
    u8 padBA4[0xBE8 - 0xBA4];
    u8 lastAct[2];          /* 0xBE8: action and step before this update */
    u8 padBEA[0xCEF - 0xBEA];
    u8 unkCEF;              /* 0xCEF */
    u8 padCF0[0xD1C - 0xCF0];
    u8 slots[0x10];         /* 0xD1C */
#endif
} HitEnemy;

typedef struct {
    u8 pad0[4];
    u8 flags;               /* 0x004: bit 7 makes the piece follow its own angles instead of the camera */
    u8 pad5[0x10 - 5];
    s16 frame;              /* 0x010: the frame of the program's tracks */
    u8 pad12[0x44 - 0x12];
    f32 pos[3];             /* 0x044 */
    u8 pad50[0x80 - 0x50];
    f32 camOffset[3];       /* 0x080 */
    u8 pad8C[0x94 - 0x8C];
    s16 spin;               /* 0x094 */
    u8 pad96[0x1F0 - 0x96];
    f32 *matrix;            /* 0x1F0: the matrix its offset is rotated by (0: none) */
    u8 **tracks;            /* 0x1F4: its track data (a pointer to the data's base at 0x1C) */
    u8 pad1F8[0x206 - 0x1F8];
    u16 trackGroup;         /* 0x206 */
    f32 color[3];           /* 0x208 */
} JointProgram;

typedef struct {
    s32 first;
    s32 n;
} LightGroup;

typedef struct {
    s16 a;
    s16 b;
    s32 c;
} LightPart;

typedef struct {
    f32 m[16];
} Mat4;

typedef struct {
    u8 unk0[0x1E4];
    f32 frame0;         /* 0x1E4: the first layer's frame */
    f32 len0;           /* 0x1E8: the first layer's length */
    u8 unk1EC[0x1F1 - 0x1EC];
    s8 flags0;          /* 0x1F1 */
    u8 unk1F2[0x364 - 0x1F2];
    f32 frame;          /* 0x364: the extra layer's frame */
    f32 len;            /* 0x368: its length */
    u8 unk36C[0x4FC - 0x36C];
    f32 root[3];        /* 0x4FC */
} MotLayers;

typedef struct {
    f32 v[3];
} MoveVec;

typedef struct {
    s8 state;           /* 0x0 */
    u8 unk1[7];
    s16 timer;          /* 0x8 */
    u8 unkA[2];
    s16 wait;           /* 0xC */
} NpcCycle;

typedef struct {
    s16 id[16];         /* 0x114 */
    void *part[16];     /* 0x134 */
} PartList;

typedef struct PhaseView {
    u8 pad0[0x28];
    struct PhaseView *unk28;
    u8 pad2C[0xD24 - 0x2C];
    f32 unkD24;
    f32 unkD28;
} PhaseView;

typedef struct {
    s8 u, v, w, h;
} PicRect;

typedef struct {
    PicRect r[12];
} PicRects;

typedef struct {
    f32 m[16];
} Pose16;

/* One of the room's switches: a moving part of the room (a door that swings or slides, a part that rises), 0x60
   bytes, 16 in the room's work area (rooms_route_cursor.c). The same records as DoorSlotEntry (actor_step.h). */
typedef struct {
    u8 unk0;
    u8 part;            /* 0x01: the model part its curve moves (D_006ED780) */
    u8 unk2;
    u8 state;           /* 0x03: 1 set going, 2 done */
    u8 runStep;         /* 0x04: 0 still, 1 starting, 2 running (Switch_RunMotion) */
    u8 unk5;
    u8 model;           /* 0x06: its room model */
    u8 anim;            /* 0x07: its program (D_006ED840 entry) */
    u8 step;            /* 0x08: in the program */
    u8 curve;           /* 0x09: the curve it plays (D_006ED8D0 keys, D_006EDD70 sounds) */
    u8 moveKind;        /* 0x0A: 0 turn, 1 slide sideways, 2 lift, 3 slide forwards */
    u8 unkB;            /* 0x0B */
    s16 frame;          /* 0x0C */
    s16 key;            /* 0x0E: in D_006ED8D0[unk9] */
    s16 ev;             /* 0x10: in D_006EDD70[unk9] (-1 done) */
    u8 unk12[0x20 - 0x12];
    Mat44 mtx;          /* 0x20 */
} RoomSwitch;

typedef struct {
    f32 v[3];
} RouteSpot;

typedef struct {
    u8 pad0[0xCBC];
    Vec3 unkCA4;        /* 0xCBC: the position to restore */
    Vec3 unkCB0;        /* 0xCC8: the way to it */
    u8 padCD4[2];
    s16 unkCBE;         /* 0xCD6: the heading to restore */
    s16 unkCC0;         /* 0xCD8: the turn to it */
    u8 unkCC2[4];       /* 0xCDA: the saved action, its step and sub-steps */
    u8 padCDE[4];
    u8 unkCCA;          /* 0xCE2: which of two ranges it is in */
} SavedPlace;

typedef struct SceneRec {
    u8 pad0[0x28 - 0x0];
    struct SceneRec *next;  /* 0x28 */
    u8 pad2C[0x30 - 0x2C];
    u8 type;                /* 0x30 */
    u8 pad31[0x40 - 0x31];
    s32 category;           /* 0x40 */
    u8 pad44[0x4C - 0x44];
    Vec3 pos;               /* 0x4C */
    s32 yaw;                /* 0x58 */
    u8 pad5C[0x6C - 0x5C];
    u32 kind;               /* 0x6C */
    u32 timer;              /* 0x70 */
    u8 pad74[0x78 - 0x74];
    s32 pose;               /* 0x78 */
    u8 pad7C[0x86 - 0x7C];
    u16 flag;               /* 0x86 */
} SceneRec;

typedef struct {
    u8 pad0[0x8000];
    u8 resident[4];         /* 0x8000: the scene's resident data starts here (curve key offsets count from it) */
    u8 *slotByModel;        /* 0x8004 */
} SceneWork;

typedef struct {
    u8 v;
    u8 pad[0x60 - 1];
} SetSlotByte;

typedef struct {
    u8 heavy;           /* 0x00: (1) a weapon with its own walk */
    u8 unk1[0x43];
} WeaponMot;

#endif
#else
/* BOTH GAMES | include > game_types.h */
#ifndef GAME_TYPES_H
#define GAME_TYPES_H

#include "common.h"
#include "coll_grid.h"

typedef struct {
    u32 flags;
    u8 unk4;
    u8 cls;         /* 0x5: the weapon's class (Item_SelectUseAction picks the action by it) */
    u8 unk6[62];
} ActionWeaponRow;

typedef struct {
    u8 unk0[0xC];
    u16 nparts;         /* 0xC */
    u8 unkE[4];
    s16 unk12;          /* 0x12 */
} EffectDef;

typedef struct EffectPartTable {
    s16 ids[16];
    void *parts[16];
} EffectPartTable;

typedef struct HitEnemy {
    s8 active;              /* 0x000 */
    s8 visible;             /* 0x001 */
    u8 type;                /* 0x002 */
    u8 pad3;
    u8 unk4;                /* 0x004: 6 and 9 are the two kinds with their own reaction */
    u8 pad5[3];
    u8 act[4];              /* 0x008: action, its step and sub-steps */
    u8 pad0C[0x38 - 0xC];
    f32 pos[3];             /* 0x038 */
    u8 pad44[0x92 - 0x44];
    s16 yaw;                /* 0x092 */
    u8 pad94[0x115 - 0x94];
    u8 flags115;            /* 0x115 */
    u8 pad116[0x11C - 0x116];
    void *held;             /* 0x11C: the object it is holding or held by */
    u8 pad120[0x138 - 0x120];
    s32 unk138;             /* 0x138 */
    u8 pad13C[4];
    u8 unk140;              /* 0x140: how it was hit: 1 or 2 count as a hard hit */
    u8 handler;             /* 0x141: its entry in gHitEffects */
    u8 pad142;
    u8 unk143;              /* 0x143: bit 4 raises the alarm */
#ifdef VERSION_F2
    u8 pad144[0x540 - 0x144];
    s16 hp;                 /* 0x540 */
    u8 pad542[0xB36 - 0x542];
    u8 unkB1E;              /* 0xB36: 1 hit by the held object, 6 hit */
    u8 behind;              /* 0xB37: the held object is behind it */
    u8 padB38[0xB3C - 0xB38];
    struct HitEnemy *unkB24;    /* 0xB3C: the one that hit it */
    u8 padB40[0xBB0 - 0xB40];
    u8 set;                 /* 0xBB0: its entry in gEnemySets */
    u8 padBB1[2];
    u8 unkB9B;              /* 0xBB3 */
    u8 padBB4[2];
    u8 unkB9E;              /* 0xBB6 */
    u8 padBB7[0xBBB - 0xBB7];
    u8 unkBA3;              /* 0xBBB */
    u8 padBBC[0xBFC - 0xBBC];
    u8 lastAct[2];          /* 0xBFC: action and step before this update */
    u8 padBFE[0xD05 - 0xBFE];
    u8 unkCEF;              /* 0xD05 */
    u8 padD06[0xD34 - 0xD06];
    u8 slots[0x10];         /* 0xD34 */
#else
    u8 pad144[0x544 - 0x144];
    s16 hp;                 /* 0x544 */
    u8 pad546[0xB1E - 0x546];
    u8 unkB1E;              /* 0xB1E: 1 hit by the held object, 6 hit */
    u8 behind;              /* 0xB1F: the held object is behind it */
    u8 padB20[0xB24 - 0xB20];
    struct HitEnemy *unkB24;    /* 0xB24: the one that hit it */
    u8 padB28[0xB98 - 0xB28];
    u8 set;                 /* 0xB98: its entry in gEnemySets */
    u8 padB99[2];
    u8 unkB9B;              /* 0xB9B */
    u8 padB9C[2];
    u8 unkB9E;              /* 0xB9E */
    u8 padB9F[0xBA3 - 0xB9F];
    u8 unkBA3;              /* 0xBA3 */
    u8 padBA4[0xBE8 - 0xBA4];
    u8 lastAct[2];          /* 0xBE8: action and step before this update */
    u8 padBEA[0xCEF - 0xBEA];
    u8 unkCEF;              /* 0xCEF */
    u8 padCF0[0xD1C - 0xCF0];
    u8 slots[0x10];         /* 0xD1C */
#endif
} HitEnemy;

typedef struct {
    u8 pad0[4];
    u8 flags;               /* 0x004: bit 7 makes the piece follow its own angles instead of the camera */
    u8 pad5[0x10 - 5];
    s16 frame;              /* 0x010: the frame of the program's tracks */
    u8 pad12[0x44 - 0x12];
    f32 pos[3];             /* 0x044 */
    u8 pad50[0x80 - 0x50];
    f32 camOffset[3];       /* 0x080 */
    u8 pad8C[0x94 - 0x8C];
    s16 spin;               /* 0x094 */
    u8 pad96[0x1F0 - 0x96];
    f32 *matrix;            /* 0x1F0: the matrix its offset is rotated by (0: none) */
    u8 **tracks;            /* 0x1F4: its track data (a pointer to the data's base at 0x1C) */
    u8 pad1F8[0x206 - 0x1F8];
    u16 trackGroup;         /* 0x206 */
    f32 color[3];           /* 0x208 */
} JointProgram;

typedef struct {
    s32 first;
    s32 n;
} LightGroup;

typedef struct {
    s16 a;
    s16 b;
    s32 c;
} LightPart;

typedef struct {
    f32 m[16];
} Mat4;

typedef struct {
    u8 unk0[0x1E4];
    f32 frame0;         /* 0x1E4: the first layer's frame */
    f32 len0;           /* 0x1E8: the first layer's length */
    u8 unk1EC[0x1F1 - 0x1EC];
    s8 flags0;          /* 0x1F1 */
    u8 unk1F2[0x364 - 0x1F2];
    f32 frame;          /* 0x364: the extra layer's frame */
    f32 len;            /* 0x368: its length */
    u8 unk36C[0x4FC - 0x36C];
    f32 root[3];        /* 0x4FC */
} MotLayers;

typedef struct {
    f32 v[3];
} MoveVec;

typedef struct {
    s8 state;           /* 0x0 */
    u8 unk1[7];
    s16 timer;          /* 0x8 */
    u8 unkA[2];
    s16 wait;           /* 0xC */
} NpcCycle;

typedef struct {
    s16 id[16];         /* 0x114 */
    void *part[16];     /* 0x134 */
} PartList;

typedef struct PhaseView {
    u8 pad0[0x28];
    struct PhaseView *unk28;
    u8 pad2C[0xD24 - 0x2C];
    f32 unkD24;
    f32 unkD28;
} PhaseView;

typedef struct {
    s8 u, v, w, h;
} PicRect;

typedef struct {
    PicRect r[12];
} PicRects;

typedef struct {
    f32 m[16];
} Pose16;

/* One of the room's switches: a moving part of the room (a door that swings or slides, a part that rises), 0x60
   bytes, 16 in the room's work area (rooms_route_cursor.c). The same records as DoorSlotEntry (actor_step.h). */
typedef struct {
    u8 unk0;
    u8 part;            /* 0x01: the model part its curve moves (D_006ED780) */
    u8 unk2;
    u8 state;           /* 0x03: 1 set going, 2 done */
    u8 runStep;         /* 0x04: 0 still, 1 starting, 2 running (Switch_RunAnimation) */
    u8 unk5;
    u8 model;           /* 0x06: its room model */
    u8 anim;            /* 0x07: its program (D_006ED840 entry) */
    u8 step;            /* 0x08: in the program */
    u8 curve;           /* 0x09: the curve it plays (D_006ED8D0 keys, D_006EDD70 sounds) */
    u8 moveKind;        /* 0x0A: 0 turn, 1 slide sideways, 2 lift, 3 slide forwards */
    u8 unkB;            /* 0x0B */
    s16 frame;          /* 0x0C */
    s16 key;            /* 0x0E: in D_006ED8D0[unk9] */
    s16 ev;             /* 0x10: in D_006EDD70[unk9] (-1 done) */
    u8 unk12[0x20 - 0x12];
    Mat44 mtx;          /* 0x20 */
} RoomSwitch;

typedef struct {
    f32 v[3];
} RouteSpot;

typedef struct {
    u8 pad0[0xCBC];
    Vec3 unkCA4;        /* 0xCBC: the position to restore */
    Vec3 unkCB0;        /* 0xCC8: the way to it */
    u8 padCD4[2];
    s16 unkCBE;         /* 0xCD6: the heading to restore */
    s16 unkCC0;         /* 0xCD8: the turn to it */
    u8 unkCC2[4];       /* 0xCDA: the saved action, its step and sub-steps */
    u8 padCDE[4];
    u8 unkCCA;          /* 0xCE2: which of two ranges it is in */
} SavedPlace;

typedef struct SceneRec {
    u8 pad0[0x28 - 0x0];
    struct SceneRec *next;  /* 0x28 */
    u8 pad2C[0x30 - 0x2C];
    u8 type;                /* 0x30 */
    u8 pad31[0x40 - 0x31];
    s32 category;           /* 0x40 */
    u8 pad44[0x4C - 0x44];
    Vec3 pos;               /* 0x4C */
    s32 yaw;                /* 0x58 */
    u8 pad5C[0x6C - 0x5C];
    u32 kind;               /* 0x6C */
    u32 timer;              /* 0x70 */
    u8 pad74[0x78 - 0x74];
    s32 pose;               /* 0x78 */
    u8 pad7C[0x86 - 0x7C];
    u16 flag;               /* 0x86 */
} SceneRec;

typedef struct {
    u8 pad0[0x8000];
    u8 resident[4];         /* 0x8000: the scene's resident data starts here (curve key offsets count from it) */
    u8 *slotByModel;        /* 0x8004 */
} SceneWork;

typedef struct {
    u8 v;
    u8 pad[0x60 - 1];
} SetSlotByte;

typedef struct {
    u8 heavy;           /* 0x00: (1) a weapon with its own walk */
    u8 unk1[0x43];
} WeaponMot;

#endif
#endif
