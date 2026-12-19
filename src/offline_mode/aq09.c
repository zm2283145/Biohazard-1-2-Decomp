/* BOTH GAMES | offline mode > aq09.c */
/* SINGLE.BIN: another player's data out of a control message, as NETAQ.BIN's aq09.c. The one function wraps a message
   the host receives for another player as a kind 1 record (the message's first word, then up to OTHER_DATA_MAX bytes
   of its data) and hands it to the host sync for that player. single.c calls it for control channels 1 to 4 and 7.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/aq/aq09.c. */
#include "capcom/types_4.h"
#include "control_message.h"

#define OTHER_DATA_MAX 32   /* the most bytes of another player's data a message carries */

void *memcpy(void *, const void *, int);

/* Wraps control message m as a kind 1 record and hands it to the host sync for its sender (player counted from 1);
   with flag set it only copies it.
   Both games. */
/* match: the loads of the payload address and the player come first and the record is reached through a pointer; the
   same code written straight through buf gets other instructions. */
// src: MH1 0x0022D740
void Single_ForwardControlMsg(ControlMsg *m, int flag) {
    ForwardMsg buf;
    u8 *payload = m->payload;
    ForwardMsg *rec = &buf;
    int player = m->player;
    int n;
    s32 first = m->first;

    rec->kind = 1;
    rec->first = first;
    n = m->payload[1];
    if (n > OTHER_DATA_MAX) {
        n = OTHER_DATA_MAX;
    }
    memcpy(rec->data, payload, n);
    if (flag == 0) {
        sync_host_sub(rec, player - 1);
    }
}
