/* BOTH GAMES | include > online_lobby_network_settings_decls.h */
#ifndef ONLINE_LOBBY_NETWORK_SETTINGS_DECLS_H
#define ONLINE_LOBBY_NETWORK_SETTINGS_DECLS_H

#include "common.h"
#include "netwk_yn.h"

s32 Yn_NetcnfMenuMove(void);
extern s32 D_0023C228;
extern s32 D_0023C22C;
extern u8 D_0035EF00[];
extern s16 gNetCommonTimer[];
extern s16 gNetCommonCursor[];
void Ncm_err_mssage_disp_req(u8 id);
void Ncm_menu_disp_req(u8 id);
void Ncm_mssage_disp_req(u8 id);
void Ncm_spr_BG_set(void);
void Ncm_spr_CON_AN_set(s32 unused);
void Ncm_spr_PRG_BAR_set(void);
void Ncm_spr_SVAE_GAME_set(void);
void Ncm_spr_TITLE_set(void);
void Ncm_spr_kill(u32 flag);
void Ncm_spr_kill_all(void);
void Ncm_spr_kill_all_ex_BG(void);
void Ncm_spr_set_diarog_b(void);
void Ncm_spr_set_diarog_m(void);
void Net_McWorkInit(void);
int Net_fade_check(void);
s32 Net_fade_execute(s16 id, s32 frames, s16 in);
void Net_fade_kill(void);
void Net_setBGcolor(void);
/* File 2: the DNAS program's connection steps (NETDNAS.BIN, inetdnas2_f2.c), called from the network start. */
s32 InetDNAS2ConnectGetError(void);
s32 InetDNAS2ConnectNetStart(); /* match: no parameter list: ms_net_patch_set calls this address with five
                                   arguments while the installer (INSDNAS.BIN) is the program loaded there */
