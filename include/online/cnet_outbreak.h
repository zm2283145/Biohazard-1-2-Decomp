#ifdef UPSTREAM_F2_PORT
#ifndef ONLINE_CNET_OUTBREAK_H
#define ONLINE_CNET_OUTBREAK_H
#include "online/cnet_west.h"
/* Outbreak's layout of the lobby-server client's work, CnetSys_w, and CNO(), which turns an offset written as MH1's
 * into Outbreak's. Included by include/capcom/lbnet.h for VERSION_F1 and VERSION_F2 in place of MH1's layout.
 *
 * Read off Outbreak's code: every MH1 lobby function (src/lobby/cnet) whose code Outbreak has, compiled with MH1's
 * layout, and each of its CnetSys_w relocations compared with Outbreak's address for it (cross-match tools,
 * 2026-12-01). What changed against MH1:
 *   - the mini data of a user is 0xF0 bytes (MH1 0x40), so a user record (CNET_B5C, CNET_LUSER) is 0x10C (MH1 0x5C)
 *     and a member entry 0x110 (MH1 0x60);
 *   - the member lists hold 4 users (MH1 8): 0x440 bytes each;
 *   - the tables hold 2 plazas, 20 lobbies and 30 rooms (MH1 10, 14, 8), and a table entry has one halfword less
 *     before the room join info (the name is at 0x1C, MH1 0x1E);
 *   - the room rule table has one byte less before its entries;
 *   - the match information is 0x634 bytes (MH1 0x5D4).
 * Fields no Outbreak function has been seen to use are left out (unk_ padding): MH1's room rule (CNET_RULE), the
 * mini data of a lobby member, and everything after the login buffer.
 *
 * File 2, read off the same comparison (2026-12-05): a table entry keeps MH1's halfword (name at 0x1E, 0x44 bytes as
 * in File 1, the explanation at 0x62), there are
 * 10 plazas and 15 lobbies (so the room table starts 0x42C later), and the unused run after the chat message is
 * 0x5D00 bytes shorter. */

#define CNET_MINI_SIZE 0xF0     /* MH1 0x40 */
#define CNET_USER_SIZE 0x10C    /* CNET_B5C, CNET_LUSER: MH1 0x5C */
#define CNET_MEMBER_SIZE 0x110  /* one entry of a member list: MH1 0x60 */
#define CNET_MEMBERS 4          /* MH1 8 */
#define CNET_MATCHINFO_WORDS 0x18D /* MH1 0x175 */
#ifdef VERSION_F2
#define CNET_PLAZAS 10
#define CNET_LOBBIES 15
#define CNET_TABLES_SHIFT 0x42C         /* what the longer tables add to every later offset */
#define CNET_ITEM_EXTRA 2               /* MH1's halfword in a table entry and in the last item */
#define CNET_GAP_AFTER_CHAT 0xC0E
#define CNET_GAP_CUT 0x5D00             /* what the shorter gap takes off the offsets after it */
#else
#define CNET_PLAZAS 2
#define CNET_LOBBIES 20
#define CNET_TABLES_SHIFT 0
#define CNET_ITEM_EXTRA 0
#define CNET_GAP_AFTER_CHAT 0x690E
#define CNET_GAP_CUT 0
#endif

#include "online/net_room_make.h"

