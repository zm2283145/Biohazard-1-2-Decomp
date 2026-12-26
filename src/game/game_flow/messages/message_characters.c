// cc: mwcps2-3.0b38-030307 -O3,s -str readonly
/* BOTH GAMES | game > game flow > messages > message_characters.c */
/* The characters a message uses: reserving player slots for the characters a message's set entries ask for, finding a
   free player slot and keeping the two lists of characters that are already taken. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "task.h"
#include "game.h"
#include "object.h"
#define Msg_AddReservedCharacter Msg_AddReservedCharacter_ext
#define Msg_IsCharacterReserved Msg_IsCharacterReserved_ext
#define Msg_SetCharacterLists Msg_SetCharacterLists_ext
#include "message.h"
#include "message_cue.h"
#undef Msg_AddReservedCharacter
#undef Msg_IsCharacterReserved
#undef Msg_SetCharacterLists
#include "gamedecl.h"

extern DrawObjFull *D_00360100[];       /* the players' pool */
extern s8 D_0023BE80;                   /* how many bytes D_0070E4F0 holds */
extern s8 D_0070E4F0[];
extern s8 D_0023BE84;                   /* how many bytes D_0070E510 holds */
extern s8 D_0070E510[];
extern CastEntry *D_00360E80[16][8];

DrawObjFull *Players_FindFreeSlot(void);
void configure_scene_actor(DrawObjFull *actor, MsgSet *set, s32 flag);

/* Empties both character lists (filling them with 0x88), then copies n ids into the second.
   Both games. */
static void Msg_SetCharacterLists(void *src, s8 n) {
    memset(D_0070E510, 0x88, 0x20);
    memset(D_0070E4F0, 0x88, 0x20);
    D_0023BE84 = 0;
    D_0023BE80 = 0;
    memcpy(D_0070E510, src, n);
    D_0023BE84 = n;
}

/* Returns 1 for 0xFF or an id that is in either of the two character lists.
   Both games. */
static s32 Msg_IsCharacterReserved(s32 v) {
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

/* Adds a character id to the list D_0070E4F0, without checking its size.
   Both games. */
static void Msg_AddReservedCharacter(s8 v) {
    D_0070E4F0[D_0023BE80] = v;
    D_0023BE80++;
}

#define RESERVE_FREE_CHARACTER(e, i, placed, used)                        \
    for (k = 0; k < gMsgWork.n; k++) {                                    \
        if (Msg_IsCharacterReserved(gMsgWork.chr[k]) == 0) {              \
            actor = Players_FindFreeSlot();                               \
            actor->character = gMsgWork.chr[k];                           \
            Msg_AddReservedCharacter(*(s8 *)&actor->character);           \
            configure_scene_actor(actor, &gMsgWork.sets[i], e->flag ^ 1); \
            placed = 1;                                                   \
            used++;                                                       \
            break;                                                        \
        }                                                                 \
    }

/* When a message starts: reserves and sets up the characters its entries ask for (by id, or from the listed players)
   and records which ids are taken.
   Both games. */
void Msg_ReserveCharacters(void) {
    s8 ids[32];
    s32 i = 0;
    s32 k;
    s32 used = 0;
    s32 kinds = 0;
    s32 placed;
    s8 nIds;
    CastEntry *e;
    DrawObjFull *actor;

    for (; i < gMsgWork.unk16; i++) {
        e = D_00360E80[i][7];
        if (e->time != 0xFFFF) {
            switch (e->kind) {
            case 0:
                kinds |= 1;
                break;
            case 3:
                kinds |= 2;
                break;
            }
        }
    }
    if (kinds == 0) {
        return;
    }
    placed = 1;
    for (i = 0; i < gMsgWork.unk16; i++) {
        e = D_00360E80[i][7];
        if (e->time != 0xFFFF && e->kind == 3 && e->param == 0) {
            placed = 0;
        }
    }
    nIds = 0;
    for (i = 0; i < gMsgWork.unk16; i++) {
        e = D_00360E80[i][7];
        if (e->time != 0xFFFF && e->kind == 0) {
            ids[nIds] = e->param;
            nIds++;
        }
    }
    Msg_SetCharacterLists(ids, nIds);
    for (i = 0; i < gMsgWork.unk16; i++) {
        e = D_00360E80[i][7];
        if (e->time == 0xFFFF) {
            continue;
        }
        switch (e->kind) {
        case 0:
            actor = Players_FindFreeSlot();
            actor->character = e->param;
            configure_scene_actor(actor, &gMsgWork.sets[i], e->flag ^ 1);
            Msg_AddReservedCharacter(*(s8 *)&actor->character);
            used++;
            break;
        case 3:
            if (e->param == 0) {
                if (gMsgWork.owner == 0) {
                    RESERVE_FREE_CHARACTER(e, i, placed, used)
                } else if (Msg_IsCharacterReserved(gMsgWork.chr[gMsgWork.owner - 1]) == 0) {
                    actor = Players_FindFreeSlot();
                    actor->character = gMsgWork.chr[gMsgWork.owner - 1];
                    Msg_AddReservedCharacter(*(s8 *)&actor->character);
                    configure_scene_actor(actor, &gMsgWork.sets[i], e->flag ^ 1);
                    placed = 1;
                    used++;
                } else {
                    RESERVE_FREE_CHARACTER(e, i, placed, used)
                }
            } else if (gMsgWork.n - (used + 1) >= 0 && placed != 0) {
                RESERVE_FREE_CHARACTER(e, i, placed, used)
            }
            break;
        }
    }
}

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

/* Returns bit 0 of byte 0x3E of the game state.
   Both games. */
s32 Msg_TestLocalAck(void) {
    return (gGame.unk3D[1] & 1) != 0;
}
