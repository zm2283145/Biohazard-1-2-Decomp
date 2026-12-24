/* BOTH GAMES | online > lobby > rooms and floors > arealist.c */
/* NETWK.BIN: the room search screen's area list: the cursor of each list and the range it may move in. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_arealist.h"
#include "keyboard_functions.h"
#include "arealist_decls.h"

/* Sets each list's range from its length, then lets the chosen place of each list narrow the range and place of the
   lists it links to.
   File 1 JP/US + File 2 only. */
void RoomSearch_UpdateRanges(void) {
    s32 i;
    s32 k;
    u8 last;
    u8 lo;
    u8 hi;
    NetAreaList *a;
    u8 cur;
    u8 row;
    u8 count;

    for (i = 0; i < 32; i++) {
        a = &gNetAreaList[i];
        a->lo = 0;
        last = a->count - 1;
        if ((s8)last < 0) {
            last = 0;
        }
        a->hi = last;
    }
    for (i = 0; i < D_005FFF94[0]; i++) {
        a = &gNetAreaList[i];
        cur = a->cur;
        if ((count = a->linkCount[cur]) != 0) {
            for (k = 0; k < count; k++) {
                lo = a->link[cur][k].lo;
                hi = a->link[cur][k].hi;
                row = a->link[cur][k].row;
                /* match: the linked list is reached through the table each time; through a pointer to it the
                   count, the link row and the cursor's address take each other's registers */
                gNetAreaList[row].lo = lo;
                gNetAreaList[row].hi = hi;
                if (gNetAreaList[row].cur < lo) {
                    gNetAreaList[row].cur = lo;
                } else if (hi < gNetAreaList[row].cur) {
                    gNetAreaList[row].cur = hi;
                }
            }
        }
    }
}

#ifdef NON_MATCHING   /* 15 words: n and the offset take other registers, so the four addresses do too. The original
   masks n in a0 itself. Also tried: gNetAreaList[n] members (15), k assigned twice, every declaration order and
   statement order (15 at best). 2026-12-23: 536 more forms (the list's members or a pointer to it, the cursor as a
   pointer or not, the enabled flag as a local, seven parameter forms, level 4): 15 every time. */
/* Moves the cursor of list n one place left or right, keeping it between its range's ends.
   File 1 JP/US + File 2 only. */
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