s32 InetDNAS2ConnectInstall();
void Net_work_init_all(void);
s32 check_option_flags(s8 *p);
void check_sum_set_cn_file(u8 *settings);
void clear_keyboard_shown(void);
s32 close_net_screens_when_ready(void);
void clr_set_work(void);
void draw_screen_pictures(void);
void draw_settings_screen(void);
void draw_step_part(void);
void end_settings_screens(void);
s32 func_0058E1D0(void);
extern s32 gNetCommonFlags[];
void go_to_settings_screen(s8 v);
s32 is_cancel_pressed(void);
s32 is_card_slot_lost(void);
s32 is_confirm_pressed(void);
void load_net_pictures(s32 *first, s32 *second);
s32 load_netcnf_modules(u8 *work);
void Net_ReturnToFrontEnd(void);
s32 ncm_center_x(u8 *s, s32 width);
s32 Net_ReadyFlagGet(void);
s32 offer_stored_settings(void);
void open_lobby_afs(void);
void play_confirm_sound(void);
void play_cursor_sound(void);
s32 read_settings_list(void);
void reset_net_screens(s32 unused);
void run_net_screens(void *a);
s32 run_settings_screens(void);
s32 run_soft_keyboard(void);
s32 set_yn_font(s32 value);
void shutdown_net_interface(void);
void start_frontend_movie(void);
void yn_button_font(void);
void yn_dialog_font_sub(void);
s32 yn_get_halftype(void);
s32 yn_hard_type_check(s32 n);
void yn_help_font(void);
void yn_keyboard_init(s32 kind, char *text);
void yn_message_font(void);
s32 yn_netcnf_exit(void);
s32 yn_netcnf_pastproxy_check(u8 *a, u8 *b);
void yn_port_init(u16 *value);
void yn_proxy_wk_load(void);
void yn_proxy_wk_save(void);
void yn_set_halftype(s32 type);
void yn_set_pal(u32 color);
void yn_set_size(s16 a, s16 b);
void yn_set_z(s32 z);
void yn_sprite_draw_sub(s32 part, s32 x, s32 y);
void yn_title_font(void);
s32 ConnError_Show(void);
extern s32 D_0023C0B0;
extern char D_005F80B0[];
void empty_adjacent_archive_startup_hook(void);
void FrontEnd_Reset(void);
void McActSave0Set(s32 port, s32 buf, s32 flags);
void McActLoadSet(s32 port, s32 buf);
void McActCheckSet(void);
s32 McActConChk(s32 port);
int compute_card_clusters_needed();
void set_session_byte_3243CD(void);
extern s32 gFrontMovieOn;
extern s32 gFrontMovieFrames;
extern u16 gOptionsScenario[];
extern char D_005F8110[];
void lz_decompress_halfwords();
void load_single_resource();
void release_assets_by_key_range(s32 first, s32 n);
s8 func_005BE100(void);
void go_to_game(void);
extern s16 D_002F88C0[];
extern u8 D_003065C2[];
extern s16 D_0023BB98;
extern s8 D_0023C0CC;
extern u8 gNetcnfSessionOpen[];
s32 SaveNetFile(void);
extern s8 D_0068C749[];
extern s8 D_0068C74A[];
extern u8 gNetCommonYesNo[];
void draw_net_screens(void);
extern s32 gNetFadeRunning;
extern u32 D_0023B620[2];
extern s8 gNetCommonBlink[];
extern s8 gNetCommonCursorFrame[];
extern s8 D_0068C624[];
extern s8 D_0068C625[];
extern s8 D_0068C626[];
extern s8 D_0068C627[];
extern s8 D_0068C628[];
extern s8 D_0068C629[];
extern s8 D_0068C62A[];
extern s8 D_0068C62B[];
extern s8 D_0068C62C[];
extern s8 D_0068C62D[];
extern s32 D_0068C700[];
extern s32 gNetScreensStep[]; /* the step of run_net_screens */
extern void *D_0023C0E0;
s32 ms_network_sub(void);
void ncm_str_disp_sub(u8 *str, s32 x, s32 y, s32 col, s32 col2, s32 size);
extern char *D_005EBD70[];
extern s8 D_005EC070[]; /* and how many */
extern char D_005FDD38[]; /* shown for an unusable entry */
extern char D_005FDD48[]; /* "%d.%s" */
extern char D_005FDD50[]; /* shown when the chosen entry is empty */
extern char D_005FDD68[]; /* the chosen entry's two strings */
extern char D_005FDD78[]; /* two strings joined: a device's vendor and product */
s32 sceNetcnfifConvAuthname(char *src, char *dst, s32 len);
extern char D_005FDDC0[]; /* "%d" */
extern char D_005FDDC8[]; /* shown for an entry without a name: "not set" */
extern s8 gNetSettingsMsgLineCounts[];
extern char D_005FB9F0[]; /* shown for an unset field */
extern s8 D_005ECAC0[];
extern f32 D_00239EB0; /* pi, kept as data in small data */
extern s8 NdgNegoMode; /* the kind of connection */
extern s32 SrvIPAddress;
extern s8 SrvType;
extern s32 D_0023BA70; /* the GS handler's ID */
extern char *D_0023B8E0[2]; /* the next program's arguments */
void flPADDestroy(void);
void end_power_off_thread(void);
void end_movie_playback(void);
extern char D_005FB260[];
extern char D_005EB150[];
extern char D_005FB290[];
extern char D_005EB1C0[];
extern s32 D_0023B838;
extern char D_005FB358[];
extern char D_005FB360[];
extern s32 gNetSettingsStep;
s32 yn_mc_device_check_all(YnCardCheck *c);
s32 yn_mc_ynfile_check();
extern s32 D_0068C744[];
void yn_scecom_reboot(void);
void Yn_KeepRepeat();
void yn_mc_gmfile_current_set(); /* match: the call passes the card block, which the empty function ignores */
s32 yn_mc_gmfile_save(); /* match: the call passes the card block, which the function ignores */
void Net_trans_set(); /* match: the call passes 0, which the function ignores */
s32 ConnError_Show(void);
extern s32 D_0023C0B0;
void empty_adjacent_archive_startup_hook(void);
void FrontEnd_Reset(void);
void McActSave0Set(s32 port, s32 buf, s32 flags);
void McActLoadSet(s32 port, s32 buf);
void McActCheckSet(void);
s32 McActConChk(s32 port);
extern u16 gOptionsScenario[];
void load_single_resource();
void flCompact(void);
void release_assets_by_key_range(s32 first, s32 n);
s8 func_005BE100(void);
void go_to_game(void);
extern s16 D_0023BB98;
s32 sceNetcnfifConvAuthname(char *src, char *dst, s32 len);
extern s8 D_0023C0B8; /* BsProxyUseFlag: 1 use the proxy, 2 and the secure one */
s32 flPS2DmaWait(void);
void flPADDestroy(void);
void end_power_off_thread(void);
void end_movie_playback(void);
void sceSifExitCmd(void);
void LoadExecPS2(char *path, s32 argc, char **argv);
void Ncm_spr_SVAE_GAME_set(); /* match: the call passes 10, which the function ignores */
void Ncm_spr_kill();
s32 check_option_flags();

/* Where and how each of the network screens' texts is drawn, four 16-bit values a text (Monster Hunter's
   name_disp_tbl): x (-1: centred), y, the size and the colour's number in gNetNameColors. */
extern s16 gNetNameDisp[];
extern u32 gNetNameColors[];
/* Net_disp_net_name's texts (net_name_display.c says why they are arrays). */
extern char gNetNameFmt[], gNetNameTextNone[], gNetNameTextSet[], gNetNamePercentFmt[], gNetNamePercentSign[];
extern char gNetNameErrorFmt[], gNetNamePostDot[];

#endif
