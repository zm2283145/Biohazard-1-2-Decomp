/* FILE 2 ONLY | online > lobby > friends and mail > friend_timers_f2.c */
/* NETWK.BIN, File 2: the friends' status re-check: the timers, counting them down, and picking the next friend to ask
   about. */
#include "common.h"
#include "netwk_f2.h"
#include "netwk_widget.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "netwk_browser.h"
#include "capcom/lbnet_proto.h"
#include "netwk_f2_screens.h"
#include "netwk_f2_mail.h"

typedef struct { u8 unk0[NETF2_ID_LEN]; s8 on; u8 unk9; s16 frames; } F2Timer;
extern F2Timer f2_D_006AE420[50];
void *memcpy(void *, const void *, unsigned int);
extern u8 D_006AE410[];
extern u8 tmp_friend_data[];
s32 count_nonempty_names(u8 *, s32);
s32 strncmp(const char *, const char *, u32);
extern s16 D_006AE418[];
extern s8 f2_D_0062E23F[];
extern u8 D_006AE400[];

/* Starts a re-check timer for each friend: the status of a friend is asked again when the timer runs out.
   File 2 only. */
void FriendTimers_Fill(void) {
    s32 i, n;

    memset(f2_D_006AE420, 0, sizeof(f2_D_006AE420));
    memset(D_006AE410, 0, NETF2_ID_LEN + 4);
    n = count_nonempty_names(tmp_friend_data, 0x32);
    for (i = 0; i < n; i++) {
        f2_D_006AE420[i].on = 1;
#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)
        memcpy(&f2_D_006AE420[i], ((NetF2Friend *)tmp_friend_data)[i].name, 0x10);     /* by name on the US and PAL discs */
#else
        memcpy(&f2_D_006AE420[i], ((NetF2Friend *)tmp_friend_data)[i].id, 8);
#endif
    }
}

/* The first of 50 entries of 12 bytes named name (8 bytes), or -1.
   File 2 only. */
s32 FriendTimers_Find(char (*entry)[NETF2_ID_LEN + 4], char *name) {
    s32 i;

    for (i = 0; i < 50; i++) {
        if (entry[i][0] != 0 && strncmp(entry[i], name, NETF2_ID_LEN) == 0) {
            return i;
        }
    }
    return -1;
}

/* Counts the friends' status re-check timers down.
   File 2 only. */
void FriendTimers_CountDown(void) {
    s32 i;

    for (i = 0; i < 50; i++) {
        if (f2_D_006AE420[i].on != 0 && f2_D_006AE420[i].frames > 0) {
            f2_D_006AE420[i].frames--;
        }
    }
}

/* Marks the next friend whose timer ran out as the one whose status is asked.
   File 2 only. */
void FriendCheck_SetNext(void *id, s32 slot) {
    memcpy(D_006AE410, id, NETF2_ID_LEN);
    D_006AE418[0] = (s16) ((s8) (slot));
    f2_D_0062E23F[0] = 1;
}

/* Puts the friend status check back to its first step.
   File 2 only. */
void FriendCheck_Reset(void) {
    memset(D_006AE400, 0, 0xC);
}