typedef struct CNET_SYS {
    s32 active;                 /* 0x0000 */
    u8 _pad0004[0x10];
    s8 x14;                     /* 0x0014 */
    u8 _pad0015[0x3];
    CNET_BG bg[0x80];           /* 0x0018 background request slots */
    CNET_BURST burst[12];       /* 0x0E18 burst slots */
    u8 _pad0FC8[0x14];
    s32 sock;                   /* 0x0FDC socket handle */
    s32 rlen;                   /* 0x0FE0 bytes read by the last select */
    s16 rcmd;                   /* 0x0FE4 command of the last packet */
    u16 rcat;                   /* 0x0FE6 category of the last packet */
    u16 rseq;                   /* 0x0FE8 sequence of the last packet */
    u16 rseq2;                  /* 0x0FEA */
    s8 rres;                    /* 0x0FEC result byte */
    u8 _pad0FED[0x1];
    u16 xfee;                   /* 0x0FEE */
    s32 xff0;                   /* 0x0FF0 */
    s32 xff4;                   /* 0x0FF4 */
    u8 *xff8;                   /* 0x0FF8 */
    s32 patch_ptr;              /* 0x0FFC */
    s32 patch_cnt;              /* 0x1000 */
    s16 x1004;                  /* 0x1004 */
    u16 patch_x;                /* 0x1006 */
    s32 patch_ver;              /* 0x1008 patch information version */
    s32 patch_size;             /* 0x100C */
    u8 _pad1010[0x4];
    char patch_a[0x10];         /* 0x1014 patch information string */
    char patch_b[8];            /* 0x1024 patch information string 2 */
    u16 rcnt;                   /* 0x102C receive counter */
    u16 echo_sum;               /* 0x102E */
    u8 echo_n;                  /* 0x1030 */
    u8 _pad1031[0x3];
    CNET_LOGIN login;           /* 0x1034 login configuration (copied by value) */
    CNET_B5C acct;              /* 0x1074 account being logged in */
    CNET_FIRSTDATA firstdata;   /* 0x1180 first data sent after login (MH1 0x10D0) */
    u8 _pad11A4[0x6];
    CNET_PDATA pdata;           /* 0x11AA personal data being registered (MH1 0x10FA) */
    NetRoomMake rule;           /* 0x137A the room being made (MH1's CNET_RULE, 0x16B bytes, has an explanation too) */
    CNET_BATRES batres;         /* 0x13E4 battle result being reported (MH1 0x1436; from one near match only) */
    u8 unk_0x140C[0x5C];
    u8 n_login_user;            /* 0x1468 (MH1 0x145E) */
    u8 _pad1469[0x3];
    CNET_LUSER login_users[4];  /* 0x146C users returned by the login server (MH1 0x1462) */
    char decide_id[8];          /* 0x189C decided user id (MH1 0x15D2) */
    char decide_handle[0x10];   /* 0x18A4 decided user handle */
    u8 unk_0x18B4[0xF4];        /* MH1 has 0x44 bytes and a lobby member's mini data (minidata) here */
    CNET_B1004 topinfo;         /* 0x19A8 top information (MH1 0x168A) */
    CNET_H1004 warnmsg;         /* 0x29AC login warning message */
    CNET_B5C leave_user;        /* 0x39B0 user who left the room */
    u8 lobby_member[CNET_MEMBERS * CNET_MEMBER_SIZE]; /* 0x3ABC (MH1 0x36EE) */
    u8 room_member[CNET_MEMBERS * CNET_MEMBER_SIZE];  /* 0x3EFC */
    u8 annex_member[CNET_MEMBERS * CNET_MEMBER_SIZE]; /* 0x433C */
    u8 extra_member[CNET_MEMBER_SIZE];                /* 0x477C extra member entry (MH1 0x3FEE) */
    u8 _pad488C[0x14];          /* counts of plaza/lobby/room at 0x488C/0x488E/0x4890, then the entry floor (CNO) */
    CNET_PIECE plaza[CNET_PLAZAS];  /* 0x48A0 plaza table (MH1 10 at 0x4064); offsets from here on are File 1's */
    CNET_PIECE lobby[CNET_LOBBIES]; /* 0x4B68 lobby table (MH1 14) */
    CNET_PIECE room[30];            /* 0x6738 room table (MH1 8) */
    u8 _pad90F0[0x8];           /* the last received item is a table entry: flags, prop */
    u16 last_id;                /* 0x90F8 id of the last received plaza/lobby/room item (MH1 0x6CEC) */
    u16 last_ja;                /* 0x90FA joined users of the last item */
#ifdef VERSION_F2
    u16 last_jb;                /* 0x90FC the item has MH1's extra halfword */
    u8 _pad90FE[0xE];
#else
    u8 _pad90FC[0xE];
#endif
    u8 last_status;             /* 0x910A status of the last item */
    u8 last_pwinfo;             /* 0x910B */
    char last_name[0x44];       /* 0x910C name of the last item */
#ifdef VERSION_F2
    u8 _pad9150[0x102];
#else
    u8 _pad9150[0x104];
#endif
    CNET_RULETBL ruletbl;       /* 0x9254 room rule allocation table (MH1 0x6E48) */
    u8 n_lobby_member;          /* 0x326F7 (MH1 0x302EC) */
    u8 n_room_member;           /* 0x326F8 */
    u8 n_annex_member;          /* 0x326F9 */
    u8 _pad326FA[0xE];
    u16 resttime;               /* 0x32708 room rest time (MH1 0x302FE) */
    u8 gsaddr[4];               /* 0x3270A game server address bytes */
    u8 _pad3270E[0x4];
    u8 gsport[2];               /* 0x32712 game server port bytes */
    u8 _pad32714[0x4];
    CNET_W5D4 matchinfo;        /* 0x32718 match information (MH1 0x30310) */
    u8 _pad32D4C[0x2A6];
    CNET_CHAT chat;             /* 0x32FF2 chat message being received (MH1 0x30B8A) */
    u8 _pad33112[CNET_GAP_AFTER_CHAT];
    CNET_B308 chatbin;          /* 0x39A20 chat binary (MH1 0x375B8) */
    char srvmsg[0x300];         /* 0x39D28 server message */
    CNET_BUF2000 loginbuf;      /* 0x3A028 */
} CNET_SYS;
/* the offsets above, checked by the compiler */
#define CNET_AT(f, o) typedef char cnet_at_##f[((u32)&((CNET_SYS *)0)->f == (o)) ? 1 : -1]
CNET_AT(firstdata, 0X1180);
CNET_AT(pdata, 0X11AA);
CNET_AT(batres, 0X13E4);
CNET_AT(n_login_user, 0X1468);
CNET_AT(login_users, 0X146C);
CNET_AT(decide_id, 0X189C);
CNET_AT(topinfo, 0X19A8);
CNET_AT(warnmsg, 0X29AC);
CNET_AT(leave_user, 0X39B0);
CNET_AT(lobby_member, 0X3ABC);
CNET_AT(extra_member, 0X477C);
CNET_AT(plaza, 0X48A0);
CNET_AT(lobby, 0X48A0 + CNET_PLAZAS * 0x164);
CNET_AT(room, 0X6738 + CNET_TABLES_SHIFT);
CNET_AT(last_id, 0X90F8 + CNET_TABLES_SHIFT);
CNET_AT(last_status, 0X910A + CNET_TABLES_SHIFT + CNET_ITEM_EXTRA);
CNET_AT(last_name, 0X910C + CNET_TABLES_SHIFT + CNET_ITEM_EXTRA);
CNET_AT(ruletbl, 0X9254 + CNET_TABLES_SHIFT);
CNET_AT(n_lobby_member, 0X326F7 + CNET_TABLES_SHIFT);
CNET_AT(resttime, 0X32708 + CNET_TABLES_SHIFT);
CNET_AT(gsaddr, 0X3270A + CNET_TABLES_SHIFT);
CNET_AT(gsport, 0X32712 + CNET_TABLES_SHIFT);
CNET_AT(matchinfo, 0X32718 + CNET_TABLES_SHIFT);
CNET_AT(chat, 0X32FF2 + CNET_TABLES_SHIFT);
CNET_AT(chatbin, 0X39A20 + CNET_TABLES_SHIFT - CNET_GAP_CUT);
CNET_AT(srvmsg, 0X39D28 + CNET_TABLES_SHIFT - CNET_GAP_CUT);
CNET_AT(loginbuf, 0X3A028 + CNET_TABLES_SHIFT - CNET_GAP_CUT);
#undef CNET_AT

