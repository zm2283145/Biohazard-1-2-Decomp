/* FILE 1 ONLY | game > enemies > thanatos > thanatos_5_f1.c */
/* Thanatos Tyrant (type 43). */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "thanatos.h"
#include "object.h"
#include "gamedecl.h"

extern void (*D_0023B288[2])(Thing *);
extern Thing *D_0023BFF4;
void func_006C4410(Thing *t);
void PlayerFlag_Put(s32 id, s32 on, u8 player);

/* A thing's zone timer. */
typedef struct {
    u8 pad0[0xD50];
    s16 timer; /* 0xD50 */
} ContactView;
extern u8 D_0023BF7C;

/* Copies the target's position into the actor and runs the handler for its substate; calls the exit step when it
   has no target. */
void func_006C1530(Thing *t) {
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

/* Counts up how long the two sides have stood in different zones of the room (scenarios 0x50 and 0x56 only) and
   clamps the count to three seconds. */
void func_006C4DB0(Thing *t, u8 slot) {
    ContactView *v = (ContactView *)t;
    s8 mine;
    s8 theirs;
    s32 limit;

    if (t->scenario != 0x50 && t->scenario != 0x56) {
        v->timer = 0;
        return;
    }
    if (t->unkBF8[0][slot] < 0xFA) {
        v->timer = 0;
        return;
    }
    mine = Thanatos_GetRoomFloorBand(t->scenario, t->pos);
    theirs = Thanatos_GetRoomFloorBand(D_0023BFF4->scenario, D_0023BFF4->pos);
    if (mine == theirs) {
        v->timer = 0;
        return;
    }
    if (t->scenario == 0x50 && ((mine == 1 && theirs == 2) || (mine == 2 && theirs == 1))) {
        v->timer = 0;
        return;
    }
    limit = 0x12C / D_0023BF7C;
    if (++v->timer >= limit) {
        v->timer = limit;
    }
}
