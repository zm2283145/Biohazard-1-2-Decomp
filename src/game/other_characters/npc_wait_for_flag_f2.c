// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > other characters > npc_wait_for_flag_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* How an NPC of File 2 waits for an event flag. */

#include "common.h"
#include "npc_wait_for_flag_f2.h"

Vec3 D_00740CC0 = {
    9213.0f,
    0.0f,
    3950.0f,
};

/* Starts a way to go, from its first step.
   File 2 only. */
static inline void set_way(NpcWalker *o, s32 way) {
    if (!(o->status & 0x08000000)) {
        if (o->way != way) {
            o->act[0] = 0;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            o->wayStep = 0;
        }
        o->way = way;
        o->visible = 1;
    }
}

/* Waits until the NPC's event flag is set, then walks to a spot, or does what its record says.
   File 2 only. */
void Npc_WaitForFlagThenWalk(NpcWalker *o) {
    Vec3 to = D_00740CC0;
    NpcRecordRow *row = (NpcRecordRow *)&gNpcRecords[o->row];

    switch (o->step) {
    case 0:
        set_way(o, 0);
        o->step++;
        o->unk1177 = 1;
        break;
    case 1:
        if (gWorldState.flagBanks[0][(o->index + 0x1A) >> 5] & (1 << ((o->index + 0x1A) & 0x1F))) {
            o->unk1177 = 0;
            if (o->npcId == 0x65) {
                o->step++;
            } else {
                o->step = 4;
                o->unkFF0 = row->unk54;
                o->unkFF2 = row->unk56;
                o->unkFF2 = 0;
                o->unk1167 = 1;
                o->unkFE8 = 1;
                o->way = 0xFF;
                set_way(o, 8);
            }
        }
        break;
    case 2:
        Npc_WalkTo(o, &to, 2);
        set_way(o, 1);
        if (Char_GetDistance((DrawObjFull *)o, &to.x) < 20.0f) {
            o->step++;
            set_way(o, 0);
        }
        break;
    case 3:
        set_way(o, 0);
        o->unk1177 = 1;
        break;
    case 4:
        if (o->unkFE8 == 0) {
            o->step = 3;
        }
        break;
    }
}
