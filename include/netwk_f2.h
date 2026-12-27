/* FILE 2 ONLY | include > netwk_f2.h */
#ifndef NETWK_F2_H
#define NETWK_F2_H
/* NETWK.BIN, File 2 only: the parts of the front-end work (gNetFront) that File 2's own screens use, and the
   state block of its list dialogs. Members are named by their offset. Below 0x440 the layout is NetFrontWork's
   (netwk_front.h); above it File 2's differs from the members netwk_front.h names by File 1 offsets. */
#include "common.h"
#include "netwk_ver.h"

/* A member id: 8 bytes in Japan, 0x10 on the US and PAL discs (NETFRONT_REGIONAL), as in US File 1. */
#define NETF2_ID_LEN (8 + NETFRONT_US(8))

/* who a message is for: filled from a friend list entry */
typedef struct {
    u8 unk0;
    char id[NETF2_ID_LEN];          /* 0x1 */
    char name[0x14];                /* 0x9 */
} NetF2Target; /* 0x1D */

/* What a target is found by: its id in Japan, its name on the US and PAL discs. */
#ifdef NETFRONT_REGIONAL
#define NETF2_TARGET_KEY(t) ((t).name)
#else
#define NETF2_TARGET_KEY(t) ((t).id)
#endif

/* a mail kept (0x9D bytes, as File 1's NetMailLine): one received, or the one being read or written */
typedef struct {
    u8 unread;                      /* 0x00 */
    char id[NETF2_ID_LEN];          /* 0x01: the sender's id */
    char name[0x14];                /* 0x09: the sender's name */
    char text[0x80];                /* 0x1D: the body, four lines of 0x30 columns at most */
} NetF2Line;

/* a record of tmp_friend_data as File 2's lists read it */
typedef struct {
    char id[NETF2_ID_LEN];          /* 0x0 */
    char name[0x28];                /* 0x8 */
} NetF2Friend; /* 0x30 */

/* three levels of a lobby and its kind and name, as File 2's lists keep them (UserSearch_StepKeepPlace) */
typedef struct {
    u16 cls;                        /* 0x0: compared with ClassInfo_by39 */
    u16 area;                       /* 0x2: with gLobbyArea */
    u16 floor;                      /* 0x4: with gLobbyFloor */
    u8 unk6;
    u8 kind;                        /* 0x7 */
    char name[0x82];                /* 0x8 */
} NetF2Level; /* 0x8A */

