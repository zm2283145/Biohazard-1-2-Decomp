#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > send_char_update.h */
#ifndef SEND_CHAR_UPDATE_H
#define SEND_CHAR_UPDATE_H

#include "char_update_msg.h"
#include "npc.h"
#include "object.h"
#include "player_action_30_descriptors_decls.h"
#ifdef VERSION_F2
#include "game_player_f2_decls.h"
#endif

extern Character gPlayers[];

u8 classify_selected_actor_stat_percent(void);
f32 Player_GetVirusPercent(void);
DrawObjFull *func_00634C00(s32 i);
s32 get_first_room_owner(s32 room);
#ifdef VERSION_F2
s32 Char_NeedsPeriodicSync(DrawObjFull *t);
s32 func_00638E50(ActorD *a);
s32 get_session_mode_byte(void);
s32 roll_eight_chances(ActorD *a, u16 weapon, f32 chance);
#endif

#endif

#else
/* BOTH GAMES | include > send_char_update.h */
#ifndef SEND_CHAR_UPDATE_H
#define SEND_CHAR_UPDATE_H

#include "char_update_msg.h"
#include "npc.h"
#include "object.h"
#include "actord.h"

#define Player_GetVirusBandLocal classify_selected_actor_stat_percent
#define Npc_FindInUseByModel func_00634C00
#define Session_SendMessage func_001AF000
#ifdef VERSION_F2
#define Char_IsAiming func_00638E50
#else
#define Char_IsStandingStep test_actor_action_one_substate_admission_set_candidate
#endif

typedef struct {
    s8 used;
    u8 room;
    u8 unk2[VER(0x16, 0x14)];
    s8 x;
    s8 y;
#ifdef VERSION_F2
    u8 unk18[3];
    u8 unk1B;
    u8 unk1C[0x40 - 0x1C];
#else
    u8 unk1A[0x3C - 0x1A];
#endif
} PlacedSlot;

extern Character gPlayers[];
extern u16 D_0023BF0C;
extern PlacedSlot gRoomObjects[32];

u8 Player_GetVirusBandLocal(void);
f32 Player_GetVirusPercent(void);
DrawObjFull *Npc_FindInUseByModel(s32 i);
s32 get_first_room_owner(s32 room);
void Session_SendMessage(s32 to, void *msg, s32 kind, s32 a3);
#ifdef VERSION_F2
extern f32 D_00726F9C[][17];
s32 func_00638BB0(DrawObjFull *t);
s32 Char_IsAiming(ActorD *a);
s32 get_session_mode_byte(void);
s32 roll_eight_chances(ActorD *a, u16 weapon, f32 chance);
#endif

#endif

#endif
