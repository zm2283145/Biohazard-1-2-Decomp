#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > enemy_f2_steps.h */
#ifndef ENEMY_F2_STEPS_H
#define ENEMY_F2_STEPS_H

/* What the File 2 enemy step files share: the zombie's go-to-target and grab steps (enemies/zombie/
   zombie_go_to_target_f2.c, zombie_grab_steps_f2.c) and the common state steps
   (enemies/common/enemy_action_steps_f2.c). */

#include "common.h"
#include "actor_f2.h"
#include "enemy.h"
#include "thing.h"

/* Data, by address. */
extern f32 D_007267C8[];    /* the offset from the route point that the zombie walks to */
extern Vec3 D_00726A48;     /* where the zombie stands beside a grabbed player (turned by the zombie's heading) */
extern Vec3 D_00726A80;     /* the same for the holding step */
extern s32 D_00720940[];    /* the shadow definitions of the variants (see ShadowDef in hit_shapes.h) */
extern void (*D_007201D0[])(ActorF2 *a);    /* the handlers of Enemy_RunAction, by step */
extern ActorF2 *gEnemyList;     /* the enemies in the room, linked by next */
extern EnemySet gEnemySets[];   /* the scenario's enemy sets */
extern u8 gEnemySetTimer[];     /* per enemy set: its wait timer (0xFF: off) */

/* The animation and routing of an actor. */
s32 Actor_AdvanceMotionTracks(ActorF2 *a, f32 speed);
void Actor_SetTrackRestartMarks();
void Zombie_SetMotionBlend(Thing *t, s32 motion, s8 mode);   /* the callers hold the enemy as an ActorF2 and cast */
void Enemy_EndAction();
s32 Enemy_TurnYawLimited(Actor *a, s16 turn, s16 step);
void move_actor_by_rotated_offset(Actor *a, f32 range, f32 *target, f32 *offset);
void func_00615DB0(ActorF2 *a, f32 x, f32 *pos, void *table);
void Enemy_StartAction1ByOnline();
void Enemy_ChangeAction(ActorF2 *a, u8 act, u8 step);
f32 Enemy_GetScale();
u8 ItemActor_FindNearestToPos(f32 *pos, f32 *out);
s32 Coll_DoorLockAhead(ActorF2 *a, Vec3 *off, s16 ang, Vec3 *hit,
                                                                  Vec3 *normal);
s32 Npc_MayInteractWith(ActorF2 *a, void *p, u32 range, s32 n, f32 far);

/* match: no prototype, the callers pass two to four of its arguments. */
void Enemy_SendChangedMessage();

#endif
#elif defined(UPSTREAM_F2_PORT)
#ifndef ENEMY_F2_STEPS_H
#define ENEMY_F2_STEPS_H

/* What the File 2 enemy step files share: the zombie's go-to-target and grab steps (enemies/zombie/
   zombie_go_to_target_f2.c, zombie_grab_steps_f2.c) and the common state steps
   (enemies/common/enemy_action_steps_f2.c). */

#include "common.h"
#include "actor_f2.h"
#include "enemy.h"
#include "thing.h"

/* Data, by address. */
extern f32 D_007267C8[];    /* the offset from the route point that the zombie walks to */
extern Vec3 D_00726A48;     /* where the zombie stands beside a grabbed player (turned by the zombie's heading) */
extern Vec3 D_00726A80;     /* the same for the holding step */
extern s32 D_00720940[];    /* the shadow definitions of the variants (see ShadowDef in hit_shapes.h) */
extern void (*D_007201D0[])(ActorF2 *a);    /* the handlers of Enemy_RunAction, by step */
extern ActorF2 *gEnemyList;     /* the enemies in the room, linked by next */
extern EnemySet gEnemySets[];   /* the scenario's enemy sets */
extern u8 gEnemySetTimer[];     /* per enemy set: its wait timer (0xFF: off) */

