/* BOTH GAMES | online > game session > aq09.c */
/* NETAQ.BIN: the AQ session's control messages.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/aq/aq09.c. */
#include "capcom/types_4.h"

#include "control_message.h"

#define OTHER_DATA_MAX 0x20     /* the most bytes of another player's data a message carries */

void *memcpy(void *, const void *, int);
s32 disabled_feature_query_zero(s32);
void draw_debug_text_at_cursor(s32, s32, const char *, s32);
extern char D_00824748[];

/* Copies another player's data out of message d (at most 0x20 bytes) and, unless flag is set, passes it to the host
   sync for that player.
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
