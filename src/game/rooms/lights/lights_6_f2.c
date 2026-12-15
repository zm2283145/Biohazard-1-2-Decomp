// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 2 ONLY | game > rooms > lights > lights_6_f2.c */
#include "common.h"
#include "options.h"
#include "item.h"
#include "object.h"
#include "gamedecl.h"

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
    LightDef entries[32]; /* 0x004 */
    u32 lit;            /* 0x684: the entries made lights */
} RoomSet;
extern RoomSet D_003AD380[4];
extern s8 D_3134CE[];
extern void *D_00712320[32];
void *memcpy(void *d, const void *s, u32 n);
void RoomLightSet_LightOff(u8 i);
void *allocate_lighting_primary_record(void *def, u8 group, u8 kind);
s32 func_00680CA0(void *l);

/* Lights light i of the selected room light set again, when it has a range. */
void RoomLightSet_LightOn(u8 i) {
    RoomSet *s = &D_003AD380[D_3134CE[0]];
    LightDef l;

    if (D_3134CE[0] < 0 || s->unk0 == 0) {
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
    D_00712320[i] = allocate_lighting_primary_record(&l, 0, 1);
    s->lit |= 1 << i;
}

/* Puts out light i of the selected room light set. */
void RoomLightSet_LightOff(u8 i) {
    RoomSet *s = &D_003AD380[D_3134CE[0]];

    if (D_00712320[i] != NULL) {
        func_00680CA0(D_00712320[i]);
    }
    s->lit &= ~(1 << i);
}

/* Selects room light set n when it exists. */
void RoomLightSet_Select(u8 n) {
    if (n < 4 && D_003AD380[n].unk0 != 0) {
        D_3134CE[0] = n;
    }
}