/* The animation and routing of an actor. */
s32 tick_actor_animation_tracks_candidate(ActorF2 *a, f32 speed);
void activate_actor_animation_track_banks(void *a);
void Zombie_SetMotionBlend(Thing *t, s32 motion, s8 mode);   /* the callers hold the enemy as an ActorF2 and cast */
void Enemy_EndAction(ActorF2 *a);
s32 Enemy_TurnYawLimited(void *a, s16 turn, s16 step);
void move_actor_by_rotated_offset(void *a, f32 range, f32 *target, f32 *offset);
void func_00615DB0(ActorF2 *a, f32 x, f32 *pos, void *table);
void select_actor_action_one_variant_from_session_mode_zero_candidate(ActorF2 *a);
void Enemy_ChangeAction(ActorF2 *a, u8 act, u8 step);
f32 read_category_resource_float_at_bba_index(ActorF2 *a);
u8 ItemObj_FindNearestPickup(f32 *pos, f32 *out);
s32 query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(ActorF2 *a, Vec3 *off, s16 ang, Vec3 *hit,
                                                                  Vec3 *normal);
s32 test_and_apply_related_actor_interaction_admission_candidate(ActorF2 *a, void *p, u32 range, s32 n, f32 far);

/* match: no prototype, the callers pass two to four of its arguments. */
s32 conditionally_encode_actor_action_and_flush_changed_record_candidate();

#endif

#else
#ifndef ENEMY_F2_STEPS_H
#define ENEMY_F2_STEPS_H

/* What the File 2 enemy step files share: the zombie's go-to-target and grab steps (enemies/zombie/
   zombie_go_to_target_f2.c, zombie_grab_steps_f2.c) and the common state steps
   (enemies/common/enemy_action_steps_f2.c). */

#include "common.h"
#include "actor_f2.h"
#include "enemy.h"
#include "thing.h"

/* Data, by address. */
extern f32 D_007267C8[];    /* the offset from the route point that the zombie walks to */
extern Vec3 D_00726A48;     /* where the zombie stands beside a grabbed player (turned by the zombie's heading) */
extern Vec3 D_00726A80;     /* the same for the holding step */
extern s32 D_00720940[];    /* the shadow definitions of the variants (see ShadowDef in hit_shapes.h) */
extern void (*D_007201D0[])(ActorF2 *a);    /* the handlers of Enemy_RunAction, by step */
extern ActorF2 *gEnemyList;     /* the enemies in the room, linked by next */
extern EnemySet gEnemySets[];   /* the scenario's enemy sets */
extern u8 gEnemySetTimer[];     /* per enemy set: its wait timer (0xFF: off) */

/* The animation and routing of an actor. */
s32 tick_actor_animation_tracks_candidate(ActorF2 *a, f32 speed);
void activate_actor_animation_track_banks(ActorF2 *a);
void Zombie_SetMotionBlend(Thing *t, s32 motion, s8 mode);   /* the callers hold the enemy as an ActorF2 and cast */
void Enemy_EndAction(ActorF2 *a);
s32 Enemy_TurnYawLimited(ActorF2 *a, s16 turn, s16 step);
void move_actor_by_rotated_offset(ActorF2 *a, f32 range, f32 *target, f32 *offset);
void func_00615DB0(ActorF2 *a, f32 x, f32 *pos, void *table);
void select_actor_action_one_variant_from_session_mode_zero_candidate(ActorF2 *a);
void Enemy_ChangeAction(ActorF2 *a, u8 act, u8 step);
f32 read_category_resource_float_at_bba_index(ActorF2 *a);
u8 ItemObj_FindNearestPickup(f32 *pos, f32 *out);
s32 query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(ActorF2 *a, Vec3 *off, s16 ang, Vec3 *hit,
                                                                  Vec3 *normal);
s32 test_and_apply_related_actor_interaction_admission_candidate(ActorF2 *a, void *p, u32 range, s32 n, f32 far);

/* match: no prototype, the callers pass two to four of its arguments. */
s32 conditionally_encode_actor_action_and_flush_changed_record_candidate();

#endif

#endif
