#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > item.h */
#ifndef ITEM_H
#define ITEM_H

#include "common.h"

/* The room's items (0x100 of them, gRoomItems). */
typedef struct {
    s8 active;          /* 0x00 */
    s8 room;            /* 0x01 */
    u8 index;           /* 0x02: its slot */
    s8 inRoom;            /* 0x03 */
    u16 place;          /* 0x04 */
    u16 itemId;           /* 0x06: the item id */
    union {
        f32 pos[3];         /* 0x08 */
        Vec3 posVec;
    };
    u16 unk14;          /* 0x14 */
    u16 unk16;          /* 0x16 */
    s32 flags;          /* 0x18 */
    void *obj;          /* 0x1C: its thing in the room (flag 0x20000) */
    s32 proxy;          /* 0x20 */
    s16 count;          /* 0x24: count */
    s16 unk26;          /* 0x26 */
    u16 owner;          /* 0x28: (character + 1); the code loads it with lhu */
    u8 reservedBy;           /* 0x2A: reserved by (player + 1), being picked up */
    u8 type;            /* 0x2B: gItemInfo's entry (0xFF: none) */
    u8 unk2C;           /* 0x2C */
    u8 unk2D;           /* 0x2D */
    u16 unk2E;          /* 0x2E */
    f32 unk30[3];       /* 0x30 */
} ItemSlot;

/* A position the map shows for an item: its class, slot, room and x, z. */
typedef struct {
    s8 kind;
    s8 slot;
    s16 room;
    s16 x;
    s16 z;
} ItemPosition;

/* Per item type (0x18 bytes, gItemInfo). */
typedef struct {
    u32 flags;          /* 0x00 */
    s16 combo;          /* 0x04: its first combination (gItemCombos, s16s) */
    s16 combos;         /* 0x06: how many */
    s16 max;            /* 0x08: a full stack */
    union {
        u8 unkA[2];     /* 0x0A: effect bits in the first byte */
        s16 becomes;    /* 0x0A: the item it turns into when used (flag 0x80000) */
    };
    s8 unkC;           /* 0x0C: (D_006EF3A0's column) */
    s8 unkD;            /* 0x0D: (D_007175A0's entry) */
    s8 weapon;          /* 0x0E: the weapon sound bank (-1: none) */
    s8 unkF;            /* 0x0F */
    s8 loadKind;                     /* 0x10: 2, 6: a weapon that takes ammunition */
    u8 unk11[1];
    u16 id;             /* 0x12 */
    s8 unk14;           /* 0x14: its kind (D_006D5C30: the thing's update) */
    u8 unk15[3];
} ItemInfo;


/* An item's thing in the room (__cnet_SendSet_ChatBinaryTU's; 0x250 bytes from the pool D_00386950). */
typedef struct ItemObj {
    s8 active;          /* 0x000 */
    u8 modelLoaded;            /* 0x001: its model is loaded */
    u8 unk2;            /* 0x002: (8: an item) */
    u8 unk3;
    u8 unk4;            /* 0x004 */
    u8 unk5;
    u8 slot;            /* 0x006: its place in the pool */
    u8 unk7;
    u8 glint;           /* 0x008: 0 waiting, 1 shining (ItemActor_UpdateGlint) */
    /* 0x009: 0 start, 1 playing (Item_StepWeaponParts) */
    u8 anim;
    u8 unkA[2];
    s16 unkC;                        /* 0xC / 0xC */
    s16 unkE;           /* 0x00E */
    s16 frame;          /* 0x010: of its animation */
    s16 unk12;          /* 0x012: the glint's wait (low 12 bits) */
    void *update;       /* 0x014: by the item's kind (D_006D5C30) */
    void *draw;         /* 0x018 */
    struct ItemObj *prev;   /* 0x01C */
    struct ItemObj *next;   /* 0x020 */
    s32 *animTbl;       /* 0x024: per bone, an offset into animData (0: none) */
    u8 *animData;       /* 0x028: per bone, 6 channels of {offset, count} */
    u8 unk2C[4];
    u8 partOn[6];       /* 0x030 */
    u16 id;             /* 0x036 */
    s8 done[6];         /* 0x038: per bone, its finished channels (0x3F all) */
    u8 unk3E[2];
    Mat44 parts[6];     /* 0x040: its bones (from the room's object model) */
    f32 mat[16];        /* 0x1C0 */
    f32 pos[3];         /* 0x200 */
    u8 unk20C[0x218 - 0x20C];
    f32 unk218;         /* 0x218 */
    s16 rot[3];         /* 0x21C */
    u8 unk222[0x22C - 0x222];
    f32 scale[3];       /* 0x22C */
    s16 unk238;         /* 0x238 */
    u8 unk23A[2];
    s32 flags;          /* 0x23C */
    u8 index;           /* 0x240 */
    u8 unk241[1];       /* 0x241 */
    s16 model;          /* 0x242 */
    u8 unk244[0x250 - 0x244];
} ItemObj;

extern ItemSlot gRoomItems[0x100];
extern ItemInfo gItemInfo[];

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > item.h */
#ifndef ITEM_H
#define ITEM_H

