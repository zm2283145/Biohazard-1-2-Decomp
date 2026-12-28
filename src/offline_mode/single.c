/* BOTH GAMES | offline mode > single.c */
#include "common.h"
#include "game.h"
#include "object.h"
#include "control_message.h"

/* SINGLE.BIN: the offline game's code (loaded at 0x820000; NETAQ.BIN takes its place online).
   The game's online code sends messages to the other players; offline there are no other players, so this file
   stands in for the network. It keeps the same message queues and room tables and answers the game's requests the
   way the server would (a player asking for an item or a room object is told yes or no). In the order of the file:
   - the session: reset_offline_session (reset), func_008201D0 (start) and func_00820200 (once a frame, with a debug
     display); func_00820820 sends what the frame collected;
   - the queues: wrap_and_append_single_outgoing_message, coalesce_single_outgoing_peer_message and the
     drain_* functions move messages between the players' queues;
   - the room script (r%03d.sgl): the get_script_* functions read its tables (rooms, links, places, switches),
     func_00825E30 sets the rooms up from it;
   - the messages: dispatch_single_gameplay_message and dispatch_single_control_channel act on what arrives;
     func_00821D60 answers item requests; func_00821B10 and func_00821950 handle a player leaving or entering
     a room (the one message, type 4: sub 0 enters, 1 leaves).
   "Peer" in the names means another player of the session (one of 8 slots). The glossary's "partner" is a
   computer-run character: a different thing, so gPartnerWork (Capcom's name for this work) is not renamed. */

#include "sgl.h"
void *memcpy(void *dst, const void *src, u32 n);

extern u8 D_0083BF60[];
extern u8 D_0083CF60[];
extern u8 D_0083DF60[];
extern u8 D_0083EF60[];
extern u8 D_0083FF60[];
extern u8 D_00840F60[];
extern u8 D_00841F60[];
extern u8 D_00842F60[];
extern u8 D_00843F60[];
extern u8 D_00844F60[];
extern u8 D_00845F60[];
extern u8 D_00846F60[];
extern u8 D_00847F60[];
extern u8 D_00848F60[];
extern u8 D_00849F60[];
extern u8 D_0084AF60[];
extern u8 D_0084BF60[];
extern u8 D_0084CF60[];

u8 *D_00838800[10] = {
    NULL, D_0084CF60, D_0084BF60, D_0084AF60, D_00849F60, D_00848F60, D_00847F60,
    D_00846F60, D_00845F60, D_00844F60,
};

u8 *D_00838830[10] = {
    NULL, D_00843F60, D_00842F60, D_00841F60, D_00840F60, D_0083FF60, D_0083EF60,
    D_0083DF60, D_0083CF60, D_0083BF60,
};

char D_0083B0C0[16] = "RS %d";

/* Clears the offline room link table and the per-room navigation records.
   Both games. */
void clear_single_room_navigation_banks(void) {
    memset(gPartnerRooms, 0, sizeof(gPartnerRooms));
    memset(&gPartnerBufs, 0, sizeof(gPartnerBufs));
}

/* The offline mode's state (it stands in for the online one's session). */
typedef struct {
    u8 state;           /* 0x00 */
    u8 unk1[2];
    s8 unk3;            /* 0x03: free send buffers (5 at the start; read as < 2 means none; not proven) */
    s8 unk4;            /* 0x04: running */
    s8 unk5;            /* 0x05: whether room changes are exchanged this session (set when it starts) */
    u8 unk6;
    u8 unk7;            /* 0x07: our player number */
    s32 frames;         /* 0x08 */
    u32 frames2;        /* 0x0C */
    u8 unk10[0x24 - 0x10];
    s32 unk24;
    s32 unk28;
    u8 unk2C[0x34 - 0x2C];
    u8 unk34[4];        /* 0x34: per player: cleared when its position arrives */
    u8 unk38[8];        /* 0x38: per player: in the session */
    s32 unk40;
    s32 unk44;
    u32 unk48;          /* 0x48: time of the last minute */
    u32 unk4C;          /* 0x4C: time now */
    s32 unk50;
    s32 unk54;
    s32 unk58;
    s32 unk5C;
} SingleWork;

extern SingleWork gPartnerWork;

/* A queue of 0x100-byte messages (offline, these stand in for the network's). */
typedef struct {
    s16 id;
    s16 count;
    u8 *buf;
    u8 *end;            /* where the next message goes */
} MsgQueue;

typedef struct {
    u16 to;             /* 0x00: 1-9 */
    u8 kind;            /* 0x02 */
    u8 len;             /* 0x03 */
    s32 time;           /* 0x04: the sender's frame */
    u16 from;           /* 0x08 */
    u8 type;            /* 0x0A */
    u8 flags;           /* 0x0B: 0x80 to everyone */
    u8 data[0xF4];
} MsgRec;

extern u8 D_0083BD60[0x80][4];   /* by room: the four players in it (0xFF: empty); the first is the room's owner */
extern u8 D_0083BB60[0x80][4];   /* the same, as sent last */
extern u8 D_0083B960[0x80][4];
extern u8 *D_00838800[10];
extern u8 *D_00838830[10];
extern MsgQueue D_0084DFD0[10];
extern MsgQueue D_0084DF60[10];
extern MsgQueue D_0083B930[4];
extern u8 D_0083B780[4][0x6C];

/* Sets up the offline session: clears its state, sets the three room tables to 0xFF (empty) and gives each
   message queue its buffer.
   Both games. */
void reset_offline_session(void) {
    s32 i;
    u8 **s;
    MsgQueue *p;
    u8 *t;
    MsgQueue *q;

    memset(&gPartnerWork, 0, sizeof(gPartnerWork));
    memset(D_0083BD60, 0xFF, sizeof(D_0083BD60));
    memset(D_0083BB60, 0xFF, sizeof(D_0083BB60));
    memset(D_0083B960, 0xFF, sizeof(D_0083B960));
    s = D_00838800;
    p = D_0084DFD0;
    for (i = 0; i < 10; i++, s++) {
        t = *s;
        if (t != NULL) {
            p->end = t;
            p->buf = t;
            p->count = 0;
            p->id = i;
            p++;
        }
    }
    s = D_00838830;
    p = D_0084DF60;
    for (i = 0; i < 10; i++, s++) {
        t = *s;
        if (t != NULL) {
            p->end = t;
            p->buf = t;
            p->count = 0;
            p->id = i;
            p++;
        }
    }
    for (i = 0; i < 4; i++) {
        q = &D_0083B930[i];
        q->buf = q->end = D_0083B780[i];
        q->count = 0;
        q->id = -1;
    }
}

