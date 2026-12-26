/* BOTH GAMES | game > enemies > thanatos > thanatos_count_apart_frames.c */
/* Thanatos Tyrant (type 43). */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "thanatos_apart.h"

extern void (*D_0023B288[2])(Thing *);
extern Thing *D_0023BFF4;
void func_006C4410(Thing *t);
void PlayerFlag_Put(s32 id, s32 on, u8 player);

/* A thing's zone timer. */
typedef struct {
    u8 pad0[VER(0xD50, 0xD68)];
    s16 timer; /* 0xD50 / 0xD68 */
} ContactView;
extern u8 gFrameStep;
s8 Thanatos_GetRoomFloorBand(u16 scenario, f32 *pos);

#ifdef VERSION_F1
/* Copies the target's position into the actor and runs the handler for its substate; calls the exit step when it
   has no target.
   File 1 only. */
void Thanatos_Chase(Thing *t) {
    if ((D_0023BFF4 = t->target) == NULL) {
        func_006C4410(t);
        return;
    }
    if (t->unkD68 == 0) {
        *(Vec3 *)t->unkC44 = *(Vec3 *)D_0023BFF4->pos;
    }
    D_0023B288[t->act[1]](t);
    PlayerFlag_Put(0x50, 1, 0);
}
#endif

/* Counts up how long the two sides have stood in different zones of the room (scenarios 0x50 and 0x56 only) and
   clamps the count to three seconds. File 2 also counts in scenario 4, laid out as 0x50.
   Both games. */
void Thanatos_CountTargetApartFrames(Thing *t, u8 slot) {
    ContactView *v = (ContactView *)t;
    s8 mine;
    s8 theirs;
    s32 limit;

    if (t->scenario != 0x50 && t->scenario != 0x56 && VER(1, t->scenario != 4)) {
        v->timer = 0;
        return;
    }
    if (t->interest[0][slot] < 0xFA) {
        v->timer = 0;
        return;
    }
    mine = Thanatos_GetRoomFloorBand(t->scenario, t->pos);
    theirs = Thanatos_GetRoomFloorBand(D_0023BFF4->scenario, D_0023BFF4->pos);
    if (mine == theirs) {
        v->timer = 0;
        return;
    }
    if (VER_LABEL(t->scenario == 0x50, (t->scenario == 0x50 || t->scenario == 4)) &&
        ((mine == 1 && theirs == 2) || (mine == 2 && theirs == 1))) {
        v->timer = 0;
        return;
    }
    limit = 0x12C / gFrameStep;
    if (++v->timer >= limit) {
        v->timer = limit;
    }
}

#ifdef VERSION_F1
/* Checks whether Thanatos has stayed on another floor band from its target for three seconds in scenarios 0x50 or
   0x56, and if so picks the jump node and flags to cross over.
   File 1 only. */
s32 Thanatos_ShouldLeaveForTarget(Thing *t) {
    ThanatosApartJumpView *v = (ThanatosApartJumpView *)t;
    s8 band;
    s8 node;

    if (!(Enemy_IsRunByThisMachine(t) & 0xFF)) {
        return 0;
    }
    if (v->timer < 300 / gFrameStep) {
        return 0;
    }
    band = Thanatos_GetRoomFloorBand(t->scenario, t->pos);
    switch (t->scenario) {
    case 0x50:
        if (band == -1) {
            v->timer -= (s16)(60 / gFrameStep);
            return 0;
        }
        node = flGetHierarchySI(t->pos, band + 3);
        if (node == -1) {
            v->timer -= (s16)(60 / gFrameStep);
            return 0;
        }
        band += 3;
        if (band == 3) {
            if (Thanatos_GetRoomFloorBand(D_0023BFF4->scenario, D_0023BFF4->pos) == 1) {
                node = 0x16;
            }
        }
        t->nextNode = node;
        v->jumpNode = node;
        Nav_GetNodePos(&v->jumpGoal.x, t->nextNode);
        v->jumpFlags = D_00707C3C[t->nextNode];
        return 1;
    case 0x56:
        if (band == -1) {
            v->timer -= (s16)(60 / gFrameStep);
            return 0;
        }
        node = flGetHierarchySI(t->pos, band);
        if (node == -1) {
            v->timer -= (s16)(60 / gFrameStep);
            return 0;
        }
        t->nextNode = node;
        v->jumpNode = node;
        Nav_GetNodePos(&v->jumpGoal.x, t->nextNode);
        v->jumpFlags = D_0023B308[t->nextNode];
        return 1;
    default:
        return 0;
    }
}
#endif
