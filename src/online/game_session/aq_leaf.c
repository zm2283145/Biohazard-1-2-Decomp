/* BOTH GAMES | online > game session > aq_leaf.c */
/* NETAQ.BIN: small functions of the AQ session layer: the room player table (up to four players for each of 128
   rooms), the four shop slots, the stored times and the text of result records. */
#include "common.h"
#include "capcom/types_4.h"
#include "aq_shop.h"
#include "online_game_session_decls.h"

/* the AQ session's state at gAqState (aq_msg.c's AQSTATE), as far as these functions reach it */
typedef struct { u8 pad0[0x28]; s32 unk28; u8 pad2C[0x14]; s32 unk40; } AQState;
typedef struct { u8 n; u8 pad1[4]; u8 host; u8 pad6; u8 id; u8 pad8[0x40]; s32 unk48; } AQSession;
/* a player's pending data (aq_msg.c's AQPENDING) */
typedef struct { s16 unk0; s16 unk2; u8 *unk4; u8 *unk8; } AQPlTime;
typedef struct { u8 pad0[4]; u8 n; u8 pad5[3]; u8 a[4]; u8 b[4]; s16 c[4]; } AQSlots;
typedef struct { u32 time; u16 unk4; } AQRecord;
/* a row of the settings file's table of 50 names (0x30 bytes each) */
#if defined(VERSION_F1_US) || defined(NETFRONT_REGIONAL)
typedef struct { u8 unk0[0x10]; s8 used; u8 pad[0x27]; } AQSLOT;      /* 0x38 bytes: the names are longer */
#else
typedef struct { s8 used; u8 pad[0x2F]; } AQSLOT;
#endif
/* the item table at D_00358F00 (12 bytes, ends at id 999) */
typedef struct {
    u16 id;
    u8 val;
    u8 unk3[9];
} AqItem;

extern u8 D_0023C278[8];
extern u8 D_0023C280;
extern u32 D_0023C284;
extern s32 D_0023C288;
extern s32 gAqHandle;
extern AQSlots gBootInfo;
extern u8 D_002F88B6[];
extern u8 gSystemSave[];
extern u16 gOptionsRoom[];
extern s8 D_003065CA[];
extern AqItem D_00358F00[];
extern AQSLOT CNFile[];
extern u8 gGamePlayerNo[];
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
#ifdef VERSION_F2_PAL
s8 get_language_byte(u16 id);           /* the lines of a record's text in the language chosen */
#endif
extern char D_00824BC8[];
extern u8 D_00825400[][3];
extern u8 D_00825410[], D_00825610[];
extern u8 D_00825810[][4];
extern u8 D_00825A10[][0xAC];
extern AQPlTime D_00825CC0[];
extern u8 gAqState[];
extern s8 D_00825CF4[];
extern s8 D_00825CF5[];
extern u8 D_00825D28[];
extern AQSHOPSLOT lbShop[];
extern u8 D_008B4C40[];
extern s32 D_008B910C[];

void *memcpy(void *, const void *, int);
void *memset(void *, int, int);
char *strcpy(char *, const char *);
int strncmp(const char *, const char *, u32);
int sprintf(char *, const char *, ...);
int read_vblank_counter();
void CngNetPS2ModuleBootInitialize();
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

