#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > row_views_f2.h */
#ifndef ROW_VIEWS_F2_H
#define ROW_VIEWS_F2_H

/* One value of a row of a table that File 2's code reads by its own address: an enemy set (0x60 bytes), a player
   (0x1100 bytes), a room camera (0x198 bytes). And small parts of other data that several files read. */

#include "common.h"

typedef struct {
    u8 v;
    u8 unk1[0x5F];
} EnemyRowByte;

typedef struct {
    s16 v;
    u8 unk2[0x5E];
} EnemyRowShort;

/* Four angles, as they are copied together. */
typedef struct {
    s16 v[4];
} ShortVec4;

/* Four numbers, as they are copied together. */
typedef struct {
    f32 v[4];
} Row4;

/* A bone, as far as its place. */
typedef struct {
    u8 unk0[0x30];
    Vec3 pos;           /* 0x30 */
} BonePlace;

/* A weapon, as far as its flags. */
typedef struct {
    u32 flags;          /* 0x00 */
    u8 unk4[0x40];
} WeaponFlags;

/* A model, as far as its head. */
typedef struct {
    u8 unk0[0x874];
    BonePlace *head;    /* 0x874 */
} ModelHead;

/* A short of an item slot's row (0x3C bytes). */
typedef struct {
    u16 v;
    u8 unk2[0x3A];
} ItemRowShort;

/* A byte of a player's row (0x1100 bytes). */
typedef struct {
    u8 v;
    u8 unk1[0x10FF];
} PlayerByte;

/* The place of a player, read by its own address. */
typedef struct {
    Vec3 v;
    u8 unkC[0x10F4];
} PlayerPlace;

/* Three sizes, by kind of body. */
typedef struct {
    f32 v[3];
} ThreeSizes;

/* A light, as far as its colour. */
typedef struct {
    u8 unk0[4];
    f32 r;              /* 0x04 */
    f32 g;              /* 0x08 */
    f32 b;              /* 0x0C */
} LightColour;

typedef struct {
    f32 x;              /* 0x00 */
    f32 y;              /* 0x04 */
    f32 z;              /* 0x08 */
    f32 w;              /* 0x0C */
} FourFloats;

typedef struct {
    u8 unk0[0x828];
    BonePlace *parts[1];
} ModelPartsLast;

/* A word of a player (0x1100 bytes). */
typedef struct {
    u32 v;
    u8 unk4[0x10FC];
} PlayerWord;

/* A byte of a room camera (0x198 bytes). */
typedef struct {
    u8 v;
    u8 unk1[0x197];
} CameraByte;

/* What a camera job keeps after its arguments. */
typedef struct {
    s32 args[6];
    u16 left;
} CameraWaitWork;

typedef struct {
    u8 unk0[0x824];
    BonePlace *parts[1];
} ModelPartsNext;

typedef struct {
    u8 kind;
    u8 unk1[0x43];
} WeaponRowKind;

typedef struct {
    u8 v;
    u8 unk1[0x5F];
} DoorByte;

/* The matrices of the room's models. */
typedef struct {
    u8 unk0[0xB20];
    Mat44 at[64];
} RoomModelMats;

/* A bank of flags: one a player when offline. */
typedef struct {
    u32 flags[16];
} FlagBank;

/* A key: how high at which frame. */
typedef struct {
    f32 y;
    s32 frame;
} SwayKey;

/* A task that moves a model of the room by keys. */
typedef struct {
    u8 unk0[4];
    u8 unk4;
    u8 unk5;
    u8 slot;            /* 0x06 */
    u8 unk7;
    u8 act[4];          /* 0x08 */
    s16 timer0;         /* 0x0C */
    s16 timer1;         /* 0x0E */
    u8 unk10[0x20];
    Mat44 mtx;          /* 0x30 */
} SwayTask;

/* A model, as far as its bones. */
typedef struct {
    u8 unk0[0x820];
    Mat44 *bones[1];
} BonesOfModel;

/* An effect, as far as its size and the matrix it follows. */
typedef struct {
    u8 unk0[0xB4];
    f32 x;              /* 0xB4 */
    f32 y;              /* 0xB8 */
    f32 z;              /* 0xBC */
    u8 unkC0[0x130];
    void *mtx;          /* 0x1F0 */
} EffectSize;

/* The state of a room's doors, one bit each. */
typedef struct {
    u16 broken;         /* 0x00 */
    u16 burning;        /* 0x02 */
    u8 unk4[2];
    u16 done;           /* 0x06 */
    u8 unk8[4];
} DoorBits;

