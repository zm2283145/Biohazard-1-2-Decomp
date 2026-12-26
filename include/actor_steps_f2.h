#if defined(UPSTREAM_F2_PORT_2)
/* FILE 2 ONLY | include > actor_steps_f2.h */
#ifndef ACTOR_STEPS_F2_H
#define ACTOR_STEPS_F2_H

/* File 2's small action-step functions that the game calls through tables (enemy actions, character action phases)
   and the room hooks that scripts and the room's jobs call. Used by enemy_action_dispatch_f2.c,
   player_zone_actions_f2.c, bone_tree_setup_f2.c, scenario_room_tasks_f2.c and script_job_hooks_f2.c. */

#include "common.h"
#include "object.h"
#include "actord.h"
#include "actor_f2.h"
#include "job.h"
#include "capcom/model_2.h"
#include "options.h"
#include "room.h"
#include "enemy.h"
#include "thing.h"

/* Enemy actions. */
extern void (*gEnemyActionHandlers[])(Thing *t);      /* per action: the handler */
typedef struct {
    f32 speed;
    u8 unk4[8];
} ActorSpeed;
extern ActorSpeed gEnemySpeeds[];           /* per speed row (Enemy.speedRow) */
s32 Enemy_IsRunByThisMachine(Thing *t);
void Enemy_SendChangedMessage(Thing *t, s32 a);
s8 Actor_AdvanceMotionTracks(DrawObjFull *o, f32 speed);
void Zombie_StartWander(Thing *t);

/* Character action phases. */
s32 Char_DoZoneAction(DrawObjFull *a, u8 b);
void Char_SaveStart(DrawObjFull *a);
void Char_StartMotion(DrawObjFull *a, s16 id, f32 x, f32 y);
void Char_TouchZones(DrawObjFull *a, u8 what, s32 kind);
void Actor_SetTrackRestartMarks();
void Char_SendUpdate(DrawObjFull *a, u8 x);
s32 Char_CheckZonesAndIdle(DrawObjFull *o);

/* The action steps (enemy_action_dispatch_f2.c, player_zone_actions_f2.c, bone_tree_setup_f2.c). */
void run_enemy_action_handler(Thing *t);
s32 handle_zone_action_phase(ActorD *a);
s32 Nav_NearestVisibleNode(const f32 *pos, s32 group);
s32 Nav_NearestNodeFacing(const f32 *pos, s32 group, s32 ang);
s32 check_player_zones_and_idle(DrawObjFull *o);
void tick_enemy_wait_step(Thing *t);

/* Room hooks. */
extern u8 gRoomCameras[];                   /* the room's cameras: [3] is the current one */
extern u8 D_3B3394[];                       /* gRoomCameras + 0x1C4: its cameras, 0x198 bytes an entry */
extern f32 D_007177D0[];                    /* per camera kind: the room's x (pairs with D_007177D4) */
extern f32 D_007177D4[];                    /* per camera kind: the room's z */
/* [0] set when the choice cursor wants drawing, [1] the task that holds it */
extern s32 gJobHooks[];
extern EnemySet gEnemySets[];
extern u8 gOptionsLanguage[];
extern s8 D_00717E38[][2];
extern u8 D_00750EE0[];
extern u8 D_00750F10[];
extern u8 D_00750F30[];
extern u8 D_00750F50[];
void Prompt_DrawBox(s16 x, s16 y, s16 w, s16 h, u32 color);
void PlayerFlag_Put(u32 id, s32 on, u8 player);
void Job_Clear(Job *j);
void Sound_StartEffectTasks();

/* The room hooks (scenario_room_tasks_f2.c, script_job_hooks_f2.c). */
void set_room_offset_from_camera(void);
void draw_choice_cursor(void);
void EnemySet_SetReleased(u8 id, u8 variant, s8 value);
void start_room_scenario_sound(Thing *t);
void hold_flag_job_while_character_flagged(Job *j, DrawObjFull *a);

#endif
#elif defined(UPSTREAM_F2_PORT)
/* FILE 2 ONLY | include > actor_steps_f2.h */
#ifndef ACTOR_STEPS_F2_H
#define ACTOR_STEPS_F2_H

/* File 2's small action-step functions that the game calls through tables (enemy actions, character action phases)
   and the room hooks that scripts and the room's jobs call. Used by enemy_action_dispatch_f2.c,
   player_zone_actions_f2.c, bone_tree_setup_f2.c, scenario_room_tasks_f2.c and script_job_hooks_f2.c. */

#include "common.h"
#include "object.h"
#include "actord.h"
#include "actor_f2.h"
#include "job.h"
#include "capcom/model_2.h"
#include "options.h"
#include "room.h"
#include "enemy.h"
#include "thing.h"

