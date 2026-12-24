/* BOTH GAMES | include > game_start_decls.h */
#ifndef GAME_START_DECLS_H
#define GAME_START_DECLS_H

#include "common.h"

extern s8 D_0023C0B4;
extern u8 D_008B9110[];
extern s8 D_0023C234[4];
void enter_lobby_screen_mode_4(void);
s32 resolve_session_profile_blob_workspace(void);
extern s16 D_005ECBE0[];
extern s16 D_005ECBE2[];
extern char D_005FE678[];
extern char D_005FE680[];
extern char D_005FE688[];
extern char D_005FE690[];
extern char D_005FE6A0[];
void NetFront_ResetBackground(u8 *);
s32 FrontEnd_HandleRequests(u8 *);
void fade_screen_out(s32, s32);
void Movie_EndAndLoadFont(void);
void fade_screen_in(s32, s32);
extern s8 gLobbyEntryKind[];
void configure_stream_channel_level_ramp(s32, s32, s32);
void stop_music(void);
void clear_lobby_avatar_slots(void);
void create_modal_for_tagged_text();
s32 input_pressed(s32);
int LobbyReq_EnterLevels(u16 plaza, u16 lobby, u16 room, void (*done)());
void start_music_if_idle(s32);
void enter_screen_mode(s32);
extern s32 D_005DE358[];
void release_overlay_callback_record(void*);
void ui_draw_set_size(s32);
void ui_draw_set_color(s16);
char *get_scenario_name(s32);
s32 lookup_id_to_index(s32);
char *get_alternate_character_name(s32);
void draw_lobby_text(s32, s32, s8, void *);
#ifdef VERSION_F2
extern u8 D_0086BDF0[], D_0086BDF1[];   /* File 2 only: two more bytes of the answer */
s32 PlazaTable_Get(s32);
#endif
#ifdef VERSION_F2
extern s32 D_0086BDEC[];            /* File 2 only: the floor's order at the match's end */
s32 cnLbc_CheckInFloorOrder(s32);
#endif
typedef struct { s16 unk0; u8 pad2[0xA]; } ObWidgetDef;
extern ObWidgetDef D_005ECB80[];
typedef struct {
s16 pos[10];
} NetCardPos;
extern NetCardPos D_005ECC20[];
extern NetCardPos D_005ECC40[];
extern NetCardPos D_005ECC70[];
extern NetCardPos D_005ECCB0[];

extern u32 gOptionsWorkMemory[]; /* the options work memory: a free buffer while no game runs */

void draw_big_text(char *s, s32 x, s32 y, s32 centred, s32 width);

#endif
