/* FILE 1 ONLY | game > enemies > caterpillar > caterpillar_4_f1.c */
/* The giant caterpillar (enemy type 10): going back to its idle behaviour. */

#include "common.h"
#include "thing.h"

extern void *D_0023A840[];
extern Vec4f **D_006F4CA8[];
void func_005A32B0(Thing *t);

/* Picks what to do next (func_005A32B0) and resets the pointers at 0x1A8 and 0x1D8 and the four floats from D_006F4CA8.
   */
void func_005A3200(Thing *t) {
    t->unkCE6 = 0;
    func_005A32B0(t);
    t->unk1A8 = NULL;
    t->unk1D8 = D_0023A840[0];
    t->unkC70 = **D_006F4CA8[0];
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
}
