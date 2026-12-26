/* BOTH GAMES | include > game_phases_decls.h */
#ifndef GAME_PHASES_DECLS_H
#define GAME_PHASES_DECLS_H

#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "object.h"
#include "options.h"
#include "game.h"
#include "relation.h"
#include "room.h"
#include "thing.h"
#include "talkcond.h"
#include "item.h"
#include "effect.h"
#include "zone.h"
#include "vu0.h"
#include "task.h"
#include "savedtarget.h"
#include "job.h"
#include "camera.h"
#include "src/game/game_flow/room_change/game_phases.h"

extern u16 D_0023BBA0;
extern GameState *D_0023BEA0;
extern s32 D_0023BE9C;
extern u8 D_0023C290;
extern s8 D_0048C029[];
extern u8 D_825400[];
void func_822300(void);
s32 func_822330(void);
s32 refresh_joined_player_flags(void);
s32 count_nonempty_peer_roster_slots(void);
void save_players_to_boot_info(s32 a);
extern u8 D_0048BF89[];
extern u8 D_0048BF8B[];

#define RAMP_CHANNEL2 VER(1, 0)   /* File 2 ramps channel 0 twice */

#define STOP_CHANNEL_A VER(1, 0)   /* File 2 stops channels 0 and 1, not 1 and 2 */

#define STOP_CHANNEL_B VER(2, 1)

extern s8 D_0048BF88[];

extern u8 D_0035FFFF[];

extern u8 D_0035FFFB[];         /* the scenario the message goes on to */
extern u8 D_0035FFFF[];

void close_sound_bank_loader(void);

void configure_stream_channel_level_ramp(s32, s32, s32);

void run_pending_player_resets(void);

s32 func_001BB080(void);

s32 stop_stream_channel(s32);

void func_0034C200(void);

void Msg_BeginNext(void);

void MsgPlay_UpdateActors(u8 a);


void Players_RunTransition(void);

void Players_FinishFaces(void);

void service_active_category_ten_model_records_in_fixed_sixteen_slot_bank(void);

void MsgPlay_End(void);

void CharModel_ClearSlot(s32 slot, DrawObjFull *obj);

void release_motion_family0(void);

void load_actor_weapon_sound_bank_sync(DrawObjFull *obj);


#endif
