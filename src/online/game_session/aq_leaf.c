/* BOTH GAMES | online > game session > aq_leaf.c */
/* NETAQ.BIN: small functions of the AQ session layer. */
#include "common.h"
#include "capcom/types_4.h"

/* the AQ session's state at D_00825CF0 (aq_msg.c's AQSTATE), as far as these functions reach it */
typedef struct { u8 pad0[0x28]; s32 unk28; u8 pad2C[0x14]; s32 unk40; } AQState;
typedef struct { u8 n; u8 pad1[4]; u8 host; u8 pad6; u8 id; u8 pad8[0x40]; s32 unk48; } AQSession;
/* a player's pending data (aq_msg.c's AQPENDING) */
typedef struct { s16 unk0; s16 unk2; u8 *unk4; u8 *unk8; } AQPlTime;
typedef struct { u8 pad0[4]; u8 n; u8 pad5[3]; u8 a[4]; u8 b[4]; s16 c[4]; } AQSlots;
typedef struct { u32 time; u16 unk4; } AQRecord;
/* a row of the settings file's table of 50 names (0x30 bytes each) */
typedef struct { s8 used; u8 pad[0x2F]; } AQSLOT;
/* the item table at D_00358F00 (12 bytes, ends at id 999) */
typedef struct {
    u16 id;
    u8 val;
    u8 unk3[9];
} AqItem;
/* one of the four lbShop entries */
typedef struct {
    s8 used;            /* 0x0 */
    s8 id;              /* 0x1 */
    s8 unk2;            /* 0x2 */
    s8 unk3;            /* 0x3 */
    s8 unk4;            /* 0x4 */
    s8 unk5;            /* 0x5 */
    u8 unk6[2];
    u8 name[8];         /* 0x8 */
    u8 second[0x14];    /* 0x10 */
} AQShopEntry;          /* 0x24 */

extern u8 D_0023C278[8];
extern u8 D_0023C280;
extern u32 D_0023C284;
extern s32 D_0023C288;
extern s32 D_0023B9B8;
extern AQSlots D_002F88B0;
extern u8 D_002F88B6[];
extern u8 D_00301D60[];
extern u16 D_003065AC[];
extern s8 D_003065CA[];
extern AqItem D_00358F00[];
extern AQSLOT D_0035E270[];
extern u8 D_0048BF7D[];
extern u8 D_0048C029[];
#ifdef VERSION_F2
s8 D_00824640[64] = {
    0, 2, 2, 2, 2, 2, 2, 3, 3, 3, 3, 3, 2, 2, 3, 2,
    2, 3, 2, 2, 2, 2, 3, 3, 3, 3, 3, 3, 3, 3, 3, 2,
    3, 2, 2, 2, 3, 3, 2, 3, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};
#else
s8 D_00824640[64] = {
    0, 2, 2, 2, 2, 2, 2, 3, 3, 3, 3, 3, 0, 0, 3, 2,
    2, 3, 2, 2, 2, 2, 3, 3, 3, 3, 3, 3, 3, 3, 3, 2,
    3, 2, 2, 2, 3, 2, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};
#endif
extern char D_00824BC8[];
extern u8 D_00825400[][3];
extern u8 D_00825410[], D_00825610[];
extern u8 D_00825810[][4];
extern u8 D_00825A10[][0xAC];
extern AQPlTime D_00825CC0[];
extern u8 D_00825CF0[];
extern s8 D_00825CF4[];
extern s8 D_00825CF5[];
extern u8 D_00825D28[];
extern AQShopEntry lbShop[];
extern u8 D_008B4C40[];
extern s32 D_008B910C[];

void *memcpy(void *, const void *, int);
void *memset(void *, int, int);
char *strcpy(char *, const char *);
int strncmp(const char *, const char *, u32);
int sprintf(char *, const char *, ...);
int read_vblank_counter();
void CngNetPS2ModuleBootInitialize(int, int);
u8 *CngNetAQcommandExec();
void CngNetAQSessionInit_online(int);
void CngNetAQSessionExit(int);
void CngNetAQSessionExit_online(int);
int CngNetAQSessionCheck();
int CngNetAQConnectIdGet();
int CngNetAQIsHost();
u8 CngNetAQJoinNumGet(s32);
void CngNetAQPacketSend(s32, s32);
void func_0064D140(s32, u8 *, s32);
char *Map_FindLabel(u16);
char *decode_event_list_text();
void enqueue_outgoing_net_message(int chan, u8 *msg, int mode, u8 seq);
void flush_peer_message_accumulators(void);

/* Sends message 0 (7 bytes) from this console's player: three values. */
void send_peer_action_result_message(int a, u8 b, u8 c) {
    u8 m[16];

    m[1] = 7;
    m[4] = a + 1;
    m[5] = b;
    m[6] = c;
    m[0] = 0;
    m[3] = 0;
    m[2] = D_0048BF7D[0];
    enqueue_outgoing_net_message(7, m, 0, 4);
}

