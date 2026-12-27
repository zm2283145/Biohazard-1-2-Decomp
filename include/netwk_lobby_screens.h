/* BOTH GAMES | include > netwk_lobby_screens.h */
#ifndef NETWK_LOBBY_SCREENS_H
#define NETWK_LOBBY_SCREENS_H
/* NETWK.BIN: the types, globals and functions that the lobby's screen files share (rooms and floors, friends and mail,
   accounts and records, chat, menus). */
#include "common.h"
#include "capcom/types_4.h"
#include "capcom/sk_g.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_ver.h"

extern s8 gMemberRequestResult[];
extern s32 D_0023C1D0, D_0023C1CC;
typedef struct { s16 a, b, c; } InetRetry; /* retry count and two cleared values */
extern InetRetry gInetRetry;
extern s8 D_0023C1F0;
extern s16 D_0023C1EC;
extern s8 gBrowserKeepAccount;
void AccountPage_Start(void);
extern s32 D_0023C1E4;
extern s8 D_0062E6C8[], D_0062E6C9[], D_0062E6CA[], D_0062E6CB[];
extern void *D_005DDD1C[];
extern u8 D_0023C200[8], D_008B8F00[], gLobbyRecord[];
extern s8 D_0023C1E0;
#define NULL 0
extern u8 D_006A7D50[], gAccountScreensState[];
extern s8 gLobbyScreen[];
u8 *allocate_first_free_overlay_callback();
extern s8 D_0062E65A[];
extern u8 D_0062E246[];
extern s8 D_0062E231[];
typedef struct { u16 id; u8 val; u8 pad[9]; } IdEntry;
extern IdEntry gNpcIdRecords[];
/* The lobby entry selection (gLobbySelection). */
typedef struct {
    u8 unk0;
    u8 unk1;
    s8 unk2;
    u8 unk3;
    u8 unk4[2];
    s8 unk6;
    u8 unk7[0x18 - 7];
    s32 unk18;
} NetLobbySel;
extern NetLobbySel gLobbySelection[];
/* A friend row seen by its first key byte, which tells whether the row is used (the key is at NET_KEY_OFS). */
#if NET_KEY_OFS
typedef struct { u8 pad0[NET_KEY_OFS]; s8 used; u8 pad1[NET_FRIEND_SIZE - 1 - NET_KEY_OFS]; } ObSlot30;
#else
typedef struct { s8 used; u8 pad1[NET_FRIEND_SIZE - 1]; } ObSlot30;
#endif
#include "netwk_list_name.h"
typedef struct { u8 unk0[F2_WEST(0x18, 0x20)]; s32 unk18; u8 unk1C[0x14 + F1_US(0, 8)]; } ObUser30b;  /* the id is 16 bytes on the US and PAL discs of File 2 */
extern ObUser30b D_006A7330[];
extern s16 gAnnexPlayerCount[];
typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkC;
    u32 unk10;
    u32 unk14;
    u8 unk18;
    u8 unk19;
    u8 unk1A;
} NetPadState;
extern NetPadState gNetPad;
extern u8 D_0023C1C0;
void update_chat_row_markers(s8 *);
extern s8 D_002193E9[];
extern u8 D_0023B7C8[8];
extern char **D_005DE1F4[];
typedef struct { s16 unk0; s16 unk2; u8 unk4; s8 unk5; u8 unk6[2]; s32 unk8; } NetRowDef;
typedef struct { s16 a, b; } NetRowSize;
extern NetRowDef *D_0023B7D0[2];
extern NetRowSize D_005E9710[];
extern u8 D_0062EBB4[], D_0062EBB0[];
void release_overlay_callback_record();
typedef struct { char name[NET_ID_LEN]; char comment[0x10]; s32 unk18; u8 unk1C[0x14]; } NetFriendRow;
s32 find_first_name_row(NetListName *, u8, char *);
extern s8 gNetFrontStep3[], gNetFrontStep4[];
extern u8 gLobbyList[];
void NetFront_ResetBackground(u8 *);
void Lb_mix_init_member(void);
typedef struct { s16 a, b, c; } NetTabDef;
extern NetTabDef D_005E97B0[];
void spawn_menu_widgets_from_table();
extern u8 D_005E97D8[];
/* Step 1 of joining a room: the plaza list's cursor (unk444, unk445); circle goes on by the chosen plaza's state
   (D_0062960E): 3 to room entry, 1 to the plaza, else the state's prompt (D_005E97D8); cross goes back. */
