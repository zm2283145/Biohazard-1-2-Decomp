/* BOTH GAMES | online > lobby > rooms and floors > arealist.c */
/* NETWK.BIN: the room search screen's area list: the cursor of each list and the range it may move in. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_arealist.h"

extern u8 D_005FFFD8[], D_005FFFDA[], D_005FFFDB[], D_005FFFDC[];

s32 input_pressed(s32);
void request_bank12_sound_by_event(s32);

#ifdef NON_MATCHING   /* the temporaries take other registers */
/* Sets each list's range from its length, then lets the chosen place of each list narrow the range and place of the
   lists it links to.
   Both games. */
void RoomSearch_UpdateRanges(void) {
    s32 i;
    s32 j;
    s32 k;
    u8 last;
    u8 cnt;
    u8 lo;
    u8 hi;
    NetAreaList *a;
    NetAreaList *b;
    NetAreaLink *l;
    u8 *p;

    for (i = 0; i < 32; i++) {
        a = &gNetAreaList[i];
        a->lo = 0;
        last = a->count - 1;
        if ((s8)last < 0) {
            last = 0;
        }
        a->hi = last;
    }
    for (j = 0; j < D_005FFF94[0]; j++) {
        a = &gNetAreaList[j];
        cnt = a->linkCount[a->cur];
        if (cnt != 0) {
            l = a->link[a->cur];
            for (k = 0; k < cnt; k++) {
                lo = l[k].lo;
                hi = l[k].hi;
                b = &gNetAreaList[l[k].row];
                b->lo = lo;
                b->hi = hi;
                p = &b->cur;
                if (*p < lo) {
                    *p = lo;
                } else if (hi < *p) {
                    *p = hi;
                }
            }
        }
    }
}

#endif

void RoomSearch_UpdateRanges(void);

#ifdef NON_MATCHING   /* 15 words: n and the offset take other registers, so the four addresses do too */
/* Moves the cursor of list n one place left or right, keeping it between its range's ends.
   Both games. */
void RoomSearch_StepChoice(u8 n) {
    s32 k;
    u8 c;
    u8 lov;
    u8 hiv;
    u8 *cur;

    k = n * 0x14A8;
    lov = D_005FFFDB[k];
    hiv = D_005FFFDC[k];
    cur = &D_005FFFDA[k];
    c = *cur;

    if (D_005FFFD8[k] != 0) {
        if (input_pressed(0x40004) != 0) {
            c--;
            if ((s8)c < (s32)lov) {
                c = hiv;
            }
            request_bank12_sound_by_event(0);
        } else if (input_pressed(0x80008) != 0) {
            c++;
            if ((s8)c > hiv) {
                c = lov;
            }
            request_bank12_sound_by_event(0);
        }
    }
    *cur = c;
    RoomSearch_UpdateRanges();
}
#endif
