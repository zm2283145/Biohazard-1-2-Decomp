#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > aq09_decls.h */
#ifndef AQ09_DECLS_H
#define AQ09_DECLS_H

#include "common.h"

extern char D_00824748[];

/* Channel 7, type 1: the net time of an answer, for the player it names. */
typedef struct {
    u8 type;        /* 0x0: 1 */
    u8 unk1[3];
    s32 time;       /* 0x4: kept in D_00825CF8 */
    u8 to;          /* 0x8: the player it is for */
} AnswerTimeMsg;
extern char D_008246E8[];
extern s16 D_0023BBA0;
extern u8 D_0023BB28;
void unpack_bundled_messages();
void apply_addressed_peer_actor_transform();
void func_00821130(int player, int row, int mode);
void func_008212F0(s32 player, s32 a, s32 b);
void apply_received_scene_ack_tuple_for_packet_sender_candidate(u8 *m);
void mark_member_bit(u8 *m);
#ifdef VERSION_F2
void func_661020(u8 *m);
void func_007D3170(int a, int row, int on);
void func_001AC0B0();  /* passed a message type and its sender */
#endif
void Item_SetRequestReply(s32 a, s32 b, s32 c);
void RoomMark_ReadMessage(u8 n, void *m, s32 a);
void Enemy_ApplyMessage(s32 n, u8 *m, s32 a);
void apply_auxiliary_actor_descriptor();  /* passed the message and 0 */

#endif

#else
/* BOTH GAMES | include > aq09_decls.h */
#ifndef AQ09_DECLS_H
#define AQ09_DECLS_H

#include "common.h"

extern char D_00824748[];

/* Channel 7, type 1: the net time of an answer, for the player it names. */
typedef struct {
    u8 type;        /* 0x0: 1 */
    u8 unk1[3];
    s32 time;       /* 0x4: kept in D_00825CF8 */
    u8 to;          /* 0x8: the player it is for */
} AnswerTimeMsg;
extern char D_008246E8[];
extern s16 D_0023BBA0;
extern u8 D_0023BB28;
void unpack_bundled_messages();
void apply_addressed_peer_actor_transform();
void func_00821130(int player, int row, int mode);
void func_008212F0(s32 player, s32 a, s32 b);
void Item_ApplyReceivedAck(u8 *m);
void mark_member_bit(u8 *m);
#ifdef VERSION_F2
void func_661020(u8 *m);
void func_007D3170(int a, int row, int on);
void func_001AC0B0();  /* passed a message type and its sender */
s32 disabled_feature_query_zero(s32);
void draw_debug_text_at_cursor(s32, s32, const char *, s32);
void Net_RecvFlagMsg(u8 *m);
extern u8 D_00825400[][3];
#endif
void Item_SetRequestReply(s32 a, s32 b, s32 c);
void RoomMark_ReadMessage(u8 n, void *m, s32 a);
void decode_inbound_actor_snapshot_events_and_apply_resolved_entity_updates_candidate(s32 n, u8 *m, s32 a);
void apply_auxiliary_actor_descriptor();  /* passed the message and 0 */

s32 disabled_feature_query_zero(s32);
void draw_debug_text_at_cursor(s32, s32, const char *, s32);
void Net_RecvFlagMsg(u8 *m);
extern u8 D_00825400[][3];
#endif

#endif
