/* BOTH GAMES | engine > drawing > ordering_table.c */
/* Ordering table. */
#include "common.h"

/* Chains count buckets in order, with no items in them; the last link is 0.
   Both games. */
// src: MH1 0x00194890
void plplInit(s32 count, u32 *buckets) {
    s32 i;

    for (i = 0; i < count - 1; i++) {
        buckets[i] = (u32)&buckets[i + 1];
    }
    buckets[i] = 0;
}

/* Links an item in right after a bucket, before the items already there.
   Both games. */
// src: MH1 0x00194990
void plplAdd(u32 *item, u32 *bucket) {
    u32 head = *bucket;

    *bucket = (u32)item | 1;
    *item = head;
}

/* Moves the cursor *list on to the next item, past the empty buckets, and returns it; 0 at the end of the chain.
   Both games. */
// src: MH1 0x001949B0
u32 plplNext(u32 *list) {
    u32 *item;
    u32 next;

    while (1) {
        item = (u32 *)*list;
        if (item == NULL) {
            return 0;
        }
        next = *item;
        if (next & 1) {
            return *list = next & ~1;
        }
        *list = next;
    }
}
