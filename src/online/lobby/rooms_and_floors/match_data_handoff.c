/* BOTH GAMES | online > lobby > rooms and floors > match_data_handoff.c */
/* NETWK.BIN: sends our match data to the other members of the joined room, 0x40 bytes a message. */
#include "common.h"
#include "menu_ver.h"
#include "capcom/types_4.h"
#include "capcom/sk_g.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_ver.h"
#include "netwk_lobby_screens.h"
#include "ver.h"

#ifdef VERSION_F2
/* File 2's names for the chat message request and the step's callback. */
#define cnLBS_Send_ChatBinaryTU LobbyReq_ChatData
#define advance_screen_sub_step advance_lobby_sub_step
#endif
void advance_screen_sub_step();
int cnLBS_Send_ChatBinaryTU();
int strcmp(const char *, const char *);

#define HANDOFF_RECS ((NetPlayerRec *)(gScreenWorkMem[0] + VER(0xD8588, 0xC3048)))
#define HANDOFF_MSG VER(0x17640, 0x2100)                /* the message being sent */
/* The match data goes out in blocks of 0x40 bytes (0x20 in US File 1, whose chat binary is smaller). */
#define HANDOFF_CHUNK US_F1(0x20, 0x40)

/* Sends our match data to the other members, 0x40 bytes a message (its sub-step is the front end's unk12): waits
   for a member who is ready (state 1), picks the first one who is ready or part way through (state 2), and sends
   them the next block of our record by cnLBS_Send_ChatBinaryTU until all 0x800 bytes are gone, then marks them done
   (state 4). p is our own record and q the member's.
   Both games. */
void Room_SendMatchData(NetFrontWork *w) {
    NetListedView *l = (NetListedView *)w;
    s32 i;
    NetPlayerRec *p;
    NetPlayerRec *q;
    s32 *msg;
    u8 *src;

    switch (w->unk12) {
    case 0:
        for (i = 0, p = HANDOFF_RECS; i < 4; i++, p++) {
            if (p->state == 1 && p->name[0] != 0) {
                w->unk12++;
                break;
            }
        }
        break;
    case 1:
        w->unk12++;
    case 2:
        q = HANDOFF_RECS;
        l->unk497 = -1;
        for (i = 0; i < 4; i++, q++) {
            if (strcmp(q->name, l->own) != 0 && q->name[0] != 0) {
                if (q->state == 1) {
                    l->unk497 = i;
                    w->unk12++;
                    q->state = 2;
                    q->sent = 0;
                    q->unk1C = HANDOFF_CHUNK;
                    break;
                } else if (q->state == 2) {
                    l->unk497 = i;
                    w->unk12++;
                    q->state = 2;
                    q->unk1C = HANDOFF_CHUNK;
                    break;
                }
            }
        }
        if (l->unk497 < 0) {
            w->unk12 = 0;
        }
        break;
    case 3:
        for (i = 0, p = HANDOFF_RECS; i < 4; i++, p++) {
            if (strcmp(p->name, l->own) == 0) {
                break;
            }
        }
        q = HANDOFF_RECS;
        q += l->unk497;
        if (q->state != 2) {
            w->unk12 = 2;
            break;
        }
        start_request_timeout();
        msg = (s32 *)(gScreenWorkMem[0] + HANDOFF_MSG);    /* the block: 1, more to come, its size, its 0x40 bytes */
        msg[0] = 1;
        src = p->unk20;
        src += q->sent;
        q->sent += HANDOFF_CHUNK;
        if (q->sent >= 0x800) {
            msg[1] = 0;
            w->unk12 = 10;
            msg += 2;
        } else {
            msg[1] = 1;
            w->unk12 = 4;
            msg += 2;
        }
        msg[0] = HANDOFF_CHUNK;
        memcpy(msg + 1, src, HANDOFF_CHUNK);
        cnLBS_Send_ChatBinaryTU(q->name + NET_KEY_OFS, gScreenWorkMem[0] + HANDOFF_MSG, 0xC + HANDOFF_CHUNK,
                                advance_screen_sub_step);
        break;
    case 4:
    case 10:
        wait_request_or_leave();
        break;
    case 5:
        w->unk12 = 2;
        break;
    case 11:
        w->unk12 = 2;
        q = HANDOFF_RECS;
        q += l->unk497;
        q->state = 4;
        break;
    }
}