typedef struct {
    u8 unk0;
    u8 unk1;                        /* 0x1 */
    u8 unk2[2];
    s16 unk4;                       /* 0x4: the list's chosen entry */
    s16 unk6;                       /* 0x6 */
    u8 unk8[0xA - 0x8];
    s16 unkA;                       /* 0xA: the list's length */
    s16 unkC;                       /* 0xC */
    s8 step;                        /* 0xE: the screen part */
    s8 step2;                        /* 0xF: the step of the part */
    s8 step3;                       /* 0x10: a step */
    s8 step4;                       /* 0x11 */
    u8 unk12[0x16 - 0x12];
    s16 countdown;                      /* 0x16: a countdown */
    u8 unk18[0x42B - 0x18];
    u8 request;                      /* 0x42B: the request awaited */
    u8 unk42C[14];
    s16 unk43A;                      /* 0x43A / 0x43A */
    s8 yesNoCursor;                      /* 0x43C: the yes/no cursor */
    s8 unk43D;                      /* 0x43D */
    u8 unk43E;
    u8 questionUp;                      /* 0x43F: the question is up */
    u8 unk440[0x443 - 0x440];
    u8 unk443;                      /* 0x443 */
    u8 unk444;                      /* 0x444: the cursor */
    s8 unk445;                      /* 0x445 */
    u8 unk446[0x44C - 0x446];
    s8 unk44C;                      /* 0x44C */
    u8 unk44D[0x44F - 0x44D];
    s8 unk44F;                      /* 0x44F: the send confirmation is up */
    u8 unk450[0x454 - 0x450];
    u8 unk454;                      /* 0x454 */
    u8 unk455;
    u16 unk456;                     /* 0x456 */
    u8 unk458[0x45A - 0x458];
    u8 unk45A;                      /* 0x45A */
    s8 unk45B;                      /* 0x45B */
    u8 unk45C;
    s8 unk45D;                      /* 0x45D */
    u8 unk45E[0x4AF - 0x45E + NETFRONT_US(8)]; /* the US and PAL discs have 8 bytes more here */
    u8 unk4AF;                      /* 0x4AF */
    u8 unk4B0[2];
    s16 pick[0x20];                 /* 0x4B2: the scenarios to pick from, -1 for none */
    u8 unk4F2[0x532 - 0x4F2];
    s16 picks;                      /* 0x532 */
    s16 picked;                     /* 0x534 */
    u8 unk536[0x5E4 - 0x536];
    char message[0x300];            /* 0x5E4: the dialog's message */
    u8 unk8E4;                      /* 0x8E4 */
    u8 unk8E5;                      /* 0x8E5 */
    u8 unk8E6[2];
    u8 *file[5];                    /* 0x8E8: the downloaded files */
    u8 unk8FC[3];
    s8 menuCursor;                      /* 0x8FF: the menu's cursor */
    u8 unk900;
    s8 unk901;                      /* 0x901: the cursor kept */
    u8 unk902[0x976 - 0x902];
    s8 unk976;                      /* 0x976 */
    u8 unk977[0x984 - 0x977];
    s32 unk984;                     /* 0x984: frames */
    u8 unk988[2];
    u8 unk98A;                      /* 0x98A */
    u8 unk98B[0x98E - 0x98B];
    u8 unk98E;                      /* 0x98E */
    s8 unk98F;                      /* 0x98F: how entering the lobby ended */
    u8 unk990[0x998 - 0x990];
    s32 unk998;                     /* 0x998: frames left before giving up */
    u8 unk99C[5];
    s8 unk9A1;                       /* 0x9A1 / 0x9A1 */
    u8 unk9A2[2];
    s8 unk9A4[0x1E];                /* 0x9A4: one per listed room: set when it is to be skipped */
    u8 unk9C2[4];
    u8 mailCount;                   /* 0x9C6: the received mails in line[] */
    u8 unk9C7[3];
    NetF2Line line[8];              /* 0x9CA */
    NetF2Line edit;                 /* 0xEB2 */
    u8 unkF4F[0xF6C - 0xF4F + NETFRONT_US(8)];
    char unkF6C[0xFEC - 0xF6C];     /* 0xF6C: Mail_RequestSendF2's text */
    NetF2Target target[3];          /* 0xFEC */
    u8 unk1043[0x1044 - 0x1043];
    u8 unk1044;                     /* 0x1044: a request's result */
    u8 unk1045;
    u8 unk1046;                     /* 0x1046 */
    u8 unk1047;
    NetF2Level cur;                 /* 0x1048: the lobby chosen */
    u8 unk10D2[0x1252 - 0x10D2];
    NetF2Level entry[3];            /* 0x1252 */
    u32 unk13F0;                    /* 0x13F0: the entry being handled */
#ifdef NETFRONT_REGIONAL
    u8 unk13F4w[4];                 /* the US and PAL discs have 4 bytes more here */
#endif
    s16 unk13F4;                    /* 0x13F4: frames */
    u8 unk13F6;                     /* 0x13F6 */
    s8 unk13F7;                     /* 0x13F7: set while unk13F4 counts */
#ifdef NETFRONT_REGIONAL
    u8 unk146C[0x5196 - 0x146C];    /* the US and PAL discs have the members below at 0x5196 */
#else
    u8 unk13F8[0x1C40 - 0x13F8];
    u8 mini[0xD0];                  /* 0x1C40: our short record for the room's members (a NetMiniData) */
    u8 unk1D10[0x76B0 - 0x1D10];
#endif
    s8 unk76B0;                     /* 0x76B0 */
    s8 unk76B1;                     /* 0x76B1: a step */
    s8 unk76B2;                     /* 0x76B2: its sub-step */
    u8 unk76B3;
    s16 unk76B4;                    /* 0x76B4: a countdown */
    u8 unk76B6[0x76BC - 0x76B6];
    u8 unk76BC;                     /* 0x76BC */
    u8 unk76BD[0x76CE - 0x76BD];
    char unk76CE[0x79CE - 0x76CE];  /* 0x76CE: its message */
    u8 unk79CE;                     /* 0x79CE: a step */
    u8 unk79CF;                     /* 0x79CF: its sub-step */
    u8 unk79D0[4];
    s16 unk79D4;                    /* 0x79D4: a countdown */
    u8 unk79D6;                     /* 0x79D6 */
    u8 unk79D7;                     /* 0x79D7 */
} NetF2Work;

/* the state of one of File 2's list dialogs */
typedef struct {
    u8 state;                       /* 0x0 */
    u8 step;                        /* 0x1 */
    u8 sub;                         /* 0x2 */
    u8 unk3;
    s16 timer;                      /* 0x4 */
    s16 unk6;                       /* 0x6 */
    s16 count;                      /* 0x8 */
    s16 sel;                        /* 0xA */
    s16 top;                        /* 0xC: the list's first line shown, or the dialog's cursor */
    union {
        u8 unkE[0x2];
        struct {
            s16 unk_E;               /* 0xE / 0xE */
        };
    };
    union {
        s16 choice;                 /* 0x10 */
        s8 mark[4];                 /* 0x10: the user search's result per id */
    } u;
    u8 unk14;                       /* 0x14 */
    u8 unk15[3];
} NetF2Dialog; /* 0x18 */

/* The choosing state of the lobby screens: 0x20 bytes at gLobbySelection, cleared whole by memset.
   match: .b is the same bytes again; widgets that reread .m.unk7 as .b[7] would otherwise reuse the first read. */
typedef union {
    struct {
        s8 unk0[7];
        s8 unk7;                    /* 0x7: the row chosen */
        s8 unk8;                    /* 0x8 */
        s8 unk9;                    /* 0x9: rows listed */
        s8 unkA;                    /* 0xA: rows shown */
        s8 unkB[9];
        s16 unk14;                  /* 0x14: scroll left to ease, in hundredths of a row */
        s8 unk16[0xA];
    } m;
    s8 b[0x20];
} NetF2Choice; /* 0x20 */

extern NetF2Choice gLobbySelection;
extern s8 D_003131A0[];             /* main's bss, File 2 only: [0] a lobby class remembered, [1] its tries left */

#endif