#include "options.h"

/* Sets the offline session up and notes in the options (sessionReady) that it has been.
   Both games. */
void func_008201D0(void) {
    reset_offline_session();
    gOptions.sessionReady = 1;
}

extern s32 gSingleLargestFrameSize;
extern f32 gSingleFrameCounter;
char gSingleSentReceivedFmt[] = "S=%3d / R=%3d";
char gSingleFlagSizeFmt[] = "FLAG %d , SIZE %d (%d)";
char gSingleFourNumbersFmt[] = "%d %d %d %d";

s32 disabled_feature_query_zero(s32 slot);
void draw_debug_text_at_cursor(s32 x, s32 line, const char *fmt, ...);
void draw_debug_text_colored(s32 x, s32 line, s32 color, const char *fmt, ...);
u32 read_vblank_counter(void);
s32 activate_single_local_peer_zero(void);
void drain_nine_single_local_channels(s32 which);
void emit_single_room_owner_deltas(void);
void decrement_remote_claim_timers(void);
void service_disconnected_timed_claim_owners(void);

/* Runs the offline session once a frame: draws the debug display, then by state starts the session, counts the
   frame's bytes, drains the message queues, sends room changes and times the room owners; state 3 resets it.
   Both games. */
void func_00820200(void) {
    SingleWork *w;

    if (gOptions.unk10[2] != 0) {
        return;
    }
    w = &gPartnerWork;
    if (disabled_feature_query_zero(0) != 0 && disabled_feature_query_zero(0x68) != 0) {
        draw_debug_text_at_cursor(0x1E, 1, gSingleSentReceivedFmt, gPartnerWork.unk58, gPartnerWork.unk5C);
        if (gSingleLargestFrameSize < w->unk28) {
            gSingleLargestFrameSize = w->unk28;
        }
        draw_debug_text_colored(0xF, 4, -1, gSingleFlagSizeFmt, gOptions.unk10[2], w->unk28, gSingleLargestFrameSize);
        draw_debug_text_colored(0x26, 3, 0xFFFF0000, gSingleFourNumbersFmt, D_0083BD60[gOptions.room][0],
                      D_0083BD60[gOptions.room][1], D_0083BD60[gOptions.room][2],
                      D_0083BD60[gOptions.room][3]);
        if (gPartnerWork.unk5 != 0) {
            draw_debug_text_colored(0x26, 4, 0xFFFF0000, gSingleFourNumbersFmt, D_0083BB60[gOptions.room][0],
                          D_0083BB60[gOptions.room][1], D_0083BB60[gOptions.room][2],
                          D_0083BB60[gOptions.room][3]);
        }
    }
    switch (w->state) {
    case 0:
        w->state++;
        break;
    case 1:
        activate_single_local_peer_zero();
        break;
    case 2:
        if (gPartnerWork.unk4 != 0) {
            w->unk4C = read_vblank_counter();
            w->unk50 += w->unk40;
            w->unk54 += w->unk44;
            w->unk40 = 0;
            w->unk44 = 0;
            if (w->unk4C - w->unk48 >= 3600) {
                w->unk48 = w->unk4C;
                w->unk58 = w->unk50;
                w->unk5C = w->unk54;
                w->unk50 = 0;
                w->unk54 = 0;
            }
            gSingleFrameCounter += 1.0f;
            w->frames2 = gSingleFrameCounter;
            w->frames++;
            w->unk24 = 0;
            w->unk28 = 0;
        }
        if (gOptions.unk10[2] == 0) {
            memcpy(D_0083B960, D_0083BB60, 0x200);
            drain_nine_single_local_channels(1);
            drain_nine_single_local_channels(0);
            emit_single_room_owner_deltas();
        }
        if (gGame.state != 0 && gGame.state != 7) {
            decrement_remote_claim_timers();
            service_disconnected_timed_claim_owners();
        }
        break;
    case 3:
        reset_offline_session();
        gGame.unk29 = 1;
        break;
    }
}

extern u32 D_0023BE14;          /* players */

/* Marks the first D_0023BE14 players in gPartnerWork.unk38 as in the session; returns that number.
   @bug: unk38 holds 8 bytes and nothing limits D_0023BE14 to 8.
   match: written as returning the count, which keeps it in v0; as a void function it sits in a3.
   Both games. */
u32 mark_players_in_session(void) {
    u32 n = D_0023BE14;
    u32 i;

    for (i = 0; i < n; i++) {
        gPartnerWork.unk38[i] = 1;
    }
    return n;
}

/* Starts the offline session as player 0: marks it running and records the start time.
   Both games. */
s32 activate_single_local_peer_zero(void) {
    gPartnerWork.unk7 = 0;
    gPartnerWork.unk4 = 1;
    gPartnerWork.unk5 = 1;
    gPartnerWork.state++;
    gPartnerWork.unk3 = 5;
    gPartnerWork.unk48 = read_vblank_counter();
    gOptions.unk3B = 2;
    gGame.playerNo = gPartnerWork.unk7;
    mark_players_in_session();
    return 1;
}

#ifdef VERSION_F2
void func_001AC0B0(s32 op, s32 from);   /* (File 2, main: empty) */
#endif

void dispatch_single_control_channel(s32 n, ControlMsg *pkt);
void dispatch_single_gameplay_message(s32 n, u8 *data);

/* Hands each control message queued for remote player n to the control channel handler, then empties the queue.
   Both games. */
void drain_single_control_packet_slots(s32 n) {
    u32 i;
    u8 *dst;
    ControlMsg *pp;
    ControlMsg pkt;
    u8 *src;
    MsgRec *r;
    MsgQueue *q;

    if (n == 0) {
        return;
    }
    q = &D_0084DF60[n - 1];
    r = (MsgRec *)q->buf;
    pp = &pkt;
    while (q->count != 0) {
        pp->first = r->time;
        pp->player = r->from;
        pp->type = r->type;
        pp->flags = r->flags;
        dst = pp->payload;
        src = r->data;
        /* match: the original's copy loop is not rotated (the test sits below the body, entered by a jump).
           Natural forms tried: while, for with pointer steps, for with an index, for (;;) with the test at the top,
           a copy inside a static inline, a 0xF4-byte struct assignment (mwcc unrolls it two bytes at a time, 39
           words off), per-function optimisation levels 0 to 4 and the optimisation pragmas (12 to 54 words off). */
        i = 0;
        goto check;
    again:
        *dst++ = *src++;
        i++;
    check:
        if (i < 0xF4) {
            goto again;
        }
        dispatch_single_control_channel(n, pp);
        r++;
        q->count--;
        /* match: the pointers are compared as integers, as the draft that matched has them; not retried with
           pointer compares. */
        if ((s32)r >= (s32)q->end) {
            q->count = 0;
        }
    }
    q->end = q->buf;
}

