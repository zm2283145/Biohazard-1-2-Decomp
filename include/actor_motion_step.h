#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > actor_motion_step.h */
#ifndef ACTOR_MOTION_STEP_H
#define ACTOR_MOTION_STEP_H

/* Shared views, data declarations, and prototypes for character, NPC, and follow-effect steps. */

#include "common.h"
#include "ver.h"
#include "actor.h"
#include "character.h"
#include "npc.h"
#include "enemy.h"
#include "thing.h"
#include "effect.h"
#include "job.h"
#include "object.h"

/* The breathing curve: (value, time) keys, ended by a time of -1. */
typedef struct {
    f32 val;
    f32 t;
} BreathKey;

typedef struct {
    u8 pad0[0x74];
    f32 y;
} BreathJointMat;

typedef struct {
    u8 pad0[0x820];
    BreathJointMat *joints[27];
} BreathModelView;

typedef struct {
    u8 pad0[VER(0xB3C, 0xB54)];
    u32 reqFlags;
    u8 padB40;
    s8 scaleMove;
    u8 subClear;
    u8 padB43[0x21];
    s16 inFrames;
    s16 holdFrames;
    s16 outFrames;
    u8 padB6A[2];
    s16 pitch;
    s16 yaw;
    f32 stepZ;
    union {
        struct {
            s16 turnStep;
            s16 turnPad;
        };
        s32 turnWord;
    };
    s32 moveSteps;
} ScriptedOffsetView;

typedef struct {
    u8 pad0[0xB8];
    f32 scaleY;
} FollowFxScaleY;

typedef struct {
    u8 pad0[3];
    u8 bank;
    u8 pad4[4];
    u8 step;
    u8 keyIdx;
    u8 padA[2];
    s16 frame;
    u8 padE[0x24 - 0xE];
    s16 *keys;
} ColorFadeTask;

typedef struct {
    u8 pad0[4];
    u8 idx;
    u8 group;
    u8 pad6[2];
    u8 step;
    u8 pad9[0x24 - 9];
    Obj250L *target;
    u8 pad28[0x70 - 0x28];
    f32 threshY;
    f32 prevY;
} HeightCrossFx;

extern BreathKey D_006D75A0[];
extern BreathKey D_006D75D0[];
extern f32 kTinyX;
extern f32 D_00239CF0;
extern f32 D_00239D80;
extern s16 D_0023A800[4];
extern u8 D_006D5A50[];
extern u8 D_006D5A60[];
extern u8 D_006D5A80[];
extern s16 *D_0023A908[2];
extern s32 D_00470924[];
#ifndef VERSION_F2
extern u16 D_0023B340[];
extern u16 D_0023B348[];
extern u16 D_0023B350[];
#endif
extern u16 *D_00708208[];
extern f32 D_007081F8[];

typedef struct NpcCycle NpcCycle;

void Actor_QueueReaction(DrawObjFull *o, u8 code);
s32 Npc_GetLifeStatus(Npc *n);
void Npc_UpdateTalkAndLife(Npc *o);
void Npc_StepConversationTurn(Npc *n, NpcCycle *b);
void Npc_WaitForLifeToSettle(Npc *o);
void Npc_StepRestoreSavedPose(Npc *a);
void Npc_SendActionToOthers(Npc *o, u8 kind);
void Player_StepReduced(DrawObjFull *o);
void send_periodic_actions_to_others(Npc *n);
void actor_command_post_update_original_noop(Npc *n);
void queue_actor_message_with_zero_payload(u8 slot);

void Char_LerpBreathNodes(Character *o, s32 step,
        u8 phase);
void Char_StepScriptedOffset(Character *o);
void Task_StepColorFade(void *task);
void Eff_StepFollowCurveSix(Obj250L *p, void *clocksIn);
void Eff_StepFollowCurveSeven(Obj250L *p, void *clocksIn);
void Npc_DispatchCommandStep(Npc *n);
s32 Item_AppendOwnedToBank(s8 bank, u8 *extra, s32 extraCount);
void Job_InitFourTargetPoses(Job *j, Character *o);
void Eff_PlaySoundCrossHeight(Obj250L *fxIn);
void Char_EnterDownOrDead(DrawObjFull *actor, u8 kind);

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > actor_motion_step.h */
#ifndef ACTOR_MOTION_STEP_H
#define ACTOR_MOTION_STEP_H