/* CNO(MH1 offset) = Outbreak's offset. Zones that moved together are shifted; inside the user records, member lists
 * and tables the record index is kept and the size changes are applied. An offset in a zone Outbreak's code has not
 * shown yet maps far outside CnetSys_w (CNO_UNSEEN), so code that uses one cannot match by accident. */
/* a field of CnetSys_w not named yet, by its File 1 offset (past the tables File 2's is further on) */
#define CNET_F1(T, off) (*(T *)((u8 *)&CnetSys_w + ((off) < 0x90F0 ? (off) : (off) + CNET_TABLES_SHIFT)))
#define CNO_UNSEEN(o) ((o) + 0x40000000)
#ifdef VERSION_F2
#define CNO_ENTRY(w) ((w) < 0x60 ? (w) : (w) + 2)                                      /* inside a table entry */
#else
#define CNO_ENTRY(w) ((w) < 0xC ? (w) : (w) < 0x60 ? (w) - 2 : (w))                   /* inside a table entry */
#endif
#define CNO_MEMBER(w) ((w) < 0x5C ? (w) : (w) + CNET_MINI_SIZE - 0x40)               /* inside a member entry */
#define CNO_TABLE(o, mbase, obase) ((obase) + ((o) - (mbase)) / 0x164 * 0x164 + CNO_ENTRY(((o) - (mbase)) % 0x164))
#define CNO_MEMBERS(o) (0x3ABC + ((o) - 0x36EE) / 0x300 * (CNET_MEMBERS * CNET_MEMBER_SIZE) + \
    ((o) - 0x36EE) % 0x300 / 0x60 * CNET_MEMBER_SIZE + CNO_MEMBER(((o) - 0x36EE) % 0x60))
#define CNO(o) ((o) < 0x10D0 ? (o) : (o) < 0x1436 ? (o) + 0xB0 : (o) < 0x145A ? (o) - 0x52 : \
    (o) < 0x145E ? CNO_UNSEEN(o) : (o) < 0x1462 ? (o) + 0xA : \
    (o) < 0x15D2 ? 0x146C + ((o) - 0x1462) / 0x5C * CNET_USER_SIZE + ((o) - 0x1462) % 0x5C : \
    (o) < 0x162E ? (o) + 0x2CA : (o) < 0x168A ? CNO_UNSEEN(o) : (o) < 0x36EE ? (o) + 0x31E : \
    (o) < 0x3FEE ? CNO_MEMBERS(o) : (o) < 0x404E ? 0x477C + CNO_MEMBER((o) - 0x3FEE) : \
    (o) < 0x4064 ? (o) + 0x83E : (o) < 0x4E4C ? CNO_TABLE(o, 0x4064, 0x48A0) : \
    (o) < 0x61C4 ? CNO_TABLE(o, 0x4E4C, 0x48A0 + CNET_PLAZAS * 0x164) : \
    (o) < 0x6CE4 ? CNO_TABLE(o, 0x61C4, 0x6738 + CNET_TABLES_SHIFT) : \
    (o) < 0x6E48 ? CNO_TABLE(o, 0x6CE4, 0x90F0 + CNET_TABLES_SHIFT) : CNO_PAST_TABLES(o) + CNET_TABLES_SHIFT)
#define CNO_PAST_TABLES(o) ((o) < 0x6E4A ? (o) + 0x240C : (o) < 0x6E4C ? CNO_UNSEEN(o) : \
    (o) < 0x302EF ? (o) + 0x240B : (o) < 0x30310 ? (o) + 0x240A : (o) < 0x308E4 ? (o) + 0x2408 : \
    (o) < 0x375B8 ? (o) + 0x2468 : (o) < 0x39BC0 ? (o) + 0x2468 - CNET_GAP_CUT : CNO_UNSEEN(o))

#endif

