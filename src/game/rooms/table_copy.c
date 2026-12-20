/* BOTH GAMES | game > rooms > table_copy.c */
/* Two tables of eight-byte entries followed by one of four-byte entries. */

#include "common.h"
#include "sce.h"

typedef struct {
    s32 n0;
    s32 n1;
    s32 n2;
    u8 data[1];         /* 0x0C */
} RoomBlk;

typedef struct {
    u8 unk0[8];
    u8 *t0;             /* 0x08 */
    u8 *t1;             /* 0x0C */
    u8 *t2;             /* 0x10 */
} RoomBlkRef;

/* Copies the room block as one piece, then points at the three tables in the copy.
   Both games. */
void RoomData_CopyThreeTables(RoomBlk *src, void *output, u8 *dst) {
    s32 n0 = src->n0;
    s32 n1 = src->n1;
    s32 n2 = src->n2;
    RoomBlkRef *out = output;
    s32 size = n0 * sizeof(u64);

    size += n1 * sizeof(u64);
    size += n2 * sizeof(u32);

    memcpy(dst, src->data, size);
    out->t0 = dst;
    out->t1 = out->t0 + n0 * 8;
    out->t2 = out->t1 + n1 * 8;
}
