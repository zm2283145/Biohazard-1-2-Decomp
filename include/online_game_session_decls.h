#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > online_game_session_decls.h */
#ifndef ONLINE_GAME_SESSION_DECLS_H
#define ONLINE_GAME_SESSION_DECLS_H

#include "common.h"
#include "control_message.h"

extern u8 gRoomPlayers[][4];
extern s8 D_00825CF4[];
extern s8 D_00825CF5[];
extern u8 D_00825D28[];
void apply_room_table_update(u8 *msg);
void configure_network_backend(void);
void copy_room_table_to_snapshots(void);
void dispatch_received_control_channel(s32 id, ControlMsg *d);
void enqueue_outgoing_net_message(int chan, u8 *msg, int mode, u8 seq);
void flush_peer_message_accumulators(void);
void func_007D4EC0(s8 first, s8 second);
void func_00821400(int player, int a1, int a2);
s32 func_008214A0(s32 i);
s32 func_008214F0(s32 i);
void func_00821B50(int host);
void func_00822760(void);
void func_00822DC0(void *dst);
/* a result record: 16 bytes */
typedef struct {
    u32 time;               /* 0x00 */
    u16 id;                 /* 0x04 */
    u8 kind;                /* 0x06 1 one line of text, 2 as many as D_00824640[id] says */
    u8 unk_0x7[3];
    u16 label;              /* 0x0A: a map label (copy_record_label_one_line) */
    u16 who;                /* 0x0C: a character or item the text names */
    u16 other;              /* 0x0E: a second character the text names */
} AQRESULT;
void Result_FormatRecordLines(AQRESULT *r, char *line1, char *line2, char *line3);
void get_result_text_line(AQRESULT *r, u16 n, char *out);
u8 get_network_auxiliary_flag_byte(void);
u8 * get_next_received_command(void *sender, int mode, int now);
s32 MatchPlayer_GetState(s8 id);
void get_stored_times(s32 *a, u32 *b);
s32 MatchPlayer_GetStateByCode(s32 id, s32 code);
s32 NetAuxFlag_GetF2(void);
void init_AQWork(int n);
void leave_online_session(void);
s32 MatchPlayer_Get(s8 id, s8 *a, s8 *b, void *name, void *second);
void repeat_room_announcement(void);
void reset_aq_session_state(void);
extern u8 D_0023C278[8];
extern u8 gNetAuxFlag;
extern u32 D_0023C284;
extern u32 D_0023C288;
extern s32 gAqHandle;
extern char D_00824BC8[];
extern u8 D_825400[][3];
extern u8 D_00825A10[][0xAC];
void CngNetPS2ModuleBootInitialize();
u8 *CngNetAQcommandExec();
int CngNetAQSessionCheck();
void func_0065DE20();
extern u8 D_0023B9B0[8]; /* two IPv4 addresses */
extern f32 D_0023C274;
extern s8 D_0048C006[];
extern s8 D_0048C007[];
extern s8 D_00824640[];
extern char D_008247B8[];
extern char D_008248C0[];
extern s8 D_00825CF3[];
extern s32 D_00825CF8[]; /* net time of the last answer sent */
extern s32 D_00825D00[];
extern s32 D_00825D18[];
extern s8 D_00825D24[];
extern s32 D_00825D2C[];
extern s32 D_00825D34[];
extern u8 D_00825D50[];
extern u8 D_00825F50[];
extern s32 aq_max_size[];
s32 func_1CAAE0(void);
void func_64EE00(void);
void func_64E9F0(void);
extern s32 D_00825D48[];
extern s32 D_00825D4C[];
extern s32 D_0023C26C;
extern u8 D_003065A2[];
extern u16 gOptionsRoom[];
extern char D_00824878[];
int CngNetAQDataPut();
void dispatch_received_gameplay_message(s32 id, u8 *d);
void send_my_position(); /* no prototype: sync_host_sub passes its int unextended */
void Net_RecvFlagMsg(u8 *d);