/* Enemy actions. */
extern void (*gEnemyActionHandlers[])(Thing *t);      /* per action: the handler */
typedef struct {
    f32 speed;
    u8 unk4[8];
} ActorSpeed;
extern ActorSpeed gEnemySpeeds[];           /* per speed row (Enemy.speedRow) */
s32 Enemy_IsRunByThisMachine(Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void Zombie_StartWander(Thing *t);

/* Character action phases. */
s32 Char_DoZoneAction(DrawObjFull *a, u8 b);
void Char_SaveStart(DrawObjFull *a);
void Char_StartMotion(DrawObjFull *a, s16 id, f32 x, f32 y);
void Char_TouchZones(DrawObjFull *a, u8 what, s32 kind);
void activate_actor_animation_track_banks();
void serialize_actor_state_message_candidate(DrawObjFull *a, u8 x);
s32 Char_CheckZonesAndIdle(DrawObjFull *o);

/* The action steps (enemy_action_dispatch_f2.c, player_zone_actions_f2.c, bone_tree_setup_f2.c). */
void run_enemy_action_handler(Thing *t);
s32 handle_zone_action_phase(ActorD *a);
s32 init_bone_tree_mode2(const f32 *pos, s32 group);
s32 init_bone_tree_mode1(const f32 *pos, s32 group, s32 ang);
s32 check_player_zones_and_idle(DrawObjFull *o);
void tick_enemy_wait_step(Thing *t);

/* Room hooks. */
extern u8 gRoomCameras[];                   /* the room's cameras: [3] is the current one */
extern u8 D_3B3394[];                       /* gRoomCameras + 0x1C4: its cameras, 0x198 bytes an entry */
extern f32 D_007177D0[];                    /* per camera kind: the room's x (pairs with D_007177D4) */
extern f32 D_007177D4[];                    /* per camera kind: the room's z */
/* [0] set when the choice cursor wants drawing, [1] the task that holds it */
extern s32 gJobHooks[];
extern EnemySet gEnemySets[];
extern u8 D_003065CD[];
extern s8 D_00717E38[][2];
extern u8 D_00750EE0[];
extern u8 D_00750F10[];
extern u8 D_00750F30[];
extern u8 D_00750F50[];
void emit_grid_sized_rectangle_from_signed_coordinates_candidate(s16 x, s16 y, s16 w, s16 h, u32 color);
void PlayerFlag_Put(u32 id, s32 on, u8 player);
void Job_Clear(Job *j);
void Sound_StartEffectTasks();

/* The room hooks (scenario_room_tasks_f2.c, script_job_hooks_f2.c). */
void set_room_offset_from_camera(void);
void draw_choice_cursor(void);
void func_0057D6F0(u8 id, u8 variant, s8 value);
void start_room_scenario_sound(Thing *t);
void hold_flag_job_while_character_flagged(Job *j, DrawObjFull *a);

#endif

#else
#ifndef ACTOR_STEPS_F2_H
#define ACTOR_STEPS_F2_H

/* File 2's small action-step functions that the game calls through tables (enemy actions, character action phases)
   and the room hooks that scripts and the room's jobs call. Used by enemy_action_dispatch_f2.c,
   player_zone_actions_f2.c, bone_tree_setup_f2.c, scenario_room_tasks_f2.c and script_job_hooks_f2.c. */

#include "common.h"
#include "object.h"
#include "actord.h"
#include "actor_f2.h"
#include "job.h"
#include "capcom/model_2.h"
#include "options.h"
#include "room.h"
#include "enemy.h"
#include "thing.h"

/* Enemy actions. */
extern void (*gEnemyActionHandlers[])(Thing *t);      /* per action: the handler */
typedef struct {
    f32 speed;
    u8 unk4[8];
} ThingSpeed;
extern ThingSpeed gEnemySpeeds[];           /* per speed row (Enemy.speedRow) */
s32 Enemy_IsRunByThisMachine(Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void Zombie_StartWander(Thing *t);

/* Character action phases. */
s32 Char_DoZoneAction(ActorD *a, u8 b);
void Char_SaveStart(ActorD *a);
void Char_StartMotion(ActorD *a, s16 id, f32 x, f32 y);
void Char_TouchZones(ActorD *a, u8 what, s32 kind);
void activate_actor_animation_track_banks(ActorD *a);
void serialize_actor_state_message_candidate(ActorD *a, s32 x);
s32 Char_CheckZonesAndIdle(DrawObjFull *o);

/* The action steps (enemy_action_dispatch_f2.c, player_zone_actions_f2.c, bone_tree_setup_f2.c). */
void run_enemy_action_handler(Thing *t);
s32 handle_zone_action_phase(ActorD *a);
s32 init_bone_tree_mode2(EmBone *bones, s32 skel);
s32 init_bone_tree_mode1(EmBone *bones, s32 skel, s32 unused);
s32 check_player_zones_and_idle(DrawObjFull *o);
void tick_enemy_wait_step(Thing *t);

/* Room hooks. */
extern u8 gRoomCameras[];                   /* the room's cameras: [3] is the current one */
extern u8 D_3B3394[];                       /* gRoomCameras + 0x1C4: its cameras, 0x198 bytes an entry */
extern f32 D_007177D0[];                    /* per camera kind: the room's x (pairs with D_007177D4) */
extern f32 D_007177D4[];                    /* per camera kind: the room's z */
/* [0] set when the choice cursor wants drawing, [1] the task that holds it */
extern s32 gJobHooks[];
extern EnemySet gEnemySets[];
extern u8 D_003065CD[];
extern s8 D_00717E38[][2];
extern u8 D_00750EE0[];
extern u8 D_00750F10[];
extern u8 D_00750F30[];
extern u8 D_00750F50[];
void emit_grid_sized_rectangle_from_signed_coordinates_candidate(s16 x, s16 y, s16 w, s16 h, u32 color);
void PlayerFlag_Put(s32 id, s32 on, u8 player);
void Job_Clear(Job *j);
void func_005AAE20(u8 *p);

/* The room hooks (scenario_room_tasks_f2.c, script_job_hooks_f2.c). */
void set_room_offset_from_camera(void);
void draw_choice_cursor(void);
void func_0057D6F0(u8 id, u8 variant, s8 value);
void start_room_scenario_sound(Thing *t);
void hold_flag_job_while_character_flagged(Job *j, DrawObjFull *a);

#endif

#endif
