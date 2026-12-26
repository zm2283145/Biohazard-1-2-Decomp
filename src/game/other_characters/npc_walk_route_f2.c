// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > other characters > npc_walk_route_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* How an NPC of File 2 walks on to the next room. */

#include "common.h"
#include "npc_walk_route_f2.h"

/* Walks an NPC to the end of its way and on through the door to the next room.
   File 2 only. */
void Npc_WalkRouteToNextRoom(Npc *n) {
    u8 more;
    u8 room;
    u8 link;
    s32 heading;
    DrawObjFull *p;
    f32 d;

    n->status |= 0x4000;
    n->moveFlags |= 5;
    n->unk31[1] = 0xFF;
    switch (n->scriptStep[0]) {
    case 0:
        *(Vec3 *)n->walkGoal = *(Vec3 *)n->pos;
        Char_FindPosePlace(n->f2_doorTarget, n, n->walkGoal, &heading, 0);
        n->walkHeading = heading;
        n->scriptStep[0]++;
        if (n->f2_doorTarget >= 0x10) {
            p = &gPlayers[n->unk1022 - 1];
            *(Vec3 *)n->walkGoal = *(Vec3 *)p->pos;
        }
    case 1:
        if (n->status & 0x8000000) {
            n->unk1022 = 0;
            Npc_QueueTransitionMessage(n, 1);
            Npc_SetAction(n, 2);
            break;
        }
        n->status &= ~0x8000000;
        if (n->f2_doorTarget < 0x10) {
            d = Char_GetDistance((Character *)n, n->walkGoal);
            p = &gPlayers[n->unk1022 - 1];
            if (!(20.0f <= d) || n->room != p->room) {
                if (n->way != 1) {
                    if (!(n->status & 0x8000000)) {
                        if (n->way != 1) {
                            n->act[0] = 0;
                            n->act[1] = 0;
                            n->act[2] = 0;
                            n->act[3] = 0;
                            n->wayStep[0] = 0;
                        }
                        n->way = 1;
                        n->visible = 1;
                    }
                    Npc_QueueTransitionMessage(n, 1);
                }
                func_34A530(160.0f, n->walkGoal, n->walkHeading);
                n->scriptStep[0]++;
                break;
            }
            if (!(n->status & 0x8000000)) {
                if (n->way != 1) {
                    n->act[0] = 0;
                    n->act[1] = 0;
                    n->act[2] = 0;
                    n->act[3] = 0;
                    n->wayStep[0] = 0;
                }
                n->way = 1;
                n->visible = 1;
            }
        } else {
            p = &gPlayers[n->unk1022 - 1];
            d = Char_GetDistance((Character *)n, n->walkGoal);
            if (!(20.0f <= d) || n->room != p->room) {
                n->scriptStep[0]++;
                if (n->way != 0) {
                    if (!(n->status & 0x8000000)) {
                        if (n->way != 0) {
                            n->act[0] = 0;
                            n->act[1] = 0;
                            n->act[2] = 0;
                            n->act[3] = 0;
                            n->wayStep[0] = 0;
                        }
                        n->way = 0;
                        n->visible = 1;
                    }
                    Npc_QueueTransitionMessage(n, 1);
                }
                break;
            }
            if (!(n->status & 0x8000000)) {
                if (n->way != 1) {
                    n->act[0] = 0;
                    n->act[1] = 0;
                    n->act[2] = 0;
                    n->act[3] = 0;
                    n->wayStep[0] = 0;
                }
                n->way = 1;
                n->visible = 1;
            }
        }
        break;
    case 2:
        d = Char_GetDistance((Character *)n, n->walkGoal);
        p = &gPlayers[n->unk1022 - 1];
        if (!(30.0f <= d) || n->room != p->room) {
            n->scriptStep[0] = 3;
            if (!(n->status & 0x8000000)) {
                if (n->way != 0) {
                    n->act[0] = 0;
                    n->act[1] = 0;
                    n->act[2] = 0;
                    n->act[3] = 0;
                    n->wayStep[0] = 0;
                }
                n->way = 0;
                n->visible = 1;
            }
            Npc_QueueTransitionMessage(n, 1);
        }
        break;
    case 3:
        if (is_session_submode_1_or_2() == 1 && !Room_ActorIsOurs(1, n->slot)) {
            break;
        }
        more = 0;
        if (read_zone_link_endpoint(n->f2_doorTarget, &more, &room, &link) == 1) {
            if (more != 0) {
                n->scriptStep[0] = 3;
                n->f2_doorTarget = link;
                n->room = room;
                queue_pair_actor_message(n->slot, room, 4);
                Npc_QueueTransitionMessage(n, 2);
            } else {
                Npc_QueueTransitionMessage(n, 1);
                Npc_SetAction(n, 2);
            }
            n->status &= ~0x4000;
            n->status &= ~0x8000000;
        } else if (n->room != gOptionsRoom[0]) {
            n->visible = 0;
        } else {
            n->visible = 1;
        }
        break;
    }
}
