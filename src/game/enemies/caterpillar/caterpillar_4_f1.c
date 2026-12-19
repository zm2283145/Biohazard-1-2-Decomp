/* FILE 1 ONLY | game > enemies > caterpillar > caterpillar_4_f1.c */
/* The giant caterpillar (enemy type 10): going back to its idle behaviour. */

#include "common.h"
#include "thing.h"

extern void *D_0023A840[];
extern Vec4f **D_006F4CA8[];
void Caterpillar_ChooseMoveStep(Thing *t);

/* Picks what to do next (Caterpillar_ChooseMoveStep) and resets two of its pointers and its four floats
   to their starting values.
   File 1 only. */
void Caterpillar_ChooseNext(Thing *t) {
    t->unkCE6 = 0;
    Caterpillar_ChooseMoveStep(t);
    t->shadowDef = NULL;
    t->hitShape = D_0023A840[0];
    t->unkC70 = **D_006F4CA8[0];
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
}