/* Hands each gameplay message queued for remote player n to the gameplay message handler, then empties the queue.
   Both games. */
void drain_single_gameplay_packet_slots(s32 n) {
    u32 i;
    u8 *dst;
    ControlMsg *pp;
    ControlMsg pkt;
    u8 *src;
    MsgRec *r;
    MsgQueue *q;

    if (n == 0) {
        return;
    }
    q = &D_0084DFD0[n - 1];
    r = (MsgRec *)q->buf;
    pp = &pkt;
    while (q->count != 0) {
        pp->first = r->time;
        pp->player = r->from;
        pp->type = r->type;
        pp->flags = r->flags;
        dst = pp->payload;
        src = r->data;
        /* match: the original's copy loop is not rotated; the natural forms are listed at the first one above. */
        i = 0;
        goto check;
    again:
        *dst++ = *src++;
        i++;
    check:
        if (i < 0xF4) {
            goto again;
        }
        dispatch_single_gameplay_message(n, pp->payload);
        r++;
        q->count--;
        /* match: the pointers are compared as integers, as the draft that matched has them; not retried with
           pointer compares. */
        if ((s32)r >= (s32)q->end) {
            q->count = 0;
        }
    }
    q->end = q->buf;
}

/* Drains the control queues (which is 1) or the gameplay queues of players 1 to 9.
   Both games. */
void drain_nine_single_local_channels(s32 which) {
    s32 i;

    if (which == 1) {
        for (i = 1; i < 10; i++) {
            drain_single_control_packet_slots(i);
        }
    } else {
        for (i = 1; i < 10; i++) {
            drain_single_gameplay_packet_slots(i);
        }
    }
}

/* A message: a 4-byte header and up to 0x6C bytes. */
typedef struct {
    u8 type;
    u8 len;
    s8 idx;
    u8 unk3;
    u8 data[0x6C];
} Msg;

void wrap_and_append_single_outgoing_message(s32 to, Msg *m, s32 kind, s32 a3);
char gSingleAqBufferFullFmt[] = "AQ buff full (%d)";
extern char D_0083B188[];

/* Sends what the four outgoing buffers hold.
   Both games. */
void flush_and_reset_single_peer_accumulators(void) {
    s32 j;
    Msg m;
    MsgQueue *q;
    s32 i;
#ifdef VERSION_F2_PAL
    u8 *p;
#endif

    for (i = 0; i < 4; i++) {
        q = &D_0083B930[i];
        if (q->id == -1 || q->count == 0) {
            continue;
        }
        if (gPartnerWork.unk3 < 2) {
            if (disabled_feature_query_zero(0) != 0 && disabled_feature_query_zero(0x68) != 0) {
                draw_debug_text_colored(0xF, 3, 0xFFFF0000, gSingleAqBufferFullFmt, gPartnerWork.unk3);
            }
            break;
        }
#ifdef VERSION_F2_PAL
        p = (u8 *)&m;
        m.type = 0;
        m.len = (u8)q->count + 4;
        p++;
        p++;
        *p++ = i;
        *p++ = 0;
        memcpy(p, q->buf, q->count);
#else
        m.type = 0;
        m.len = (u8)q->count + 4;
        m.idx = i;
        m.unk3 = 0;
        memcpy(m.data, q->buf, q->count);
#endif
        wrap_and_append_single_outgoing_message(q->id, &m, 0, 4);
        if (disabled_feature_query_zero(0) != 0 && disabled_feature_query_zero(0x68) != 0) {
            draw_debug_text_colored(q->id % 4 * 6 + 0xD, q->id / 4 + 0xC, 0xFFFF0000, D_0083B188, q->id);
        }
    }
    for (j = 0; j < 4; j++) {
        D_0083B930[j].end = D_0083B930[j].buf;
        D_0083B930[j].count = 0;
        D_0083B930[j].id = -1;
    }
}

/* While the session runs: sends what the peers' buffers hold and keeps the frame's byte count (unk28 in unk40).
   Both games. */
void func_00820820(void) {
    if (gPartnerWork.unk4 != 0) {
        flush_and_reset_single_peer_accumulators();
        gPartnerWork.unk40 = gPartnerWork.unk28;
    }
}

/* The offline script (r%03d.sgl, loaded at D_008534C0): word 2 is the offset of a table, a count
   and then 12-byte entries; each entry's block has 16 offsets made pointers when it is loaded. */

typedef struct {
    s16 a;
    s16 b;
    s32 off;            /* 0x04: the entry's block, from the start of the file */
    s32 unk8;
} SglEntry;

extern s32 D_008534C0[];

static s32 get_script_room_count(void);
static SglEntry *get_script_room_entry(s32 i);
static s32 get_script_place_count(s32 i);
static u8 *get_script_places(s32 i);
static u8 *get_script_places_end(s32 i);
static s32 *get_script_room_offset_table(s32 i);
static s32 get_script_switch_count(s32 i);
static u8 *get_script_switches(s32 i);
static u8 *get_script_second_part(s32 i);
static s32 get_script_link_count(void);
static s32 *get_script_links(void);
static u8 *get_script_links_end(void);
static u8 *get_script_link_matrix(void);

typedef struct {
    u8 unk0[0x2A0];
    u8 roomVariant[0x80];   /* 0x2A0 */
} SceneData2A0;

extern SceneData2A0 D_0048AC10;
extern DrawObjFull gPlayers[];   /* the players */
void func_006CCDE0(s16 room);
void func_006CCD20(void);
void func_006CCDA0(void *players);

#ifdef VERSION_F2
s32 has_single_script(void);
#endif
void func_00825E30(s32 mode);
/* Sets up the offline script's rooms (mode 2: without starting them).
   Both games. */
