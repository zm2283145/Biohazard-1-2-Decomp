/* FILE 2 ONLY | include > effect_parts_and_fragments_f2.h */
#ifndef EFFECT_PARTS_AND_FRAGMENTS_F2_H
#define EFFECT_PARTS_AND_FRAGMENTS_F2_H

#include "common.h"
#include "enemy_f2_steps.h"
#include "effect.h"

typedef struct {
    s16 ids[16];
    void *parts[16];
} TimedPartSlots;

typedef struct {
    Vec3 v[5];
} FivePoints;

typedef struct {
    u8 unk0[0x1F0];
    Vec3 at;
} FlareSource;

extern u8 D_00363950[];
extern FivePoints D_00717BE0;    /* by its number */

u16 random_number(s32 n);
void func_003404F0();
void request_bank2_sound_remapped();
void f2_func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
Obj250L *Effect_AllocForId();
void Effect_SelectVariant(Obj250L *p, u16 id, s16 variant);
s32 Effect_Free();
void Effect_ReleaseParts();
u8 func_00661AF0(void *o, void *part, s32 id, s32 a);
void Effect_UpdateTumblingFragment();
void func_00341EB0();
Obj250L *Effect_FindByKind(u8 kind);
s32 Task_Free();

void Effect_UpdateTimedParts(Obj250L *e);
void Effect_UpdateFragmentShower(Obj250L *e);
void Effect_UpdateFallingFlare(ActorF2 *o);
void Task_SoundWhenSwingPasses(ActorF2 *t);

#endif