#include "common.h"

/* The room's items (0x100 of them, gRoomItems). */
typedef struct {
    s8 active;          /* 0x00 */
    s8 room;            /* 0x01 */
    u8 index;           /* 0x02: its slot */
    s8 inRoom;            /* 0x03 */
    u16 place;          /* 0x04 */
    u16 itemId;           /* 0x06: the item id */
    union {
        f32 pos[3];         /* 0x08 */
        Vec3 posVec;
    };
    u16 unk14;          /* 0x14 */
    u16 unk16;          /* 0x16 */
    s32 flags;          /* 0x18 */
    void *obj;          /* 0x1C: its thing in the room (flag 0x20000) */
    s32 proxy;          /* 0x20 */
    s16 count;          /* 0x24: count */
    s16 unk26;          /* 0x26 */
    u16 owner;          /* 0x28: (character + 1); the code loads it with lhu */
    u8 reservedBy;           /* 0x2A: reserved by (player + 1), being picked up */
    u8 type;            /* 0x2B: gItemInfo's entry (0xFF: none) */
    u8 unk2C;           /* 0x2C */
    u8 unk2D;           /* 0x2D */
    u16 unk2E;          /* 0x2E */
    f32 unk30[3];       /* 0x30 */
} ItemSlot;

/* A position the map shows for an item: its class, slot, room and x, z. */
typedef struct {
    s8 kind;
    s8 slot;
    s16 room;
    s16 x;
    s16 z;
} ItemPosition;

/* Per item type (0x18 bytes, gItemInfo). */
typedef struct {
    u32 flags;          /* 0x00 */
    s16 combo;          /* 0x04: its first combination (gItemCombos, s16s) */
    s16 combos;         /* 0x06: how many */
    s16 max;            /* 0x08: a full stack */
    union {
        u8 unkA[2];     /* 0x0A: effect bits in the first byte */
        s16 becomes;    /* 0x0A: the item it turns into when used (flag 0x80000) */
    };
    s8 unkC;           /* 0x0C: (D_006EF3A0's column) */
    s8 unkD;            /* 0x0D: (D_007175A0's entry) */
    s8 weapon;          /* 0x0E: the weapon sound bank (-1: none) */
    s8 unkF;            /* 0x0F */
    s8 loadKind;                     /* 0x10: 2, 6: a weapon that takes ammunition */
    u8 unk11[1];
    u16 id;             /* 0x12 */
    s8 unk14;           /* 0x14: its kind (D_006D5C30: the thing's update) */
    u8 unk15[3];
} ItemInfo;


/* An item's thing in the room (__cnet_SendSet_ChatBinaryTU's; 0x250 bytes from the pool D_00386950). */
typedef struct ItemObj {
    s8 active;          /* 0x000 */
    u8 modelLoaded;            /* 0x001: its model is loaded */
    u8 unk2;            /* 0x002: (8: an item) */
    u8 unk3;
    u8 unk4;            /* 0x004 */
    u8 unk5;
    u8 slot;            /* 0x006: its place in the pool */
    u8 unk7;
    u8 glint;           /* 0x008: 0 waiting, 1 shining (ItemObj_UpdateGlint) */
    /* 0x009: 0 start, 1 playing (Item_StepWeaponParts) */
    u8 anim;
    u8 unkA[2];
    s16 unkC;                        /* 0xC / 0xC */
    s16 unkE;           /* 0x00E */
    s16 frame;          /* 0x010: of its animation */
    s16 unk12;          /* 0x012: the glint's wait (low 12 bits) */
    void *update;       /* 0x014: by the item's kind (D_006D5C30) */
    void *draw;         /* 0x018 */
    struct ItemObj *prev;   /* 0x01C */
    struct ItemObj *next;   /* 0x020 */
    s32 *animTbl;       /* 0x024: per bone, an offset into animData (0: none) */
    u8 *animData;       /* 0x028: per bone, 6 channels of {offset, count} */
    u8 unk2C[4];
    u8 partOn[6];       /* 0x030 */
    u16 id;             /* 0x036 */
    s8 done[6];         /* 0x038: per bone, its finished channels (0x3F all) */
    u8 unk3E[2];
    Mat44 parts[6];     /* 0x040: its bones (from the room's object model) */
    f32 mat[16];        /* 0x1C0 */
    f32 pos[3];         /* 0x200 */
    u8 unk20C[0x218 - 0x20C];
    f32 unk218;         /* 0x218 */
    s16 rot[3];         /* 0x21C */
    u8 unk222[0x22C - 0x222];
    f32 scale[3];       /* 0x22C */
    s16 unk238;         /* 0x238 */
    u8 unk23A[2];
    s32 flags;          /* 0x23C */
    u8 index;           /* 0x240 */
    u8 unk241[1];       /* 0x241 */
    s16 model;          /* 0x242 */
    u8 unk244[0x250 - 0x244];
} ItemObj;

extern ItemSlot gRoomItems[0x100];
extern ItemInfo gItemInfo[];

#endif

#else
#ifndef ITEM_H
#define ITEM_H