#endif

#else
/* BOTH GAMES | include > online_game_session_decls.h */
#ifndef ONLINE_GAME_SESSION_DECLS_H
#define ONLINE_GAME_SESSION_DECLS_H

#include "common.h"
#include "control_message.h"

extern u8 gRoomPlayers[][4];
extern s8 D_00825CF4[];
extern s8 D_00825CF5[];
extern u8 D_00825D28[];
void apply_room_table_update(u8 *msg);
void configure_network_backend(void);
void copy_room_table_to_snapshots(void);
void dispatch_received_control_channel(s32 id, ControlMsg *d);
void enqueue_outgoing_net_message(int chan, u8 *msg, int mode, u8 seq);
void flush_peer_message_accumulators(void);
void func_007D4EC0(s8 first, s8 second);
void func_00821400(int player, int a1, int a2);
s32 func_008214A0(s32 i);
s32 func_008214F0(s32 i);
void func_00821B50(int host);
void func_00822760(void);
void func_00822DC0(void *dst);
/* a result record: 16 bytes */
typedef struct {
    u32 time;               /* 0x00 */
    u16 id;                 /* 0x04 */
    u8 kind;                /* 0x06 1 one line of text, 2 as many as D_00824640[id] says */
    u8 unk_0x7[3];
    u16 label;              /* 0x0A: a map label (copy_record_label_one_line) */
    u16 who;                /* 0x0C: a character or item the text names */
    u16 other;              /* 0x0E: a second character the text names */
} AQRESULT;
void Result_FormatRecordLines(AQRESULT *r, char *line1, char *line2, char *line3);
void get_result_text_line(AQRESULT *r, u16 n, char *out);
u8 get_network_auxiliary_flag_byte(void);
u8 * get_next_received_command(void *sender, int mode, int now);
s32 MatchPlayer_GetState(s8 id);
void get_stored_times(s32 *a, u32 *b);
s32 MatchPlayer_GetStateByCode(s32 id, s32 code);
s32 NetAuxFlag_GetF2(void);
void init_AQWork(int n);
void leave_online_session(void);
s32 MatchPlayer_Get(s8 id, s8 *a, s8 *b, void *name, void *second);
void repeat_room_announcement(void);
void reset_aq_session_state(void);
extern u8 D_0023C278[8];
extern u8 gNetAuxFlag;
extern u32 gClampedTime;
extern u32 gSessionTime;
extern s32 gAqHandle;
extern char D_00824BC8[];
extern u8 gPeerCharacters[][3];
extern u8 D_00825A10[][0xAC];
void CngNetPS2ModuleBootInitialize();
u8 *CngNetAQcommandExec();
int CngNetAQSessionCheck();
void func_0064D140(s32, u8 *, s32);
extern u8 D_0023B9B0[8]; /* two IPv4 addresses */
extern f32 D_0023C274;
extern s8 D_0048C006[];
extern s8 gGameOwnCharOut[];
extern s8 D_00824640[];
extern char D_008247B8[];
extern char D_008248C0[];
extern s8 D_00825CF3[];
extern s32 D_00825CF8[]; /* net time of the last answer sent */
extern s32 D_00825D00[];
extern s32 D_00825D18[];
extern s8 D_00825D24[];
extern s32 D_00825D2C[];
extern s32 D_00825D34[];
extern u8 D_00825D50[];
extern u8 D_00825F50[];
extern s32 aq_max_size[];
s32 func_1CAAE0(void);
void func_64EE00(void);
void func_64E9F0(void);
extern s32 D_00825D48[];
extern s32 D_00825D4C[];
extern s32 D_0023C26C;
extern u8 D_003065A2[];
extern u16 gOptionsRoom[];
extern char D_00824878[];
int CngNetAQDataPut();
void dispatch_received_gameplay_message(s32 id, u8 *d);
void send_my_position(); /* no prototype: sync_host_sub passes its int unextended */
void Net_RecvFlagMsg(u8 *d);

#endif

#endif
