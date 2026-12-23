/* FILE 1 ONLY | online > lobby > rooms and floors > character_choice_f1.c */
/* NETWK.BIN, File 1: the room's character choice: the cursor skips characters another member already plays. */
#include "common.h"
#include "netwk_ver.h"

/* A choice of the list: kind says how id is written (lookup_id_to_byte turns the one into the other). */
typedef struct {
    s8 kind;                        /* 0x0 */
    u8 unk1;
    u8 id;                          /* 0x2 */
    u8 unk3;
} NetPickChoice;

typedef struct {
    u8 unk0[0xC8];
    s16 id;                         /* 0xC8 */
    s16 kind;                       /* 0xCA */
} NetPickRecord;

/* One of the four players (0x3B0 bytes in US File 1, whose record starts at 0x24). */
typedef struct {
    s8 used;                        /* 0x000 */
    u8 unk1[US_F1(0x24, 0x1C) - 1];
    NetPickRecord record;           /* 0x01C */
    u8 unkE8[US_F1(0x3B0, 0x3A8) - US_F1(0x24, 0x1C) - sizeof(NetPickRecord)];
} NetPick;

typedef struct {
    u8 unk0[4];
    s16 cursor;                     /* 0x0004 */
    u8 unk6[0x1A - 6];
    NetPickChoice choice[(US_F1(0x2E34, 0x2C24) - 0x1A) / 4];
    u8 unk2C22[2];
    NetPick pick[4];                /* 0x2C24 (US File 1: 0x2E34) */
} NetPickList;

s32 input_pressed(s32 buttons);
s32 wrap_index_mod(u8 *o, s32 i);
s32 lookup_id_to_byte(s32 id);

/* Moves the cursor one step (left goes back, any other direction goes on), passing over the choices another
   player holds.
   File 1 only. */
void CharChoice_MoveCursor(NetPickList *list) {
    s32 i;
    s32 cur;
    s32 step;
    s32 taken;

    if (input_pressed(0x40004) != 0) {
        step = -1;
    } else {
        input_pressed(0x80008);
        step = 1;
    }
    cur = wrap_index_mod((u8 *)list, list->cursor);
    for (;;) {
        s8 *kind = &list->choice[cur].kind;
        u8 *id = &list->choice[cur].id;

        taken = 0;
        for (i = 0; i < 4; i++) {
            NetPickRecord *rec = &list->pick[i].record;

            if (list->pick[i].used == 0) {
                continue;
            }
            if (*kind == 0) {
                if (rec->kind != 0) {
                    if (*id != lookup_id_to_byte(rec->id)) {
                        continue;
                    }
                } else if (rec->id != *id) {
                    continue;
                }
            } else if (rec->kind == 0) {
                if (rec->id != lookup_id_to_byte(*id)) {
                    continue;
                }
            } else if (rec->id != *id) {
                s32 other = lookup_id_to_byte(rec->id);

                if (other != lookup_id_to_byte(*id)) {
                    continue;
                }
            }
            taken = 1;
        }
        if (!taken) {
            break;
        }
        cur += step;
        cur = wrap_index_mod((u8 *)list, cur);
    }
    list->cursor = cur;
}
