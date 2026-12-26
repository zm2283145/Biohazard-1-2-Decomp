// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > other characters > npc_run_room_steps_f2.c */
#define UPSTREAM_F2_PORT 1
/* What File 2's NPCs do in a room. */

#include "common.h"
#include "npc_run_room_steps_f2.h"

/* Shows an NPC, and has it begin its action afresh when `n` is a new step.
   File 2 only. */
static inline void Npc_ShowInStep(ActorF2 *o, s32 n) {
    if (!(o->unkBB8 & 0x8000000)) {
        if (o->unkFD3 != n) {
            o->act[0] = 0;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            o->unkFD4 = 0;
        }
        o->unkFD3 = n;
        o->visible = 1;
    }
}

/* Runs the step an NPC is in: following, waiting, being shown when an event flag is set, or leaving.
   Runs when func_006F8380 calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Npc_RunRoomStep(ActorF2 *o) {
    NpcRecord *r = &D_003614F0[o->unkFD1];

    if (r->unk3 == 0) {
        switch (o->unk1168) {
        case 0:
            Npc_StepFollowPlayer(o);
            func_006F8750(o);
            break;
        case 1:
            func_006F89F0(o);
            func_006F8AF0(o);
            break;
        case 2:
            if (o->room == 0x3F) {
                Npc_ShowInStep(o, 0);
                if (gEventFlags[1] & 0x400) {
                    func_006F8730(o);
                    o->unk1168 = 10;
                    o->unk103E = 0;
                    Npc_SendActionToOthers(o, 1);
                } else {
                    func_006F93C0(o);
                }
            } else {
                func_006F8730(o);
                o->unk1168 = 0;
                Npc_SendActionToOthers(o, 1);
            }
            break;
        case 3:
            func_006F8C00(o);
            break;
        case 4:
            func_006F8C80(o);
            break;
        case 5:
            func_006F8D40(o);
            break;
        case 6:
            func_006F8DE0(o);
            break;
        case 10:
            Npc_WalkFixedRoute(o);
            break;
        case 11:
            func_006F91F0(o);
            break;
        case 12:
            func_006F92F0(o);
            break;
        }
    } else if (r->unk3 == 4) {
        switch (o->unk1168) {
        case 0:
            Npc_ShowInStep(o, 0);
            if (gEventFlags[1] & 0x800) {
                o->unk1168++;
            }
            break;
        case 1:
            Npc_ShowInStep(o, 3);
            o->unkFE8 = 1;
            o->unk1168++;
        case 2:
            if ((D_47C8E8[gGame.playerNo].v & 0x2000000) || o->unkFE8 == 0) {
                o->visible = 0;
                EvFlag_PutAsOurs(0x2C, 1);
                o->unk1168++;
            }
            break;
        case 3:
            break;
        }
    }
}
