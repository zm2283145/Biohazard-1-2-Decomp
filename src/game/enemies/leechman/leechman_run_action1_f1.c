/* FILE 1 ONLY | game > enemies > leechman > leechman_run_action1_f1.c */
/* Leechman (type 27).
 *
 * Its actions are in D_006D6F20: 1 moving (steps in D_006D6F40), 2 attacking, 3 hurt, 4 down or dead, 5 in another room
 * or hidden (steps in jtbl_006D6FB0). It can leave its room and come out again in another one, at one of the points
 * D_006FC040 has for it. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "enemy.h"
#include "game.h"
#include "leechman.h"
#include "object.h"
#include "options.h"
#include "vu0.h"

/* The leechman's own fields, which thing.h does not have yet. */
typedef struct {
    u8 thing[VER(0xCD8, 0xCD8)];
    u8 slots[0x10];          /* 0xCD8 */
    s8 unkCE8;               /* 0xCE8 */
    u8 padCE9[0xCFC - 0xCE9];
    s8 unkCFC;               /* 0xCFC */
    u8 padCFD[0xD2C - 0xCFD];
    s16 wait;                /* 0xD2C: frames before it leaves its room */
    s16 chaseTime;           /* 0xD2E: frames spent waiting or chasing in this room */
    u8 padD30[0xD32 - 0xD30];
    s8 unkD32;               /* 0xD32: the player it remembers (-1: none) */
    u8 unkD33;               /* 0xD33 */
} Leechman;

extern s8 D_0023BE14; /* how many players are in the game */
extern u8 gFrameStep; /* frames per game frame */
extern DrawObjFull gPlayers[]; /* the players */
extern void (*D_006D6F20[])(Thing *t); /* its actions */

s32 Char_IsOutOfGame(DrawObjFull *o, s32 a);
s32 get_first_room_owner(u16 room);
s32 Leechman_FindTargetOrItem(void *o);
s8 Leechman_GetRememberedPlayer(Thing *t);

typedef void (*EnemyStep)(Thing *t);

void Leechman_GlideStep();
void Leechman_IdleStep();
void Leechman_LeaveRoomStep();
void Leechman_ListenStep();
void Leechman_LungeStep();
void Leechman_TakeItemStep();
void Leechman_TurnInPlaceStep();
void Leechman_TurnWhileIdleStep();
void Leechman_WaitStep();
void Leechman_WalkAlongRouteStep();

/* Movement. */
EnemyStep D_006D6F40[16] = {
    Leechman_IdleStep,
    Leechman_ListenStep,
    (EnemyStep)Leechman_TurnWhileIdleStep,
    Leechman_WalkAlongRouteStep,
    Leechman_WaitStep,
    Leechman_ChaseTarget,
    Leechman_TurnInPlaceStep,
    Leechman_LungeStep,
    Leechman_ChaseItem,
    Leechman_ReachItem,
    Leechman_TakeItemStep,
    Leechman_WalkToPoint,
    (EnemyStep)Leechman_LeaveRoomStep,
    (EnemyStep)Leechman_UseDoorAction29,
    (EnemyStep)Leechman_StrikeDoor,
    Leechman_GlideStep,
};

/* Action 1. Updates target awareness, checks whether it should leave the room, and runs its movement step.
   File 1 only. */
void Leechman_RunAction1(Thing *t) {
    Leechman *leech = (Leechman *)t;

    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0x15);
    if (t->always != 0 && t->act[1] >= 0 && t->act[1] < 4) {
        leech->wait--;
    } else if (t->act[1] >= 4 && t->act[1] < 7) {
        DrawObjFull *target = t->target;
        u8 found = Leechman_FindTargetOrItem(t);

        if (t->always != 0 && gGame.playerNo == get_first_room_owner(t->room) && t->act[2] != 0 && target != NULL) {
            if ((target->status & 2) && (target->flags & 0x10000) && t->room != 0x20) {
                s32 i;
                s32 count = 0;

                /* match: Leechman_RunAction1 loads the 4-byte player count word with lw; line 213 reads s8. */
                for (i = 0; i < *(s32 *)&D_0023BE14; i++) {
                    DrawObjFull *p = &gPlayers[i];

                    if (Char_IsOutOfGame(p, 0) == 0 && p->isNpc != 0 && p != target && t->room == p->room) {
                        count++;
                    }
                }
                if (count > 0) {
                    Leechman_StartAction(t, 1, 11);
                    return;
                }
            } else {
                if (found == 0 && Leechman_GetRememberedPlayer(t) != 0) {
                    Leechman_StartAction(t, 1, 11);
                    return;
                }
                if (leech->chaseTime > 7200 / gFrameStep) {
                    Leechman_StartAction(t, 1, 11);
                    return;
                }
            }
        }
    }
    if (t->act[1] == 10) {
        t->unkC37 = 0;
    } else {
        t->unkC37 = 1;
    }
    if (t->act[2] == 0) {
        t->visible = 1;
    }
    D_006D6F40[t->act[1]](t);
}
