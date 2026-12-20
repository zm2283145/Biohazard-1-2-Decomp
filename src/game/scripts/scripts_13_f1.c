/* FILE 1 ONLY | game > scripts > scripts_13_f1.c */
/* Scripts. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "savedtarget.h"
#include "gamedecl.h"

extern DrawObjFull gPlayers[];
extern u32 D_0023BE14;

DrawObjFull *Char_Get(s32 kind, s32 id);
s32 get_actor_primary_or_fallback_related_identity_byte(void *t);
void EvFlag_PutAsOurs(s32 id, s32 on);
s32 Char_IsOutOfGame(DrawObjFull *o, s32 a);

/* The scene data (D_0048AC10) as the room reassignment reads it: which rooms hold which enemy sets, and the sets' event
   bits. */
typedef struct {
    u8 pad0[VER(0xBA0, 0xBA0)];
    u16 firstSet[0x80];     /* 0xBA0: per room, how many enemies of the first set type it has */
    u16 secondSet[0x80];    /* 0xCA0: and of the second */
    u16 setType[2];         /* 0xDA0: the two set types in use */
    u8 padDA4[0xFB0 - 0xDA4];
    u32 setBits[8];         /* 0xFB0: per set, its event bit */
} SceneSets;

/* An enemy set record (0x60 bytes) as the reassignment reads it. */
typedef struct {
    u8 pad0[2];
    u8 type;                /* 0x02 */
    u8 pad3;
    u8 flag;                /* 0x04: its event bit and id */
    u8 pad5[0x22 - 5];
    u8 room;                /* 0x22 */
    u8 pad23[0x2A - 0x23];
    u8 unk2A;               /* 0x2A */
    u8 pad2B[0x60 - 0x2B];
} SetRecord;

extern SceneSets D_0048AC10;
extern SetRecord gEnemySets[];
extern s8 D_0048C01E[];         /* how many set records there are */
void *memset(void *p, s32 c, u32 n);

/* script_op_set_flag_on_actor_pair_match: room script command, set flag on actor pair match.
   Script command: sets an event flag when a character matching the two given bytes is found; returns 0.
   File 1 only. */
s32 script_op_set_flag_on_actor_pair_match(s32 *args) {
    s32 flag = args[2];
    u8 a = args[0];
    u8 b = args[1];
    u32 i;
    DrawObjFull *c;

    for (i = 0; i < D_0023BE14; i++) {
        c = Char_Get(2, get_actor_primary_or_fallback_related_identity_byte(&gPlayers[i]));
        if (c != NULL && c->kind == a && c->unk4[0] == b) {
            EvFlag_PutAsOurs(flag, 1);
            break;
        }
    }
    return 0;
}

/* In scenario 0x1C, moves the type 0x1B enemy set named by the script op to the room a living player is in, unless two
   such sets already stand there, and marks the players that are out of game for that set to come back (flag 0x1000);
   always returns 0.
   File 1 only. */
#ifdef NON_MATCHING /* REG-ONLY, 124 words off, confidence high: asm read in full; 199 against 185 instructions, the original keeps the player and record pointers in saved registers and reads the player count as a signed byte; next: use pointer walks over the player pool and the set records */
s32 script_op_scenario1c_reassign_type1b_room_candidate(u8 *op) {
    s8 count[0x24];
    s16 i;
    s16 j;
    u8 room = 0;
    u8 id;

    if (gOptionsScenario[0] != 0x1C) {
        return 0;
    }
    for (i = 0; i < D_0023BE14; i++) {
        DrawObjFull *p = &gPlayers[i];

        if (p->active == 0 || Char_IsOutOfGame(p, 0) != 0) {
            continue;
        }
        if (D_0048AC10.setType[0] == 0x1B) {
            if (D_0048AC10.firstSet[p->room] != 0) {
                room = p->room;
                break;
            }
        } else if (D_0048AC10.setType[1] == 0x1B) {
            if (D_0048AC10.secondSet[p->room] != 0) {
                room = p->room;
                break;
            }
        }
    }
    if (room <= 0) {
        return 0;
    }
    id = op[0];
    memset(count, 0, sizeof(count));
    for (j = 0; j < (u8)D_0048C01E[0]; j++) {
        SetRecord *rec = &gEnemySets[j];

        if (rec->type == 0x1B && (D_0048AC10.setBits[rec->flag >> 5] & (1 << (rec->flag & 0x1F))) && rec->room < 0x24
            && id != rec->flag) {
            count[rec->room]++;
        }
    }
    if (count[room] >= 2) {
        return 0;
    }
    for (j = 0; j < (u8)D_0048C01E[0]; j++) {
        SetRecord *rec = &gEnemySets[j];

        if (rec->flag == id && rec->type == 0x1B) {
            rec->room = room;
            rec->unk2A = 5;
            break;
        }
    }
    for (i = 0; i < D_0023BE14; i++) {
        DrawObjFull *p = &gPlayers[i];

        if (p->active != 0 && Char_IsOutOfGame(p, 0) != 0 && p->character == id - 0x10) {
            p->status |= 0x1000;
            return 0;
        }
    }
    return 0;
}
#endif
