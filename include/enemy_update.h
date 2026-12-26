#ifdef UPSTREAM_F2_PORT_2
/* BOTH GAMES | include > enemy_update.h */
#ifndef ENEMY_UPDATE_H
#define ENEMY_UPDATE_H

#include "common.h"
#include "enemy.h"
#include "object.h"
#include "thing.h"

/* The common enemy update and the enemy messages: what the enemies' own code calls in common_update/ and in the
   online messages, and the functions of other parts that they call and that no header declares yet. */

/* from options.c */
s32 is_session_submode_1_or_2(void);

/* from common.c */
u16 Enemy_GetAngleFromPlayer(Actor *t, s8 p);
s32 Enemy_TakeTouchedAsTarget(Thing *t);

/* from enemy_damage_and_route_goal.c */
void Enemy_StartSetTimerByDifficulty(Thing *t, u8 kind);

/* from targeting.c */
void Actor_RotateVector(Thing *t, f32 *v, f32 *out);
s8 Enemy_NoticesIfRunHere(Thing *t, void *p, s32 a, s32 b, f32 c);

/* from targeting_interest_and_waits.c */
s16 Enemy_RollWaitByDifficulty(Thing *t, u8 kind);
s16 Enemy_RollWaitFrames(u8 kind);
s16 Enemy_RandomWaitFrames(void);

/* from collision_and_npc_movement.c */
s32 Coll_IsLineBlocked(const f32 *from, const f32 *to, s32 kind, s32 skip);

/* from enemy_messages_knockback_and_motions.c */
void Enemy_StartMotion(Thing *t, s16 motion, f32 start,
                                                                              f32 blend);
void Enemy_StartReactionTimer(Thing *t);

/* from player.c */
void Char_SaveStart(DrawObjFull *o);

/* from player_28_f2.c */
void Enemy_StartMotionLayers(Thing *t, s16 id, f32 start, f32 blend);
void Enemy_StartMotionF2(Thing *t, s16 id, f32 start, f32 blend);

/* from player_26_f2.c */
void Enemy_StartMotionOnTrackF2(Thing *t, s16 idx, s8 layer, f32 start, f32 blend);

/* from collision.c */
void Coll_PutOnFloor(const f32 *p, f32 *out, s32 want);

/* from enemy_messages.c */
u8 *encode_float_xyz(f32 *v, u8 *p, s8 bit, s8 *end);

/* from (no definition in the source: not decompiled yet) */
void Dog_ChooseNextAction();
s32 Dog_TakeHit(Thing *t);
void Dog_PitchToSlope(Thing *t);
void GMutant_WalkAlongRoute(Thing *t);
void GMutant_ChaseAlongRoute(Thing *t);
void Enemy_WriteInterestStepMsg43();
void Enemy_WriteInterestStepMsg44();
void Enemy_WriteHitMsg();
void Dog_UpdateHeadTrack(Thing *t, s32 a);
void Enemy_DripBlood(Thing *t, u8 *counter);

typedef struct {
    union {
        Thing e;
        struct {
            u8 pad0[0xCE8];
            u8 sharkSaveFlag;   /* 0xCE8 */
        };
    };
} EnemyActionSaveView;

#endif

#else
#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > enemy_update.h */
#ifndef ENEMY_UPDATE_H
#define ENEMY_UPDATE_H

#include "common.h"
#include "ver.h"
#include "enemy.h"
#include "object.h"
#include "thing.h"

/* The common enemy update and the enemy messages: what the enemies' own code calls in common_update/ and in the
   online messages, and the functions of other parts that they call and that no header declares yet. */

/* from options.c */
s32 is_session_submode_1_or_2(void);

/* from common.c */
u16 Enemy_GetRawPlayerAngle(Actor *t, s8 p);
s32 Enemy_TakeTouchedAsTarget(Thing *t);

/* from enemy_damage_and_route_goal.c */
void Enemy_StartSetTimerByDifficulty(Thing *t, u8 kind);

/* from targeting.c */
void Thing_RotateVector(Thing *t, f32 *v, f32 *out);
s8 gate_related_actor_admission_by_room_owner_authority_candidate(Thing *t, void *p, s32 a, s32 b, f32 c);

/* from targeting_interest_and_waits.c */
s16 Enemy_ScaleDifficultyWait(Thing *t, u8 kind);
s16 sample_factor_scaled_actor_timer_from_eight_value_row_candidate(u8 kind);
s16 Enemy_RandomWaitFrames(void);

/* from collision_and_npc_movement.c */
s32 Coll_IsLineBlocked(const f32 *from, const f32 *to, s32 kind, s32 skip);

/* from enemy_messages_knockback_and_motions.c */
void Enemy_StartMotion(Thing *t, s16 motion, f32 start,
                                                                              f32 blend);
