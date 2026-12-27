/* BOTH GAMES | game > rooms > lights > lights_2.c */
/* Room lighting and fog. */

#include "common.h"
#include "gamedecl.h"
#include "scene.h"
#include "ver.h"
#include "options.h"
#include "thing.h"
#include "object.h"
#include "vu0.h"

typedef struct {
    s32 used;           /* 0x00 */
    f32 fogNear;        /* 0x04 */
    f32 fogFar;         /* 0x08 */
    u32 ambient;        /* 0x0C: 0xRRGGBB */
    u32 colorA;         /* 0x10 */
    u32 colorB;         /* 0x14 */
    u32 unk18;          /* 0x18: Scene.unk32C (low byte) and shadows (high half) */
    u16 rx;             /* 0x1C */
    u8 pad1E[2];
    u16 ry;             /* 0x20 */
    u8 pad22[2];
    u8 unk24[0x10];     /* 0x24 */
    u8 unk34[0x10];     /* 0x34 */
    u8 unk44[0x10];     /* 0x44 */
    s32 unk54;          /* 0x54 */
    s32 unk58;          /* 0x58 */
    s32 unk5C;          /* 0x5C */
} LightSet;             /* 0x60 */

typedef struct {
    s32 version;        /* 2 */
    s32 n;
    s32 offs[1];
} LightFile;

extern LightSet D_003ACD80[16];
extern Vec3 D_006EC0D8;         /* the light's direction before turning */

void *memset(void *p, s32 c, u32 n);
void *memcpy(void *d, const void *s, u32 n);
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);

extern u8 D_007131A0[];
extern s8 D_0023BF64;
extern void *D_007122A0[];
extern void *D_0023BF58;
void RoomLightSet_Select(u8 a);
void RoomLightSet_LightOn(u8 a);
void *allocate_lighting_primary_record(void *def, u8 group, u8 kind);
void *allocate_lighting_auxiliary_record(void *a, void *b);
typedef struct {
    s32 a;
    s32 b;
} LightPair;
extern LightPair D_0035FE60[32];
void select_top_two_eligible_lights(f32 *p, s32 group);

Vec3 D_006EC0D8 __attribute__((aligned(8))) = { 0.0f, 0.0f, -1.0f };

/* Makes light set n the room's (unless it already is).
   Both games. */
void RoomLight_SetCurrent(u8 n) {
    LightSet *l;
    f32 m[16];
    Vec3 dir = D_006EC0D8;

    l = &D_003ACD80[n];
    if (D_00305FA0.unk31D == n) {
        return;
    }
    if (n < 16 && l->used != 0) {
        D_00305FA0.fogNear = l->fogNear;
        D_00305FA0.fogFar = l->fogFar;
        D_00305FA0.ambient[0] = l->ambient >> 16;
        D_00305FA0.ambient[1] = l->ambient >> 8;
        D_00305FA0.ambient[2] = l->ambient;
        D_00305FA0.color1[0] = l->colorA >> 16;
        D_00305FA0.color1[1] = l->colorA >> 8;
        D_00305FA0.color1[2] = l->colorA;
        D_00305FA0.color1[3] = 0xFF;
        D_00305FA0.color2[0] = l->colorB >> 16;
        D_00305FA0.color2[1] = l->colorB >> 8;
        D_00305FA0.color2[2] = l->colorB;
        D_00305FA0.color2[3] = 0xFF;
        D_00305FA0.unk32C = (u8)l->unk18;
        D_00305FA0.shadows = l->unk18 >> 16;
        func_00340310(l->rx, l->ry, 0, m);
        flvecApplyMat33((f32 *)&D_00305FA0.unk320, &dir.x, m);
        memcpy(&D_00305FA0.b[0].w[1], l->unk24, 0x10);
        memcpy(&D_00305FA0.b[0].w[9], l->unk34, 0x10);
        memcpy(&D_00305FA0.b[0].w[5], l->unk44, 0x10);
        D_00305FA0.angB[0].x = l->unk54;
        D_00305FA0.angB[0].y = l->unk58;
        D_00305FA0.flags = l->unk5C;
    }
    D_00305FA0.unk31D = n;
}

/* Copies the room's light sets from f (version 2), takes the fog colour that follows them, and sets the first.
   Both games. */
void RoomLight_Load(LightFile *f) {
    s32 version;
    s32 i;
    s32 n;
    s32 *off;
    LightSet *l;
    u32 w;

    off = (s32 *)f;
    version = f->version;
    n = f->n;
    l = D_003ACD80;
    off += 2;
    memset(l, 0, sizeof(D_003ACD80));
    if (version == 2) {
        if (n == 0) {
            return;
        }
    } else {
        return;
    }
    for (i = 0; i < n; i++, off++, l++) {
        memcpy(l, (u8 *)f + *off, sizeof(LightSet));
    }
    memcpy(&w, (u8 *)off + n * sizeof(LightSet), 4);
    D_00305FA0.fogColor[2] = w;
    D_00305FA0.fogColor[0] = w >> 16;
    D_00305FA0.fogColor[1] = w >> 8;
    RoomLight_SetCurrent(0);
}

/* Claims the first free record of the 64 at D_007131A0; returns NULL when all are in use.
   Both games. */
u8 *func_00680880(void) {
    s32 i;
    u8 *e;
    u8 *r = NULL;

    if (D_0023BF64 >= 0x40) {
        return r;
    }
    for (i = 0; i < 64; i++) {
        e = &D_007131A0[i * 0x38];
        if (*e == 0) {
            r = e;
            *e = 1;
            D_0023BF64++;
            break;
        }
    }
    return r;
}

/* Switches on the room's default lights and allocates 32 lighting records and one auxiliary record.
   Both games. */
void instantiate_default_lighting_handles(void) {
    s32 i;

    RoomLightSet_Select(0);
    for (i = 0; i < 32; i++) {
        RoomLightSet_LightOn(i);
    }
    RoomLight_SetCurrent(0);
    for (i = 0; i < 32; i++) {
        D_007122A0[i] = allocate_lighting_primary_record(0, 0, 3);
    }
    D_0023BF58 = allocate_lighting_auxiliary_record(0, 0);
}

/* Clears the 32 start and end light records of the cutscene.
   Both games. */
void clear_thirty_two_cutscene_light_start_end_record_pairs(void) {
    s32 i;
    LightPair *p;

    for (i = 0; i < 32; i++) {
        p = &D_0035FE60[i];
        p->a = 0;
        p->b = 0;
    }
}

/* Looks up the floor class at a position and picks the two strongest lights there.
   Both games. */
void sample_position_sector(f32 *p) {
    u8 sub;

    query_floor_height_and_return_class_with_local_scratch_candidate(p, &sub, 0xFF);
    select_top_two_eligible_lights(p, sub);
}
