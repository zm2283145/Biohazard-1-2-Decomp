/* BOTH GAMES | online > connection > packet_queue_session.c */
/* Online packet queue: the send buffer, the session's start and end, and the per-frame poll.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/cng06.c. */
#include "capcom/types_4.h"
#include "cngnet.h"

int CngNetAQSessionWait();

void CngSessionStart_online(CNGP2P *p);

int CngSessionStatGet(CNGP2P *s);

void CngNetMcsP2PPoll(CNGP2P *p);

void CngExitSession_online(CNGP2P *p);
void CngExitSession(CNGP2P *p);

/* Rewinds the send buffer, and the command buffer when its position was unset. */
// src: MH1 0x0022ED30
void CngNetAQSendBuffReset(CNGAQ *q) {
    if (q->rcur == 0) {
        q->rcur = q->rbuf;
    }
    q->scur = q->sbuf;
}

/* Starts the online session of a command queue. */
// src: MH1 0x0022ED60
void CngNetAQSessionInit_online(CNGAQ *q) {
    CngSessionStart_online(&q->p2p);
}

/* Leaves the session of a command queue. */
// src: MH1 0x0022ED70
void CngNetAQSessionExit(CNGAQ *q) {
    CngExitSession(&q->p2p);
}

/* Leaves the online session of a command queue. */
// src: MH1 0x0022ED80
void CngNetAQSessionExit_online(CNGAQ *q) {
    CngExitSession_online(&q->p2p);
}

/* Returns 1 when the session is running (status 3), and 0 otherwise. */
// src: MH1 0x0022ED90
int CngNetAQSessionWait(CNGAQ *q) {
    /* match: the same goto as CngNetAQPoll below; a plain if/return folds into xori/sltiu */
    if (CngSessionStatGet(&q->p2p) != 3) {
        goto stopped;
    }
    return 1;
stopped:
    return 0;
}

/* Checks whether the session is running (calls CngNetAQSessionWait). */
// src: MH1 0x0022EDD0
int CngNetAQSessionCheck(CNGAQ *q) {
    return CngNetAQSessionWait(q);
}

/* Runs the session a step and counts it; 1 while the session is running (state 3). */
// src: MH1 0x0022EDE0
int CngNetAQPoll(CNGAQ *q) {
    CngNetMcsP2PPoll(&q->p2p);
    q->dropPolls++;
    /* match: the goto gives the original's branch over `return 1`; a plain if/return folds into xori/sltiu */
    if (CngSessionStatGet(&q->p2p) != 3) {
        goto stopped;
    }
    return 1;
stopped:
    return 0;
}
