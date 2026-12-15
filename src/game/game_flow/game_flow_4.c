/* BOTH GAMES | game > game flow > game_flow_4.c */
/* GAME.BIN: what an NPC leaves in its record. */

#include "common.h"
#include "object.h"

/* An entry of D_003614F0 (0x78 bytes), the NPCs' records. */
typedef struct {
    u8 pad0;
    s8 room;
    u8 pad2[6];
    Vec3 pos;
    s16 yaw;
    u8 pad16[0x28 - 0x16];
    s32 phase;
    u8 pad2C[0x78 - 0x2C];
} SavedRec;

extern SavedRec D_003614F0[];

/* Saves the NPC's position, heading, room and the word at 0x1150 in its record. */
void save_actor_6d6de0_transform_and_sequence(Npc *n) {
    SavedRec *r = &D_003614F0[n->slot];

    r->pos = *(Vec3 *)n->unk38;
    r->yaw = n->unk92;
    r->room = n->unk1E2;
    r->phase = n->unk1150;
}
