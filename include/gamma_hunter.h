#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > gamma_hunter.h */
#ifndef GAMMA_HUNTER_H
#define GAMMA_HUNTER_H

/* The gamma hunter's own functions and the helpers its files call, declared once. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"

extern u8 gEnemySetTimer[];
extern void (*D_006D6250[])(Thing *t);
void Sound_StartFromBank(Thing *t, s32 a, s32 b);
void GammaHunter_AlignToFloor(Thing *t, s32 a);
extern void (*jtbl_006D62A0[])(Thing *t);
extern void (*jtbl_006D62B0[])(Thing *t);
void Enemy_StartReactionTimer(Thing *t);
extern void (*jtbl_006D6280[])(Thing *t);
u16 Enemy_GetBearingToPlayer(Thing *t, s8 p);
s16 Enemy_RollWaitByDifficulty(Thing *t, u8 p);
s32 select_actor_surface_variant_transition_from_target_geometry_candidate(Thing *t);
void Enemy_StartMotionF2(Thing *t, s16 motion, f32 start, f32 blend);
s32 GammaHunter_TryStepByWater(); /* File 2's own version of the surface variant selection */
void GammaHunter_StartMoving(Thing *t);
void GammaHunter_SetStepTimers(Thing *t);
void or_primary_motion_track_flags_82(Thing *t);
extern void (*D_00718460[])(Thing *t); /* the steps of action 1 */

void Enemy_UpdatePlayerInterest(Thing *t, f32 c, s32 a, f32 d, s32 b);
void GammaHunter_StartAction(Thing *t, s32 a, s32 b);
s32 Enemy_ChooseAnswerToTarget(Thing *t, s32 range, s32 a, f32 far);
void GammaHunter_PlayMotion(Thing *t, s32 motion, f32 start);

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > gamma_hunter.h */
#ifndef GAMMA_HUNTER_H
#define GAMMA_HUNTER_H

/* The gamma hunter's own functions and the helpers its files call, declared once. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"

extern u8 gEnemySetTimer[];
extern void (*D_006D6250[])(Thing *t);
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, s32 a, s32 b);
void GammaHunter_AlignToFloor(Thing *t, s32 a);
extern void (*jtbl_006D62A0[])(Thing *t);
extern void (*jtbl_006D62B0[])(Thing *t);
void Enemy_StartReactionTimer(Thing *t);
extern void (*jtbl_006D6280[])(Thing *t);
u16 Enemy_GetBearingToPlayer(Thing *t, s8 p);
s16 Enemy_ScaleDifficultyWait(Thing *t, u8 p);
s32 select_actor_surface_variant_transition_from_target_geometry_candidate(Thing *t);
void func_0057CC60(Thing *t, s16 motion, f32 start, f32 blend);
s32 GammaHunter_TryStepByWater(); /* File 2's own version of the surface variant selection */
void GammaHunter_StartMoving(Thing *t);
void GammaHunter_SetStepTimers(Thing *t);
void or_primary_animation_track_flags_82(Thing *t);
extern void (*D_00718460[])(Thing *t); /* the steps of action 1 */

void Enemy_UpdatePlayerInterest(Thing *t, f32 c, s32 a, f32 d, s32 b);
void GammaHunter_StartAction(Thing *t, s32 a, s32 b);
s32 select_interaction_response_code_from_actor_policy_and_contact_candidate(Thing *t, s32 range, s32 a, f32 far);
void GammaHunter_PlayMotion(Thing *t, s32 motion, f32 start);

#endif

#else
#ifndef GAMMA_HUNTER_H
#define GAMMA_HUNTER_H

/* The gamma hunter's own functions and the helpers its files call, declared once. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"

extern u8 gEnemySetTimer[];
extern void (*D_006D6250[])(Thing *t);
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, s32 a, s32 b);
void GammaHunter_AlignToFloor(Thing *t, s32 a);
extern void (*jtbl_006D62A0[])(Thing *t);
extern void (*jtbl_006D62B0[])(Thing *t);
void refresh_actor_control_and_snapshot_current_substate_candidate(Thing *t);
extern void (*jtbl_006D6280[])(Thing *t);
u16 Enemy_GetBearingToPlayer(Thing *t, s8 p);
s16 Enemy_ScaleDifficultyWait(Thing *t, u8 p);
s32 GammaHunter_TryStartWaterJump(Thing *t);
void func_0057CC60(Thing *t, s16 motion, f32 start, f32 blend);
s32 func_00583150(Thing *t); /* File 2's own version of the surface variant selection */
void GammaHunter_StartMoving(Thing *t);
void GammaHunter_SetStepTimers(Thing *t);
void or_primary_animation_track_flags_82(Thing *t);
extern void (*D_00718460[])(Thing *t); /* the steps of action 1 */

void Enemy_UpdatePlayerInterest(Thing *t, f32 c, s32 a, f32 d, s32 b);
void GammaHunter_StartAction(Thing *t, s32 a, s32 b);
s32 select_interaction_response_code_from_actor_policy_and_contact_candidate(Thing *t, s32 range, s32 a, f32 far);
void GammaHunter_PlayMotion(Thing *t, s32 motion, f32 start);

#endif

#endif
