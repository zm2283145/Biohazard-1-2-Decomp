/* FILE 2 ONLY | menus > inventory map and files > position_record_store_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* How File 2 keeps the marks of the map. */

#include "common.h"
#include "position_record_store_f2.h"

/* Keeps a mark of the map: in the place of the one with its number, in a free one, or as the last after the oldest has
   gone.
   File 2 only. */
void store_position_record(PosPoolEntry *rec) {
    PosPoolEntry *e;
    s32 i;
    PosPoolEntry *src;
    s32 n;

    if (rec->type == 5) {
        rec->type = 4;
    }
    for (i = 0, e = gPositionRecords; i < 64; i++, e++) {
        if (e->type & 0x80) {
            if (e->id == rec->id) {
                if ((e->type & 0x7F) != 4) {
                    return;
                }
                deactivate_first_position_record(e->id);
                break;
            }
        } else if (rec->id == 0) {
            break;
        } else {
            break;
        }
    }
    if (i >= 0x40) {
        e = gPositionRecords;
        src = &gPositionRecords[1];
        for (n = 0; n < 63; n++) {
            *e = *src;
            src++;
            e++;
        }
    }
    *e = *rec;
    e->type = (e->type & 0x7F) | 0x80;
}
