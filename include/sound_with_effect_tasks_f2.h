/* FILE 2 ONLY | include > sound_with_effect_tasks_f2.h */
#ifndef SOUND_WITH_EFFECT_TASKS_F2_H
#define SOUND_WITH_EFFECT_TASKS_F2_H

#include "common.h"
#include "task.h"

/* A sound that waits for an effect: which one, and until when. */
typedef struct {
    u8 kind;
    u8 a;
    u8 b;
    u8 c;
    union {
        f32 f;
        u32 n;
    } at;
} SoundRow;

/* A task that starts a sound with an effect. */
typedef struct {
    u8 active;
    u8 unk1;
    u8 type;
    u8 kind;
    u8 unk4;
    u8 unk5;
    u8 unk6[5];
    u8 unkB;
    u8 unkC[8];
    void (*update)();
    void *draw;
    u8 unk1C[0xC];
    void *owner;
    u8 unk2C[0x44];
    f32 at;
} SoundTask;

Task *func_00543600(s32 last);
void Task_SoundWhenEffectDrops();
void Task_SoundWhenSwingPasses();
void Task_SoundAtEffectSize();
void Task_SoundAtEffectStage();
void Task_SoundWhenSizePasses();

void Sound_StartEffectTasks(SoundRow *row);

#endif