extern NetListLine *D_005DDFC0[];
extern u16 D_0062DB5E[];
extern s8 gChatFocus[];
extern char D_005FA380[], D_005FA388[];
s32 Chat_CanSend(char *);
void spawn_room_entry_widgets();
void CharChoice_Build(u8 *w);
void alloc_room_browser_rows();
extern NetRowFlag D_0062960E[];
extern s8 gModalCloseId[], D_0062E66E[];
void clear_task_busy_flag(u8 *);
void SoftKeyboard_exit(void);
/* Waits out the chosen room: when its scenario (attribute bits 20-23) is not ours, says so and goes back to the
   list. */
extern u8 D_00306645[];
extern u8 D_003065A1[];
s32 wait_request_or_leave();
void Room_RequestLeave(void (*)());
void create_modal_for_tagged_text();
typedef struct { s16 x, y; } NetRowPos;
extern NetRowPos D_005E9800[];
extern s8 D_0062E674[];
extern NetRowFlag D_0062960F[];
extern u8 D_0062DCC2[];
/* views of the room list's entries (0x15C bytes) at their members' addresses */
extern NetRoomAttr D_00629614[];
/* match: the function returns s8; its callers here were built against this declaration. */
s32 read_profile_signed_mode_byte(void);
extern WidgetDef *D_005E9A00[], D_005E9820[];
extern NetMenuPos D_005E9A10[];
extern u8 gNetFrontServerMessage[];
void cnLBS_Get_RoomProperty(u16, s32 *);
/* where the room entry dialog's widgets go, by the dialog's step: position, frame and lit frame */
typedef struct {
    s16 x;
    s16 y;
    s16 frame;
    s16 lit;
} NetDlgFrame;
extern NetDlgFrame D_005E9A50[], D_005E9A98[];
extern u8 D_0062EB08[];
/* match: the steps (gNetFront + 0x8D7/0x8D8) read through a byte view, so every store through w reloads them */
extern u8 D_0062EB07[];
extern s16 D_0062E234[];
extern NetListEntry D_0062E24A[];
extern char **D_005DE1F0[], **D_005DE1EC[], D_005FA508[], D_005FA4D8[], D_005FA4D0[], D_005FA4F0[];
typedef struct { u8 unk0[4]; u8 unk4[8]; u32 unkC[4]; } NetUnlocks;
extern NetUnlocks gSystemSave;
s32 FrontEnd_HandleRequests(u8 *);
void run_member_page(u8 *);
void service_member_lookup_modal(u8 *);
void func_005A9930(u8 *);
extern u8 D_005FFF52[], D_005FFF92[], D_005FFF41[];
extern NetPlazaInfo PlazaInfo[];
void cnLBS_Read_RoomMemberList(u16, void (*)());
void cnLBS_Read_RoomRuleAllocation(u16, void (*)());
void snapshot_area_data_block(u16, void *);
void start_request_timeout(void);
s32 cursor_nav_byte(s8 *, s32, s32);
void ChatWindow_DrawRows(s32);
void Room_RequestTiming();
void Room_FillOwnRecord();
extern u16 D_0062E66A[], D_0062E682[], D_0062E684[];
extern s8 D_0062E680[];
void Lobby_AskMatchEntry(s32, void (*)(void));
void build_joined_room_summary(NetFrontWork *);
void build_joined_room_detail_panels_and_menu(NetFrontWork *);
void RoomListMenu_Run();
s32 MemberView_Step();
void *memcpy(void *, const void *, int);
/* a view of the room list's member counts at their address */
typedef struct { u16 v; u8 pad[0x15A]; } NetRoomCount;
extern NetRoomCount D_0062960A[];
s32 cnLbc_CheckInFloorOrder(s32);
extern s32 gScreenWorkMem[];
extern u8 D_0062EB7E[], D_0062EB7D[];
void AnnexCount_OnResult();
extern s16 D_0023C1C8;
extern s32 gRoomRestTime[];
void func_005AB360(void);
void Caption_Spawn(s32, s32, void *);
void alloc_chat_row_marker_cbs(u8);
void Widget_PickPicture();
void draw_room_time_or_short_time_warning();
void select_preview_icon();
extern s8 D_006A72B0[];
extern s16 D_005E9AD0[];
extern s8 gMemberLineCount[];
/* a friend screen's menu state */
typedef struct {
    s8 screen;                      /* 0x00 */
    s8 step;                        /* 0x01 */
    s8 sub;                         /* 0x02 */
    u8 unk3[3];
    s8 cursor;                      /* 0x06 */
    u8 unk7[3 + BY_GAME(0, 1)];
    s8 unkA;                        /* 0x0A: a yes/no cursor */
    u8 unkB;
    u8 unkC;
    u8 unkD[0x18 - 0xD - BY_GAME(0, 1)];
    s32 wait;                       /* 0x18 */
} NetFriendMenu;
extern s8 D_0062E673[];
extern u8 tmp_friend_data[];
s32 count_nonempty_names(ObSlot30 *, u8);
void SoftKeyboard_pos_set(f32, s16);
void SoftKeyboard_set(s32, u8, u16, char *);
s32 SoftKeyboard_move();
s32 input_confirm_pressed(void);
s32 input_cancel_pressed(void);
extern u8 gNetUsbMods[], gNetUsbKey[], ClassInfo_by39[], gLobbyArea[], gLobbyFloor[];
extern s8 gNetFrontAwaitedRequest[], D_0062EB02[];
extern u8 D_0062F1D6[];
extern u16 D_0062F1D8[], D_0062F1DA[];
void enter_screen_mode(s32);
void cnLBS_Get_ServerMessage(void *);
extern u16 D_0062F1DC[];
extern s8 gNetFrontStep[], gNetFrontStep2[];
extern u8 D_0062F1DF[], D_0062F1E0[];
void init_joined_room_frontend_plain(void);
extern s16 D_005E9C20[], D_005E9C1C[];
/* The friend list's cursor widgets (w->unk3 0: the arrow, 1: the lit arrow, 2 and up: the row marks), while the list
   has entries (D_0062EB05); D_0062EB06 is the row chosen. */