/* Hands each gameplay update bundled in msg (after its 4-byte header, each padded to a whole word) to func_0064D140. */
void apply_aligned_bundled_gameplay_updates(s32 a, u8 *msg) {
    s32 n;
    u8 *p;

    p = msg + 4;
    n = msg[1] - 4;

    while (n > 0) {
        s32 len = p[1];

        func_0064D140(a, p, 0);
        len = (len + 3) / 4 * 4;
        n -= len;
        p += len;
    }
}

/* The byte D_00825CF5. */
s8 func_00820F20(void) {
    return D_00825CF5[0];
}

/* Empty. */
void func_00820F30(void) {
}

/* Applies the room owner rows a message carries: each 5-byte entry names a room and gives its four owners. */
void apply_received_room_owner_row_deltas(u8 *msg) {
    u8 *p = msg + 6;
    s32 i;
    s32 n = (msg[1] - 6) / 5;

    for (i = 0; i < n; i++) {
        u8 *e = D_00825810[p[0]];
        e[0] = p[1];
        e[1] = p[2];
        e[2] = p[3];
        e[3] = p[4];
        p += 5;
    }
}

/* Whether player i (0 to 3) is the first owner listed for the current room (D_003065AC). */
s32 func_008214A0(s32 i) {
    u16 r;

    if (i > 3) {
        return 0;
    }
    r = D_003065AC[0];
    if (r >= 0x80) {
        return 0;
    }
    return (u8)i == D_00825810[r][0];
}

/* Whether player i (0 to 3) is one of the four owners listed for the current room. */
s32 func_008214F0(s32 i) {
    u16 r;
    u8 *p;
    s32 k;

    if (i > 3) {
        return 0;
    }
    r = D_003065AC[0];
    if (r >= 0x80) {
        return 0;
    }
    p = D_00825810[r];
    for (k = 0; k < 4; k++, p++) {
        if (*p == (u8)i) {
            return 1;
        }
    }
    return 0;
}

/* Byte i of D_00825D28. */
u8 func_00821570(int i) {
    return D_00825D28[i];
}

/* The first owner listed for room i, or -1 (none, or i out of range). */
s32 func_00821590(s32 i) {
    s32 v;

    if (i >= 0x80) {
        return -1;
    }
    v = D_00825810[i][0];
    if (v == 0xFF) {
        return -1;
    }
    return v;
}

/* Counts the entries of D_00825400 (of 4) that are in use (not 0xFF). */
s32 count_nonempty_peer_roster_slots(void) {
    s32 n = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (D_00825400[i][0] != 0xFF) {
            n++;
        }
    }
    return n;
}

/* Copies the first n of the three-byte entries D_00825400 into the AQ slots D_002F88B0, clears the other slots. */
void publish_peer_roster_prefix_and_count(s32 n) {
    AQSlots *s = &D_002F88B0;
    s32 i;

    for (i = 0; i < n; i++) {
        s->a[i] = D_00825400[i][0];
        s->b[i] = D_00825400[i][1];
        s->c[i] = D_00825400[i][2];
    }
    for (; i < 4; i++) {
        s->a[i] = 0;
        s->b[i] = 0;
        s->c[i] = 0;
    }
    s->n = n;
}

/* Clears the AQ session's state, player tables and message lists. */
void reset_network_overlay_state(void) {
    s32 i;

    memset(D_00825CF0, 0, 0x60);
    memset(D_0023C278, 0, 8);
    memset(D_00825810, 0xFF, 0x200);
    memset(D_00825610, 0xFF, 0x200);
    memset(D_00825410, 0xFF, 0x200);
    for (i = 0; i < 4; i++) {
        D_00825CC0[i].unk4 = D_00825CC0[i].unk8 = D_00825A10[i];
        D_00825CC0[i].unk2 = 0;
        D_00825CC0[i].unk0 = -1;
    }
}

/* Joins the online session and counts the attempt. */
void start_online_session(void) {
    CngNetAQSessionInit_online(D_0023B9B8);
    D_00825CF0[0]++;
}

/* Once the session is up, takes its connection id and whether this console hosts it; 1 when up. */
s32 poll_session_up(void) {
    s32 r = 0;
    AQSession *s = (AQSession *)D_00825CF0;

    D_00825CF4[0] = CngNetAQSessionCheck(D_0023B9B8);
    if (D_00825CF4[0] != 0) {
        s->n++;
        s->id = CngNetAQConnectIdGet(D_0023B9B8);
        s->host = CngNetAQIsHost(D_0023B9B8);
        s->unk48 = read_vblank_counter();
        r = 1;
        D_003065CA[1] = r;
        D_0048BF7D[0] = s->id;
        D_0048C029[0] = r;
    }
    return r;
}

