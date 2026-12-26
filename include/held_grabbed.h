/* BOTH GAMES | include > held_grabbed.h */
#ifndef HELD_GRABBED_H
#define HELD_GRABBED_H

#include "common.h"
#include "ver.h"
#include "options.h"
#include "thing.h"
#include "object.h"
#include "enemy.h"
#include "motion_ref.h"
#include "gamedecl.h"
#include "tentacle_tip.h"
#include "vu0.h"

extern Enemy gEnemyPool[50];
extern EnemySet gEnemySets[];
extern f32 D_00239CB0;

void Char_SaveStart(DrawObjFull *o);
void Char_KnockDown(DrawObjFull *o);
void Char_PickEndAction(DrawObjFull *o, s32 step);
void *Char_Get(u8 type, u8 n);
s32 Char_TakeMotionChange(DrawObjFull *o);
void or_primary_animation_track_flags_82(DrawObjFull *o);
void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, MotRef *ref);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void interpolate_position_smooth(f32 *pos, const f32 *from, const f32 *to, f32 t, f32 n);
u8 VER_LABEL(Enemy_SavesActionInSet, Enemy_HasActionTwoFlag)(Enemy *t);
void VER_LABEL(Char_TakeHitByKind, func_0063BEF0)(DrawObjFull *o, u8 kind);
void Char_BlendTwoMotions(DrawObjFull *o, void *a, void *b, f32 w);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
s32 advance_four_animation_bank_channels_then_blend_and_publish_class_zero_motion_flags_candidate(
    DrawObjFull *o, f32 speed, f32 w);
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, u8 track, f32 frame, f32 speed);
void serialize_actor_state_message_candidate(DrawObjFull *o, u8 kind);
void set_head_node_height_by_mode(DrawObjFull *o, u8 how);
void activate_actor_animation_track_banks(DrawObjFull *o);
void request_class0_actor_sound(DrawObjFull *o, s32 kind);
s32 Char_DropHeldItems(DrawObjFull *o, s32 a);
void play_footstep_sound(DrawObjFull *o, s32 kind);
void Actor_PlayKindSound(DrawObjFull *o, s32 kind, s32 sub);
void Eff_SpawnWaterSplash(DrawObjFull *o, s32 which);
f32 Coll_GetFloorHeight(const f32 *pos, u8 *kind, s32 want);
void Angle_Ease(s16 *h, const s16 *from, const s16 *to, f32 t, f32 n);
void spawn_effect41_at_actor_node_xz_and_actor_height_candidate(DrawObjFull *o);
s16 func_00346C50(const f32 *a, const f32 *b);
s32 Char_IsInFrontOf(DrawObjFull *o, DrawObjFull *p, s8 how);
s32 is_session_offline(void);
s32 is_session_submode_1_or_2(void);
void request_random_actor_sound_variant(DrawObjFull *o);
void func_00639CF0(f32 *pos, const f32 *from, const f32 *to, f32 t, f32 n);

extern u8 VER_LABEL(D_006DD1A0, D_0071E540)[];
extern MotRef VER_LABEL(D_006DD210, D_0071E590)[12];
extern MotRef VER_LABEL(D_006DD270, D_0071E5F0)[12];
extern MotRef VER_LABEL(D_006DD2D0, D_0071E650)[VER(14, 10)];
extern MotRef VER_LABEL(D_006DC460, D_0071DFA0)[];
extern MotRef VER_LABEL(D_006DD390, D_0071E6D0)[8];
extern MotRef VER_LABEL(D_006DD3D0, D_0071E710)[8];
extern Vec3 D_006DD8A8;
extern Vec3 D_006DD8B8;
extern s32 gHoldBone;
extern MotRef VER_LABEL(D_006DD460, D_0071E7A0)[8];
#ifdef VERSION_F2
extern MotRef D_0071E7E0[6];
#endif
#ifdef VERSION_F2
extern Vec3 D_0071EAA0;
#endif
#ifdef VERSION_F2
extern Vec3 D_0071EAB0;
#endif
#ifdef VERSION_F2
extern MotRef D_0071E9C0[8];
#endif
#ifdef VERSION_F2
extern Vec3 D_0071EB00;
#endif
extern MotRef VER_LABEL(D_006DD630, D_0071E880)[12];
extern MotRef VER_LABEL(D_006DD690, D_0071E8E0)[12];
extern Vec3 D_006DD8C8;
extern Vec3 D_006DD8D8;
extern Vec3 D_006DD8E8;
extern Vec3 D_006DD8F8;
extern MotRef VER_LABEL(D_006DD7D0, D_0071E960)[12];

#define GRAB_CAUGHT 1
#define GRAB_DEAD 2
#define GRAB_DOWN 3
#define GRAB_ESCAPED 4
#define GRAB_KICKED_OFF 5
#define GRAB_ENEMY_HURT 6
#define GRAB_READY 98
#define GRAB_KILL 99
#define ACTOR_BONES(o) ((FlBone **)((TentacleModelView *)(o)->model)->bones)

/* Both games. */
static inline void start_step(DrawObjFull *o, s32 action, s32 step) {
    o->act[0] = action;
    o->act[1] = step;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o);
}

/* Both games. */
static inline void stand_again(DrawObjFull *o, f32 blend) {
    o->motionKind = 0;
    o->hurtFlags &= ~1;
    o->act[0] = 1;
    o->act[1] = 0;
    o->act[2] = 1;
    o->act[3] = 0;
    Char_SaveStart(o);
    Char_StartMotion(o, 0x2050, 0.0f, blend);
    activate_actor_animation_track_banks(o);
}

#endif
