/* FILE 2 ONLY | include > room_timed_jobs_f2.h */
#ifndef ROOM_TIMED_JOBS_F2_H
#define ROOM_TIMED_JOBS_F2_H

#include "common.h"
#include "game.h"
#include "job.h"
#include "zone.h"
#include "actor_f2.h"
#include "script.h"
#include "player_head_look_f2.h"

typedef struct {
    s32 id[2];
} TwoSounds;

extern TwoSounds D_0024A420;    /* 0x68 and 0x69 */
extern DrawObjFull gPlayers[];
extern u8 D_475080[];    /* by model slot: flags, 0x80 hides it */
extern const Vec3 D_0074FD50;    /* where the sounds play */
extern u32 gEventFlags[];

u16 random_number(s32 n);
s32 Zone_Contains();
void Job_Clear();
s32 is_session_offline();
s32 test_selected_player_BA0_mask20000(void);
u8 resolve_resource_byte_id_table32(u8 id);
void request_bank2_sound_remapped();
void Actor_QueueReaction();
void publish_selected_notification_ID_duration_and_active_record_candidate(u8 n, u16 v);
void close_status_menu();
struct ActorC4View *find_linked_interaction_proxy_kind_one_by_id_candidate();
void dispatch_linked_collision_proxy_callback_from_type_high_bit_candidate();
struct Shot *Shot_CreateAt();

void Job_ShowFiveModelPairs(Job *job);
void Job_PlayTwoChanceSounds(Job *job);
void Job_AlternateTwoSounds(Job *job);
void Job_SendPlayerThroughDoor(Job *job);
void Job_RepeatEffectWhileFlags(Job *job);
void Job_SetFlagIfPlayerInZone(Job *job);

#endif
