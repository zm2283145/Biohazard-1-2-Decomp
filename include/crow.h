#ifndef CROW_H
#define CROW_H

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "enemy.h"
#include "object.h"

typedef struct {
    u8 pad0[VER(3328, 3352)];
    f32 speedX;              /* 0xD00 / 0xD18 */
    f32 speedY;              /* 0xD04 / 0xD1C */
    f32 speedZ;              /* 0xD08 / 0xD20 */
    s16 glideYaw;            /* 0xD0C / 0xD24 */
    s16 padD0E;
    f32 groundY;             /* 0xD10 / 0xD28 */
} CrowWork;

extern f32 D_00239D4C;
extern u8 D_0023BF7C;
extern u32 D_0048AD90[];
extern EnemySet D_0071A030[];

void activate_actor_animation_track_banks(DrawObjFull *o);
void choose_variant_e_state7_or_rotate_followup_candidate(Thing *t);
void clear_active_byte_zero_for_both_actor_animation_track_banks(DrawObjFull *o);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
void EvFlag_PutAsOurs(s32 id, s32 on);
s8 flGetHierarchySI(f32 *pos, s8 prev);
/* match: empty parameter list preserves C89 s16 sign-extension while agreeing with geom.c. */
f32 func_003400C0();
f32 func_00340100();
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void func_005B4600(Thing *t, s32 motion, f32 start);
void Nav_GetNodePos(f32 *out, s32 node);
u16 random_number(s32 n);
void rotate_variant_e_followup_state_using_category_cycle_candidate(Thing *t);
s16 sample_factor_scaled_actor_timer_from_eight_value_row_candidate(u8 row);
void set_variant_e_action_and_initialize_transition_candidate(Thing *t, s32 act, s32 step);
void SetVector(Vec3 *v, f32 x, f32 y, f32 z);
s32 Thing_PickTarget(Thing *t, s32 range);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

void Crow_IdlePeckOrLook(Thing *t);
void Crow_DescendAndLand(Thing *t);
void Crow_DropAndTakeOff(Thing *t);
void Crow_RecoilAndFlyOff(Thing *t);
void Crow_WaitReleaseTakeOff(Thing *t);

#endif
