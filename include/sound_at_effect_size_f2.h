/* FILE 2 ONLY | include > sound_at_effect_size_f2.h */
#ifndef SOUND_AT_EFFECT_SIZE_F2_H
#define SOUND_AT_EFFECT_SIZE_F2_H

#include "common.h"
#include "job.h"
#include "row_views_f2.h"
#include "effect.h"

/* A task that plays a sound when an effect grows or shrinks past a size. */
typedef struct {
    u8 unk0[4];
    u8 unk4;
    u8 unk5;
    u8 unk6[2];
    u8 act[4];          /* 0x08 */
    u8 unkC[0x18];
    EffectSize *e;      /* 0x24 */
    u8 unk28[0x48];
    f32 edge;           /* 0x70 */
    f32 last;           /* 0x74 */
} SizeSoundTask;

u16 random_number(s32 n);
void request_bank2_sound_remapped();
Obj250L *Effect_FindByKind(u8 kind);
s32 Task_Free();

void Task_SoundAtEffectSize(SizeSoundTask *t);

void Task_SoundWhenSizePasses(SizeSoundTask *t);

#endif
