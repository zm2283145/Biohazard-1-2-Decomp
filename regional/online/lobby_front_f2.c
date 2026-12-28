/* US AND PAL FILE 2 ONLY | online > the lobby screens' additions */
/* NETWK.BIN of the US and PAL releases of File 2: functions of the lobby screens that the Japanese game does not
 * have. The functions here are verified by tools/region_only.py against the addresses in config/regional/. */
#include "common.h"

/* The part of the front work (gNetFront) that asks the server for a list again at intervals. */
typedef struct FrontRefresh {
    u8 unk0[0x1464];
    s16 period[2];      /* 0x1464: frames between two requests, by kind */
    s16 timer;          /* 0x1468 */
    s8 due;             /* 0x146A: the timer ran out; ListRefresh_Take clears it */
    s8 on;              /* 0x146B */
    s32 kind;           /* 0x146C */
} FrontRefresh;

/* The PAL disc shortens the wait when the game runs at 50 frames a second. */
#ifdef VERSION_F2_PAL
extern u8 gPalVideoMode;        /* 1: 50 Hz */
extern const f32 gListRefreshScale50;   /* 0.84, in the module's constants */
#define LIST_REFRESH_FOR_50HZ(w) \
    if (gPalVideoMode == 1) { \
        (w)->timer = gListRefreshScale50 * (w)->timer; \
    }
#else
#define LIST_REFRESH_FOR_50HZ(w)
#endif

extern u8 D_006D8DB0[];         /* the front work (gNetFront) */
extern u8 *gScreenWorkMem;
void *memset(void *, int, unsigned int);

typedef struct FrontTexts {
    u8 unk0[0x8F0];
    u8 *text[3];        /* 0x8F0: the three long texts, in the screen work memory */
} FrontTexts;

void UsFront_5B5310(void);
void UsFront_5B54C0(void);

/* Counts the refresh timer down by a frame; when it runs out, marks a refresh as due and starts it again. */
void ListRefresh_Tick(FrontRefresh *w) {
    if (w->on != 0) {
        w->timer--;
        if (w->timer < 0) {
            w->timer = w->period[w->kind];
            LIST_REFRESH_FOR_50HZ(w);
            w->due = 1;
        }
    }
}

/* Starts the refresh timer with the period of a kind. */
void ListRefresh_Start(FrontRefresh *w, s32 kind) {
    w->timer = w->period[kind];
    LIST_REFRESH_FOR_50HZ(w);
    w->kind = kind;
    w->due = 0;
    w->on = 1;
}

/* Stops the refresh timer. */
void ListRefresh_Stop(FrontRefresh *w) {
    w->on = 0;
}

/* When a refresh is due, sends the request: the first one for which 0, the second one otherwise. */
void ListRefresh_Take(FrontRefresh *w, s32 which) {
    if (w->due != 0) {
        w->due = 0;
        if (which == 0) {
            UsFront_5B5310();
        } else {
            UsFront_5B54C0();
        }
    }
}

/* Clears the 0x8000 bytes at the start of the screen work memory and points the front work's three text pointers
   into it, 0x177C bytes apart and each on a 64-byte boundary. The US and PAL discs keep the server's long texts
   there; the Japanese disc holds them inside the front work. */
void FrontTexts_Setup(void) {
    u8 *p;
    s32 i;

    memset(gScreenWorkMem, 0, 0x8000);
    p = gScreenWorkMem;
    for (i = 0; i < 3; i++) {
        ((FrontTexts *)D_006D8DB0)->text[i] = p;
        p = (u8 *)((u32)(p + 0x177C) + 0x3F & ~0x3F);
    }
}
