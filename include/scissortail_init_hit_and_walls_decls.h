/* BOTH GAMES | include > scissortail_init_hit_and_walls_decls.h */
#ifndef SCISSORTAIL_INIT_HIT_AND_WALLS_DECLS_H
#define SCISSORTAIL_INIT_HIT_AND_WALLS_DECLS_H

#include "common.h"
#include "thing.h"
typedef struct HeadingView HeadingView;

typedef struct {
    u8 pad0[0xBC];
    f32 speed;
    f32 vel[3];
} MoveView;

extern u8 gFrameStep;
extern void (*gHitEffects[])(Thing *, s32);
extern u8 D_0023ACB0[8];
void *Enemy_FindAttacker(Thing *t);
void request_spatial_actor_sound_bank12(DrawObjFull *o, s32 se, s32 unused);
void clear_class_zero_actor_d2c_word_candidate(DrawObjFull *o);
void Net_ReportHit(DrawObjFull *o);
void Knockback_StartRandomPair(u8 *pairs, Knock *slots);
void *memset(void *p, s32 c, u32 n);
#endif