#ifndef VERSION_F2
char D_00824BE0[48] = {
    37, 50, 100, 58, 37, 48, 50, 100, 32, 37, 115, -126, -16, -114, 103, -105, 112, -126, -75, -126, -67, 0, 0, 0, 32,
    32, 32, 32, 32, 32, -127, 105, 37, 115, -127, 106, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

char D_00824C10[32] = "%2d:%02d %s\202\360\216g\202\301\202\304\211\360\223\305\202\265\202\275";

char D_00824C30[32] = "%2d:%02d %s\202\360\216g\202\301\202\304\216~\214\214\202\265\202\275";

char D_00824C50[32] = "%2d:%02d \221\274\202m\202o\202b\202\311\214\250\202\360\221\335\202\265\202\275";

char D_00824C70[32] = "%2d:%02d %s\202\311\214\250\202\360\221\335\202\265\202\275";

char D_00824C90[32] = "%2d:%02d \221\274\202m\202o\202b\202\311\214\250\202\360\216\330\202\350\202\275";

char D_00824CB0[32] = "%2d:%02d %s\202\311\214\250\202\360\216\330\202\350\202\275";

char D_00824CD0[48] = "%2d:%02d \223G\202\311\217P\202\355\202\352\202\304\202\242\202\275\221\274\202"
    "m\202o\202b\202\360";

char D_00824D00[32] = "%2d:%02d \223G\202\311\217P\202\355\202\352\202\304\202\242\202\275%s\202\360";

char D_00824D20[16] = "      \217\225\202\257\202\275";

char D_00824D30[32] = "%2d:%02d \223G\202\311\217P\202\355\202\352\202\304\202\242\202\275\216\236";

char D_00824D50[32] = "      \221\274\202m\202o\202b\202\311\217\225\202\257\202\347\202\352\202\275";

char D_00824D70[32] = "      %s\202\311\217\225\202\257\202\347\202\352\202\275";

char D_00824D90[32] = "%2d:%02d \225m\216\200\217\363\221\324\202\314\221\274\202m\202o\202b\202\360";

char D_00824DB0[48] = {
    37, 50, 100, 58, 37, 48, 50, 100, 32, -107, 109, -114, -128, -113, -13, -111, -44, -126, -52, 37, 115, -126, -16,
    0, 37, 50, 100, 58, 37, 48, 50, 100, 32, 37, 115, -126, -16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

char D_00824DE0[32] = "      \221\274\202m\202o\202b\202\311\202\240\202\260\202\275";

char D_00824E00[32] = "      %s\202\311\202\240\202\260\202\275";

char D_00824E20[32] = "      \221\274\202m\202o\202b\202\251\202\347\202\340\202\347\202\301\202\275";

char D_00824E40[32] = "      %s\202\251\202\347\202\340\202\347\202\301\202\275";

char D_00824E60[32] = "%2d:%02d \225m\216\200\217\363\221\324\202\314\202\306\202\261\202\353\202\360";

char D_00824E80[32] = "%2d:%02d \203x\203b\203h\202\311\211B\202\352\202\275";

char D_00824EA0[32] = "%2d:%02d \203\215\203b\203J\201[\202\311\211B\202\352\202\275";

char D_00824EC0[48] = "%2d:%02d \203\215\203b\203J\201[\202\311\211B\202\352\202\304\202\242\202\275"
    "\202\347\223G\202\311";

char D_00824EF0[32] = "      \210\370\202\253\202\270\202\350\217o\202\263\202\352\202\275";

char D_00824F10[48] = "%2d:%02d \224\340\202\360\203L\201[\203s\203b\203N\202\305\211\360\217\234\202"
    "\265\202\275";

char D_00824F40[32] = "%2d:%02d %s\202\305\211\361\225\234\215\334\202\360\215\354\202\301\202\275";

char D_00824F60[48] = "%2d:%02d \203O\203\212\201[\203\223\203n\201[\203u\202\305\211\360\223\305\215"
    "\334\202\360\215\354\202\301\202\275";

char D_00824F90[48] = "%2d:%02d \203\214\203b\203h\203n\201[\203u\202\305\216~\214\214\215\334\202\360"
    "\215\354\202\301\202\275";

char D_00824FC0[32] = "%2d:%02d \222\262\215\207\202\265\202\275\203n\201[\203u\202\305";

char D_00824FE0[32] = "      \211\361\225\234\215\334\201i\221\345\201j\202\360\215\354\202\301\202\275";

char D_00825000[32] = "      \215R\203E\203B\203\213\203X\215\334\202\360\215\354\202\301\202\275";

char D_00825020[48] = "      \215R\203E\203B\203\213\203X\215\334\201i\221\345\201j\202\360\215\354"
    "\202\301\202\275";

char D_00825050[48] = "%2d:%02d \220V\225\267\216\206\201{\203{\203g\203\213\202\306\203\211\203C\203^"
    "\201[\202\305";

char D_00825080[32] = "      \211\316\211\212\225r\202\360\215\354\202\301\202\275";

char D_008250A0[32] = "%2d:%02d \226\330\220\273\202\314\226_\202\306\225\357\222\232\202\305";

char D_008250C0[32] = "      \203\204\203\212\202\360\215\354\202\301\202\275";

char D_008250E0[48] = "%2d:%02d \216E\222\216\203X\203v\203\214\201[\202\306\203\211\203C\203^\201["
    "\202\305";

char D_00825110[32] = "      \211\316\211\212\203X\203v\203\214\201[\202\360\215\354\202\301\202\275";

char D_00825130[48] = "%2d:%02d \223S\203p\203C\203v\202\306\203R\203\223\203N\203\212\201[\203g\225"
    "\320\202\305";

char D_00825160[32] = "      \203n\203\223\203}\201[\202\360\215\354\202\301\202\275";

char D_00825180[32] = "%2d:%02d \203W\203\203\203\223\203N\203p\201[\203c\202\305";

char D_008251A0[32] = "      \203n\203\223\203h\203K\203\223\202\360\217C\227\235\202\265\202\275";

char D_008251C0[32] = "      \203V\203\207\203b\203g\203K\203\223\202\360\217C\227\235\202\265\202\275";

char D_008251E0[48] = "%2d:%02d \221\274\202m\202o\202b\202\311\216\350\223\226\202\304\202\360\216{"
    "\202\265\202\275";

char D_00825210[32] = "%2d:%02d %s\202\311\216\350\223\226\202\304\202\360\216{\202\265\202\275";

char D_00825230[16] = "      \217E\202\301\202\275";

char D_00825240[32] = "%2d:%02d \212\264\220\365\227\246\202\25250\201\223\202\311\202\310\202\301\202\275";

char D_00825260[32] = "%2d:%02d \212\264\220\365\227\246\202\25270\201\223\202\311\202\310\202\301\202\275";

char D_00825280[32] = "%2d:%02d \212\264\220\365\227\246\202\25290\201\223\202\311\202\310\202\301\202\275";

char D_008252A0[32] = "%2d:%02d \212\264\220\365\227\246\202\252100\201\223\202\311\202\310\202\301"
    "\202\275";

char D_008252C0[32] = "      \203]\203\223\203r\211\273\202\265\202\275";

char D_008252E0[32] = "%2d:%02d \221\274\202m\202o\202b\202\311\217P\202\355\202\352\202\275";

char D_00825300[32] = "%2d:%02d %s\202\311\217P\202\355\202\352\202\275";

char D_00825320[32] = "%2d:%02d \216\200\226S\202\265\202\275";
#endif

/* Sends message 0 (7 bytes) from this console's player: three values.
   Both games. */
void send_peer_action_result_message(int a, u8 b, u8 c) {
    u8 m[16];

    m[1] = 7;
    m[4] = a + 1;
    m[5] = b;
    m[6] = c;
    m[0] = 0;
    m[3] = 0;
    m[2] = gGamePlayerNo[0];
    enqueue_outgoing_net_message(7, m, 0, 4);
}

/* Hands each gameplay update bundled in msg (after its 4-byte header, each padded to a whole word) to func_0064D140.
   Both games. */
void unpack_bundled_messages(s32 a, u8 *msg) {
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

/* 1 when this console is the session's host: receive_session_packets sets D_00825CF5 when the library says so.
   Both games. */
s8 func_00820F20(void) {
    return D_00825CF5[0];
}

/* Empty.
   Both games. */
void func_00820F30(void) {
}

/* Applies the room table update a message carries: each 5-byte entry names a room and gives its four players.
   Both games. */
void apply_room_table_update(u8 *msg) {
    u8 *p = msg + 6;
    s32 i;
    s32 n = (msg[1] - 6) / 5;

    for (i = 0; i < n; i++) {
#ifdef VERSION_F2_PAL
        u8 *e = D_00825810[*p++];
        *e++ = *p++;
        *e++ = *p++;
        *e++ = *p++;
        *e++ = *p++;
#else
        u8 *e = D_00825810[p[0]];
        e[0] = p[1];
        e[1] = p[2];
        e[2] = p[3];
        e[3] = p[4];
        p += 5;
#endif
    }
}

/* Whether player i (0 to 3) is the first player listed for the current room (gOptionsRoom).
   Both games. */
s32 func_008214A0(s32 i) {
    u16 r;

    if (i > 3) {
        return 0;
    }
    r = gOptionsRoom[0];
    if (r >= 0x80) {
        return 0;
    }
    return (u8)i == D_00825810[r][0];
}

/* Whether player i (0 to 3) is one of the four players listed for the current room.
   Both games. */
s32 func_008214F0(s32 i) {
    u16 r;
    u8 *p;
    s32 k;

    if (i > 3) {
        return 0;
    }
    r = gOptionsRoom[0];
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

/* Byte i of D_00825D28.
   Both games. */
u8 func_00821570(int i) {
    return D_00825D28[i];
}

/* The first player listed for room i, or -1 (none, or i out of range).
   Both games. */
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

/* Counts the entries of D_00825400 (of 4) that are in use (not 0xFF).
   Both games. */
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

/* Copies the first n of the three-byte entries D_00825400 into the AQ slots gBootInfo, clears the other slots.
   Both games. */
void save_players_to_boot_info(s32 n) {
    AQSlots *s = &gBootInfo;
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

/* reset_aq_session_state: reset online packet queue session state.
   Clears the AQ session's state, the room player tables (0xFF for no player) and the pending message lists.
   Both games. */
void reset_aq_session_state(void) {
    s32 i;

    memset(gAqState, 0, 0x60);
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

/* Joins the online session and counts the attempt.
   Both games. */
void start_online_session(void) {
    CngNetAQSessionInit_online(gAqHandle);
    gAqState[0]++;
}

/* Once the session is up, takes its connection id and whether this console hosts it; 1 when up.
   Both games. */
s32 poll_session_up(void) {
    s32 r = 0;
    AQSession *s = (AQSession *)gAqState;

    D_00825CF4[0] = CngNetAQSessionCheck(gAqHandle);
    if (D_00825CF4[0] != 0) {
        s->n++;
        s->id = CngNetAQConnectIdGet(gAqHandle);
        s->host = CngNetAQIsHost(gAqHandle);
        s->unk48 = read_vblank_counter();
        r = 1;
        D_003065CA[1] = r;
        gGamePlayerNo[0] = s->id;
        D_0048C029[0] = r;
    }
    return r;
}

/* Copies the room player table D_00825810 (128 rooms of four players) into its two copies: D_00825410, which joins
   and leaves change, and D_00825610, which holds what was last sent (send_room_table_changes sends the difference).
   Both games. */
void copy_room_table_to_snapshots(void) {
    memcpy(D_00825610, D_00825810, 0x200);
    memcpy(D_00825410, D_00825810, 0x200);
}

/* Fetches the next received command due by now from a sender's lists (the second list when bit 7 of mode is set);
   0 when none is due. It runs nothing itself.
   Both games. */
u8 *get_next_received_command(void *sender, int mode, int now) {
    return CngNetAQcommandExec(sender, mode, now);
}

/* When the session runs and this frame queued anything: sends the peers' buffers and then the frame's packet.
   Both games. */
void func_00822760(void) {
    AQPlTime *t = &D_00825CC0[gGamePlayerNo[0]];
    AQState *s = (AQState *)gAqState;

    if (D_00825CF4[0] != 0) {
        if (s->unk28 != 0 || t->unk2 != 0) {
            flush_peer_message_accumulators();
            s->unk40 = s->unk28 + t->unk2;
            CngNetAQPacketSend(gAqHandle, 1);
        }
    }
}

/* Marks the joined players (the AQ state's bytes 0x38 + i), clears the rest of the four; returns the number
   joined.
   Both games. */
s32 refresh_joined_player_flags(void) {
    s32 n = (u8)CngNetAQJoinNumGet(gAqHandle);
    s32 i;

    for (i = 0; i < n; i++) {
        gAqState[0x38 + i] = 1;
    }
    for (; i < 4; i++) {
        gAqState[0x38 + i] = 0;
    }
    return n;
}

/* Leaves the offline session and clears the session flags.
   Both games. */
void func_008229C0(void) {
    CngNetAQSessionExit(gAqHandle);
    D_003065CA[0] = 0;
    D_003065CA[1] = 0;
}

/* Leaves the online session and clears the session flags.
   Both games. */
void leave_online_session(void) {
    CngNetAQSessionExit_online(gAqHandle);
    D_003065CA[0] = 0;
    D_003065CA[1] = 0;
}

/* Sets the network device module up.
   Both games. */
void configure_network_backend(void) {
    CngNetPS2ModuleBootInitialize(1, 11);
}

/* Sets the time D_0023C288, clamped to 0 .. 0x405F76F8 (which time it is has not been proven).
   Both games. */
void set_session_time_clamped(s32 t) {
    s32 v;

    /* match: volatile accesses make the store and the read back both happen; plain accesses forward t. */
    *(volatile s32 *)&D_0023C288 = t;
    v = *(volatile s32 *)&D_0023C288;
    v = v < 0 ? 0 : v > 0x405F76F8 ? 0x405F76F8 : v;
    D_0023C288 = v;
}

/* Copies the 0x800 bytes at D_008B4C40 to dst.
   Both games. */
void func_00822DC0(void *dst) {
    memcpy(dst, D_008B4C40, 0x800);
}

/* Stores t in D_0023C284, at most 999,999,999 (it returns nothing; which value it is has not been proven).
   Both games. */
void clamp_time_value(u32 t) {
    D_0023C284 = t > 999999999 ? 999999999 : t;
}

/* Returns the two stored times (D_0023C288, then D_0023C284).
   Both games. */
void get_stored_times(s32 *a, u32 *b) {
    *a = D_0023C288;
    *b = D_0023C284;
}

/* Counts over up to 0x80 entries of 16 bytes: 1 for each of kind 1 and the table D_00824640's value for each of
   kind 2; any other kind ends the list.
   Both games. */
s32 count_result_record_lines(u8 *e) {
    s32 i;
    s32 n = 0;

    for (i = 0; i < 128; i++, e += 0x10) {
        switch (e[6]) {
        case 1:
            n++;
            break;
        case 2:
#ifdef VERSION_F2_PAL
            n += get_language_byte(*(u16 *)(e + 4));
#else
            n += D_00824640[*(u16 *)(e + 4)];
#endif
            break;
        default:
            i = 0x80;           /* any other kind ends the list */
            break;
        }
    }
    return n;
}

/* format_aq_record_text: format online packet queue record text.
   Writes a record as text: hours (at most 99), minutes of the rest, and the name decode_event_list_text gives.
   Both games. */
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

/* Copies the record label of id into dst with its line breaks turned into spaces; empty when there is none.
   Both games. */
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

extern char D_00824BE0[];
extern char D_00824BF8[];
extern char D_00824C08[];
extern char D_00824C10[];
extern char D_00824C30[];
extern char D_00824C50[];
extern char D_00824C70[];
extern char D_00824C90[];
extern char D_00824CB0[];
extern char D_00824CD0[];
extern char D_00824D00[];
extern char D_00824D20[];
extern char D_00824D30[];
extern char D_00824D50[];
extern char D_00824D70[];
extern char D_00824D90[];
extern char D_00824DB0[];
extern char D_00824DC8[];
extern char D_00824DE0[];
extern char D_00824E00[];
extern char D_00824E20[];
extern char D_00824E40[];
extern char D_00824E60[];
extern char D_00824E80[];
extern char D_00824EA0[];
extern char D_00824EC0[];
extern char D_00824EF0[];
extern char D_00824F10[];
extern char D_00824F40[];
extern char D_00824F60[];
extern char D_00824F90[];
extern char D_00824FC0[];
extern char D_00824FE0[];
extern char D_00825000[];
extern char D_00825020[];
extern char D_00825050[];
extern char D_00825080[];
extern char D_008250A0[];
extern char D_008250C0[];
extern char D_008250E0[];
extern char D_00825110[];
extern char D_00825130[];
extern char D_00825160[];
extern char D_00825180[];
extern char D_008251A0[];
extern char D_008251C0[];
extern char D_008251E0[];
extern char D_00825210[];
extern char D_00825230[];
extern char D_00825240[];
extern char D_00825260[];
extern char D_00825280[];
extern char D_008252A0[];
extern char D_008252C0[];
extern char D_008252E0[];
extern char D_00825300[];
extern char D_00825320[];
char *func_599D00(s32 id);
char *get_default_character_name_unchecked(s32 id);
s32 MatchPlayer_IsCoded(u8 id);

#ifndef VERSION_F2   /* File 2 has its own (stubs_f2.c) */
/* Writes the three lines of text of result record r: the time (hours, at most 99, and minutes) and what happened,
   by its id, with the names and map label it carries. Ids 12 and 13 and unknown ones write nothing.
   File 1 JP/US only.
   File 1 only. */
void Result_FormatRecordLines(AQRESULT *r, char *line1, char *line2, char *line3) {
    char label[64];
    u16 h;
    u16 min;
    u32 t = r->time;

    h = t / 108000;
    t -= h * 108000;
    if (h > 99) {
        h = 99;
    }
    min = t / 1800;
    switch (r->id) {
    case 1:
        sprintf(line1, D_00824BE0, h, min, func_599D00(r->who));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_00824BF8, label);
        sprintf(line3, D_00824C08);
        break;
    case 2:
        sprintf(line1, D_00824BE0, h, min, func_599D00(r->who));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_00824BF8, label);
        sprintf(line3, D_00824C08);
        break;
    case 3:
        sprintf(line1, D_00824C10, h, min, func_599D00(r->who));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_00824BF8, label);
        sprintf(line3, D_00824C08);
        break;
    case 4:
        sprintf(line1, D_00824C30, h, min, func_599D00(r->who));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_00824BF8, label);
        sprintf(line3, D_00824C08);
        break;
    case 5:
        if (MatchPlayer_IsCoded((u8)r->who) != 0) {
            sprintf(line1, D_00824C50, h, min);
        } else {
            sprintf(line1, D_00824C70, h, min, get_default_character_name_unchecked(r->who));
        }
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_00824BF8, label);
        sprintf(line3, D_00824C08);
        break;
    case 6:
        if (MatchPlayer_IsCoded((u8)r->who) != 0) {
            sprintf(line1, D_00824C90, h, min);
        } else {
            sprintf(line1, D_00824CB0, h, min, get_default_character_name_unchecked(r->who));
        }
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_00824BF8, label);
        sprintf(line3, D_00824C08);
        break;
    case 7:
        if (MatchPlayer_IsCoded((u8)r->who) != 0) {
            sprintf(line1, D_00824CD0, h, min);
        } else {
            sprintf(line1, D_00824D00, h, min, get_default_character_name_unchecked(r->who));
        }
        sprintf(line2, D_00824D20);
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_00824BF8, label);
        break;
    case 8:
        sprintf(line1, D_00824D30, h, min);
        if (MatchPlayer_IsCoded((u8)r->who) != 0) {
            sprintf(line2, D_00824D50);
        } else {
            sprintf(line2, D_00824D70, get_default_character_name_unchecked(r->who));
        }
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_00824BF8, label);
        break;
    case 9:
        if (MatchPlayer_IsCoded((u8)r->who) != 0) {
            sprintf(line1, D_00824D90, h, min);
        } else {
            sprintf(line1, D_00824DB0, h, min, get_default_character_name_unchecked(r->who));
        }
        sprintf(line2, D_00824D20);
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_00824BF8, label);
        break;
    case 10:
        sprintf(line1, D_00824DC8, h, min, func_599D00(r->who));
        if (MatchPlayer_IsCoded(r->other) != 0) {
            sprintf(line2, D_00824DE0);
        } else {
            sprintf(line2, D_00824E00, get_default_character_name_unchecked(r->other));
        }
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_00824BF8, label);
        break;
    case 11:
        sprintf(line1, D_00824DC8, h, min, func_599D00(r->who));
        if (MatchPlayer_IsCoded(r->other) != 0) {
            sprintf(line2, D_00824E20);
        } else {
            sprintf(line2, D_00824E40, get_default_character_name_unchecked(r->other));
        }
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_00824BF8, label);
        break;
    case 14:
        sprintf(line1, D_00824E60, h, min);
        if (MatchPlayer_IsCoded((u8)r->who) != 0) {
            sprintf(line2, D_00824D50);
        } else {
            sprintf(line2, D_00824D70, get_default_character_name_unchecked(r->who));
        }
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_00824BF8, label);
        break;
    case 15:
        sprintf(line1, D_00824E80, h, min);
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_00824BF8, label);
        sprintf(line3, D_00824C08);
        break;
    case 16:
        sprintf(line1, D_00824EA0, h, min);
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_00824BF8, label);
        sprintf(line3, D_00824C08);
        break;
    case 17:
        sprintf(line1, D_00824EC0, h, min);
        sprintf(line2, D_00824EF0);
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_00824BF8, label);
        break;
    case 18:
        sprintf(line1, D_00824F10, h, min);
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_00824BF8, label);
        sprintf(line3, D_00824C08);
        break;
    case 19:
        sprintf(line1, D_00824F40, h, min, func_599D00(r->who));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_00824BF8, label);
        sprintf(line3, D_00824C08);
        break;
    case 20:
        sprintf(line1, D_00824F60, h, min);
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_00824BF8, label);
        sprintf(line3, D_00824C08);
        break;
    case 21:
        sprintf(line1, D_00824F90, h, min);
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_00824BF8, label);
        sprintf(line3, D_00824C08);
        break;
    case 22:
        sprintf(line1, D_00824FC0, h, min);
        sprintf(line2, D_00824FE0);
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_00824BF8, label);
        break;
    case 23:
        sprintf(line1, D_00824FC0, h, min);
        sprintf(line2, D_00825000);
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_00824BF8, label);
        break;
    case 24:
        sprintf(line1, D_00824FC0, h, min);
        sprintf(line2, D_00825020);
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_00824BF8, label);
        break;
    case 25:
        sprintf(line1, D_00825050, h, min);
        sprintf(line2, D_00825080);
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_00824BF8, label);
        break;
    case 26:
        sprintf(line1, D_008250A0, h, min);
        sprintf(line2, D_008250C0);
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_00824BF8, label);
        break;
    case 27:
        sprintf(line1, D_008250E0, h, min);
        sprintf(line2, D_00825110);
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_00824BF8, label);
        break;
    case 28:
        sprintf(line1, D_00825130, h, min);
        sprintf(line2, D_00825160);
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_00824BF8, label);
        break;
    case 29:
        sprintf(line1, D_00825180, h, min);
        sprintf(line2, D_008251A0);
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_00824BF8, label);
        break;
    case 30:
        sprintf(line1, D_00825180, h, min);
        sprintf(line2, D_008251C0);
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_00824BF8, label);
        break;
    case 31:
        if (MatchPlayer_IsCoded((u8)r->who) != 0) {
            sprintf(line1, D_008251E0, h, min);
        } else {
            sprintf(line1, D_00825210, h, min, get_default_character_name_unchecked(r->who));
        }
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_00824BF8, label);
        sprintf(line3, D_00824C08);
        break;
    case 32:
        sprintf(line1, D_00824DC8, h, min, func_599D00(r->who));
        sprintf(line2, D_00825230);
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_00824BF8, label);
        break;
    case 33:
        sprintf(line1, D_00825240, h, min);
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_00824BF8, label);
        sprintf(line3, D_00824C08);
        break;
    case 34:
        sprintf(line1, D_00825260, h, min);
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_00824BF8, label);
        sprintf(line3, D_00824C08);
        break;
    case 35:
        sprintf(line1, D_00825280, h, min);
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_00824BF8, label);
        sprintf(line3, D_00824C08);
        break;
    case 36:
        sprintf(line1, D_008252A0, h, min);
        sprintf(line2, D_008252C0);
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_00824BF8, label);
        break;
    case 37:
        if (MatchPlayer_IsCoded((u8)r->who) != 0) {
            sprintf(line1, D_008252E0, h, min);
        } else {
            sprintf(line1, D_00825300, h, min, get_default_character_name_unchecked(r->who));
        }
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_00824BF8, label);
        sprintf(line3, D_00824C08);
        break;
    case 38:
        sprintf(line1, D_00825320, h, min);
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_00824BF8, label);
        sprintf(line3, D_00824C08);
    }
}
#endif

