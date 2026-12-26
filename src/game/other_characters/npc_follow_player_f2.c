// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > other characters > npc_follow_player_f2.c */
#define UPSTREAM_F2_PORT 1
/* How a computer-run character of File 2 follows its player. */

#include "common.h"
#include "npc_follow_player_f2.h"

/* Gives the character a way to go, from its first step, unless it is being moved by a script.
   File 2 only. */
static inline void set_way(Npc *n, s32 way) {
    if (!(((DrawObjFull *)n)->status & 0x08000000)) {
        if (n->way != way) {
            n->act[0] = 0;
            n->act[1] = 0;
            n->act[2] = 0;
            n->act[3] = 0;
            n->wayStep[0] = 0;
        }
        n->way = way;
        n->visible = 1;
    }
}

/* Follows its player: walks when more than 100 units away, stands when nearer, and gives up beyond 300.
   Runs when Npc_RunRoomStep calls it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
/* match: Npc_GetFollowedPlayer has no prototype here: the original takes its result as a full int. */
void Npc_StepFollowPlayer(Npc *n) {
    DrawObjFull *p;
    f32 d;
    s32 i;
    NpcRecord *record = &D_003614F0[n->slot];

    record->flags |= 1;
    n->moveFlags &= ~1;
    if (n->followWait != 0) {
        n->followWait--;
    }
    n->followDistance = 300.0f;
    if (Npc_GetFollowedPlayer(n) == 0) {
        return;
    }
    i = n->unk1022 - 1;
    p = &gPlayers[i];
    if (Npc_LetGoOfPlayerF2(n, i) == 0) {
        return;
    }
    if (func_006F9940(n, p) == 0) {
        return;
    }
    d = Char_GetDistance(n, p->pos);
    if (d > 300.0f) {
        Npc_StopFollowing(n);
        set_way(n, 0);
        n->scriptStep[3] = 0;
        n->followWait = 0;
        return;
    }
    if ((p->status & 0x02000000) && Npc_FollowThroughDoor(n) != 0) {
        return;
    }
    if (d > 100.0f) {
        set_way(n, 1);
        if (n->followWait == 0) {
            Npc_FindWayToPlayer(n, p);
        }
    } else {
        set_way(n, 0);
        n->scriptStep[3] = 0;
        n->followWait = 0;
    }
}

/* Starts a way to go, from its first step.
   File 2 only. */
static inline void start_way(Npc *n, s32 way) {
    if (n->way != way) {
        n->act[0] = 2;
        n->act[1] = 0;
        n->act[2] = 0;
        n->act[3] = 0;
        n->wayStep[0] = 0;
    }
    n->visible = 1;
    n->way = way;
}

/* An NPC goes to someone it is looking for, when they are near.

   In: a, the NPC. Out: nothing.
        step 0: take up the "looking" pose (state value 9). If the one it wants is within 300 units and not dead in
                the room's record, note their place and start walking to it (state value 0xC)
        step 1: when that move is over, tell the other players and go back to step 0
   Runs when func_006A0A90 calls it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Npc_WaitForCharacterWithin300(Npc *n) {
    DrawObjFull *p;

    switch (n->scriptStep[2]) {
    case 0:
        start_way(n, 9);
        n->findKind = 8;
        Npc_FindWantedTarget(n);
        p = (DrawObjFull *)n->found;
        if (p != NULL && 300.0f > Char_GetDistance(n, p->pos) && !(gEnemySetsDead[p->character].v & 1)) {
            *(Vec3 *)n->walkGoal = *(Vec3 *)p->pos;
            n->unk113C = 1;
            start_way(n, 0xC);
            n->scriptStep[2] = 1;
            n->scriptKind = 1;
        }
        break;
    case 1:
        if (n->scriptKind == 0) {
            Npc_SendActionToOthers(n, 1);
            n->scriptStep[2] = 0;
        }
        break;
    }
}