#else
#ifndef ONLINE_CNET_OUTBREAK_H
#define ONLINE_CNET_OUTBREAK_H
/* Outbreak's layout of the lobby-server client's work, CnetSys_w, and CNO(), which turns an offset written as MH1's
 * into Outbreak's. Included by include/capcom/lbnet.h for VERSION_F1 and VERSION_F2 in place of MH1's layout.
 *
 * Read off Outbreak's code: every MH1 lobby function (src/lobby/cnet) whose code Outbreak has, compiled with MH1's
 * layout, and each of its CnetSys_w relocations compared with Outbreak's address for it (cross-match tools,
 * 2026-12-01). What changed against MH1:
 *   - the mini data of a user is 0xF0 bytes (MH1 0x40), so a user record (CNET_B5C, CNET_LUSER) is 0x10C (MH1 0x5C)
 *     and a member entry 0x110 (MH1 0x60);
 *   - the member lists hold 4 users (MH1 8): 0x440 bytes each;
 *   - the tables hold 2 plazas, 20 lobbies and 30 rooms (MH1 10, 14, 8), and a table entry has one halfword less
 *     before the room join info (the name is at 0x1C, MH1 0x1E);
 *   - the room rule table has one byte less before its entries;
 *   - the match information is 0x634 bytes (MH1 0x5D4).
 * Fields no Outbreak function has been seen to use are left out (unk_ padding): MH1's room rule (CNET_RULE), the
 * mini data of a lobby member, and everything after the login buffer.
 *
 * File 2, read off the same comparison (2026-12-05): a table entry keeps MH1's halfword (name at 0x1E, 0x44 bytes as
 * in File 1, the explanation at 0x62), there are
 * 10 plazas and 15 lobbies (so the room table starts 0x42C later), and the unused run after the chat message is
 * 0x5D00 bytes shorter. */

#define CNET_MINI_SIZE 0xF0     /* MH1 0x40 */
#ifdef CNET_WEST
#define CNET_USER_SIZE 0x114    /* US File 1: the user id is 0x10 bytes (Japanese 8) */
#else
#define CNET_USER_SIZE 0x10C    /* CNET_B5C, CNET_LUSER: MH1 0x5C */
#endif
#ifdef CNET_WEST_F2
#define CNET_BURSTS 19          /* US and PAL File 2: 19 slots of 0x28 bytes (the fields after them are 0x94 later) */
#elif defined(CNET_WEST)
#define CNET_BURSTS 17          /* US File 1 (cnLBS_Init clears 0x264 bytes, __cnetSub_Run_BgProcess runs 17) */
#else
#define CNET_BURSTS 12
#endif
#define CNET_MEMBER_SIZE 0x110  /* one entry of a member list: MH1 0x60 */
#define CNET_MEMBERS 4          /* MH1 8 */
#define CNET_MATCHINFO_WORDS 0x18D /* MH1 0x175 */
#ifdef VERSION_F2
#define CNET_PLAZAS 10
#define CNET_LOBBIES 15
#define CNET_TABLES_SHIFT 0x42C         /* what the longer tables add to every later offset */
#define CNET_ITEM_EXTRA 2               /* MH1's halfword in a table entry and in the last item */
#define CNET_GAP_AFTER_CHAT 0xC0E
#define CNET_GAP_CUT 0x5D00             /* what the shorter gap takes off the offsets after it */
#else
#define CNET_PLAZAS 2
#define CNET_LOBBIES 20
#define CNET_TABLES_SHIFT 0
#define CNET_ITEM_EXTRA 0
#define CNET_GAP_AFTER_CHAT 0x690E
#define CNET_GAP_CUT 0
#endif

