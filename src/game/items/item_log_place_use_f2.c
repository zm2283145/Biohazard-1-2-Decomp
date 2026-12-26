// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > items > item_log_place_use_f2.c */
#define UPSTREAM_F2_PORT 1
/* What File 2 notes when an item is used at a certain place. */

#include "common.h"
#include "enums/character.h"
#include "item_log_place_use_f2.h"

/* Notes in the log of events which item George or David used, when he is ours, at one of the places where that counts.
   Runs when Item_Combine calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Item_LogPlaceUse(s32 where, s16 item, s16 count, DrawObjFull *who) {
    if (is_locally_controlled_actor(who) != 0) {
        if (who->character == CHARACTER_GEORGE && (where == 15 || where == 16)) {
            switch (item) {
            case 0x136:
            case 0x13B:
                Log_EventRecordWithValues(0x13, count, 0);
                break;
            case 0x13A:
                Log_EventRecordWithValues(0x14, count, 0);
                break;
            case 0x137:
                Log_EventRecordWithValues(0x15, count, 0);
                break;
            case 0x13C:
            case 0x13D:
                Log_EventRecordWithValues(0x17, count, 0);
                break;
            }
        } else if (who->character == CHARACTER_DAVID && (where == 17 || where == 18 || where == 19)) {
            switch (item) {
            case 0x6A:
                Log_EventRecordWithValues(0x16, 0, 0);
                break;
            case 0x75:
                Log_EventRecordWithValues(0x18, 0, 0);
                break;
            case 0x71:
                Log_EventRecordWithValues(0x1A, 0, 0);
                break;
            case 0x1D:
                Log_EventRecordWithValues(0x1B, 0, 0);
                break;
            case 0x73:
                Log_EventRecordWithValues(0x1C, 0, 0);
                break;
            case 0:
            case 1:
                Log_EventRecordWithValues(0x1D, 0, 0);
                break;
            case 0xB:
                Log_EventRecordWithValues(0x1E, 0, 0);
                break;
            case 0xA0:
                Log_EventRecordWithValues(0x27, 0, 0);
                break;
            }
        } else if (where == 9 || where == 10) {
            switch (item) {
            case 0x72:
                Log_EventRecordWithValues(0x19, 0, 0);
                break;
            }
        }
    }
}
