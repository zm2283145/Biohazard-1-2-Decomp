#ifndef CATERPILLAR_H
#define CATERPILLAR_H

#include "enemy_angles.h"
#include "gamedecl.h"
#include "object.h"
#include "thing.h"
#include "vu0.h"

typedef struct {
    u8 fallMotion;
    u8 deadMotion;
    u8 side;
} CatDeathRow;

typedef struct {
    u8 pad0[0xCD8];
    f32 slip[3];        /* 0xCD8 */
    s16 hitAngle;       /* 0xCE4 */
    u8 unkCE6;          /* 0xCE6 */
    u8 unkCE7;          /* 0xCE7 */
    u8 deathRow;        /* 0xCE8 */
} CatView;

extern f32 D_00239D50;
extern void *D_0023A840[];
extern s16 D_0023A8D0[4];
extern s16 D_0023A8D8[4];
extern void *D_0023BE60;
extern s8 D_0023BE6C;
extern u8 D_0023BF7C;
extern s16 D_006D6434[];
extern s16 D_006D644C[];
extern CatDeathRow D_006D7540[];
extern u8 D_006D7542[];
extern void (*D_006F74F0[])(Thing *, s32);
extern EnemySet D_0071A030[];

void clear_active_byte_zero_for_both_actor_animation_track_banks(DrawObjFull *o);
void dispatch_contact_effect_for_stored_reference_and_clear_target_class_word_candidate(Thing *t, s32 a);
void Player_CountHit(DrawObjFull *o);
void *Thing_GetHeldObject(Thing *t);
u16 return_cached_target_bearing_relative(DrawObjFull *o, u8 *t);
s32 flip_cached_target_bearing_half_turn_and_return_signed16_candidate(Thing *t, Thing *target);
void clear_class_zero_actor_d2c_word_candidate(DrawObjFull *o);
s8 Nav_NeighbourToward(f32 *out, const f32 *pos, s8 from, s32 limit, s8 group, s16 ang);
void func_005A2730(Thing *t);
void func_005A3200(Thing *t);
s32 periodically_recompute_target_heading_and_return_limited_turn_step_candidate(Thing *t, SeePos *pos, s32 a, u16 view,
                                                                                s8 frames);

#ifdef VERSION_F1
void Caterpillar_CrawlAlongRoute(Thing *t);
void Caterpillar_WaitCrawlAndRest(Thing *t);
void Caterpillar_WaitAndDropIn(Thing *t);
void Caterpillar_FlinchBack(Thing *t);
void Caterpillar_Init(Thing *t);
s32 Caterpillar_TakeHit(Thing *t);
#endif

#endif