typedef struct CNET_SYS {
    s32 active;                 /* 0x0000 */
    u8 _pad0004[0x10];
    s8 x14;                     /* 0x0014 */
    u8 _pad0015[0x3];
    CNET_BG bg[0x80];           /* 0x0018 background request slots */
    CNET_BURST burst[CNET_BURSTS]; /* 0x0E18 burst slots (US File 1 0x1018) */
    u8 _pad0FC8[0x14];
    s32 sock;                   /* 0x0FDC socket handle */
    s32 rlen;                   /* 0x0FE0 bytes read by the last select */
    s16 rcmd;                   /* 0x0FE4 command of the last packet */
    u16 rcat;                   /* 0x0FE6 category of the last packet */
    u16 rseq;                   /* 0x0FE8 sequence of the last packet */
    u16 rseq2;                  /* 0x0FEA */
    s8 rres;                    /* 0x0FEC result byte */
    u8 _pad0FED[0x1];
    u16 xfee;                   /* 0x0FEE */
    s32 xff0;                   /* 0x0FF0 */
    s32 xff4;                   /* 0x0FF4 */
    u8 *xff8;                   /* 0x0FF8 */
    s32 patch_ptr;              /* 0x0FFC */
    s32 patch_cnt;              /* 0x1000 */
    s16 x1004;                  /* 0x1004 */
    u16 patch_x;                /* 0x1006 */
    s32 patch_ver;              /* 0x1008 patch information version */
    s32 patch_size;             /* 0x100C */
    u8 _pad1010[0x4];
    char patch_a[0x10];         /* 0x1014 patch information string */
    char patch_b[8];            /* 0x1024 patch information string 2 */
    u16 rcnt;                   /* 0x102C receive counter */
    u16 echo_sum;               /* 0x102E */
    u8 echo_n;                  /* 0x1030 */
    u8 _pad1031[0x3];
    CNET_LOGIN login;           /* 0x1034 login configuration (copied by value) */
    CNET_B5C acct;              /* 0x1074 account being logged in */
    CNET_FIRSTDATA firstdata;   /* 0x1180 first data sent after login (MH1 0x10D0) */
    u8 _pad11A4[0x6];
    CNET_PDATA pdata;           /* 0x11AA personal data being registered (MH1 0x10FA) */
    u8 unk_0x137A[0x6A];        /* MH1 has its room rule (CNET_RULE, 0x16B bytes) here; Outbreak's is not seen yet */
    CNET_BATRES batres;         /* 0x13E4 battle result being reported (MH1 0x1436; from one near match only) */
#ifdef CNET_WEST
#ifdef CNET_WEST_F2
    u8 unk_0x140C[0x5C - 0x8];  /* US and PAL File 2: 0x10 more than US File 1 (SLUS_209.84 n_login_user 0x64E060) */
#else
    u8 unk_0x140C[0x5C - 0x18]; /* US File 1: 0x18 fewer bytes before n_login_user (0x170C, SLUS_207.65 0x584A40) */
#endif
#else
    u8 unk_0x140C[0x5C];
#endif
    u8 n_login_user;            /* 0x1468 (MH1 0x145E) */
    u8 _pad1469[0x3];
    CNET_LUSER login_users[4];  /* 0x146C users returned by the login server (MH1 0x1462) */
#ifdef CNET_WEST
    char decide_id[0x10];       /* 0x1B60 decided user id */
#else
    char decide_id[8];          /* 0x189C decided user id (MH1 0x15D2) */
#endif
    char decide_handle[0x10];   /* 0x18A4 decided user handle */
    u8 unk_0x18B4[0xF4];        /* MH1 has 0x44 bytes and a lobby member's mini data (minidata) here */
    CNET_B1004 topinfo;         /* 0x19A8 top information (MH1 0x168A) */
#ifdef CNET_WEST
    /* US File 1 (SLUS_207.65), read off its code: the user who left is 6 bytes after the top information, the last
       item's id and the room rule table come much earlier, and from the rule table on the layout is the Japanese one,
       0x3B3C earlier. Where the fields between them sit is not known yet: they are at the end. */
    u8 us_2C78[6];
    CNET_B5C leave_user;        /* 0x2C7E user who left the room (SLUS_207.65 0x588040) */
    u8 us_2D92[0x3BE0 - 0x2D92];
    /* The tables (SLUS_207.65 0x5866F0, 0x586CD0, 0x587660): entries of 0x34 bytes; the room table starts 101
       entries after the lobby table, and the last received item is one more entry after the room table. */
#ifdef CNET_WEST_F2
    /* US and PAL File 2 (SLUS_209.84, SLES_533.19): everything up to here is US File 1's, 0xA4 later. The tables
       have entries of 0x144 bytes again: 47 of them lie between the place bytes and the last received item, which
       is one more entry, and the rule table follows it. From the rule table on the layout is US File 1's, 0x222C
       later. The rooms are the last 30 entries; that the 17 before them are 2 plazas and 15 lobbies is a guess. */
    CNET_PIECE plaza[10];           /* 0x3C84 */
    CNET_PIECE lobby[7];            /* 0x492C */
    CNET_PIECE room[30];            /* 0x5208 (SLUS_209.84 0x5A25E0 clears a room's counts) */
    u8 us_7800[0x8];
    u16 last_id;                /* 0x7808 (SLUS_209.84 cnetGet_Room_LastRecvNumber) */
    u16 last_ja;
    u16 last_jb;
    u8 us_780E[0xE];
    u8 last_status;
    u8 last_pwinfo;
    char last_name[0x144 - 0x1E];
#else
    CNET_PIECE plaza[CNET_PLAZAS];  /* 0x3BE0 */
    CNET_PIECE lobby[101];          /* 0x3C48 */
    CNET_PIECE room[30];            /* 0x50CC */
    u8 us_56E4[0x8];
    u16 last_id;                /* 0x56EC (SLUS_207.65 0x588660) */
    u16 last_ja;                /* 0x56EE */
    u8 us_56F0[0xE];
    u8 last_status;             /* 0x56FE */
    u8 last_pwinfo;             /* 0x56FF */
    char last_name[0x18];       /* 0x5700 */
#endif
    CNET_RULETBL ruletbl;       /* 0x5718 (SLUS_207.65 0x588680) */
#else
    CNET_H1004 warnmsg;         /* 0x29AC login warning message */
    CNET_B5C leave_user;        /* 0x39B0 user who left the room */
#endif
#ifndef CNET_WEST
    u8 lobby_member[CNET_MEMBERS * CNET_MEMBER_SIZE]; /* 0x3ABC (MH1 0x36EE) */
    u8 room_member[CNET_MEMBERS * CNET_MEMBER_SIZE];  /* 0x3EFC */
    u8 annex_member[CNET_MEMBERS * CNET_MEMBER_SIZE]; /* 0x433C */
    u8 extra_member[CNET_MEMBER_SIZE];                /* 0x477C extra member entry (MH1 0x3FEE) */
    u8 _pad488C[0x14];          /* counts of plaza/lobby/room at 0x488C/0x488E/0x4890, then the entry floor (CNO) */
    CNET_PIECE plaza[CNET_PLAZAS];  /* 0x48A0 plaza table (MH1 10 at 0x4064); offsets from here on are File 1's */
    CNET_PIECE lobby[CNET_LOBBIES]; /* 0x4B68 lobby table (MH1 14) */
    CNET_PIECE room[30];            /* 0x6738 room table (MH1 8) */
    u8 _pad90F0[0x8];           /* the last received item is a table entry: flags, prop */
    u16 last_id;                /* 0x90F8 id of the last received plaza/lobby/room item (MH1 0x6CEC) */
    u16 last_ja;                /* 0x90FA joined users of the last item */
#ifdef VERSION_F2
    u16 last_jb;                /* 0x90FC the item has MH1's extra halfword */
    u8 _pad90FE[0xE];
#else
    u8 _pad90FC[0xE];
#endif
    u8 last_status;             /* 0x910A status of the last item */
    u8 last_pwinfo;             /* 0x910B */
    char last_name[0x44];       /* 0x910C name of the last item */
#ifdef VERSION_F2
    u8 _pad9150[0x102];
#else
    u8 _pad9150[0x104];
#endif
    CNET_RULETBL ruletbl;       /* 0x9254 room rule allocation table (MH1 0x6E48) */
#endif
    u8 n_lobby_member;          /* 0x326F7 (MH1 0x302EC) */
    u8 n_room_member;           /* 0x326F8 */
    u8 n_annex_member;          /* 0x326F9 */
    u8 _pad326FA[0xE];
    u16 resttime;               /* 0x32708 room rest time (MH1 0x302FE) */
    u8 gsaddr[4];               /* 0x3270A game server address bytes */
    u8 _pad3270E[0x4];
    u8 gsport[2];               /* 0x32712 game server port bytes */
    u8 _pad32714[0x4];
    CNET_W5D4 matchinfo;        /* 0x32718 match information (MH1 0x30310) */
#ifdef CNET_WEST
    u8 _pad32D4C[0x2A6 + 0x28]; /* US File 1: the search result after it is 0x28 later (SLUS_207.65 0x58AED0); where
                                   the 0x28 bytes come in is a guess */
#else
    u8 _pad32D4C[0x2A6];
#endif
    CNET_CHAT chat;             /* 0x32FF2 chat message being received (MH1 0x30B8A) */
#ifdef CNET_WEST
    u8 _pad33112[0x156];        /* US File 1: the chat binary is 0x156 bytes after the chat (SLUS_207.65
                                   cnLBS_Get_ChatBinary) */
#else
    u8 _pad33112[CNET_GAP_AFTER_CHAT];
#endif
    CNET_CHATBIN chatbin;       /* 0x39A20 chat binary (MH1 0x375B8); US File 1's is 0x310 bytes */
#ifdef CNET_WEST
    char srvmsg[0x160];         /* server message: US File 1's is 0x160 bytes (SLUS_207.65 __cnet_Recv_ServerMessage) */
#else
    char srvmsg[0x300];         /* 0x39D28 server message */
#endif
    CNET_BUF2000 loginbuf;      /* 0x3A028 */
#ifdef CNET_WEST
    /* US File 1: fields not placed yet (see above) */
    CNET_H1004 warnmsg;
    u8 lobby_member[CNET_MEMBERS * CNET_MEMBER_SIZE];
    u8 room_member[CNET_MEMBERS * CNET_MEMBER_SIZE];
    u8 annex_member[CNET_MEMBERS * CNET_MEMBER_SIZE];
    u8 extra_member[CNET_MEMBER_SIZE];
#endif
} CNET_SYS;
/* the offsets above, checked by the compiler */
#define CNET_AT(f, o) typedef char cnet_at_##f[((u32)&((CNET_SYS *)0)->f == (o)) ? 1 : -1]
#ifndef CNET_WEST /* US File 1's layout is still being read off its code */
CNET_AT(firstdata, 0X1180);
CNET_AT(pdata, 0X11AA);
CNET_AT(batres, 0X13E4);
CNET_AT(n_login_user, 0X1468);
CNET_AT(login_users, 0X146C);
CNET_AT(decide_id, 0X189C);
CNET_AT(topinfo, 0X19A8);
CNET_AT(warnmsg, 0X29AC);
CNET_AT(leave_user, 0X39B0);
CNET_AT(lobby_member, 0X3ABC);
CNET_AT(extra_member, 0X477C);
CNET_AT(plaza, 0X48A0);
CNET_AT(lobby, 0X48A0 + CNET_PLAZAS * 0x164);
CNET_AT(room, 0X6738 + CNET_TABLES_SHIFT);
CNET_AT(last_id, 0X90F8 + CNET_TABLES_SHIFT);
CNET_AT(last_status, 0X910A + CNET_TABLES_SHIFT + CNET_ITEM_EXTRA);
CNET_AT(last_name, 0X910C + CNET_TABLES_SHIFT + CNET_ITEM_EXTRA);
CNET_AT(ruletbl, 0X9254 + CNET_TABLES_SHIFT);
CNET_AT(n_lobby_member, 0X326F7 + CNET_TABLES_SHIFT);
CNET_AT(resttime, 0X32708 + CNET_TABLES_SHIFT);
CNET_AT(gsaddr, 0X3270A + CNET_TABLES_SHIFT);
CNET_AT(gsport, 0X32712 + CNET_TABLES_SHIFT);
CNET_AT(matchinfo, 0X32718 + CNET_TABLES_SHIFT);
CNET_AT(chat, 0X32FF2 + CNET_TABLES_SHIFT);
CNET_AT(chatbin, 0X39A20 + CNET_TABLES_SHIFT - CNET_GAP_CUT);
CNET_AT(srvmsg, 0X39D28 + CNET_TABLES_SHIFT - CNET_GAP_CUT);
CNET_AT(loginbuf, 0X3A028 + CNET_TABLES_SHIFT - CNET_GAP_CUT);
#elif defined(CNET_WEST_F2) /* SLUS_209.84 and SLES_533.19, from their code */
CNET_AT(burst, 0X1018);
CNET_AT(firstdata, 0X14D0);
CNET_AT(pdata, 0X14FA);
CNET_AT(n_login_user, 0X17B0);
CNET_AT(login_users, 0X17B4);
CNET_AT(decide_id, 0X1C04);
CNET_AT(topinfo, 0X1D18);
CNET_AT(leave_user, 0X2D22);
CNET_AT(plaza, 0X3C84);
CNET_AT(room, 0X5208);
CNET_AT(last_id, 0X7808);
CNET_AT(ruletbl, 0X7944);
CNET_AT(gsaddr, 0X30DFA);
CNET_AT(chat, 0X3170A);
CNET_AT(chatbin, 0X31988);
CNET_AT(srvmsg, 0X31C98);
CNET_AT(loginbuf, 0X31DF8);
#else /* SLUS_207.65, from its code */
CNET_AT(firstdata, 0X143C);
CNET_AT(n_login_user, 0X170C);
CNET_AT(login_users, 0X1710);
CNET_AT(decide_id, 0X1B60);
CNET_AT(topinfo, 0X1C74);
CNET_AT(leave_user, 0X2C7E);
CNET_AT(last_id, 0X56EC);
CNET_AT(ruletbl, 0X5718);
CNET_AT(gsaddr, 0X2EBCE);
CNET_AT(chat, 0X32FF2 - 0x3B14);
CNET_AT(chatbin, 0X2F75C);
CNET_AT(srvmsg, 0X2FA6C);
#endif
#undef CNET_AT