/* Copies the 0x200-byte table D_00825810 into D_00825610 and D_00825410 */
void copy_item_table(void) {
    memcpy(D_00825610, D_00825810, 0x200);
    memcpy(D_00825410, D_00825810, 0x200);
}

/* Takes the next command due by now from a sender's lists (the second when bit 7 of mode is set); 0 when none is. */
u8 *run_net_command(void *sender, int mode, int now) {
    return CngNetAQcommandExec(sender, mode, now);
}

/* When the session runs and this frame queued anything: sends the peers' buffers and then the frame's packet. */
void func_00822760(void) {
    AQPlTime *t = &D_00825CC0[D_0048BF7D[0]];
    AQState *s = (AQState *)D_00825CF0;

    if (D_00825CF4[0] != 0) {
        if (s->unk28 != 0 || t->unk2 != 0) {
            flush_peer_message_accumulators();
            s->unk40 = s->unk28 + t->unk2;
            CngNetAQPacketSend(D_0023B9B8, 1);
        }
    }
}

/* Marks the joined players (the AQ state's bytes 0x38 + i), clears the rest of the four; returns the number
   joined. */
s32 publish_connected_peer_prefix_flags(void) {
    s32 n = (u8)CngNetAQJoinNumGet(D_0023B9B8);
    s32 i;

    for (i = 0; i < n; i++) {
        D_00825CF0[0x38 + i] = 1;
    }
    for (; i < 4; i++) {
        D_00825CF0[0x38 + i] = 0;
    }
    return n;
}

/* Leaves the offline session and clears the session flags. */
void func_008229C0(void) {
    CngNetAQSessionExit(D_0023B9B8);
    D_003065CA[0] = 0;
    D_003065CA[1] = 0;
}

/* Leaves the online session and clears the session flags. */
void func_008229F0(void) {
    CngNetAQSessionExit_online(D_0023B9B8);
    D_003065CA[0] = 0;
    D_003065CA[1] = 0;
}

/* Sets the network device module up. */
void configure_network_backend_mode_1_11(void) {
    CngNetPS2ModuleBootInitialize(1, 11);
}

/* Sets the time D_0023C288, clamped to 0 .. 0x405F76F8. */
void set_session_time_clamped(s32 t) {
    s32 v;

    /* match: volatile accesses make the store and the read back both happen; plain accesses forward t. */
    *(volatile s32 *)&D_0023C288 = t;
    v = *(volatile s32 *)&D_0023C288;
    v = v < 0 ? 0 : v > 0x405F76F8 ? 0x405F76F8 : v;
    D_0023C288 = v;
}

/* Copies the 0x800 bytes at D_008B4C40 to dst. */
void func_00822DC0(void *dst) {
    memcpy(dst, D_008B4C40, 0x800);
}

/* Sets the time D_0023C284, at most 999,999,999. */
void clamp_time_value(u32 t) {
    if (t > 999999999) {
        t = 999999999;
    }
    D_0023C284 = t;
}

/* Returns the two stored times (D_0023C288, then D_0023C284). */
void func_00822DA0(s32 *a, u32 *b) {
    *a = D_0023C288;
    *b = D_0023C284;
}

/* Counts over up to 0x80 entries of 16 bytes: 1 for each of kind 1 and the table D_00824640's value for each of
   kind 2; any other kind ends the list. */
s32 func_00822DD0(u8 *e) {
    s32 n = 0;
    s32 i;

    for (i = 0; i < 128; i++, e += 0x10) {
        switch (e[6]) {
        case 1:
            n++;
            break;
        case 2:
            n += D_00824640[*(u16 *)(e + 4)];
            break;
        default:
            i = 0x80;
            break;
        }
    }
    return n;
}

/* Writes a record as text: hours (at most 99), minutes of the rest, and the name decode_event_list_text gives. */
void format_aq_record_text(AQRecord *r, char *out) {
    u16 h;
    u32 t = r->time;

    h = t / 108000;
    t -= h * 108000;
    if (h > 99) {
        h = 99;
    }
    sprintf(out, D_00824BC8, h, (u16)(t / 1800), decode_event_list_text(D_002F88B6[0], r->unk4));
}

/* Copies the record label of id into dst with its line breaks turned into spaces; empty when there is none. */
void copy_record_label_one_line(char *dst, s32 id) {
    char *s = Map_FindLabel((u16)id);
    s32 i;

    if (s == NULL) {
        dst[0] = 0;
        return;
    }
    strcpy(dst, s);
    for (i = 0; dst[i] != 0; i++) {
        if (dst[i] == '\n') {
            dst[i] = ' ';
        }
    }
}