void func_00825E30(s32 mode) {
    s32 i;
    s32 n;
    SglEntry *e;
    SglRoom *r;

    clear_single_room_navigation_banks();
#ifdef VERSION_F2   /* File 2: nothing without the data has_single_script checks */
    if (!has_single_script()) {
        return;
    }
#endif
    n = get_script_room_count();
    for (i = 0; i < n; i++) {
        if ((e = get_script_room_entry(i)) != NULL && D_0048AC10.roomVariant[e->a] == e->b) {
            r = &gPartnerRooms[e->a];
            r->used = 1;
            r->entry = i;
            r->nplaces = get_script_place_count(i);
            r->places = (SglPlace *)get_script_places(i);
            r->routes = get_script_places_end(i);
            r->unk94 = get_script_room_offset_table(i);
            r->n = get_script_switch_count(i);
            r->sw = (SglSwitch *)get_script_switches(i);
            r->ids = get_script_second_part(i);
            if (mode != 2) {
                func_006CCDE0(e->a);
            }
        }
    }
    gPartnerBufs.size = get_script_link_count();
    gPartnerBufs.links = (SglLink *)get_script_links();
    gPartnerBufs.unk8 = get_script_links_end();
    gPartnerBufs.buf = get_script_link_matrix();
    if (mode == 0) {
        func_006CCD20();
    } else if (mode == 1) {
        func_006CCDA0(gPlayers);
    }
}


/* The room table: its address (word 2 of the script is its offset).
   Both games. */
static s32 *get_script_room_table(void) {
    return (s32 *)((u8 *)D_008534C0 + D_008534C0[2]);
}

/* How many rooms the table lists.
   Both games. */
static s32 get_script_room_count(void) {
    return *get_script_room_table();
}

/* Entry i of the room table (NULL past the end).
   @bug: the test is count < i, so i == count passes and gives the record one past the last room.
   Both games. */
static SglEntry *get_script_room_entry(s32 i) {
    if (get_script_room_count() < i) {
        return NULL;
    }
    return (SglEntry *)(get_script_room_table() + 1) + i;
}

/* The data block of room table entry i (NULL without one).
   Both games. */
static u8 *get_script_room_block(s32 i) {
    SglEntry *e = get_script_room_entry(i);

    if (e == NULL) {
        return NULL;
    }
    return (u8 *)D_008534C0 + e->off;
}

/* The script's entry for room a, variant b (NULL: none).
   Both games. */
static SglEntry *find_script_room_entry(s32 a, s32 b) {
    s32 n = get_script_room_count();
    s32 i;
    SglEntry *e;

    for (i = 0; i < n; i++) {
        e = get_script_room_entry(i);
        if (e != NULL && e->a == a && e->b == b) {
            return e;
        }
    }
    return NULL;
}

/* Its unk8 (-1: none).
   Both games. */
s32 get_single_resource_variant_or_minus_one(s32 a, s32 b) {
    SglEntry *e = find_script_room_entry(a, b);

    if (e != NULL) {
        return e->unk8;
    }
    return -1;
}

void set_single_actor_goal_and_clear_nested_state_candidate(DrawObjFull *obj, u16 v);
void set_single_actor_action_and_clear_substates(DrawObjFull *obj, u16 v);

/* Sets the entry's unk8 to n (0-3) and makes every present partner think again.
   @bug: there is no test for a missing entry: a room and variant the script does not list write through NULL.
   Both games. */
void select_single_resource_variant(s32 a, s32 b, s32 n) {
    s32 i;
    DrawObjFull *o;

    if (n < 4) {
        find_script_room_entry(a, b)->unk8 = n;
        for (i = 0; i < 8; i++) {
            o = &gPlayers[i];
            if (o->active != 0 && o->isNpc != 0) {
                set_single_actor_goal_and_clear_nested_state_candidate(o, 0);
                set_single_actor_action_and_clear_substates(o, 0);
            }
        }
    }
}

/* How many places (64-byte records) entry i's block holds.
   Both games. */
static s32 get_script_place_count(s32 i) {
    s32 *p = (s32 *)get_script_room_block(i);

    if (p == NULL) {
        return 0;
    }
    return p[2];
}

/* What the second word of entry i's block points to (a table of 16 offsets).
   Both games. */
static s32 *get_script_room_offset_table(s32 i) {
    s32 *p = (s32 *)get_script_room_block(i);

    if (p == NULL) {
        return NULL;
    }
    return (s32 *)((u8 *)p + p[1]);
}

/* Turns the 16 offsets of each room's table into pointers (once, when the script is loaded).
   Both games. */
void func_008263B0(void) {
    s32 i;
    s32 j;
    s32 n;
    s32 *p;

    n = get_script_room_count();
    for (i = 0; i < n; i++) {
        p = get_script_room_offset_table(i);
        for (j = 0; j < 16; j++) {
            if (p[j] != 0) {
                p[j] += (s32)p;
            }
        }
    }
}

/* The link table: its address (word 1 of the script is its offset).
   Both games. */
static s32 *get_script_link_table(void) {
    return (s32 *)((u8 *)D_008534C0 + D_008534C0[1]);
}

/* How many links the table holds.
   Both games. */
static s32 get_script_link_count(void) {
    return *get_script_link_table();
}

/* Where the link records (12 bytes each) start.
   Both games. */
static s32 *get_script_links(void) {
    return get_script_link_table() + 1;
}

/* Where the link records end.
   Both games. */
static u8 *get_script_links_end(void) {
    s32 n = get_script_link_count();

    return (u8 *)get_script_links() + n * 12;
}

/* What follows the link records: a table of count x count bytes, in whole words.
   Both games. */
static u8 *get_script_link_matrix(void) {
    s32 n = get_script_link_count();

    return get_script_links_end() + ((n * n + 3) & ~3);
}

/* Where entry i's places start (12 bytes into its block).
   Both games. */
static u8 *get_script_places(s32 i) {
    u8 *p = get_script_room_block(i);

    if (p == NULL) {
        return NULL;
    }
    return p + 0xC;
}

/* Where entry i's places end (its routes follow).
   Both games. */
static u8 *get_script_places_end(s32 i) {
    s32 k = get_script_place_count(i);
    u8 *p = get_script_places(i);

    if (p == NULL) {
        return NULL;
    }
    return p + k * 64;
}

/* The number of switches entry i has, stored after the first part of its block (whose size is the block's first
   word).
   Both games. */
static s32 get_script_switch_count(s32 i) {
    s32 *p = (s32 *)get_script_room_block(i);

    if (p == NULL) {
        return 0;
    }
    return *(s32 *)((u8 *)p + (p[0] / 4) * 4 + 4);
}

/* Where entry i's switches start (after their count).
   Both games. */
static u8 *get_script_switches(s32 i) {
    s32 *p = (s32 *)get_script_room_block(i);

    if (p == NULL) {
        return NULL;
    }
    return (u8 *)(p + p[0] / 4 + 2);
}