/* CNO(MH1 offset) = Outbreak's offset. Zones that moved together are shifted; inside the user records, member lists
 * and tables the record index is kept and the size changes are applied. An offset in a zone Outbreak's code has not
 * shown yet maps far outside CnetSys_w (CNO_UNSEEN), so code that uses one cannot match by accident. */
/* a field of CnetSys_w not named yet, by its File 1 offset (past the tables File 2's is further on) */
#define CNET_F1(T, off) (*(T *)((u8 *)&CnetSys_w + CNET_US((off) < 0x90F0 ? (off) : (off) + CNET_TABLES_SHIFT)))
#define CNO_UNSEEN(o) ((o) + 0x40000000)
/* CNET_US(Outbreak File 1 offset) = US File 1's offset, as far as its code has shown it: request slots are 0x20 bytes
   (Japanese 0x1C), there are 17 burst slots (12), and a user record's id is 0x10 bytes (8). */
#ifdef CNET_WEST
#define CNET_US_USER(w) ((w) < 8 ? (w) : (w) + 8)
#ifdef CNET_WEST_F2
/* US and PAL File 2: CNET_US(Japanese File 2 offset) = the offset on those discs (SLUS_209.84 and SLES_533.19 agree
   on every one their code shows). Request slots are 0x20 bytes, the 19 burst slots 0x28 with the progress byte
   first, user ids 0x10 bytes; the zones between moved as blocks. */
