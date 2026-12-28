/* BOTH GAMES | online > connection > session_getters.c */
/* Online session getters and the packet queue's set-up.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/cng05.c. */
#include "capcom/types_4.h"
#include "cngnet.h"
#include "capcom/aqcmd.h"
#include "ps2mem.h"

extern u8 m_bTimerInitialized;
extern s32 old_time;
extern f32 total_time;
extern double D_00239C80;    /* 1.0256 */
extern u8 aq_receive_buff[];
extern u8 aq_send_buff[];

char *strcpy(char *, const char *);

void *memcpy(void *, const void *, u32);
void *memset(void *, int, u32);
int CngNetAQConnectIdGet();
int CngNet_MSG_Init();
void CngNetMcsP2PInit(CNGP2P *p);

/* CngIsHost: in-game network library, is host.
   Tells whether this machine hosts the session.
   Both games. */
// src: MH1 0x0022E860
s8 CngIsHost(CNGP2P *s) {
    return s->isHost;
}

/* CngGetConnectID: in-game network library, get connect ID.
   Returns this machine's connection id.
   Both games. */
// src: MH1 0x0022E870
int CngGetConnectID(CNGP2P *s) {
    return s->me;
}

/* Returns a pointer to the session's join count.
   Both games. */
// src: MH1 0x0022E880
u8 *CngGetSessionInfo(CNGP2P *s) {
    return (u8 *)&s->num;
}

/* CngHostIPSet: in-game network library, host IP set.
   Copies the host's IP address string into the session.
   Both games. */
// src: MH1 0x0022E890
void CngHostIPSet(CNGP2P *s, char *ip) {
    strcpy(s->ip, ip);
}

/* CngSessionTimeGet: in-game network library, session time get.
   Returns the session's current time.
   Both games. */
// src: MH1 0x0022E8A0
f32 CngSessionTimeGet(CNGP2P *s) {
    return s->elapsed;
}

/* CngNetAQInit: in-game network library, net online packet queue set up.
   Sets up the receive and send messages and the peer-to-peer session of a command queue. The queue is passed as its
   receive message, which is its first member.
   Both games. */
// src: MH1 0x0022E8B0
void CngNetAQInit(CNGAQ *q) {
    q->x1CC = 0;
    CngNet_MSG_Init(q, aq_receive_buff, 8192);
    CngNet_MSG_Init(&q->txm, aq_send_buff, 8192);
    CngNetMcsP2PInit(&q->p2p);
}

/* CngNetAQDataPut: in-game network library, net online packet queue data put.
   Appends a command to the buffer of commands to send; 0 when it is empty or does not fit.
   Both games. */
// src: MH1 0x0022E900
int CngNetAQDataPut(CNGAQ *q, AQPKT *pkt) {
    AQPKT *slot = (AQPKT *)q->rcur;
    u8 *dst = (u8 *)slot + AQPKT_HEAD_SIZE;
    u8 *src = (u8 *)pkt + AQPKT_HEAD_SIZE;
    int cid;
    u8 idv;
    int len;
    u8 flags;
    u16 esz;

    if (pkt == 0) {
        return 0;
    }
    if (pkt->pl == 0 || (len = pkt->len) == 0 || pkt->id == 0) {
        return 0;
    }
    esz = q->esize;
    if ((u32)((u8 *)slot + esz) > (u32)(q->rbuf + q->rsize)) {
        return 0;
    }
    len = len & 0xFF;
    if (len <= esz - AQPKT_HEAD_SIZE) {
        memcpy(dst, src, len);
    } else {
        return 0;
    }
    slot->pl = pkt->pl;
    slot->kind = pkt->kind;
    slot->len = pkt->len + AQPKT_HEAD_SIZE;
    slot->time = pkt->time;
    slot->id = pkt->id;
    slot->x0A = pkt->x0A;
    flags = pkt->flags & 0xE0;
    cid = CngNetAQConnectIdGet(q) & 0xFF;
    if (cid != 0xFF) {
        idv = cid & 0x1F;
    } else {
        idv = 0;
    }
    slot->flags = flags | idv;
    q->rcur = q->rcur + q->esize;
    len = slot->len;
    if (len % 4 != 0) {
        len += 4 - len % 4;
    }
    q->bytes = q->bytes + len;
    q->cnt = q->cnt + 1;
    return 1;
}

/* CngNetAQPacketMake: in-game network library, net online packet queue packet make.
   Builds the packet to send from the buffered commands: all of them when they fit, else the most urgent first;
   urgent ones that do not fit stay for next time. A command's byte 2 is its kind (the low 4 bits its urgency, 4 the
   most), byte 3 its length.
   Both games. */
// src: MH1 0x0022EAA0
int CngNetAQPacketMake(CNGAQ *q) {
    int pri;
    int moved = 0;
    u32 used = 0;
    u8 *first = 0;
    int len;
    u8 *p;
    u8 *dst;

    memset(q->sbuf, 0, q->ssize);
    if (q->cnt == 0) {
        return 0;
    }
    p = q->rbuf;
    if ((u32)q->bytes <= q->ssize) {
        while (p < q->rcur) {
            len = p[3];
            if (len % 4 != 0) {
                len += 4 - len % 4;
            }
            memcpy(q->scur, p, len);
            q->scur = q->scur + len;
            p += q->esize;
        }
        q->bytes = 0;
        q->cnt = 0;
    } else {
        for (pri = 4; pri > 0; pri--) {
            p = q->rbuf;
            while (p <= q->rcur) {
                if ((p[2] & 0xF) == pri) {
                    len = p[3];
                    if (len % 4 != 0) {
                        len += 4 - len % 4;
                    }
                    if (used + len <= q->ssize) {
                        memcpy(q->scur, p, len);
                        p[2] = 0;
                        used += len;
                        q->scur = q->scur + len;
                        q->bytes = q->bytes - len;
                        q->cnt = q->cnt - 1;
                    } else if (pri >= 4) {
                        if (moved == 0) {
                            first = p;
                            moved++;
                        }
                    } else {
                        p[2] = 0;
                    }
                }
                p += q->esize;
            }
        }
    }
    if (first != 0) {
        dst = q->rbuf;
        while (first < q->rcur) {
            if ((first[2] & 0xF) >= 4) {
                memcpy(dst, first, q->esize);
                first[2] = 0;
                dst += q->esize;
            }
            first += q->esize;
        }
        q->rcur = dst;
    } else {
        q->rcur = 0;
    }
    return 1;
}

/* CngNetTimeGet: in-game network library, net time get.
   Seconds since the first call, from hardware timer 1, which the first call starts counting horizontal blanks. Its
   count is at 0x10000800 and its mode at 0x10000810. The code scales the count by 1.0256, so about 15600 blanks make
   a second. A step in which the 16-bit count wrapped round is not added.
   Both games. */
// src: MH1 0x002303F0
f32 CngNetTimeGet(void) {
    s32 now;
    s32 d;

    if (m_bTimerInitialized == 0) {
        HW_REG32(0x10000810) = 0;
        HW_REG32(0x10000800) = 0;
        HW_REG32(0x10000810) = 0x83;
        m_bTimerInitialized = 1;
    }
    now = HW_REG32(0x10000800);
    d = now - old_time;
    old_time = now;
    if (d > 0) {
        total_time += (f32)(D_00239C80 * ((double)(f32)d / 16.0 / 1000L));
    }
    return total_time;
}

double D_00239C80 = 1.0256;
