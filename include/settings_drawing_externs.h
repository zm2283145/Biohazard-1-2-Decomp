#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > settings_drawing_externs.h */
#ifndef SETTINGS_DRAWING_EXTERNS_H
#define SETTINGS_DRAWING_EXTERNS_H

#include "common.h"
#include "sdk/game_2.h"
#include "capcom/yn.h"
#include "netwk_yn.h"
#include "online_lobby_network_settings_types.h"
#include "ctrl.h"

extern char *D_005EBD18[]; /* the devices: the PlayStation BB Unit and the two memory card slots */
int printf();
#include "capcom/render_state.h" /* flSetRenderState */
void func_001A83F0(void);
int sceGsSyncPath(s32 mode, u16 timeout);
extern char *D_005EBD30[]; /* the button legends */
s32 yn_mc_get_current(YnCardCheck *card);
extern YnLine *D_005EC000[]; /* each screen's lines */
extern DEVW DeviceWork[35];
extern char *D_005EBD50[]; /* the kinds of connection */
extern YnLine *gNetSettingsMsgLines[]; /* each message's lines */
extern YnLine *D_005ECA20[]; /* each help text's lines */
s32 strlen(char *s);
void SoftKeyboard_pos_set(f32 x, s16 y);
void SoftKeyboard_set(s32 type, u8 mode, u16 maxLength, char *text);
extern s16 D_003063E8[];
s32 flReloadTexture(s32 n, s32 *handles);
extern s8 PppRecognize;
extern s8 MyDialType;
extern s16 SrvPort;
extern NetYnProxy D_0035F920[];
extern s32 flPs2VIF1Control[]; /* the DMA channel's handler record */
void stop_three_stream_channels(void);
extern char D_005FDC50[], D_005FDC70[], D_005FDC90[], D_005FDCB0[]; /* the text fields' labels */
extern char D_005FDFB0[], D_005FDFD0[], D_005FDFF0[], D_005FE010[], D_005FE030[]; /* the summary's lines */
extern char D_005FE050[], D_005FE070[], D_005FE090[], D_005FE0B0[], D_005FE0D0[];
extern char MyPassword[], MyUserName[], MyDomain[]; /* the connection's password, user name and DHCP host name */
extern char MyDialOutline[], MyDialNumber[], SrvDomain[];
extern s32 MyGateway, MyNetmask, MyIPAddr; /* the fixed gateway, netmask and address */
extern s32 MyDns2, MyDns1; /* the second and first name servers */
extern char BsProxyUrlstr[0x100], BsProxyUrlstr_S[0x100];
extern char D_005FE0F8[], D_005FE108[]; /* "http://%s:%d", "https://%s:%d" */
typedef struct YnPart {
u8 first;
u8 count;
u8 pulseFirst;
u8 pulseCount;
} YnPart;
typedef struct { u32 a[0x82]; } NetYnProxy2;
extern YnPart D_005EBC90[];
extern NetYnProxy2 D_0035EBE4[];
int sceGsSyncVCallback(int arg0);

#endif

#else
/* BOTH GAMES | include > settings_drawing_externs.h */
#ifndef SETTINGS_DRAWING_EXTERNS_H
#define SETTINGS_DRAWING_EXTERNS_H

#include "common.h"
#include "netwk_ext_decls.h"
#include "capcom/yn.h"
#include "netwk_yn.h"
#include "online_lobby_network_settings_types.h"
#include "ctrl.h"

extern char *D_005EBD18[]; /* the devices: the PlayStation BB Unit and the two memory card slots */
int printf();
void flSetRenderState(s32 cmd, u32 arg);
void func_001A83F0(void);
int sceGsSyncPath(s32 mode, u16 timeout);
extern char *D_005EBD30[]; /* the button legends */
s32 yn_mc_get_current(YnCardCheck *card);
extern YnLine *D_005EC000[]; /* each screen's lines */
extern DEVW DeviceWork[35];
extern char *D_005EBD50[]; /* the kinds of connection */
extern YnLine *gNetSettingsMsgLines[]; /* each message's lines */
extern YnLine *D_005ECA20[]; /* each help text's lines */
s32 strlen(char *s);
void SoftKeyboard_pos_set(f32 x, s16 y);
void SoftKeyboard_set(s32 type, u8 mode, u16 maxLength, char *text);
extern s16 gMenuPadHeld[];
s32 flReloadTexture(s32 n, s32 *handles);
extern s8 PppRecognize;
extern s8 MyDialType;
extern s16 SrvPort;
extern NetYnProxy D_0035F920[];
extern s32 flPs2VIF1Control[]; /* the DMA channel's handler record */
void stop_three_stream_channels(void);
extern char D_005FDC50[], D_005FDC70[], D_005FDC90[], D_005FDCB0[]; /* the text fields' labels */
extern char D_005FDFB0[], D_005FDFD0[], D_005FDFF0[], D_005FE010[], D_005FE030[]; /* the summary's lines */
extern char D_005FE050[], D_005FE070[], D_005FE090[], D_005FE0B0[], D_005FE0D0[];
extern char MyPassword[], MyUserName[], MyDomain[]; /* the connection's password, user name and DHCP host name */
extern char MyDialOutline[], MyDialNumber[], SrvDomain[];
extern s32 MyGateway, MyNetmask, MyIPAddr; /* the fixed gateway, netmask and address */
extern s32 MyDns2, MyDns1; /* the second and first name servers */
extern char BsProxyUrlstr[0x100], BsProxyUrlstr_S[0x100];
extern char D_005FE0F8[], D_005FE108[]; /* "http://%s:%d", "https://%s:%d" */
typedef struct YnPart {
u8 first;
u8 count;
u8 pulseFirst;
u8 pulseCount;
} YnPart;
typedef struct { u32 a[0x82]; } NetYnProxy2;
extern YnPart D_005EBC90[];
extern NetYnProxy2 D_0035EBE4[];
int sceGsSyncVCallback(int arg0);

#endif

#endif