#define CNET_W2_SLOT(w) ((w) < 0x20 ? (w) : (w) == 0x20 ? 0x24 : (w) == 0x21 ? 0x20 : (w) + 3)
#define CNET_US(o) ((o) < 0x18 ? (o) : (o) < 0xE18 ? 0x18 + ((o) - 0x18) / 0x1C * 0x20 + ((o) - 0x18) % 0x1C : \
    (o) < 0xFC8 ? 0x1018 + ((o) - 0xE18) / 0x24 * 0x28 + CNET_W2_SLOT(((o) - 0xE18) % 0x24) : \
    (o) < 0x1074 ? (o) + 0x348 : (o) < 0x1180 ? 0x13BC + CNET_US_USER((o) - 0x1074) : \
    (o) < 0x140C ? (o) + 0x350 : (o) < 0x1468 ? CNO_UNSEEN(o) : (o) < 0x146C ? (o) + 0x348 : \
    (o) < 0x189C ? 0x17B4 + ((o) - 0x146C) / 0x10C * 0x114 + CNET_US_USER(((o) - 0x146C) % 0x10C) : \
    (o) < 0x18A4 ? (o) + 0x368 : (o) < 0x29AC ? (o) + 0x370 : (o) < 0x39B0 ? CNO_UNSEEN(o) : \
    (o) < 0x3ABC ? 0x2D22 + CNET_US_USER((o) - 0x39B0) : (o) >= 0x488C && (o) < 0x48A0 ? (o) - 0xC1E : \
    (o) >= 0x951C && (o) < 0x953C ? (o) - 0x1D1C : (o) >= 0x9680 && (o) < 0x32B44 ? (o) - 0x1D3C : \
    (o) >= 0x33178 && (o) < 0x33180 ? (o) - 0x1D1C : (o) >= 0x33180 && (o) < 0x3353E ? (o) - 0x1D14 : \
    (o) >= 0x34454 && (o) < 0x34754 ? (o) - 0x27BC : CNO_UNSEEN(o))