/* Where the second part of entry i's block begins: the word that holds the switch count.
   Both games. */
static u8 *get_script_second_part(s32 i) {
    s32 *p = (s32 *)get_script_room_block(i);

    if (p == NULL) {
        return NULL;
    }
    return (u8 *)(p + p[0] / 4);
}


/* Queues a message for its receiver (offline, everything stays in this machine). Static, as in the original unit:
 * wrap_and_append_single_outgoing_message's registers depend on the compiler knowing what this uses.
 * Both games. */
static void append_single_packet_to_fixed_local_slot(MsgRec *m) {
    MsgRec *d;
    MsgQueue *q;
    u8 *dst;
    u8 *src;
    u32 i;

    if (m->to == 0) {
        return;
    }
    if (m->flags == 0) {
        q = &D_0084DFD0[m->to - 1];
    } else {
        q = &D_0084DF60[m->to - 1];
    }
    d = (MsgRec *)q->end;
    d->to = m->to;
    d->kind = m->kind;
    d->len = m->len;
    d->time = m->time;
    d->from = m->from;
    d->type = m->type;
    d->flags = m->flags;
    src = m->data;
    dst = d->data;
    /* match: the original's copy loop is not rotated; the natural forms are listed at the first one above. */
    i = 0;
    goto check;
again:
    *dst++ = *src++;
    i++;
check:
    if (i < 0xF4) {
        goto again;
    }
    q->count++;
    q->end += 0x100;
}

extern char gSingleStarsMsg[];

/* Sends a message: kind 0 to one receiver, 1 to everyone.
   Both games. */
void wrap_and_append_single_outgoing_message(s32 to, Msg *msg, s32 kind, s32 a3) {
    MsgRec r;
    MsgRec *p;

    if (to > 0) {
        if (to >= 10) {
            return;
        }
    } else {
        return;
    }
    if (msg->len > 0xF0U) {
        draw_debug_text_colored(0xD, 5, 0xFFFF0000, gSingleStarsMsg);
    } else {
        r.kind = a3;
        p = &r;
        r.len = msg->len;
        r.time = gPartnerWork.frames;
        r.type = msg->type;
        switch (kind) {
        case 0:
            p->to = to;
            /* match: `from` is read back from the halfword just written to `to`, as the matching code has it (the
               two hold the same value here); not retried with `to`. */
            p->from = *(u16 *)&p->to;
            p->flags = 0;
            break;
        case 1:
            p->to = 7;
            p->from = gGame.playerNo + 1;
            p->flags = 0x80;
            break;
        }
        memcpy(p->data, msg, p->len);
        gPartnerWork.unk24++;
        gPartnerWork.unk28 += p->len + 0x10;
        append_single_packet_to_fixed_local_slot(p);
    }
}

/* A Msg with room for the most changes one message carries: 2 header bytes and 8 changes of 5 bytes. */
typedef struct {
    u8 type;
    u8 len;
    s8 idx;
    u8 unk3;
    u8 data[0x2C];
} OwnerDeltaMsg;

/* Sends the rooms whose four players changed since the last send (as the owner's room change message).
   @bug: more than 8 changed rooms in one frame make it loop forever (while (1)); the message has room for 8.
   Both games. */
void emit_single_room_owner_deltas(void) {
    u8 *out;
    u8 *b;
    s32 i;
    s32 n;
    u8 *rb;
    u8 *a;
    u8 *ra;
    s32 j;
    OwnerDeltaMsg buf;

    if (gPartnerWork.unk5 == 0) {
        return;
    }
    buf.type = 4;
    buf.len = 0;
    buf.data[0] = 2;
    out = &buf.data[2];
    buf.idx = gGame.playerNo;
    n = 0;
    buf.unk3 = 4;
    buf.data[1] = 0;
    for (i = 0; i < 128; i++) {
        ra = D_0083BB60[i];
        rb = D_0083B960[i];
        a = ra;
        b = rb;
        for (j = 0; j < 4; j++, a++, b++) {
            if (*a != *b) {
#ifdef VERSION_F2_PAL
                *out++ = i;
                n++;
                *out++ = rb[0];
                *out++ = rb[1];
                *out++ = rb[2];
                *out++ = rb[3];
#else
                out[0] = i;
                n++;
                out[1] = rb[0];
                out[2] = rb[1];
                out[3] = rb[2];
                out[4] = rb[3];
                out += 5;
#endif
                memcpy(ra, rb, 4);
                break;
            }
        }
    }
    if (n == 0) {
        return;
    }
    if (n > 8) {
        while (1) {
        }
    }
    buf.len = n * 5 + 6;
    wrap_and_append_single_outgoing_message(7, (Msg *)&buf, 1, 4);
}

/* Tells whether room changes are exchanged this session (gPartnerWork.unk5).
   Both games. */
s32 func_00821750(void) {
    return gPartnerWork.unk5;
}

/* Tells whether player i is in the session.
   Both games. */
s32 func_00821D00(s32 i) {
    return gPartnerWork.unk38[i];
}

/* Which player is in room (-1: nobody).
   Both games. */
s32 func_00821D20(s32 room) {
    u8 p;

    if (room >= 0x80) {
        return -1;
    }
    p = D_0083BD60[room][0];
    if (p == 0xFF) {
        return -1;
    }
    return p;
}

/* The message with a player's position (type 2). */
typedef struct {
    u8 type;
    u8 len;
    s8 idx;
    u8 unk3;
    Vec3 pos;           /* 0x04 */
    s16 dir;            /* 0x10 */
    s16 to;             /* 0x12 */
    s16 from;           /* 0x14 */
} PosMsg;

/* Sends our player's position and heading to player `to`.
   Both games. */
void enqueue_single_local_actor_transform(s32 to) {
    PosMsg m;
    DrawObjFull *o;

    m.type = 2;
    m.len = 0x18;
    m.idx = 0;
    m.unk3 = 2;
    o = &gPlayers[gGame.playerNo];
    m.pos = *(Vec3 *)o->pos;
    m.dir = o->unk92;
    m.to = to;
    m.from = gGame.playerNo;
    wrap_and_append_single_outgoing_message(7, (Msg *)&m, 0, 1);
}

/* Takes a position message meant for us: puts its sender there.
   Both games. */
void apply_single_addressed_actor_transform(PosMsg *m, s32 from) {
    DrawObjFull *o;

    if (m->to == gGame.playerNo) {
        o = &gPlayers[m->from];
        *(Vec3 *)o->pos = m->pos;
        o->unk92 = m->dir;
        gPartnerWork.unk34[m->from] = 0;
        /* match: the original reaches this byte from &gPlayers->visible, not through o */
        ((u8 *)&gPlayers->visible)[m->from * sizeof(DrawObjFull)] |= 0x80;
    }
}

