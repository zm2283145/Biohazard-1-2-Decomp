// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > player > player_14.c */
/* GAME.BIN: the game's object pools. Most are an array of objects, a table of pointers to them and
   three counters (in use, free, and a third) that start empty. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"

typedef struct {
    u8 unk0[3];
    u8 id;
    u8 unk4[CHR(0x1170) - CHR(4)];
} Obj1170;

#ifdef VERSION_F2
extern u8 gPlayers[CHR(0x8800)];
#else
extern u8 gPlayers[CHR(0x8700)];
#endif
extern Obj1170 gNpcPool[10];
extern Obj1170 *D_00386BA0[10];
extern s32 D_0023BE00;
extern s32 gNpcList;
extern s32 D_0023BDF8;
extern u8 D_003614F0[CHR(0x1E00)];
extern s32 D_003614C0[10];

/* Clears the table of the eight primary actors.
   Both games. */
void clear_all_eight_primary_actor_slots_8700_bytes_candidate(void) {
    memset(gPlayers, 0, sizeof(gPlayers));
}

/* NOT USED BY FILE 2: its own is in game/player/player_26_f2.c. */
/* Clears a pool of ten records and lists each one in its free table.
   File 1 only. */
void func_00651040(void) {
    u8 i;
    Obj1170 *p;

    memset(gNpcPool, 0, sizeof(gNpcPool));
    D_0023BE00 = 0;
    D_0023BDFC = 10;
    gNpcList = 0;
    for (i = 0; i < 10; i++) {
        p = &gNpcPool[i];
        D_00386BA0[i] = p;
        p->id = i;
    }
    memset(&D_0023BDF8, 0, 4);
}

/* Clears the 64 persistent descriptors of the auxiliary actors.
   Both games. */
void clear_sixty_four_auxiliary_actor_persistent_descriptors(void) {
    memset(D_003614F0, 0, sizeof(D_003614F0));
}

/* Clears one entry of a table, or the whole table when the index is 0xFF.
   Both games. */
void func_00651E10(u8 i) {
    if (i == 0xFF) {
        memset(D_003614C0, 0, sizeof(D_003614C0));
    } else {
        memset(&D_003614C0[i], 0, sizeof(D_003614C0[i]));
    }
}

/* Clears the registry of the room's entities and its pending message buffers.
   Both games. */
void clear_room_owned_entity_registry_and_pending_message_buffers(void) {
    memset(D_0070F8B0, 0, sizeof(D_0070F8B0));
}
