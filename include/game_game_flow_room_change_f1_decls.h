/* BOTH GAMES | include > game_game_flow_room_change_f1_decls.h */
#ifndef GAME_GAME_FLOW_ROOM_CHANGE_F1_DECLS_H
#define GAME_GAME_FLOW_ROOM_CHANGE_F1_DECLS_H

#include "common.h"
#include "game.h"

void invalidate_local_registry_ownership(void);
extern u8 D_825400[][3]; /* (online) the players: character, ... */
extern char D_0070AEA0[];
extern char D_0070AEC0[];
extern char D_0070AEE0[];
s32 query_stream_channel_start_ready(s32 a);
void conditionally_release_stream_start_wait(s32 a);
extern u8 *D_00306608[];
extern u8 *D_00306648[];
s32 load_item_message_event_list(u32 addr);
void clear_session_byte_3243CD(void);
void release_scene_caches_variant(void);
void go_to_network_screens_second_task(void);
extern u8 D_0030665B[];
extern GameState *D_0023AAD4;
void func_1CFC50(void);
void func_836F70(void);
s32 func_837040(void);
void func_1C0940(s32 a, s32 b);
s32 func_1C0C20(void);
s32 func_34CA70(void);
s32 func_34B0C0(s32 a);
extern u8 D_006DA330[];
extern char *D_0023AAC8;
extern char *D_0023AACC;
extern s16 D_0023AAA0[4];
extern ScreenSprite D_006D98A8[];
extern ScreenSprite D_006D9580[];
extern ScreenSprite D_006D9688[];
extern ScreenSprite D_006D96A0[];
extern ScreenSprite D_006D9540[];
extern u32 gResultHeadingColor[];
extern GameState *D_0023AAD0;
extern const char D_0070AA00[];
extern const char D_0070AA30[];
extern const char D_0070AA60[];
extern const char D_0070AA90[];
extern s32 D_006DA2F0[];
s32 ResultScreen_RunOnline(void);
void func_1D6CF0(void);
void func_34BBC0(s32 a);
extern u32 gResultTextColor[];
extern ScreenSprite D_006DA0B0[];
extern ScreenSprite D_006DA0BC[];
extern ScreenSprite D_006DA11C[];
extern ScreenSprite D_006DA29C[];
extern ScreenSprite D_006DA2A8[];
extern s16 D_006DA2C0[];
extern s16 D_006DA2C2[];
extern char D_0070ABD0[];
extern ScreenSprite D_006D9C50[];
extern ScreenSprite D_006D9C80[];
extern ScreenSprite D_006D9D58[];
extern u32 D_006D9530[];
extern s16 D_006D9FE0[];
extern s16 D_006DA060[];
extern s16 D_006DA090[];
extern u8 D_0023BEA8[5];
extern u8 D_00389694[];
extern u16 D_00389688[];
extern const char D_0070AB88[];
extern const char D_0070AB90[];
extern const char D_0070AB98[];
void func_34CE90(u8 *out);
f32 Player_GetVirusPercent(void);
void draw_menu_backdrop_and_border(void);

#endif
