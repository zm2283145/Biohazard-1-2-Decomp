/* BOTH GAMES | include > end_of_netwk_short_externs.h */
#ifndef END_OF_NETWK_SHORT_EXTERNS_H
#define END_OF_NETWK_SHORT_EXTERNS_H

#include "common.h"
#include "netwk_arealist.h"
#include "netwk_front.h"
#include "netwk_ext_decls.h"
#include "sprite2d.h"
#include "net_level1_settings_f2_decls.h"
#include "character_portrait_f1_decls.h"

extern s8 gNetFront[];
extern s8 gNetFrontStep3[];
extern u8 gNetFrontAwaitedRequest[];
void stop_three_stream_channels(void);
void load_start_sound_bank(void);
void Vram_DeleteAllTextures(void);
void clear_saved_session_record(u8 i);
void Frame_RunSystemFrames(s32);
void Movie_Destroy(void);
s32 disabled_feature_query_zero();
void request_bank_twelve_sound_by_event(s32);
void CharSelect_Draw(NetSelectWork *s);
extern s16 D_005ED2E0[2][5];     /* where the costume pictures go: with one costume, with more */
extern s16 D_005ECDB0[5][3];     /* the five text lines' place and letter size */
extern char *D_005ECD10[];       /* five lines of text for each character */
extern char *D_005ECD00[];       /* the costumes' names */
extern s16 D_0023B8E8[2];        /* where the costume's name goes */
extern UiDef D_005ECF38[];
void NetSelect_DrawPictures(NetSelectWork *s, UiElem *e, s32 n);
void set_active_font_draw_order(s32 z);
void set_active_font_palette_index(s32 clut);
void set_font_square_size(s32 size);
void set_active_font_cursor_xy(s32 x, s32 y);
void set_active_font_packed_rgba(u32 color);
void draw_text_at_cursor(char *s);
void set_background_colour(s32 i);
void load_selection_textures_key_4200(s32 *offsets, s32 *tex, s32 n);
extern u32 D_005ED250[], D_005ED300[];
void load_font_and_start_text_list(u32 mode);
void reset_to_frontend_mode_11();
extern NetPlazaInfo PlazaInfo[];
void NetFront_ResetBackground(u8 *);
void start_request_timeout(void);
void build_play_statistics();
s32 cnLbc_CheckInFloorOrder(s32);
s32 cnLBS_Read_RoomAllocation();
int cnLBS_RoomCreate(u16 id, void (*done)());
int cnLBS_Read_RoomRuleAllocation(int room, int cb);
int cnLBS_Set_RoomProperty(int property, int cb);
int snapshot_area_data_block();
s32 create_slot_sm_arm();
void func_005D3010(NetResult);
void RoomRules_OnResult(NetResult);
void func_005D3170(void);
void func_005D31C0(void);
void func_005D2EA0(void);            /* File 2's answers for the same two requests */
void func_005D2EF0(void);
extern u8 D_005FFF41[], D_005FFF94[], D_005FFF52[];
void fade_screen_in(s32, s32);
s32 input_pressed(s32);
extern u8 gNetFrontAwaitedRequest[];
extern u8 gNetFrontAwaitedRequest[];
extern u8 gNetFrontServerMessage[];
void enter_screen_mode(s32);
extern u8 D_0062EB7E[];
s32 cnetGet_Room_LastRecvNumber(u16 *);
extern u8 gLobbyFloor[];
extern NetPlazaMark D_006294A6[];
s32 flReloadTexture(s32 n, s32 *handles);
void Movie_EndAndLoadFont(void);
extern u8 CNFile[];
void *memcpy(void *, const void *, unsigned int);
char *strcpy(char *, const char *);
extern u8 tmp_friend_data[];
s32 SaveNetFile_ForLobby(void);
int strcmp(const char *, const char *);
void *strncpy(void *dst, const void *src, u32 n);
extern s8 gLobbyCount[];
void start_request_timeout(void);
void Movie_EndAndLoadFont(void);
void fade_screen_in(s32, s32);
s32 cnLbc_CheckInFloorOrder(s32);
int cnLBS_LobbyEntry();
int cnLBS_Read_RoomAllocation();
extern s8 gNetFront[], gNetFrontStep[], gNetFrontStep2[], gNetFrontStep3[], gNetFrontStep4[];
extern u8 gLobbyArea[], gLobbyFloor[];
extern u8 D_00306645[], D_005FFF42[];
extern s8 gNetFront[], gNetFrontStep2[], gNetFrontStep3[];
extern u8 gNetFrontServerMessage[], D_0062DCC2[];
extern s8 gNetFront[], gNetFrontStep2[], gNetFrontStep3[], gNetFrontStep4[];
extern u8 gNetFrontServerMessage[], D_0062DCC2[];
extern u16 D_0062E682[], D_0062E684[];
extern s16 D_005ED2C2[], D_005ED2C8[], D_005ED2CA[];
extern u8 D_006BF0C0[], D_006BF0D0[];
typedef struct { s16 x; s16 y; } NetSlotPos;
/* The work of the screen that opens with the title pictures (pointed to by D_003065FC): the lobby's smaller copy of
   the title screen's work (title.c's TitleWork). */
typedef struct {
    u8 unk0[0x14];
    s8 step;                    /* 0x14 */
    u8 unk15;
    s8 picStep;                 /* 0x16: the pictures' step (DemoWork_StepPictures) */
    u8 unk17[0x3C - 0x17];
    u8 visible[4];              /* 0x3C */
    u8 unk40[0x4C - 0x40];
    s32 itemTex[4];             /* 0x4C: each picture's texture */
    u8 unk5C[0x8C - 0x5C];
    Sprite2D items[4];          /* 0x8C: the pictures */
    u8 unkDC[0x1CC - 0xDC];
    s16 frames;                 /* 0x1CC */
    s16 unk1CE;                 /* 0x1CE */
    u8 unk1D0[4];
    s32 tex[16];                /* 0x1D4: the common demo textures */
    s32 unk214;                 /* 0x214 */
} NetBootWork;
extern NetSlotPos D_005ED2C0[];
void DemoWork_StepPictures(NetBootWork *);
extern Sprite2D D_005ED384, D_005ED398, D_005ED3AC;     /* the title pictures' places */
extern u8 D_0023B8EC[4];           /* which texture each one uses */
/* One song of the lobby's table, as far as its id. */
typedef struct { s32 id; u8 unk4[20]; } NetSong;
extern NetSong D_005DB040[];
#ifdef VERSION_F2
void FriendTimers_Fill(void);
#endif

#endif