extern void *D_005DDD14[];
extern s16 D_005E9C10[];
extern char **D_005DE200[], **D_005DE1FC[], D_005FA7E8[], D_005FA7D8[], D_005FA7E0[];
void *memset(void *, s32, u32);
extern s8 D_0062EB0C[];
extern char D_0062F13A[], D_0062F142[];
extern s16 D_005E9C00[][2];
extern char **D_005DE23C[], **D_005DE234[], **D_005DE240[], D_0062FC0C[];
int strcmp(const char *, const char *);
extern s16 D_005E9C30[];
extern u8 D_0062EB05[];
extern s16 D_005E9C50[], D_0062EB14[];
extern NetListLine *D_005DDFD0[];
extern char **D_005DE1D4[], D_005FA818[], D_005FA828[], D_005FA808[];
extern s16 D_005E9C40[];
extern f32 kTwoPi;
extern s16 D_0023B800[4], D_005E9C60[];
void enable_special_black_overlay_pass(void);
extern s8 D_00630E54[], gNetFront[], D_0062EB06[], *D_005DDFD8[];
extern char D_005FA838[], D_005FA840[], *D_005DE358[];
char *get_scenario_name(s32);
char *get_alternate_character_name(s32);
s32 lookup_id_to_index(s32);
extern u8 D_005FFF42[];
extern char **D_005DE1E4[], **D_005DE254[], **D_005DE264[], **D_005DE1E8[], **D_005DE250[], D_005FA848[];
extern s16 gLobbyDialogGrow[];
char *resolve_profile_record_name(s8);
extern s16 gLobbyTcpStatus[];
extern u16 D_0031E83A[];
extern s32 gLobbyRecvSize, gLobbyRecvGot;
extern u8 gLobbyRecvHdrDone, gLobbyRecvPart;
extern s16 D_0023C204, D_0023C206, D_0023C202;
extern u16 D_0023C1D4, D_0023C1D8;
extern u8 D_006A7C90[0x40];
extern s32 gConnSocket[];
s32 CpInetTcpAbort(s32);
s32 CpInetTcpDelete(s32*);
char *strncpy(char *, const char *, int);
extern s8 D_0023C0B4;
extern u8 D_0062E752[], D_31F843[];
/* The packet being built for the lobby server: its length, header and body. */
typedef struct { u16 len; u8 unk2[2]; u8 head[0xC]; u8 body[1]; } NetSendWork;
extern NetSendWork send_work;
extern u8 recv_work[], recv_header[], D_008B5BC1[];
extern s32 D_008B910C[];
void cnLbc_Init_NgServerId(void);
/* one entry of the connection settings' account list (0x14 bytes) */
typedef struct {
    char name[0xC];
    u8 unkC[2];
    u16 unkE;                       /* 0x0E: the account record's field at 0x2522 */
    u16 unk10;                      /* 0x10: its field at 0x266C; 0 for an unused entry */
    u16 unk12;                      /* 0x12: unk10 - unkE, at least 0: the list is sorted by it */
} NetAccount;
extern NetAccount D_008B8FD0[];
extern u8 D_008B90A6[];
/* Takes the account D_008B90A4 picks: 0 when it is unused or (with D_008B90A6) already in the list at D_008B8F00, else
   copies it (to D_008B8EE0) and its settings (to D_008B90AC) and returns 1. */