/* Shared views, data declarations, and prototypes for character, NPC, and follow-effect steps. */

#include "common.h"
#include "ver.h"
#include "actor.h"
#include "character.h"
#include "npc.h"
#include "enemy.h"
#include "thing.h"
#include "effect.h"
#include "job.h"
#include "object.h"

/* The breathing curve: (value, time) keys, ended by a time of -1. */
typedef struct {
    f32 val;
    f32 t;
} BreathKey;

typedef struct {
    u8 pad0[0x74];
    f32 y;
} BreathJointMat;

typedef struct {
    u8 pad0[0x820];
    BreathJointMat *joints[27];
} BreathModelView;

typedef struct {
    u8 pad0[VER(0xB3C, 0xB54)];
    u32 reqFlags;
    u8 padB40;
    s8 scaleMove;
    u8 subClear;
    u8 padB43[0x21];
    s16 inFrames;
    s16 holdFrames;
    s16 outFrames;
    u8 padB6A[2];
    s16 pitch;
    s16 yaw;
    f32 stepZ;
    union {
        struct {
            s16 turnStep;
            s16 turnPad;
        };
        s32 turnWord;
    };
    s32 moveSteps;
} ScriptedOffsetView;

typedef struct {
    u8 pad0[0xB8];
    f32 scaleY;
} FollowFxScaleY;

typedef struct {
    u8 pad0[3];
    u8 bank;
    u8 pad4[4];
    u8 step;
    u8 keyIdx;
    u8 padA[2];
    s16 frame;
    u8 padE[0x24 - 0xE];
    s16 *keys;
} ColorFadeTask;

typedef struct {
    u8 pad0[4];
    u8 idx;
    u8 group;
    u8 pad6[2];
    u8 step;
    u8 pad9[0x24 - 9];
    Obj250L *target;
    u8 pad28[0x70 - 0x28];
    f32 threshY;
    f32 prevY;
} HeightCrossFx;

extern BreathKey D_006D75A0[];
extern BreathKey D_006D75D0[];
extern f32 kTinyX;
extern f32 D_00239CF0;
extern f32 D_00239D80;
extern s16 D_0023A800[4];
extern u8 D_006D5A50[];
extern u8 D_006D5A60[];
extern u8 D_006D5A80[];
extern s16 *D_0023A908[2];
extern s32 D_00470924[];
#ifndef VERSION_F2
extern u16 D_0023B340[];
extern u16 D_0023B348[];
extern u16 D_0023B350[];
#endif
extern u16 *D_00708208[];
extern f32 D_007081F8[];

typedef struct NpcCycle NpcCycle;

void Actor_QueueReaction(DrawObjFull *o, u8 code);
s32 Npc_GetLifeState(Npc *n);
void Command_RouteResult(Npc *o);
void tick_actor_related_record_retry_sequence_candidate(Npc *n, NpcCycle *b);
void poll_actor_command_transition_and_route_primary_state_candidate(Npc *o);
void tick_actor_saved_transform_restore_sequence_candidate(Npc *a);
void pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(Npc *o, u8 kind);
void service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(DrawObjFull *o);
void schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(Npc *n);
void actor_command_post_update_original_noop(Npc *n);
void publish_zero_actor_transition_payload_candidate(u8 slot);

void Char_LerpBreathNodes(Character *o, s32 step,
        u8 phase);
void Char_StepScriptedOffset(Character *o);
void Task_StepColorFade(void *task);
void Eff_StepFollowCurveSix(Obj250L *p, void *clocksIn);
void Eff_StepFollowCurveSeven(Obj250L *p, void *clocksIn);
void Npc_DispatchCommandStep(Npc *n);
s32 Item_AppendOwnedToBank(s8 bank, u8 *extra, s32 extraCount);
void Job_InitFourTargetPoses(Job *j, Character *o);
void Eff_PlaySoundCrossHeight(Obj250L *fxIn);
void Char_EnterDownOrDead(DrawObjFull *actor, u8 kind);