/* 1 if the shop slot (of 4) whose id byte is id is in use and coded.
   File 1 only. */
s32 MatchPlayer_IsCoded(u8 id) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (id == lbShop[i].id && lbShop[i].used != 0 && lbShop[i].coded != 0) {
            return 1;
        }
    }
    return 0;
}

#pragma push
/* match: -O3 swaps the table base and temporary registers */
#pragma optimization_level 4
/* Fills shop slot id (0 to 3): marks it used, with state 1, its code, the name and the 0x14 bytes after it. Its id
   byte is the code, or, with `coded` set, the byte D_00358F00 lists for code - 1.
   Both games. */
void MatchPlayer_Set(int id, int code, int coded, void *name, void *second) {
    s32 n = (s8)id;
    u16 i;
    AQSHOPSLOT *e;

    if (n < 4) {
        if (coded != 0) {
            for (i = 0; D_00358F00[i].id != 999; i++) {
#ifdef VERSION_F2
                /* File 2 compares the two as signed bytes */
                if ((s8)code - 1 == (s8)D_00358F00[i].id) {
#else
                if ((u8)code - 1 == D_00358F00[i].id) {
#endif
                    lbShop[n].id = D_00358F00[i].val;
                    break;
                }
            }
        } else {
            lbShop[n].id = code;
        }
        e = &lbShop[n];
        e->used = 1;
        lbShop[n].state = 1;
        lbShop[n].coded = coded;
        lbShop[n].code = code;
        memcpy(e->name, name, MATCH_NAME_LEN);
        memcpy(e->second, second, 0x14);
    }
}
#pragma pop

/* Copies shop slot id's code and coded bytes, its name and the 0x10 bytes after it out; returns its flag.
   Both games. */
s32 MatchPlayer_Get(s8 id, s8 *a, s8 *b, void *name, void *second) {
    *a = lbShop[id].code;
    *b = lbShop[id].coded;
    memcpy(name, lbShop[id].name, MATCH_NAME_LEN);
    memcpy(second, lbShop[id].second, 0x10);
    return lbShop[id].flag;
}

/* Finds the shop slot (of 4) in use by id and copies its name and 0x10 bytes out; 0 when there is none.
   File 1 only. */
s32 MatchPlayer_GetNames(s8 id, void *a, void *b) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (id == lbShop[i].id && lbShop[i].used != 0) {
            memcpy(a, lbShop[i].name, MATCH_NAME_LEN);
            memcpy(b, lbShop[i].second, 0x10);
            return 1;
        }
    }
    return 0;
}

