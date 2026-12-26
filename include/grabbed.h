#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > grabbed.h */
#ifndef GRABBED_H
#define GRABBED_H

/* A character held by an enemy (action 5): what its steps share. The enemy and the character tell each other where they
   are by a signal byte. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "thing.h"
#include "object.h"
#include "enemy.h"
#include "motion_ref.h"
#include "gamedecl.h"
#include "game_player_decls.h"
#include "tentacle_tip.h"
#include "vu0.h"

extern Enemy gEnemyPool[50];
extern EnemySet gEnemySets[];

s32 Char_TakeMotionChange(DrawObjFull *o);
void or_primary_animation_track_flags_82(DrawObjFull *o);
void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, MotRef *ref);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void interpolate_position_smooth(f32 *pos, const f32 *from, const f32 *to, f32 t, f32 n);
u8 Enemy_HasActionTwoFlag(Enemy *t);
void Char_TakeHitByKind(DrawObjFull *o, u8 kind);
void Char_BlendTwoMotions(DrawObjFull *o, void *a, void *b, f32 w);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
s32 advance_four_animation_bank_channels_then_blend_and_publish_class_zero_motion_flags_candidate(DrawObjFull *o, f32 speed, f32 w);
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
void serialize_actor_state_message_candidate(DrawObjFull *o, u8 kind);
void set_head_node_height_by_mode(DrawObjFull *o, u8 mode);
void activate_actor_animation_track_banks(DrawObjFull *o);
void request_class0_actor_sound(DrawObjFull *o, s32 kind);
s32 Char_DropHeldItems(DrawObjFull *o, s32 a);

f32 Coll_GetFloorHeight(const f32 *pos, u8 *kind, s32 want);
void Angle_Ease(s16 *h, const s16 *from, const s16 *to, f32 t, f32 n);
void spawn_effect41_at_actor_node_xz_and_actor_height_candidate(DrawObjFull *o);

/* What the two tell each other. */
#define GRAB_CAUGHT 1       /* the character: it has me */
#define GRAB_DEAD 2         /* the enemy: the character is finished */
#define GRAB_DOWN 3         /* the character: it has me on the floor */
#define GRAB_ESCAPED 4      /* the character: I got away */
#define GRAB_KICKED_OFF 5   /* the character: I pushed you off */
#define GRAB_ENEMY_HURT 6   /* the enemy lets go: it was hurt */
#define GRAB_READY 98       /* the enemy has reached the character */
#define GRAB_KILL 99        /* the enemy finishes the character off */

/* An actor's skeleton: its bones by number. match: as a pointer to them, which orders the sums for a bone's address. */
#define ACTOR_BONES(o) ((FlBone **)((TentacleModelView *)(o)->model)->bones)

/* Starts a step of an action, from its first part.
   Both games. */
static inline void start_step(DrawObjFull *o, s32 action, s32 step) {
    o->act[0] = action;
    o->act[1] = step;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o);
}

/* Lets the character stand again, its motion blended in over so many frames.
   Both games. */
static inline void stand_again(DrawObjFull *o, f32 blend) {
    o->motionKind = 0;
    o->actionFlags &= ~1;
    o->act[0] = 1;
    o->act[1] = 0;
    o->act[2] = 1;
    o->act[3] = 0;
    Char_SaveStart(o);
    Char_StartMotion(o, 0x2050, 0.0f, blend);
    activate_actor_animation_track_banks(o);
}

#endif

#else
/* BOTH GAMES | include > grabbed.h */
#ifndef GRABBED_H
#define GRABBED_H

/* A character held by an enemy (action 5): what its steps share. The enemy and the character tell each other where they
   are by a signal byte. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "thing.h"
#include "object.h"
#include "enemy.h"
#include "motion_ref.h"
#include "gamedecl.h"
#include "game_player_decls.h"
#include "tentacle_tip.h"
#include "vu0.h"

extern Enemy gEnemyPool[50];
extern EnemySet gEnemySets[];

s32 Char_TakeMotionChange(DrawObjFull *o);
void or_primary_animation_track_flags_82(DrawObjFull *o);
void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, MotRef *ref);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void interpolate_position_smooth(f32 *pos, const f32 *from, const f32 *to, f32 t, f32 n);
u8 Enemy_SavesActionInSet(Enemy *t);
void Char_TakeHitByKind(DrawObjFull *o, u8 kind);
void Char_BlendTwoMotions(DrawObjFull *o, void *a, void *b, f32 w);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
s32 advance_four_animation_bank_channels_then_blend_and_publish_class_zero_motion_flags_candidate(DrawObjFull *o, f32 speed, f32 w);
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
void serialize_actor_state_message_candidate(DrawObjFull *o, u8 kind);
void set_head_node_height_by_mode(DrawObjFull *o, u8 mode);
void activate_actor_animation_track_banks(DrawObjFull *o);
void request_class0_actor_sound(DrawObjFull *o, s32 kind);
s32 Char_DropHeldItems(DrawObjFull *o, s32 a);

f32 Coll_GetFloorHeight(const f32 *pos, u8 *kind, s32 want);
void Angle_Ease(s16 *h, const s16 *from, const s16 *to, f32 t, f32 n);
void spawn_effect41_at_actor_node_xz_and_actor_height_candidate(DrawObjFull *o);

/* What the two tell each other. */
#define GRAB_CAUGHT 1       /* the character: it has me */
#define GRAB_DEAD 2         /* the enemy: the character is finished */
#define GRAB_DOWN 3         /* the character: it has me on the floor */
#define GRAB_ESCAPED 4      /* the character: I got away */
#define GRAB_KICKED_OFF 5   /* the character: I pushed you off */
#define GRAB_ENEMY_HURT 6   /* the enemy lets go: it was hurt */
#define GRAB_READY 98       /* the enemy has reached the character */
#define GRAB_KILL 99        /* the enemy finishes the character off */

/* An actor's skeleton: its bones by number. match: as a pointer to them, which orders the sums for a bone's address. */
#define ACTOR_BONES(o) ((FlBone **)((TentacleModelView *)(o)->model)->bones)

/* Starts a step of an action, from its first part.
   Both games. */
static inline void start_step(DrawObjFull *o, s32 action, s32 step) {
    o->act[0] = action;
    o->act[1] = step;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o);
}

/* Lets the character stand again, its motion blended in over so many frames.
   Both games. */
static inline void stand_again(DrawObjFull *o, f32 blend) {
    o->motionKind = 0;
    o->unk548 &= ~1;
    o->act[0] = 1;
    o->act[1] = 0;
    o->act[2] = 1;
    o->act[3] = 0;
    Char_SaveStart(o);
    Char_StartMotion(o, 0x2050, 0.0f, blend);
    activate_actor_animation_track_banks(o);
}

#endif

#endif