/* Does nothing: the handler of the roster message (channel 6, kind 1, while in state 7).
   Both games. */
void ignore_channel6_roster_message(u8 a, u8 *p) {
}

/* Ends the offline session: clears the options' sessionReady and unk3B. (MH1's symbol name: SaveNetFile_init, "save
   net file init".)
   Both games. */
void SaveNetFile_init(void) {
    gOptions.sessionReady = 0;
    gOptions.unk3B = 0;
}

/* Whether player p (0-3) is the first one in the current room.
   Both games. */
s32 func_00821C30(s32 p) {
    u16 room;

    if (p > 3) {
        return 0;
    }
    room = gOptions.room;
    if (room >= 0x80) {
        return 0;
    }
    return (u8)p == D_0083BD60[room][0];
}

/* Whether player p (0-3) is in the current room.
   Both games. */
s32 func_00821C80(s32 p) {
    u16 room;
    s32 i;
    u8 *q;

    if (p > 3) {
        return 0;
    }
    room = gOptions.room;
    if (room >= 0x80) {
        return 0;
    }
    for (i = 0, q = D_0083BD60[room]; i < 4; i++, q++) {
        if (*q == (u8)p) {
            return 1;
        }
    }
    return 0;
}

char gSingleSendDataFullFmt[] = "!!Send data full (%d)!!";
char gSinglePlayerDataFullFmt[] = "!!PL DATA full (%d)!!";
void coalesce_single_outgoing_peer_message(s32 to, Msg *m, s32 kind);

/* Sends message m to 'to' (1-9; 10 means 8): to players 1-4 (kind 0) it is queued, else it is sent now when there is
   room. Nothing is sent while the session is not running.
   Both games. */
void func_00821170(s32 to, Msg *m, s32 kind, s32 a3);
void func_00821170(s32 to, Msg *m, s32 kind, s32 a3) {
    SingleWork *w = &gPartnerWork;
    s32 n;
    s16 c;
    MsgQueue *q;

    if (gPartnerWork.unk4 == 0) {
        return;
    }
    if (w->frames == 0 && to != 6 && to != 7) {
        return;
    }
    if (to == 10) {
        to = 8;
    } else if (to > 0 && to < 10) {
        m->idx = gGame.playerNo;
    } else {
        return;
    }
    if (to > 0 && to < 5 && kind == 0) {
        coalesce_single_outgoing_peer_message(to, m, kind);
        return;
    }
    if (w->unk3 < 2) {
        if (disabled_feature_query_zero(0) != 0 && disabled_feature_query_zero(0x68) != 0) {
            draw_debug_text_colored(0xF, 3, 0xFFFF0000, gSingleAqBufferFullFmt, w->unk3);
        }
        return;
    }
    q = &D_0083B930[gGame.playerNo];
    c = q->count;
    n = w->unk28;
    if (c != 0) {
        n += (s16)(s32)c + 0x10;    /* match: the original re-extends the loaded count */
    }
    if (n >= 0x200) {
        if (disabled_feature_query_zero(0) != 0 && disabled_feature_query_zero(0x68) != 0) {
            draw_debug_text_colored(0xF, 3, 0xFFFF0000, gSingleSendDataFullFmt, n);
        }
        return;
    }
    wrap_and_append_single_outgoing_message(to, m, kind, a3);
    if (disabled_feature_query_zero(0) != 0 && disabled_feature_query_zero(0x68) != 0) {
        draw_debug_text_colored(to % 4 * 6 + 0xD, to / 4 + 0xC, 0xFFFF0000, D_0083B188, to);
    }
}

/* Queues m for player 'to' (1-4), in 4-byte steps (another player's queue: sent now).
   Both games. */
void coalesce_single_outgoing_peer_message(s32 to, Msg *m, s32 kind) {
    s32 total;
    s32 len;
    s32 n;
    MsgQueue *q;
    s32 c;

    if (to == 0) {
        return;
    }
    len = m->len;
    q = &D_0083B930[to - 1];
    if (len == 0) {
        return;
    }
    n = (len + 3) / 4 * 4;
    if (q->id != -1 && q->id != to) {
        wrap_and_append_single_outgoing_message(to, m, kind, 4);
        if (disabled_feature_query_zero(0) != 0 && disabled_feature_query_zero(0x68) != 0) {
            draw_debug_text_colored(to % 4 * 6 + 0xD, to / 4 + 0xC, 0xFFFF0000, D_0083B188, to);
        }
    }
    total = gPartnerWork.unk28;
    if (q->count != 0) {
        total += (s16)(s32)q->count + 0x10;    /* match: the original re-extends the loaded count */
    }
    if (total >= 0x200) {
        if (disabled_feature_query_zero(0) != 0 && disabled_feature_query_zero(0x68) != 0) {
            draw_debug_text_colored(0xF, 3, 0xFFFF0000, gSingleSendDataFullFmt, total);
        }
        return;
    }
    q->id = to;
    c = q->count + n;
    if (c >= 0x6C) {
        if (disabled_feature_query_zero(0) != 0 && disabled_feature_query_zero(0x68) != 0) {
            draw_debug_text_colored(0xF, 3, 0xFFFF0000, gSinglePlayerDataFullFmt, c);
        }
        return;
    }
    q->count = c;
    memcpy(q->end, m, len);
    q->end += n;
}

extern char D_0083B0C0[];       /* "RS %d" */
extern s8 D_0084E045[];

/* Player 0 (the only one offline) enters room `room`: with `mode` zero it tells the others its room value (message
   4, while that is under 0x80); otherwise, when unk5 is set, it is put in the room's first free place of D_0083B960
   and taken out of every other room, closing the gap. The offline copy of NETAQ.BIN's func_00821130;
   func_00821B10 is the leaving case.
   Both games. */