void Enemy_StartReactionTimer(Thing *t);

/* from player.c */
void Char_SaveStart(DrawObjFull *o);

/* from player_28_f2.c */
void Enemy_StartMotionLayers(Thing *t, s16 id, f32 start, f32 blend);
void func_0057CC60(Thing *t, s16 id, f32 start, f32 blend);

/* from player_26_f2.c */
void func_0057CD80(Thing *t, s16 idx, s8 layer, f32 start, f32 blend);

/* from collision.c */
void Coll_PutOnFloor(const f32 *p, f32 *out, s32 want);

/* from enemy_messages.c */
u8 *encode_float_xyz(f32 *v, u8 *p, s8 bit, s8 *end);

/* from (no definition in the source: not decompiled yet) */
void Dog_ChooseNextAction();
s32 Dog_TakeHit(Thing *t);
void Dog_PitchToSlope(Thing *t);
void GMutant_WalkAlongRoute(Thing *t);
void GMutant_ChaseAlongRoute(Thing *t);
void Enemy_WriteInterestStepMsg43();
void Enemy_WriteInterestStepMsg44();
void Enemy_WriteHitMsg();
void Dog_UpdateHeadTrack(Thing *t, s32 a);
void tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(Thing *t, u8 *counter);

typedef struct {
    union {
        Thing e;
        struct {
            u8 pad0[ENM(0xCE8)];
            u8 sharkSaveFlag;   /* 0xCE8 */
        };
    };
} EnemyActionSaveView;

#endif

#else
#ifndef ENEMY_UPDATE_H
#define ENEMY_UPDATE_H

#include "common.h"
#include "ver.h"
#include "enemy.h"
#include "object.h"
#include "thing.h"

/* The common enemy update and the enemy messages: what the enemies' own code calls in common_update/ and in the
   online messages, and the functions of other parts that they call and that no header declares yet. */

/* from options.c */
s32 is_session_submode_1_or_2(void);

/* from common.c */
u16 Enemy_GetRawPlayerAngle(Thing *t, s8 p);
s32 Thing_TakeCandidateTarget(Thing *t);

/* from enemy_damage_and_route_goal.c */
void Enemy_StartSetTimerByDifficulty(Thing *t, u8 kind);

/* from targeting.c */
void Thing_RotateVector(Thing *t, f32 *v, f32 *out);
s8 gate_related_actor_admission_by_room_owner_authority_candidate(Thing *t, void *p, s32 a, s32 b, f32 c);

/* from targeting_3.c */
s16 Enemy_ScaleDifficultyWait(Thing *t, u8 kind);
s16 sample_factor_scaled_actor_timer_from_eight_value_row_candidate(u8 kind);
s16 Enemy_RandomWaitFrames(void);

/* from collision_and_npc_movement.c */
s32 Coll_IsLineBlocked(const f32 *from, const f32 *to, s32 kind, s32 skip);

/* from enemy_messages_knockback_and_motions.c */
void configure_all_animation_tracks_from_category_motion_descriptor_candidate(Thing *t, s16 motion, f32 start,
                                                                              f32 blend);
void refresh_actor_control_and_snapshot_current_substate_candidate(Thing *t);

/* from player.c */
void Char_SaveStart(DrawObjFull *o);

/* from player_28_f2.c */
void Enemy_StartMotionLayers(Thing *t, s16 id, f32 start, f32 blend);
void func_0057CC60(Thing *t, s16 id, f32 start, f32 blend);

/* from collision.c */
void Coll_PutOnFloor(const f32 *p, f32 *out, s32 want);

/* from enemy_messages.c */
u8 *encode_float_xyz(f32 *v, u8 *p, s8 bit, s8 *end);

/* from (no definition in the source: not decompiled yet) */
void Dog_ChooseNextAction(Thing *t);
s32 Dog_TakeHit(Thing *t);
void Dog_PitchToSlope(Thing *t);
void GMutant_WalkAlongRoute(Thing *t);
void GMutant_ChaseAlongRoute(Thing *t);
void func_006EC7E0(Thing *t, EnemySet *set);
void func_006ECA70(Thing *t, EnemySet *set);
void func_006ECD30(Thing *t, EnemySet *set);
typedef struct {
    union {
        Thing e;
        struct {
            u8 pad0[ENM(0xCE8)];
            u8 sharkSaveFlag;   /* 0xCE8 */
        };
    };
} EnemyActionSaveView;

s32 Enemy_SavesActionInSet(EnemyActionSaveView *t);
void Dog_UpdateHeadTrack(Thing *e, s32 a);
void tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(Thing *t, u8 *counter);

#endif

#endif

#endif