/* A character, as far as how far the blend into its second motion is. */
typedef struct {
    u8 unk0[0x204];
    f32 blend;          /* 0x204 */
    f32 full;           /* 0x208 */
} TrackBlend;

/* An enemy of type 41, as far as its kind and its counters. */
typedef struct {
    u8 unk0[0xBBC];
    u8 unkBBC;
    u8 unkBBD[0xD60 - 0xBBD];
    s16 unkD60;
    s16 unkD62;
    s16 unkD64;
    s16 unkD66;
} Enemy41Counters;

/* The room's models, as far as whether they are drawn: 0x80 hides one. */
typedef struct {
    u8 unk0[0x8A0];
    u8 shown[64];
} RoomModelsShown;

/* One layer of motion. */
typedef struct {
    f32 frame;          /* 0x00 */
    f32 unk4;
    f32 unk8;           /* 0x08 */
    u8 unkC[4];
    s32 unk10;
    f32 weight;         /* 0x14 */
    s16 unk18;
    u8 unk1A;
    u8 unk1B;           /* 0x1B */
    u8 unk1C[4];
} MotionTrackF2;

/* A character, as far as its motion layers. */
typedef struct {
    u8 unk0[0x1E4];
    MotionTrackF2 track[8];     /* 0x200 */
    u8 unk2E4[0x4E4 - 0x2E4];
    Vec3 rootMove;      /* 0x500 */
    u8 unk4F0[0xC];
    Vec3 keptMove;      /* 0x518 */
    u8 unk508[0x522 - 0x508];
    u8 layers;          /* 0x53E */
    u8 unk523[0xBE0 - 0x523];
    s16 pitch;          /* 0xBFC */
} TrackedCharF2;

/* A character, as far as how far its second motion is. */
typedef struct {
    u8 unk0[0x204];
    f32 at;             /* 0x204 */
    u8 unk208[4];
    f32 end;            /* 0x20C */
} SecondMotion;

/* A place where one comes back to the room. */
typedef struct {
    u8 kind;            /* 0x00 */
    u8 variant;         /* 0x01 */
    u16 yaw;            /* 0x02 */
    s32 pos[3];         /* 0x04 */
} RespawnSpot;

#endif
#else
/* FILE 2 ONLY | include > row_views_f2.h */
#ifndef ROW_VIEWS_F2_H
#define ROW_VIEWS_F2_H

/* One value of a row of a table that File 2's code reads by its own address: an enemy set (0x60 bytes), a player
   (0x1100 bytes), a room camera (0x198 bytes). And small parts of other data that several files read. */

#include "common.h"

typedef struct {
    u8 v;
    u8 unk1[0x5F];
} EnemyRowByte;

typedef struct {
    s16 v;
    u8 unk2[0x5E];
} EnemyRowShort;

/* Four angles, as they are copied together. */
typedef struct {
    s16 v[4];
} ShortVec4;

/* A bone, as far as its place. */
typedef struct {
    u8 unk0[0x30];
    Vec3 pos;           /* 0x30 */
} BonePlace;

/* A weapon, as far as its flags. */
typedef struct {
    u32 flags;          /* 0x00 */
    u8 unk4[0x40];
} WeaponFlags;

/* A model, as far as its head. */
typedef struct {
    u8 unk0[0x874];
    BonePlace *head;    /* 0x874 */
} ModelHead;

/* A short of an item slot's row (0x3C bytes). */
typedef struct {
    u16 v;
    u8 unk2[0x3A];
} ItemRowShort;

/* A byte of a player's row (0x1100 bytes). */
typedef struct {
    u8 v;
    u8 unk1[0x10FF];
} PlayerByte;

/* The place of a player, read by its own address. */
typedef struct {
    Vec3 v;
    u8 unkC[0x10F4];
} PlayerPlace;

/* Three sizes, by kind of body. */
typedef struct {
    f32 v[3];
} ThreeSizes;

/* A light, as far as its colour. */
typedef struct {
    u8 unk0[4];
    f32 r;              /* 0x04 */
    f32 g;              /* 0x08 */
    f32 b;              /* 0x0C */
} LightColour;

typedef struct {
    f32 x;              /* 0x00 */
    f32 y;              /* 0x04 */
    f32 z;              /* 0x08 */
    f32 w;              /* 0x0C */
} FourFloats;

typedef struct {
    u8 unk0[0x828];
    BonePlace *parts[1];
} ModelPartsLast;