void func_00821950(s32 player, s32 room, s32 mode) {
    struct {
        u8 type;
        u8 len;
        u8 from;
        u8 unk3;
        u8 unk4;
        u8 who;
        u8 room;
        u8 unk7;
        u8 pad[8];
    } m;
    s32 i;
    s32 j;
    u8 *e;
    u8 *p;
    u8 *q;
    u16 r;

    if (player != 0) {
        return;
    }
    /* match: the original tests player < 4 after player != 0 (always true), as func_00821B10; unk4 is set after
       unk3, the order of func_00821B10's stores */
    if (player < 4) {
        if (mode == 0) {
            r = gPlayers[player].room;
            if (r < 0x80 && player == gGame.playerNo) {
                m.len = 8;
                m.room = r;
                m.type = 4;
                m.from = gGame.playerNo;
                m.who = gGame.playerNo;
                m.unk3 = 4;
                m.unk4 = 0;
                m.unk7 = 0;
                wrap_and_append_single_outgoing_message(7, (Msg *)&m, 0, 4);
            }
        } else if (gPartnerWork.unk5 != 0) {
            for (i = 0, p = e = D_0083B960[room]; i < 4; i++, p++) {
                if (*p == (u8)player) {
                    return;
                }
            }
            for (i = 0; i < 4; i++, e++) {
                if (*e == 0xFF) {
                    *e = player;
                    break;
                }
            }
            p = D_0083B960[0];
            for (i = 0; i < 512; i++, p++) {
                if (i / 4 != room && *p == (u8)player) {
                    q = D_0083B960[i / 4];
                    for (j = 0; j < 4; j++, q++) {
                        if (*q == (u8)player) {
                            break;
                        }
                    }
                    for (; j < 3; j++, q++) {
                        q[0] = q[1];
                    }
                    *q = 0xFF;
                }
            }
        }
    }
}

extern s32 D_0084E048[];
extern s16 D_0023BBA0;
extern u8 D_0023BB28;
void draw_debug_text_at_cursor(s32 x, s32 line, const char *fmt, ...);
void Net_RecvFlagMsg(u8 *m, s32 from);
void ignore_channel6_roster_message(u8 a, u8 *p);
void set_actor_room_object_reply_code(u8 a, u8 b, u8 c);
void func_00821B10(s32 player, s32 room, s32 gone);
void RoomMark_ReadMessage(u8 channel, void *data, s32 unused);
void decode_inbound_actor_snapshot_events_and_apply_resolved_entity_updates_candidate(s32 n, u8 *m, s32 a);
void apply_auxiliary_actor_descriptor(u8 *m, s32 a);

/* A message that arrived on channel n (1 to 9); m[2] is who sent it.
   Both games. */
