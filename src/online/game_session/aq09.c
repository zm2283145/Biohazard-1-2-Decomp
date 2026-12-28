/* BOTH GAMES | online > game session > aq09.c */
/* NETAQ.BIN: the AQ session's control messages.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/aq/aq09.c. */
#include "capcom/types_4.h"

#include "control_message.h"
#include "gamedecl.h"
#include "netwk_lobby_screens.h"
#include "aq09_decls.h"
#include "game.h"
#include "online_game_session_decls.h"

#define OTHER_DATA_MAX 0x20     /* the most bytes of another player's data a message carries */

/* Acts on a gameplay message that arrived on channel n (1 to 9) from player m[2]: bundles (1 to 4), flags (5), game
   setup while the game starts (6, state 7) and item and member news after it, item, position and room-entry news
   (7), room marks and actor updates (8) and actor descriptors (9). SINGLE.BIN has the same dispatcher for the offline
   game (dispatch_single_gameplay_message). File 2 has no difficulty message: its type 5 repeats type 0.
   File 1 JP/US + File 2 only.
   Both games. */
void dispatch_received_gameplay_message(s32 n, u8 *m) {
    s32 from;
    s32 bit;
    u8 *p;
    u8 slot;

    if (disabled_feature_query_zero(0) != 0 && disabled_feature_query_zero(0x68) != 0) {
        draw_debug_text_at_cursor(n % 4 * 6 + 0xD, n / 4 + 7, D_008246E8, n);
    }
    if (n < 0) {
        return;
    }
    from = m[2];
    switch (n) {
    case 0:
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        if (from != gGame.playerNo) {
            unpack_bundled_messages(n, m, 0);
        }
        break;
    case 5:
        if (gGame.unkA6 == 0 && from != gGame.playerNo) {
            Net_RecvFlagMsg(m);
        }
        break;
    case 6:
        if (gGame.state == 7) {
            switch (m[0]) {
            case 0:
                D_0023BBA0 = m[6] | (m[7] << 8);
                gGame.step2++;
                break;
            case 1:
                D_00825400[m[4]][0] = m[5];
                D_00825400[m[4]][1] = m[6];
                D_00825400[m[4]][2] = m[7];
                break;
            case 2:
                *(u8 *)&gGame.unk62 = m[4];
                break;
            case 3:
                gGame.unkB7 = 1;
                break;
            case 5:
#ifdef VERSION_F2
                D_0023BBA0 = m[6] | (m[7] << 8);
                gGame.step2++;
#else
                if (from != gGame.playerNo) {
                    gGame.difficulty = m[4];
                    gGame.unkBB = 1;
                }
#endif
                break;
            case 6:
#ifdef VERSION_F2_PAL
                D_0023BB28 = m[4];
                D_0023BBA0 = *(u16 *)&m[6];
                gGame.unkC5 = 1;
#else
                if (from != gGame.playerNo) {
                    D_0023BB28 = m[4];
                    gGame.unkC5 = 1;
                }
#endif
                break;
            case 7:
                if (gGame.step == 3) {
                    bit = 1 << from;
                    if (!(gGame.unkB6 & bit)) {
                        gGame.unkB6 |= bit;
                    }
                }
                break;
            case 8:
                break;
            }
        } else {
            switch (m[0]) {
            case 0:
                if (from != gGame.playerNo) {
                    Item_ApplyReceivedAck(m);
                }
                break;
            case 1:
#ifdef VERSION_F2
            case 2:
                func_661020(m);
#else
                mark_member_bit(m);
#endif
                break;
            case 4:
                slot = m[4];
                bit = 1 << slot;
                if (!(gGame.unkB6 & bit)) {
                    gGame.unkB6 |= bit;
                    if (*(u8 *)&gGame.unkBF != 0) {
                        (*(u8 *)&gGame.unkBF)--;
                    }
                }
                p = &D_00825D28[slot];
                if (*p != 0) {
                    *p = 0;
                    if (*(u8 *)&gGame.unk62 != 0) {
                        (*(u8 *)&gGame.unk62)--;
                    }
                }
                break;
#ifdef VERSION_F2
            case 8:
                func_001AC0B0(8, from);
                break;
            case 9:
                func_001AC0B0(9, from);
                break;
#endif
            }
        }
        break;
    case 7:
        switch (m[0]) {
        case 0:
            if (m[4] == gGame.playerNo + 1) {
                Item_SetRequestReply(m[4], m[5], m[6]);
            }
            break;
        case 1:
            if (D_00825CF5[0] == 0 && ((AnswerTimeMsg *)m)->to == gGame.playerNo) {
                D_00825CF8[0] = ((AnswerTimeMsg *)m)->time;
            }
            break;
        case 2:
            apply_addressed_peer_actor_transform(m);
            break;
        case 3:
            m[0] = m[3];
            Net_RecvFlagMsg(m);
            break;
        case 4:
            switch (m[4]) {
            case 0:
#ifdef VERSION_F2
                func_007D3170(m[5], m[6], 1);
#else
                func_00821130(m[5], m[6], 1);
#endif
                break;
            case 1:
                func_008212F0(m[5], m[6], 1);
                break;
            case 2:
                break;
            }
            break;
        }
        break;
    case 8:
        if ((u8)from & 0x80) {
            RoomMark_ReadMessage(n, m, 0);
        } else if (gGame.unkA6 == 0) {
            decode_inbound_actor_snapshot_events_and_apply_resolved_entity_updates_candidate(n, m, 0);
        }
        break;
    case 9:
        if (gGame.unkA6 == 0) {
            apply_auxiliary_actor_descriptor(m, 0);
        }
        break;
    }
}

/* Copies another player's data out of message d (at most 0x20 bytes) and, unless flag is set, passes it to the host
   sync for that player.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x0022D740
void set_other_data(ControlMsg *m, int flag) {
    ForwardMsg buf;
    u8 *src = m->payload;
    ForwardMsg *b = &buf;
    int pl = m->player;
    int n;

    {
        s32 t = m->first;
        b->kind = 1;
        b->first = t;
    }
    n = m->payload[1];
    if (n > OTHER_DATA_MAX) {
        n = OTHER_DATA_MAX;
    }
    memcpy(b->data, src, n);
    if (flag == 0) {
        sync_host_sub(b, pl - 1);
    }
}

/* Handles a control message by its channel: channels 1 to 4 and 7 set another player's data; the rest need nothing.
   File 1 JP/US + File 2 only.
   Both games. */
void dispatch_received_control_channel(s32 id, ControlMsg *d) {
    if (disabled_feature_query_zero(0) != 0 && disabled_feature_query_zero(0x68) != 0) {
        draw_debug_text_at_cursor((id % 4) * 6 + 0xD, id / 4 + 7, D_00824748, id);
    }
    switch (id) {
    case 1:
    case 2:
    case 3:
    case 4:
        set_other_data(d, 0);
        break;
    case 7:
        set_other_data(d, 0);
        break;
    case 0:
    case 5:
    case 6:
    case 8:
        break;
    }
}

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

/* The debug line dispatch_received_control_channel shows (aq09.c). */
char D_00824748[8] = "RO %d";