/* A word of a player (0x1100 bytes). */
typedef struct {
    u32 v;
    u8 unk4[0x10FC];
} PlayerWord;

/* A byte of a room camera (0x198 bytes). */
typedef struct {
    u8 v;
    u8 unk1[0x197];
} CameraByte;

/* What a camera job keeps after its arguments. */
typedef struct {
    s32 args[6];
    u16 left;
} CameraWaitWork;

typedef struct {
    u8 unk0[0x824];
    BonePlace *parts[1];
} ModelPartsNext;

typedef struct {
    u8 kind;
    u8 unk1[0x43];
} WeaponRowKind;

typedef struct {
    u8 v;
    u8 unk1[0x5F];
} DoorByte;

/* The matrices of the room's models. */
typedef struct {
    u8 unk0[0xB20];
    Mat44 at[64];
} RoomModelMats;

/* A bank of flags: one a player when offline. */
typedef struct {
    u32 flags[16];
} FlagBank;

/* A key: how high at which frame. */
typedef struct {
    f32 y;
    s32 frame;
} SwayKey;

/* A task that moves a model of the room by keys. */
typedef struct {
    u8 unk0[4];
    u8 unk4;
    u8 unk5;
    u8 slot;            /* 0x06 */
    u8 unk7;
    u8 act[4];          /* 0x08 */
    s16 timer0;         /* 0x0C */
    s16 timer1;         /* 0x0E */
    u8 unk10[0x20];
    Mat44 mtx;          /* 0x30 */
} SwayTask;

/* A model, as far as its bones. */
typedef struct {
    u8 unk0[0x820];
    Mat44 *bones[1];
} BonesOfModel;

/* An effect, as far as its size and the matrix it follows. */
typedef struct {
    u8 unk0[0xB4];
    f32 x;              /* 0xB4 */
    f32 y;              /* 0xB8 */
    f32 z;              /* 0xBC */
    u8 unkC0[0x130];
    void *mtx;          /* 0x1F0 */
} EffectSize;

/* The state of a room's doors, one bit each. */
typedef struct {
    u16 broken;         /* 0x00 */
    u16 burning;        /* 0x02 */
    u8 unk4[2];
    u16 done;           /* 0x06 */
    u8 unk8[4];
} DoorBits;

/* A character, as far as how far the blend into its second motion is. */
typedef struct {
    u8 unk0[0x204];
    f32 blend;          /* 0x204 */
    f32 full;           /* 0x208 */
} TrackBlend;

/* An enemy of type 41, as far as its kind and its counters. */
typedef struct {
    u8 unk0[0xBBC];
    u8 unkBBC;
    u8 unkBBD[0xD60 - 0xBBD];
    s16 unkD60;
    s16 unkD62;
    s16 unkD64;
    s16 unkD66;
} Enemy41Counters;

/* The room's models, as far as whether they are drawn: 0x80 hides one. */
typedef struct {
    u8 unk0[0x8A0];
    u8 shown[64];
} RoomModelsShown;

/* One layer of motion. */
typedef struct {
    f32 frame;          /* 0x00 */
    f32 unk4;
    f32 unk8;           /* 0x08 */
    u8 unkC[4];
    s32 unk10;
    f32 weight;         /* 0x14 */
    s16 unk18;
    u8 unk1A;
    u8 unk1B;           /* 0x1B */
    u8 unk1C[4];
} MotionTrackF2;

/* A character, as far as its motion layers. */
typedef struct {
    u8 unk0[0x1E4];
    MotionTrackF2 track[8];     /* 0x200 */
    u8 unk2E4[0x4E4 - 0x2E4];
    Vec3 rootMove;      /* 0x500 */
    u8 unk4F0[0xC];
    Vec3 keptMove;      /* 0x518 */
    u8 unk508[0x522 - 0x508];
    u8 layers;          /* 0x53E */
    u8 unk523[0xBE0 - 0x523];
    s16 pitch;          /* 0xBFC */
} TrackedCharF2;

/* A character, as far as how far its second motion is. */
typedef struct {
    u8 unk0[0x204];
    f32 at;             /* 0x204 */
    u8 unk208[4];
    f32 end;            /* 0x20C */
} SecondMotion;

/* A place where one comes back to the room. */
typedef struct {
    u8 kind;            /* 0x00 */
    u8 variant;         /* 0x01 */
    u16 yaw;            /* 0x02 */
    s32 pos[3];         /* 0x04 */
} RespawnSpot;

#endif
#endif