#else
#define CNET_US(o) ((o) < 0x18 ? (o) : (o) < 0xE18 ? 0x18 + ((o) - 0x18) / 0x1C * 0x20 + ((o) - 0x18) % 0x1C : \
    (o) < 0xFC8 ? (o) + 0x200 : (o) < 0x1074 ? (o) + 0x2B4 : (o) < 0x1180 ? 0x1328 + CNET_US_USER((o) - 0x1074) : \
    (o) < 0x140C ? (o) + 0x2BC : (o) < 0x1468 ? CNO_UNSEEN(o) : (o) < 0x146C ? (o) + 0x2A4 : \
    (o) < 0x189C ? 0x1710 + ((o) - 0x146C) / 0x10C * 0x114 + CNET_US_USER(((o) - 0x146C) % 0x10C) : \
    (o) < 0x18A4 ? (o) + 0x2C4 : (o) < 0x29AC ? (o) + 0x2CC : (o) < 0x39B0 ? CNO_UNSEEN(o) : \
    (o) < 0x3ABC ? 0x2C7E + CNET_US_USER((o) - 0x39B0) : (o) == 0x90F8 ? 0x56EC : \
    (o) >= 0x488C && (o) < 0x48A0 ? (o) - 0xCC2 : \
    (o) >= 0x9254 && (o) < 0x32718 ? (o) - 0x3B3C : (o) >= 0x32D4C && (o) < 0x32D54 ? (o) - 0x3B1C : (o) >= 0x32D54 && (o) < 0x33112 ? (o) - 0x3B14 : \
    (o) >= 0x39D28 && (o) < 0x3A028 ? (o) - 0xA2BC : \
    CNO_UNSEEN(o))
#endif
#else
#define CNET_US(o) (o)
#endif
#ifdef VERSION_F2
#define CNO_ENTRY(w) ((w) < 0x60 ? (w) : (w) + 2)                                      /* inside a table entry */
#else
#define CNO_ENTRY(w) ((w) < 0xC ? (w) : (w) < 0x60 ? (w) - 2 : (w))                   /* inside a table entry */
#endif
#define CNO_MEMBER(w) ((w) < 0x5C ? (w) : (w) + CNET_MINI_SIZE - 0x40)               /* inside a member entry */
#define CNO_TABLE(o, mbase, obase) ((obase) + ((o) - (mbase)) / 0x164 * 0x164 + CNO_ENTRY(((o) - (mbase)) % 0x164))
#define CNO_MEMBERS(o) (0x3ABC + ((o) - 0x36EE) / 0x300 * (CNET_MEMBERS * CNET_MEMBER_SIZE) + \
    ((o) - 0x36EE) % 0x300 / 0x60 * CNET_MEMBER_SIZE + CNO_MEMBER(((o) - 0x36EE) % 0x60))
#define CNO(o) ((o) < 0x10D0 ? (o) : (o) < 0x1436 ? (o) + 0xB0 : (o) < 0x145A ? (o) - 0x52 : \
    (o) < 0x145E ? CNO_UNSEEN(o) : (o) < 0x1462 ? (o) + 0xA : \
    (o) < 0x15D2 ? 0x146C + ((o) - 0x1462) / 0x5C * CNET_USER_SIZE + ((o) - 0x1462) % 0x5C : \
    (o) < 0x162E ? (o) + 0x2CA : (o) < 0x168A ? CNO_UNSEEN(o) : (o) < 0x36EE ? (o) + 0x31E : \
    (o) < 0x3FEE ? CNO_MEMBERS(o) : (o) < 0x404E ? 0x477C + CNO_MEMBER((o) - 0x3FEE) : \
    (o) < 0x4064 ? (o) + 0x83E : (o) < 0x4E4C ? CNO_TABLE(o, 0x4064, 0x48A0) : \
    (o) < 0x61C4 ? CNO_TABLE(o, 0x4E4C, 0x48A0 + CNET_PLAZAS * 0x164) : \
    (o) < 0x6CE4 ? CNO_TABLE(o, 0x61C4, 0x6738 + CNET_TABLES_SHIFT) : \
    (o) < 0x6E48 ? CNO_TABLE(o, 0x6CE4, 0x90F0 + CNET_TABLES_SHIFT) : CNO_PAST_TABLES(o) + CNET_TABLES_SHIFT)
#define CNO_PAST_TABLES(o) ((o) < 0x6E4A ? (o) + 0x240C : (o) < 0x6E4C ? CNO_UNSEEN(o) : \
    (o) < 0x302EF ? (o) + 0x240B : (o) < 0x30310 ? (o) + 0x240A : (o) < 0x308E4 ? (o) + 0x2408 : \
    (o) < 0x375B8 ? (o) + 0x2468 : (o) < 0x39BC0 ? (o) + 0x2468 - CNET_GAP_CUT : CNO_UNSEEN(o))

#endif

#endif
