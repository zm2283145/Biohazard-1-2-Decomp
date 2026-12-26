/* FILE 2 ONLY | include > giant_spider_start_f2.h */
#ifndef GIANT_SPIDER_START_F2_H
#define GIANT_SPIDER_START_F2_H

#include "common.h"
#include "enemy_starts_and_first_steps_f2.h"

/* A giant spider, as far as the wall it is on. */
typedef struct {
    u8 unk0[0xD24];
    f32 v[3];           /* 0xD24 */
    f32 q[4];           /* 0xD30 */
    f32 unkD40;
    f32 floorAt;        /* 0xD44 */
} WallSpider;

extern FourFloats *D_0073E250[], *D_0073E258[];
extern u16 gOptionsRoom[];
extern f32 D_002492F0, D_002492F4;
extern s32 D_0024A088[];
extern s32 D_0024A08C[];
extern u8 gEnemySetTimer[];
extern EnemyRowByte D_00760650[];

s16 Spider_TraceNearestWall();
void build_up_alignment_quaternion_for_one_or_two_modes_candidate(f32 *q, f32 *v, s8 mode);
void func_003404F0();
void GiantSpider_SetStepTimers();
void GiantSpider_SetRestingMotion();

void GiantSpider_StartF2(ActorF2 *o);

#endif