#endif

#else
#ifndef ACTOR_MOTION_STEP_H
#define ACTOR_MOTION_STEP_H

/* Shared views, data declarations, and prototypes for character, NPC, and follow-effect steps. */

#include "common.h"
#include "ver.h"
#include "actor.h"
#include "character.h"
#include "npc.h"
#include "enemy.h"
#include "thing.h"
#include "effect.h"
#include "job.h"
#include "object.h"

/* The breathing curve: (value, time) keys, ended by a time of -1. */
typedef struct {
    f32 val;
    f32 t;
} BreathKey;

typedef struct {
    u8 pad0[0x74];
    f32 y;
} BreathJointMat;

typedef struct {
    u8 pad0[0x820];
    BreathJointMat *joints[27];
} BreathModelView;

typedef struct {
    u8 pad0[VER(0xB3C, 0xB54)];
    u32 reqFlags;
    u8 padB40;
    s8 scaleMove;
    u8 subClear;
    u8 padB43[0x21];
    s16 inFrames;
    s16 holdFrames;
    s16 outFrames;
    u8 padB6A[2];
    s16 pitch;
    s16 yaw;
    f32 stepZ;
    union {
        struct {
            s16 turnStep;
            s16 turnPad;
        };
        s32 turnWord;
    };
    s32 moveSteps;
} ScriptedOffsetView;

typedef struct {
    u8 pad0[0xB8];
    f32 scaleY;
} FollowFxScaleY;

typedef struct {
    u8 pad0[3];
    u8 bank;
    u8 pad4[4];
    u8 step;
    u8 keyIdx;
    u8 padA[2];
    s16 frame;
    u8 padE[0x24 - 0xE];
    s16 *keys;
} ColorFadeTask;

typedef struct {
    u8 pad0[4];
    u8 idx;
    u8 group;
    u8 pad6[2];
    u8 step;
    u8 pad9[0x24 - 9];
    Obj250L *target;
    u8 pad28[0x70 - 0x28];
    f32 threshY;
    f32 prevY;
} HeightCrossFx;

extern BreathKey D_006D75A0[];
extern BreathKey D_006D75D0[];
extern f32 kTinyX;
extern f32 D_00239CF0;
extern f32 D_00239D80;
extern s16 D_0023A800[4];
extern u8 D_006D5A50[];
extern u8 D_006D5A60[];
extern u8 D_006D5A80[];
extern s16 *D_0023A908[2];
extern s32 D_00470924[];
#ifndef VERSION_F2
extern u16 D_0023B340[];
extern u16 D_0023B348[];
extern u16 D_0023B350[];
#endif
extern u16 *D_00708208[];
extern f32 D_007081F8[];

typedef struct NpcCycle NpcCycle;

void Actor_QueueReaction(DrawObjFull *o, u8 code);
s32 Npc_GetLifeState(Npc *n);
void Command_RouteResult(Npc *o);
void tick_actor_related_record_retry_sequence_candidate(Npc *n, NpcCycle *b);
void poll_actor_command_transition_and_route_primary_state_candidate(Npc *o);
void tick_actor_saved_transform_restore_sequence_candidate(Npc *a);
void pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(Npc *o, u8 kind);
void service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(DrawObjFull *o);
void schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(Npc *n);
void actor_command_post_update_original_noop(Npc *n);
void publish_zero_actor_transition_payload_candidate(u8 slot);

void Char_LerpBreathNodes(Character *o, s32 step, u8 phase);
void Char_StepScriptedOffset(Character *o);
void Task_StepColorFade(void *task);
void Eff_StepFollowCurveSix(Obj250L *p, void *clocksIn);
void Eff_StepFollowCurveSeven(Obj250L *p, void *clocksIn);
void Npc_DispatchCommandStep(Npc *n);
s32 Item_AppendOwnedToBank(s8 bank, u8 *extra, s32 extraCount);
void Job_InitFourTargetPoses(Job *j, Character *o);
void Eff_PlaySoundCrossHeight(Obj250L *fxIn);
void Char_EnterDownOrDead(DrawObjFull *actor, u8 kind);

#endif

#endif
