// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > game flow > messages > message_characters.c */
/* The characters a message uses: finding a free player slot for one and keeping the two lists of characters that are
   already taken. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "task.h"
#include "game.h"
#include "object.h"
#include "message.h"
#include "gamedecl.h"

extern DrawObjFull *D_00360100[];       /* the players' pool */
extern s8 D_0023BE80;                   /* how many bytes D_0070E4F0 holds */
extern s8 D_0070E4F0[];
extern s8 D_0023BE84;                   /* how many bytes D_0070E510 holds */
extern s8 D_0070E510[];

/* Returns the first of the 8 pool players that is not active, and sets its kind to its number. Returns NULL when all
   are in use.
   Both games. */
DrawObjFull *Players_FindFreeSlot(void) {
    DrawObjFull *p = D_00360100[0];
    s32 i;

    if (p == NULL) {
        return NULL;
    }
    for (i = 0; i < 8; i++, p++) {
        if (p->active == 0) {
            p->kind = i;
            return p;
        }
    }
    return NULL;
}

/* Adds a character id to the list D_0070E4F0, without checking its size.
   Both games. */
void Msg_AddReservedCharacter(u8 v) {
    D_0070E4F0[D_0023BE80] = v;
    D_0023BE80++;
}

/* Returns 1 for 0xFF or an id that is in either of the two character lists.
   Both games. */
s32 Msg_IsCharacterReserved(s32 v) {
    s32 i;

    if (v == 0xFF) {
        return 1;
    }
    for (i = 0; i < D_0023BE84; i++) {
        if (D_0070E510[i] == v) {
            return 1;
        }
    }
    for (i = 0; i < D_0023BE80; i++) {
        if (D_0070E4F0[i] == v) {
            return 1;
        }
    }
    return 0;
}

/* Empties both character lists (filling them with 0x88), then copies n ids into the second.
   Both games. */
void Msg_SetCharacterLists(void *src, s8 n) {
    memset(D_0070E510, 0x88, 0x20);
    memset(D_0070E4F0, 0x88, 0x20);
    D_0023BE84 = 0;
    D_0023BE80 = 0;
    memcpy(D_0070E510, src, n);
    D_0023BE84 = n;
}

/* Returns bit 0 of byte 0x3E of the game state.
   Both games. */
s32 Msg_TestLocalAck(void) {
    return (gGame.unk3D[1] & 1) != 0;
}