extern u8 gAccountCount;
extern u8 D_008B8EE0[], D_008B90A4[];
extern char gAccountTexts[];
extern u8 gAccountList[];
s32 strncmp(const char *, const char *, u32);
extern u8 gLobbyEntryKind[], D_0023C290;
void Movie_PlaySmallLoop();
void fade_screen_in(s32, s32);
void fade_screen_out(s32, s32);
s32 is_fade_idle(void);
void Movie_EndAndLoadFont(void);
void stop_music(void);
void FrontEnd_ClearFade(void);
typedef struct { s16 id; u8 unk2[6]; void (*fn)(void); } NetNodeDef;
extern NetNodeDef D_005E9C90[];
void spawn_room_header_widget(s32);
extern s8 D_006A7CD0[][2], D_0023C1DC, D_008B90A3[];
s32 input_pressed(s32);
void request_bank12_sound_by_event(s32);
void create_modal_with_choice_cursor(s32, void *);
void request_modal_close_by_id_or_all_marker(s8);
extern char *D_0023B808[2], **D_005DE2E0[], **D_005DE1DC[], **D_005DE2E4[], D_005FA928[];
void draw_tagged_text_default_font(f32, f32, f32, u8 *);
u32 strlen(const char *);
extern u8 gBrowserTopMode;
extern s8 D_0023C1E8;
extern struct BrowserState *gBrowserState;
extern char D_008B5BCC[], D_005FA930[], gBrowserStartUrl[], D_008B5CCD[];
extern s32 gOptionsWorkMemory[];
void InetDisconnect_Start(void);
void AccountScreens_Restart(void);
void clear_overlay_callback_pool(void);
char *strcpy(char *, const char *);
extern s16 D_008B90A8[];
extern s8 D_008B90AB[], D_008B90A7[], D_008B90AA[];
extern u8 *lpSKey;
extern char gSymbolStartText[];
extern u8 kouhogun[];
void ui_draw_set_color(s16);
void ui_draw_set_size(s32);
void draw_lobby_text(s32, s32, s8, void *);
extern u8 D_005FAB20[], D_005FAB50[], D_005FAB60[];
extern s8 D_0062EB7B[];
extern s16 D_0062E774[];
extern s8 gNetFrontSubStep[];
void invoke_overlay_callbacks(void);
extern s16 D_005E9C80[][2];
extern s8 D_0062EBAE[];
extern s16 D_0023C1C4;
extern u8 *D_0023B7F8[2];
extern s16 D_005E9BE0[][2];
s32 Menu_MoveListCursor();
extern u8 *D_005E9F60[];
extern s16 D_005E9F78[][2];
u8 *alloc_menu_widget_obj();
int sprintf(char *, const char *, ...);
extern char D_005FA5D0[];
extern void **D_005DE2D4[], **D_005DE2D0[];
extern s16 D_0023B7E8[2][2], D_0023B7F0, D_005E9760[];
extern char D_005FA1B0[], D_005FA1D0[];
extern u8 gNetCommonStep[], D_0068C600[], gNetcnfSessionOpen[];
extern s8 D_0062EB40[];
extern s16 D_0062EB50[];
extern s8 gNetReadyFlag[];
extern s32 gNetCommonFlags[];
extern u8 gNetCommonSub[], D_0068C5F3[], D_0068C602[], D_0068C605[], D_0068C5FC[];
extern s32 D_0023C0B0;
extern char D_0068C678[], D_005F8090[];

extern s8 gModalCloseId[];
s32 func_005A8E20(char *);
void Room_RequestLeave(void (*)());
s32 FrontEnd_HandleRequests(u8 *);
void func_005A8650(s32);
void Room_RequestTiming();
void Room_FillOwnRecord();
void RoomListMenu_Run();
s32 MemberView_Step();
void AnnexCount_OnResult();
void Caption_Spawn(s32, s32, void *);
void Widget_PickPicture();
void Movie_PlaySmallLoop();
void Movie_EndAndLoadFont(void);
void FrontEnd_ClearFade(void);
void InetDisconnect_Start(void);
void func_005BC9E0(void);
#endif
