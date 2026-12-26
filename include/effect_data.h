/* BOTH GAMES | include > effect_data.h */
#ifndef EFFECT_DATA_H
#define EFFECT_DATA_H

#include "common.h"
#include "model.h"

/* The room's effects model (ef%02d, textures 0x2000) and its effect table (efdata%02d.bin). */
typedef struct {
    u8 unk0[0x18];
    Slot1468 *model;    /* 0x18 */
    u8 *unk1C;          /* 0x1C: -> unk460 */
    s32 unk20;
    s32 unk24;
    u8 unk28[0x60 - 0x28];
    u8 data[0x400];     /* 0x60 */
    u8 unk460[4];
} EffectData;

extern EffectData D_00363950;

#endif
