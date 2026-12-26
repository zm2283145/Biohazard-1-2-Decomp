#ifdef UPSTREAM_F2_PORT_2
/* BOTH GAMES | include > game_enemies_targeting_decls.h */
#ifndef GAME_ENEMIES_TARGETING_DECLS_H
#define GAME_ENEMIES_TARGETING_DECLS_H

#include "common.h"
#include "thing.h"
#include "actord.h"

s16 Angle_TurnStepToward(s16 from, s16 to, s16 limit);
extern f32 gBestTargetDist;
extern u8 gBestTargetKind;
extern u8 gBestTargetIndex;
void Effect_StartContactEffect0(f32 *pos, s16 *angles);
s16 Enemy_GetRandomLongWait(void);
s16 Enemy_GetTurnStep(s16 cur, s16 target, s16 step);
s32 Enemy_IsPointInHeadingRange(ActorD *a, f32 *to, u32 range);
void Enemy_ListActive(void);
void Vec_StepForward10(f32 *out, s32 unused1, s32 unused2, s32 ang);
s16 Enemy_GetTurnRate(f32 base, f32 factor, s16 angle);
s16 Enemy_PickRandomWait(u8 row);

extern s8 D_006F7700[][8];
void register_hit_entry();
extern s16 D_006F78D0[8];       /* frame counts to pick from */
extern s16 D_006F7840[][8];
extern u8 D_006F7740[4][8][8];
extern u8 D_006F79E0[];
void Enemy_ScoreAll(Thing *t, f32 c, s32 a, f32 d, s32 b);

#endif
#else
/* BOTH GAMES | include > game_enemies_targeting_decls.h */
#ifndef GAME_ENEMIES_TARGETING_DECLS_H
#define GAME_ENEMIES_TARGETING_DECLS_H

#include "common.h"
#include "thing.h"
#include "actord.h"

s16 Angle_TurnStepToward(s16 from, s16 to, s16 limit);
extern f32 D_0023BEE0;
extern u8 D_0023BEEC;
extern u8 D_0023BEF0;
void emit_type_one_visual_effect_from_world_position_and_euler_halves_candidate(f32 *pos, s16 *angles);
s16 Enemy_GetRandomLongWait(void);
s16 Enemy_GetTurnStep(s16 cur, u16 target, s16 step);
s32 Enemy_IsPointInHeadingRange(ActorD *a, f32 *to, u32 range);
void Enemy_ListActive(void);
void write_length10_yaw_forward_xz_leaving_y_unchanged_candidate(f32 *out, s32 unused1, s32 unused2, s32 ang);
s16 derive_positive_counter(f32 base, f32 factor, s16 angle);
s16 draw_signed_byte_row_value_divide_clock(u8 row);

extern s8 D_006F7700[][8];
void register_hit_entry();
extern s16 D_006F78D0[8];       /* frame counts to pick from */
extern s16 D_006F7840[][8];
extern u8 D_006F7740[4][8][8];
extern u8 D_006F79E0[];
void Enemy_ScoreAll(Thing *t, f32 c, s32 a, f32 d, s32 b);

#endif
#endif