/* Writes the state of the in-use shop slot (of 4) whose id byte is id.
   File 1 only. */
void MatchPlayer_SetState(s32 kind, s32 id) {
    s32 i;
    s8 k = kind;
    s32 want = (u8)id;

    for (i = 0; i < 4; i++) {
        if (want == lbShop[i].id && lbShop[i].used != 0) {
            lbShop[i].state = (s8)k;     /* match: without the cast five instructions use other registers */
        }
    }
}

/* The state of the in-use shop slot whose id byte is id, or 0 when there is none.
   File 1 only. */
s32 MatchPlayer_GetState(s8 id) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (id == lbShop[i].id && lbShop[i].used != 0) {
            return lbShop[i].state;
        }
    }
    return 0;
}

/* Stores v in D_0023C280 (only get_network_auxiliary_flag_byte reads it; what it is for is not proven).
   File 1 only. */
void set_network_auxiliary_flag_byte(u8 v) {
    D_0023C280 = v;
}

/* The byte set_network_auxiliary_flag_byte stored in D_0023C280.
   File 1 only. */
u8 get_network_auxiliary_flag_byte(void) {
    return D_0023C280;
}

/* Clears entry i of the 12-byte records at 0x4154 in gSystemSave.
   File 1 only. */
void clear_saved_session_record(u8 i) {
    memset(gSystemSave + i * 12 + 0x4154, 0, 12);
}

