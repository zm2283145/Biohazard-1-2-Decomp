// cc: mwcps2-3.0b38-030307 -O4,s -str readonly
/* BOTH GAMES | game > rooms > lights > lights_3.c */
/* GAME.BIN: the room's four light sets (made lights by script ops), and the room objects' places
   on their grid: their things, areas, collision and pushing. */

#include "common.h"
#include "options.h"
#include "item.h"
#include "object.h"
#include "gamedecl.h"
#include "thing.h"
#include "roomslot.h"

/* A light as the records give it (scene_f2.c's RoomLight from 0x04). */
typedef struct {
    f32 color[4];       /* 0x00 */
    f32 unk10[4];       /* 0x10 */
    f32 pos[3];         /* 0x20 */
    f32 range;          /* 0x2C */
    f32 reach;          /* 0x30 */
} LightDef;

typedef struct {
    u16 unk0;           /* 0x000: (non-zero: present) */
    u16 n;              /* 0x002 */
#ifdef VERSION_F1 /* File 2's light sets have no header block: entries start at 0x004 */
    u8 unk4[0x34];      /* 0x004 */
    u8 unk38[0x38];     /* 0x038 */
#endif
    LightDef entries[32]; /* File 1 0x070, File 2 0x004 */
    u32 lit;            /* File 1 0x6F0, File 2 0x684: the entries made lights */
} RoomSet;              /* File 1 0x6F4, File 2 0x688 */

typedef struct {
    s32 unk0;
    s32 n;              /* 0x04 */
    u8 unk8[0x34];      /* 0x08 */
    u8 unk3C[0x38];     /* 0x3C */
    u8 entries[1][0x34]; /* 0x74 */
} RoomSetDef;

typedef struct {
    s32 version;        /* 0x0: 4 */
    s32 n;              /* 0x4 */
    s32 offs[1];        /* 0x8 */
} RoomSetFile;

extern RoomSet gRoomLightSets[4];
extern s32 D_0023BF58;
extern u8 D_0023BF60;
extern u8 D_0023BF64;
extern s8 D_003062BE[];
extern u8 D_00306290[];
extern u8 D_0030629C[];
extern u8 D_003062A4[];
extern u8 D_003062B0[];
extern s32 D_007122A0[32];
extern void *gRoomLights[32];   /* the lights made from the entries */
extern u8 D_007123A0[];
extern u8 D_007131A0[];

void *memset(void *p, s32 c, u32 n);
void *memcpy(void *d, const void *s, u32 n);
void RoomLightSet_LightOff(u8 i);
void *allocate_lighting_primary_record(void *def, u8 group, u8 kind);
s32 func_00680CA0(void *l);

/* Resets the tables that go with them.
   File 1 only. */
void RoomLightSet_Reset(void) {
    s32 i;

    D_003062BE[0] = -1;
    D_0023BF5C = 0;
    memset(gRoomLights, 0, 0x80);
    memset(D_007131A0, 0, 0xE00);
    D_0023BF64 = 0;
    memset(D_007123A0, 0, 0xE00);
    D_003062BD[0] = -1;
    D_0023BF60 = 0;
    memset(D_00306290, 0, 8);
    memset(D_0030629C, 0, 8);
    memset(D_003062B0, 0, 0xC);
    memset(D_003062A4, 0, 0xC);
    for (i = 31; i >= 0; i--) {
        D_007122A0[i] = 0;
    }
    D_0023BF58 = 0;
}

/* Copies the records in f (version 4 only).
   File 1 only. */
void RoomLightSet_Load(RoomSetFile *f) {
    s32 i;
    s32 j;
    s32 n;
    s32 *off;
    RoomSetDef *d;
    RoomSet *s;

    s = gRoomLightSets;
    memset(s, 0, sizeof(gRoomLightSets));
    n = f->n;
    off = f->offs;
    if (f->version == 4) {
        for (i = 0; i < n; i++, s++, off++) {
            d = (RoomSetDef *)((u8 *)f + *off);
            s->unk0 = d->unk0;
            s->n = d->n;
#ifdef VERSION_F1
            memcpy(s->unk4, d->unk8, 0x34);
            memcpy(s->unk38, d->unk3C, 0x38);
#endif
            for (j = 0; j < s->n; j++) {
                memcpy(&s->entries[j], d->entries[j], 0x34);
            }
        }
        RoomLightSet_Reset();
    }
}

/* Picks record n (when it's there).
   Both games. */
void RoomLightSet_Select(u8 n) {
    if (n < 4 && gRoomLightSets[n].unk0 != 0) {
        D_003062BE[0] = n;
    }
}

/* NOT USED BY FILE 2: its own is in game/rooms/lights/lights_6_f2.c. */
/* Makes entry i of the picked record a light (the second set, kind 1).
   File 1 only. */
void RoomLightSet_LightOn(u8 i) {
    RoomSet *s = &gRoomLightSets[D_003062BE[0]];
    LightDef l;

    if (D_003062BE[0] < 0 || s->unk0 == 0) {
        return;
    }
    if (s->entries[i].range <= 0.0f) {
        return;
    }
    RoomLightSet_LightOff(i);
    memcpy(l.color, s->entries[i].color, 0x10);
    memcpy(l.unk10, s->entries[i].unk10, 0x10);
    memcpy(l.pos, s->entries[i].pos, 0xC);
    l.range = s->entries[i].range;
    l.reach = s->entries[i].reach;
    gRoomLights[i] = allocate_lighting_primary_record(&l, 0, 1);
    s->lit |= 1 << i;
}

/* NOT USED BY FILE 2: its own is in game/rooms/lights/lights_6_f2.c. */
/* Takes entry i's light away again.
   File 1 only. */
void RoomLightSet_LightOff(u8 i) {
    RoomSet *s = &gRoomLightSets[D_003062BE[0]];

    if (gRoomLights[i] != NULL) {
        func_00680CA0(gRoomLights[i]);
    }
    s->lit &= ~(1 << i);
}
