/* BOTH GAMES | game > enemies > thanatos > thanatos_2.c */
/* Thanatos Tyrant (type 43). Its actions are listed at the top of thanatos_f1.c. */

#include "common.h"
#include "thing.h"

extern void *D_00707D70[];
extern void *D_0023B318[];
extern Vec4f **D_006F4D2C[];

void func_006C44D0(Thing *t);
void func_006C45B0(Thing *t);

/* NOT USED BY FILE 2: its own is in game/scripts/scripts_f2.c. */
/* Picks its next action anew and gives it back its usual shadow and collision sphere; one that another player's console
   runs waits instead. */
void func_006C4410(Thing *t) {
    t->unkD65 = 0;
    t->unkD68 = 0;
    t->unkC2E = 0;
    func_006C44D0(t);
    t->unk1A8 = D_00707D70[0];
    t->unk1D8 = D_0023B318[0];
    t->unkC70 = **D_006F4D2C[0];
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
    func_006C45B0(t);
}

/* Starts action 10: hidden, without a shadow and out of play. */
void func_006BF240(Thing *t) {
    t->act[0] = 10;
    t->act[1] = 0;
    t->act[2] = 1;
    t->act[3] = 0;
    t->visible = 0;
    t->shadow = 0;
    t->unk32 = 0xFF;
}
