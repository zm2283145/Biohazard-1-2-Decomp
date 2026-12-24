/* BOTH GAMES | include > netwk_cnfwork.h */
#ifndef NETWK_CNFWORK_H
#define NETWK_CNFWORK_H

#include "common.h"

/* net_common_w: the network screens' work (Monster Hunter's NETCW, mh1-xbox include/netcw.h, MIT). File 1 uses it
   directly and clears 0x15C bytes; File 2 also reaches it through gNetCnfWork (CnfWork_Start sets it) and clears
   0x194. The games agree up to 0x157; File 2 adds a word at 0x158, so File 1's bytes at 0x158 sit at 0x15C there.
   Several members also have their own names in the symbol lists (gNetCommonStep, gNetMsgQueues and others). */
typedef struct {
    u8 mode;                    /* 0x000: File 2's CnfWork step runner switches on it */
    u8 step;                    /* 0x001: the step within the screen (NETCW.step) */
    u8 sub;                     /* 0x002: the sub step, or a countdown (NETCW.sub) */
    u8 unk3;
    s16 timer;                  /* 0x004: a frame countdown (NETCW.timer), or InetSys's status while connecting */
    s16 wait;                   /* 0x006: frames left before the screen acts (after confirming, or before a notice) */
    s16 cursor;                 /* 0x008: the menu cursor (NETCW.x08) */
    s16 unkA;                   /* 0x00A */
    u8 unkC;                    /* 0x00C */
    u8 unkD;                    /* 0x00D */
    u8 unkE;                    /* 0x00E: bit 1 stops CnfWork_Draw's call */
    u8 unkF;
    u8 unk10;                   /* 0x010: passed to set_yn_font */
    u8 unk11;                   /* 0x011 */
    u8 unk12;                   /* 0x012 */
    u8 unk13;
    u8 unk14;                   /* 0x014: the settings file's byte 0xC76, once it is read */
    s8 unk15;                   /* 0x015: the connection's state, 0 to 3 (disp_spr_sub fades by it) */
    u8 unk16[0x23 - 0x16];
    u8 unk23[5];                /* 0x023: the settings file's 5 bytes from 0xC77, once it is read */
    u8 unk28;                   /* 0x028 */
    u8 yesNo;                   /* 0x029: the yes/no cursor (gNetCommonYesNo) */
    u8 blink;                   /* 0x02A: counts up by 2 each frame to 5 (gNetCommonBlink) */
    u8 cursorFrame;             /* 0x02B: the cursor's frame, steps by 2 below 0x10 (gNetCommonCursorFrame) */
    s32 parts;                  /* 0x02C: a bit for each part of the screen that is drawn */
    u8 dialogSize;              /* 0x030: also the start of gNetMsgQueues (0x30 to 0x5F) */
    u8 unk31;
    s8 msgCountA;               /* 0x032: the messages queued in the first list this frame (gNetMsgQueues.countA) */
    s8 msgCountB;               /* 0x033: and in the second list (countB) */
    u8 unk34[4];
    u8 unk38[6];
    s8 unk3E[2];
    u8 msgIdA[8];               /* 0x040: the first list's message numbers (idA), drawn by draw_net_screens */
    u8 msgKindA[8];             /* 0x048: and their kinds (kindA): 0 help page, 1 menu lines, 2 text, 3 short help */
    u8 msgIdB[8];               /* 0x050: the second list's (idB) */
    u8 msgKindB[8];             /* 0x058: (kindB) */
    s16 unk60;                  /* 0x060: the first menu's cursor row y, -0x8000 for none (disp_spr_sub) */
    s16 unk62;                  /* 0x062: the second menu's */
    char unk64[0x15];           /* 0x064: the name being edited in NetMenu_ChooseConnection (File 1), up to 20 bytes */
    s8 unk79;                   /* 0x079: the memory card port NetAutoLoad reads (File 1) */
    s16 unk7A;                  /* 0x07A: load_network_card_icon_asset's result */
    s8 dialogStep;              /* 0x07C: the save dialog's state: 0x64 when it opens, 0x6E when it closes */
    s8 nextStep;                /* 0x07D: the step after the dialog */
    s8 message;                 /* 0x07E: the message the dialog shows */
    u8 unk7F;
    s32 unk80;                  /* 0x080: the DNAS connection's last error (D_0023C244) once it failed */
    u8 unk84[4];
    char unk88[0x80];           /* 0x088: a name, D_005FCFC0 when empty (NetFront_ModeStart) */
    s32 screensStep;            /* 0x108: the step of run_net_screens (File 1) and CnfWork_Start (File 2) */
    u8 unk10C[4];
    s32 tex[7];                 /* 0x110: the pictures' textures (File 1 loads six from 0x114, File 2 seven) */
    u8 unk12C[0x150 - 0x12C];
    s32 tex2[2];                /* 0x150: the textures of the last two pictures */
#ifdef VERSION_F2
    s32 scrollBgOn;             /* 0x158: CnfWork_Draw draws the scrolling background while it is set */
#endif
    u8 unk158[4];               /* File 1 0x158, File 2 0x15C: ms_net_patch_set_init clears [1] and [2] */
#ifdef VERSION_F2
    u8 unk160;                  /* 0x160: 0x160 to 0x167 cleared by CnfWork_SetupCardJob */
    s8 cardStep;                /* 0x161: the step of the card job's checks (CnfWork_RunCardSteps) */
    u8 unk162;
    u8 unk163;
    s32 unk164;
    s32 unk168;                 /* 0x168: CnfWork_SetupCardJob's argument */
    s32 cardMsg;                /* 0x16C: the message the card job shows (Ncm_mssage_disp_req) */
    s32 unk170;                 /* 0x170: the settings file being written (an address in the shared work area) */
    s32 unk174;                 /* 0x174: the settings file being read (an address in the shared work area) */
    u8 *unk178;                 /* 0x178 */
    s32 unk17C;                 /* 0x17C: load_network_card_icon_asset's result */
    s32 unk180;                 /* 0x180 */
    s32 cardWait;               /* 0x184: frames to wait in the card job's steps 0x5A and 0x5B */
    s32 cardTime;               /* 0x188: ps2_v_counter when a card step last read a result */
    f32 scroll0;                /* 0x18C: the background's two offsets, below 512 */
    f32 scroll1;                /* 0x190 */
#endif
} NetCommonWork; /* File 1 0x15C, File 2 0x194 */

extern NetCommonWork net_common_w;
#ifdef VERSION_F2
extern NetCommonWork *gNetCnfWork;
#endif

#endif