void dispatch_single_gameplay_message(s32 n, u8 *m) {
    s32 from;
    s32 bit;

    if (disabled_feature_query_zero(0) != 0 && disabled_feature_query_zero(0x68) != 0) {
        draw_debug_text_at_cursor(n % 4 * 6 + 0xD, n / 4 + 7, D_0083B0C0, n);
    }
    if (n < 0) {
        return;
    }
    from = m[2];
    switch (n) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        break;
    case 5:
        if (gGame.unkA6 == 0 && from != gGame.playerNo) {
            Net_RecvFlagMsg(m, from);
        }
        break;
    case 6:
        if (gGame.state == 7) {
            switch (m[0]) {
            case 0:
                if (from != gGame.playerNo) {
                    gGame.unk20[0] = m[4];
                    gGame.unk2F = m[5];
                    D_0023BBA0 = m[6] | (m[7] << 8);
                }
                break;
            case 1:
                if (D_0084E045[0] == 0) {
                    ignore_channel6_roster_message(m[4], m + 5);
                }
                break;
            case 2:
                gGame.unk62 = m[4];
                break;
            case 3:
                gGame.unkB7 = 1;
                break;
            case 5:
                if (from != gGame.playerNo) {
                    gGame.difficulty = m[4];
                    gGame.unkBB = 1;
                }
                break;
            case 6:
                if (from != gGame.playerNo) {
                    D_0023BB28 = m[4];
                    gGame.unkBB = 1;
                }
                break;
            }
        } else {
            switch (m[0]) {
            case 4:
                bit = 1 << m[4];
                if (!(gGame.unkB6 & bit)) {
                    gGame.unkB6 |= bit;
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
            set_actor_room_object_reply_code(m[4], m[5], m[6]);
            break;
        case 1:
            if (D_0084E045[0] == 0 && m[8] == gGame.playerNo) {
                D_0084E048[0] = *(s32 *)(m + 4);
            }
            break;
        case 2:
            apply_single_addressed_actor_transform((PosMsg *)m, from);
            break;
        case 3:
            m[0] = m[3];
            Net_RecvFlagMsg(m, from);
            break;
        case 4:
            switch (m[4]) {
            case 0:
                func_00821950(m[5], m[6], 1);
                break;
            case 1:
                func_00821B10(m[5], m[6], 1);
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

extern char D_0083B118[];

/* Acts on a packet that arrived on control channel n (1 to 4 and 7 are passed on to Single_ForwardControlMsg; 8 is
   ignored)
   and shows the channel on the debug screen.
   Both games. */
void dispatch_single_control_channel(s32 n, ControlMsg *m) {
    if (disabled_feature_query_zero(0) != 0 && disabled_feature_query_zero(0x68) != 0) {
        draw_debug_text_at_cursor(n % 4 * 6 + 0xD, n / 4 + 7, D_0083B118, n);
    }
    switch (n) {
    case 1:
    case 2:
    case 3:
    case 4:
        Single_ForwardControlMsg(m, 0);
        return;
    case 7:
        Single_ForwardControlMsg(m, 0);
        break;
    case 8:
        break;
    }
}

/* A time message (type 1). */
typedef struct {
    u8 type;
    u8 len;
    s8 idx;
    u8 unk3;
    s32 time;           /* 0x04 */
    u8 to;              /* 0x08 */
} TimeMsg;

/* The answer to an item request (8 bytes). */
typedef struct {
    u8 type;
    u8 len;
    u8 from;            /* our player */
    u8 unk3;
    u8 to;              /* the player asking + 1 */
    u8 r;               /* 1 granted, 2 refused */
    u8 req;             /* its number */
    u8 unk7[9];
} ItemReply;

/* Answers player to's item request req with r (as the server would).
   Both games. */
void send_item_request_reply(s32 to, s32 r, s32 req);
void send_item_request_reply(s32 to, s32 r, s32 req) {
    ItemReply m;
    /* match: 7 is the length and the target in one variable, as the matching code has it; not retried plain. */
    s32 n = 7;

    m.r = r;
    m.req = req;
    m.len = n;
    m.to = to + 1;
    m.type = 0;
    m.unk3 = 0;
    m.from = gGame.playerNo;
    wrap_and_append_single_outgoing_message(n, (Msg *)&m, 0, 4);
}
s32 func_00821C30(s32 player);
s32 ItemSlot_IsReservedByOther(u8 item, u8 who);
void ItemSlot_Reserve(u8 item, u8 who);
void ItemSlot_Release(u8 item, u8 who);
s32 claim_room_grid_object_secondary_direction_when_input_gate_allows_candidate(u8 item, u16 dir);
void clear_room_grid_object_secondary(u8 item);
s32 test_room_grid_object_counter_below_capacity_and_not_transitioning_candidate(u8 item);
void increment_room_grid_object_capacity(u8 item);
void decrement_room_grid_object_capacity(u8 item);

/* The first byte of gPlayers's element unk1E2, which the original reaches through its own symbol D_00476FB2. */
typedef struct {
    u8 v;
#ifdef VERSION_F1_PAL
    u8 pad[0x10EF];
#else
    u8 pad[0x10DF];
#endif
} DrawObjByte;
extern DrawObjByte D_00476FB2[];

/* NOT USED BY FILE 2: its own is in offline_mode/item_request_f2.c. */
/* (Offline, standing in for the server) an item request from player to, of the kind in the message (1 reserve an
   item, 2 release it, 3 to 6 the room grid object's claims and counts), answered with
   send_item_request_reply (1 yes, 2 no); with c, ours is only granted when func_00821C30 says.
   File 1 only. */
void func_00821D60(ForwardMsg *f, s32 to, s32 c);
void func_00821D60(ForwardMsg *f, s32 to, s32 c) {
    s32 r;
    s32 kind;
    s32 ok;
    s32 item;
    s32 req;
    u8 who;

    kind = f->data[0];
    item = f->data[4];
    who = f->data[5];
    req = f->data[6];

    if (c != 0) {
        if (who == D_00476FB2[gGame.playerNo].v) {
            ok = func_00821C30(gGame.playerNo);
        } else {
            ok = 0;
        }
    } else {
        ok = 1;
    }
    switch (kind) {
    case 1:
        r = 2;
        if (ItemSlot_IsReservedByOther(item, to) == 0 && ok != 0) {
            ItemSlot_Reserve(item, to);
            r = 1;
        }
        send_item_request_reply(to, r, req);
        break;
    case 2:
        ItemSlot_Release(item, to);
        break;
    case 3:
        r = 2;
        if (claim_room_grid_object_secondary_direction_when_input_gate_allows_candidate(item, f->data[7] << 8) != 0
            && ok != 0) {
            r = 1;
        }
        send_item_request_reply(to, r, req);
        break;
    case 4:
        clear_room_grid_object_secondary(item);
        send_item_request_reply(to, 1, req);
        break;
    case 5:
        r = 2;
        if (test_room_grid_object_counter_below_capacity_and_not_transitioning_candidate(item) != 0 && ok != 0) {
            increment_room_grid_object_capacity(item);
            r = 1;
        }
        send_item_request_reply(to, r, req);
        break;
    case 6:
        decrement_room_grid_object_capacity(item);
        break;
    }
}
void enqueue_single_local_actor_transform(s32 to);
/* Takes the rooms' four players from a message: (len - 6) / 5 entries of a room number and its 4 player bytes.
   Both games. */
void apply_single_received_owner_deltas(u8 *data) {
    u8 *p = data + 6;
    s32 i;
    s32 n = (data[1] - 6) / 5;

    for (i = 0; i < n; i++) {
        u8 *f = D_0083BD60[p[0]];

#ifdef VERSION_F2_PAL
        p++;
        *f++ = *p++;
        *f++ = *p++;
        *f++ = *p++;
        *f++ = *p++;
#else
        f[0] = p[1];
        f[1] = p[2];
        f[2] = p[3];
        f[3] = p[4];
        p += 5;
#endif
    }
}

/* Acts on a message passed on from slot `to`, by its type (data[3]): 0 an item request (answered), 1 a time
   reply, 2 another player's actor position, 3 a scenario flag message, 4 a room owner change.
   Both games. */
void sync_host_sub(ForwardMsg *f, s32 to) {
    s32 save;
    TimeMsg m;

    if (f->kind == 0) {
        return;
    }
    switch (f->data[3]) {
    case 0:
        if (D_0084E045[0] != 0) {
            func_00821D60(f, to, 0);
        }
        break;
    case 1:
        if (D_0084E045[0] != 0) {
            save = D_0084E048[0];
            m.len = 0xA;
            m.to = to;
            m.type = 1;
            m.unk3 = 1;
            m.idx = 0;
            m.time = save + 6;
            D_0084E048[0] = f->first;
            wrap_and_append_single_outgoing_message(7, (Msg *)&m, 0, 4);
            D_0084E048[0] = save;
        }
        break;
    case 2:
        if (to != gGame.playerNo) {
            enqueue_single_local_actor_transform(to);
        }
        break;
    case 3:
        Net_RecvFlagMsg(f->data, to);
        break;
    case 4:
        switch (f->data[4]) {
        case 0:
        case 1:
            break;
        case 2:
            apply_single_received_owner_deltas(f->data);
            break;
        }
        break;
    }
}

/* (Offline) player 0 leaves room (gone 0: tells the others its room; else it leaves room's
   list D_0083B960, when unk5).
   Both games. */
void func_00821B10(s32 player, s32 room, s32 gone) {
    struct {
        u8 type;
        u8 len;
        u8 from;
        u8 unk3;
        u8 unk4;
        u8 who;
        u8 room;
        u8 unk7;
        u8 pad[8];
    } m;
    s32 i;
    s32 j;
    u8 *e;
    u16 r;

    if (player != 0) {
        return;
    }
    /* match: the original tests player < 4 after player != 0 (always true) */
    if (player < 4) {
        if (gone == 0) {
            r = gPlayers[player].room;
            if (r < 0x80 && player == gGame.playerNo) {
                m.len = 8;
                m.room = r;
                m.type = 4;
                m.unk4 = 1;
                m.from = gGame.playerNo;
                m.who = gGame.playerNo;
                m.unk3 = 4;
                m.unk7 = 0;
                wrap_and_append_single_outgoing_message(7, (Msg *)&m, 0, 4);
            }
        } else if (gPartnerWork.unk5 != 0) {
            for (i = 0, e = D_0083B960[room]; i < 4; i++, e++) {
                if (*e == (u8)player) {
                    u8 *q;
                    for (j = i, q = e; j < 3; j++, q++) {
                        q[0] = q[1];
                    }
                    *q = 0xFF;
                }
            }
        }
    }
}

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

char gSingleStarsMsg[] = "***";

char D_0083B118[] = "RO %d";

char D_0083B188[] = "S- %d";