/* Counts the free rows of the table of 50 names.
   Both games. */
int count_free_name_rows(void) {
    int n = 0;
    int i;
    AQSLOT *p = CNFile;

    for (i = 0; i < 50; i++, p++) {
        if (p->used == 0) {
            n++;
        }
    }
    return n;
}

/* Looks a name up in the table of 50: 1 if its entry's second string matches too, 2 if not, 0 if the name is
   absent.
   Both games. */
s32 lookup_session_name(const char *name, const char *second) {
    s32 i;
    AQSLOT *p = CNFile;

    for (i = 0; i < 50; i++, p++) {
#if defined(VERSION_F1_US) || defined(NETFRONT_REGIONAL)    /* the 16-byte name alone is looked up */
        if (strncmp((char *)&p->used, second, 0x10) == 0) {
            return 1;
        }
#else
        if (p->used != 0 && strncmp((char *)p, name, 8) == 0) {
            return strncmp((char *)p + 8, second, 0x10) != 0 ? 2 : 1;
        }
#endif
    }
    return 0;
}

/* Sets the flag of the shop slot (of 4) whose id byte is id.
   Both games. */
void MatchPlayer_SetFlag(s32 id) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (id == lbShop[i].id) {
            lbShop[i].flag = 1;
            return;
        }
    }
}

/* Stores v in D_008B910C (game_start.c sets it to 1 and the results code to 3; what it means is not proven).
   Both games. */
void func_008244F0(s32 v) {
    D_008B910C[0] = v;
}
