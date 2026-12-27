// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > other characters > npc_way_to_player_f2.c */
#define UPSTREAM_F2_PORT 1
/* How a computer-run character of File 2 finds its way to its player. */

#include "common.h"
#include "npc_way_to_player_f2.h"

/* Gives the character a way to go, from its first step, unless it is being moved by a script.
   File 2 only. */
static inline void set_way(DrawObjFull *n, s32 way) {
    if (!(n->status & 0x08000000)) {
        if (n->way != way) {
            n->act[0] = 0;
            n->act[1] = 0;
            n->act[2] = 0;
            n->act[3] = 0;
            n->wayStep = 0;
        }
        n->way = way;
        n->visible = 1;
    }
}

/* Walks straight to its player, or to a nav point when something is in the way, for 20 frames; stands when there is no
   way.
   Runs when Npc_StepFollowPlayer calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
/* match: Coll_IsBlockedOnGrid0 has no prototype here: the original takes its result as a full int. */
void Npc_FindWayToPlayer(DrawObjFull *o, DrawObjFull *p) {
    Npc *n = (Npc *)o;
    s32 which;

    switch (n->scriptStep[3]) {
    case 0:
        *(Vec3 *)n->walkGoal = *(Vec3 *)p->pos;
        if (Coll_IsBlockedOnGrid0(o->pos, n->walkGoal, 0x4FFFF, 0, &which) == 1 || (((ActorF2 *)o)->wallFlags & 1)) {
            n->scriptStep[3] = 1;
            Nav_GetNodePos(n->walkGoal, (s8)init_bone_tree_mode1(o->pos, -1, get_yaw_between_points(o->pos, p->pos)));
            if (Coll_IsBlockedOnGrid0(o->pos, n->walkGoal, 0x4FFFF, 0, &which) == 1) {
                Nav_GetNodePos(n->walkGoal, (s8)init_bone_tree_mode2(o->pos, -1));
                if (Coll_IsBlockedOnGrid0(o->pos, n->walkGoal, 0x4FFFF, 0, &which) == 1) {
                    n->scriptStep[3] = 0;
                    set_way(o, 0);
                    break;
                }
            }
            n->followWait = 20;
            if (!(o->status & 0x08000000)) {
                o->way = 0xFF;
                set_way(o, 1);
            }
        }
        break;
    case 1:
        if (Coll_IsBlockedOnGrid0(o->pos, n->walkGoal, 0x4FFFF, 0, &which) == 1 || (((ActorF2 *)o)->wallFlags & 1)) {
            n->scriptStep[3] = 0;
        }
        if (Char_GetDistance(o, n->walkGoal) < 20.0f) {
            n->scriptStep[3] = 0;
            n->followWait = 0;
        }
        break;
    }
}