/* 1 if the lbShop entry (of 4) whose id byte is id is in use and its byte 4 is set. */
s32 is_lb_shop_entry_ready(u8 id) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (id == lbShop[i].id && lbShop[i].used != 0 && lbShop[i].unk4 != 0) {
            return 1;
        }
    }
    return 0;
}

#pragma push
/* match: -O3 swaps the table base and temporary registers */
#pragma optimization_level 4
/* Fills lbShop entry id (0 to 3): marks it used, with the name, the 0x14 bytes after it and its id byte: kind, or with
   flag set the byte D_00358F00 lists for kind - 1. */
void func_00823FF0(int id, int kind, int flag, void *name, void *second) {
    s32 n = (s8)id;
    u16 i;
    AQShopEntry *e;

    if (n < 4) {
        if (flag != 0) {
            for (i = 0; D_00358F00[i].id != 999; i++) {
#ifdef VERSION_F2
                /* File 2 compares the two as signed bytes */
                if ((s8)kind - 1 == (s8)D_00358F00[i].id) {
#else
                if ((u8)kind - 1 == D_00358F00[i].id) {
#endif
                    lbShop[n].id = D_00358F00[i].val;
                    break;
                }
            }
        } else {
            lbShop[n].id = kind;
        }
        e = &lbShop[n];
        e->used = 1;
        lbShop[n].unk2 = 1;
        lbShop[n].unk4 = flag;
        lbShop[n].unk5 = kind;
        memcpy(e->name, name, 8);
        memcpy(e->second, second, 0x14);
    }
}
#pragma pop

/* Copies lbShop entry id's fields out (two bytes, the name and the 0x10 bytes after it); returns its byte 3. */
s32 func_00824140(s8 id, s8 *a, s8 *b, void *name, void *second) {
    *a = lbShop[id].unk5;
    *b = lbShop[id].unk4;
    memcpy(name, lbShop[id].name, 8);
    memcpy(second, lbShop[id].second, 0x10);
    return lbShop[id].unk3;
}

/* Finds the lobby shop slot (of 4) in use by id and copies its 8 and 0x10 bytes of data out; 0 when there is none. */
s32 find_shop_slot_data(s8 id, void *a, void *b) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (id == lbShop[i].id && lbShop[i].used != 0) {
            memcpy(a, lbShop[i].name, 8);
            memcpy(b, lbShop[i].second, 0x10);
            return 1;
        }
    }
    return 0;
}

/* Writes kind into byte 2 of the in-use lbShop entry (of 4) whose id byte is id. */
void set_lb_shop_entry_kind(s32 kind, s32 id) {
    s32 i;
    s8 k = kind;
    s32 want = (u8)id;

    for (i = 0; i < 4; i++) {
        if (want == lbShop[i].id && lbShop[i].used != 0) {
            lbShop[i].unk2 = (s8)k;     /* match: without the cast five instructions use other registers */
        }
    }
}

/* Byte 2 of the in-use lbShop entry whose id byte is id, or 0 when there is none. */
s32 get_first_active_peer_state_byte(s8 id) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (id == lbShop[i].id && lbShop[i].used != 0) {
            return lbShop[i].unk2;
        }
    }
    return 0;
}

/* Sets the byte D_0023C280. */
void set_network_auxiliary_flag_byte(u8 v) {
    D_0023C280 = v;
}

/* The byte D_0023C280. */
u8 get_network_auxiliary_flag_byte(void) {
    return D_0023C280;
}

/* Clears entry i of the 12-byte records at 0x4154 in D_00301D60. */
void clear_session_auxiliary_record_12_bytes(u8 i) {
    memset(D_00301D60 + i * 12 + 0x4154, 0, 12);
}

/* Counts the free rows of the table of 50 names. */
int count_nonempty_network_identity_entries(void) {
    int n = 0;
    int i;
    AQSLOT *p = D_0035E270;

    for (i = 0; i < 50; i++, p++) {
        if (p->used == 0) {
            n++;
        }
    }
    return n;
}

/* Looks a name up in the table of 50: 1 if its entry's second string matches too, 2 if not, 0 if the name is
   absent. */
s32 lookup_session_name(const char *name, const char *second) {
    s32 i;
    AQSLOT *p = D_0035E270;

    for (i = 0; i < 50; i++, p++) {
        if (p->used != 0 && strncmp((char *)p, name, 8) == 0) {
            return strncmp((char *)p + 8, second, 0x10) != 0 ? 2 : 1;
        }
    }
    return 0;
}

/* Sets byte 3 of the lbShop entry (of 4) whose id byte is id. */
void set_lb_shop_entry_flag(s32 id) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (id == lbShop[i].id) {
            lbShop[i].unk3 = 1;
            return;
        }
    }
}

/* Stores v in D_008B910C. */
void func_008244F0(s32 v) {
    D_008B910C[0] = v;
}