#include "common.h"

/* The room's items (0x100 of them, gRoomItems). */
typedef struct {
    s8 active;          /* 0x00 */
    s8 room;            /* 0x01 */
    u8 index;           /* 0x02: its slot */
    s8 inRoom;            /* 0x03 */
    u16 place;          /* 0x04 */
    union { u16 itemId; u16 unk6; };           /* 0x06: the item id */
    union {
        f32 pos[3];     /* 0x08 */
        Vec3 posVec;
    };
    u16 unk14;          /* 0x14 */
    u16 unk16;          /* 0x16 */
    s32 flags;          /* 0x18 */
    void *obj;          /* 0x1C: its thing in the room (flag 0x20000) */
    s32 proxy;          /* 0x20 */
    s16 count;          /* 0x24: count */
    u8 unk26[2];
    u16 owner;          /* 0x28: (character + 1); the code loads it with lhu */
    u8 reservedBy;           /* 0x2A: reserved by (player + 1), being picked up */
    u8 type;            /* 0x2B: gItemInfo's entry (0xFF: none) */
    u8 unk2C;           /* 0x2C */
    u8 unk2D;           /* 0x2D */
    u16 unk2E;          /* 0x2E */
    f32 unk30[3];       /* 0x30 */
} ItemSlot;

/* A position the map shows for an item: its class, slot, room and x, z. */
typedef struct {
    s8 kind;
    s8 slot;
    s16 room;
    s16 x;
    s16 z;
} ItemPosition;

/* Per item type (0x18 bytes, gItemInfo). */
typedef struct {
    u32 flags;          /* 0x00 */
    s16 combo;          /* 0x04: its first combination (gItemCombos, s16s) */
    s16 combos;         /* 0x06: how many */
    s16 max;            /* 0x08: a full stack */
    union {
        u8 unkA[2];     /* 0x0A: effect bits in the first byte */
        s16 becomes;    /* 0x0A: the item it turns into when used (flag 0x80000) */
    };
    s8 unkC;           /* 0x0C: (D_006EF3A0's column) */
    s8 unkD;            /* 0x0D: (D_007175A0's entry) */
    s8 weapon;          /* 0x0E: the weapon sound bank (-1: none) */
    s8 unkF;            /* 0x0F */
    union { s8 loadKind; s8 unk_10; }; /* 0x10 / 0x10 */
    u8 unk11[1];
    u16 id;             /* 0x12 */
    s8 unk14;           /* 0x14: its kind (D_006D5C30: the thing's update) */
    u8 unk15[3];
} ItemInfo;


/* An item's thing in the room (__cnet_SendSet_ChatBinaryTU's; 0x250 bytes from the pool D_00386950). */
typedef struct ItemObj {
    s8 active;          /* 0x000 */
    u8 modelLoaded;            /* 0x001: its model is loaded */
    u8 unk2;            /* 0x002: (8: an item) */
    u8 unk3;
    u8 unk4;            /* 0x004 */
    u8 unk5;
    u8 slot;            /* 0x006: its place in the pool */
    u8 unk7;
    u8 glint;           /* 0x008: 0 waiting, 1 shining (ItemObj_UpdateGlint) */
    u8 anim;            /* 0x009: 0 start, 1 playing (tick_owned_weapon_instance_six_parts_six_wmd_channels_and_matrices_candidate) */
    u8 unkA[2];
    s16 unkC;                        /* 0xC / 0xC */
    s16 unkE;           /* 0x00E */
    s16 frame;          /* 0x010: of its animation */
    s16 unk12;          /* 0x012: the glint's wait (low 12 bits) */
    void *update;       /* 0x014: by the item's kind (D_006D5C30) */
    void *draw;         /* 0x018 */
    struct ItemObj *prev;   /* 0x01C */
    struct ItemObj *next;   /* 0x020 */
    s32 *animTbl;       /* 0x024: per bone, an offset into animData (0: none) */
    u8 *animData;       /* 0x028: per bone, 6 channels of {offset, count} */
    u8 unk2C[4];
    u8 partOn[6];       /* 0x030 */
    u16 id;             /* 0x036 */
    s8 done[6];         /* 0x038: per bone, its finished channels (0x3F all) */
    u8 unk3E[2];
    Mat44 parts[6];     /* 0x040: its bones (from the room's object model) */
    f32 mat[16];        /* 0x1C0 */
    f32 pos[3];         /* 0x200 */
    u8 unk20C[0x218 - 0x20C];
    f32 unk218;         /* 0x218 */
    s16 rot[3];         /* 0x21C */
    u8 unk222[0x22C - 0x222];
    f32 scale[3];       /* 0x22C */
    s16 unk238;         /* 0x238 */
    u8 unk23A[2];
    s32 flags;          /* 0x23C */
    u8 index;           /* 0x240 */
    u8 unk241[1];       /* 0x241 */
    s16 model;          /* 0x242 */
    u8 unk244[0x250 - 0x244];
} ItemObj;

extern ItemSlot gRoomItems[0x100];
extern ItemInfo gItemInfo[];

#endif

#endif
