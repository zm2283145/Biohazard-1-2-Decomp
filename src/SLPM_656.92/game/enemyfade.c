/* File 2 enemy fade and relocation. Steps 0 and 4 select the motion. The other steps share handlers. */

#include "common.h"
#include "thing.h"

extern u8 D_0071A075[];
extern void (*jtbl_00726C20[])(Thing *);
extern void (*jtbl_00726C40[])(Thing *);

void func_006050D0(Thing *t);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void func_00679370(Thing *t, s32 motion, s8 mode);

void func_0067E090(Thing *t) {
    t->unk54A = 4;
    t->unkC94 |= 0x201;
    t->unk32 = 0xFF;
    t->unkC94 |= 8;
    D_0071A075[t->set * 0x60] &= 0xF7;
    jtbl_00726C20[t->act[2]](t);
}

void func_0067E100(Thing *t) {
    t->act[2]++;
    t->unkE = 20;
    func_006050D0(t);
    if (t->act[3] != 0) {
        func_00678E60(t, 0x12, 0);
    } else {
        func_00679370(t, 0x12, 0);
    }
}

void func_0067E350(Thing *t) {
    t->unk54A = 4;
    t->unkC94 |= 0x201;
    t->unk32 = 0xFF;
    t->unkC94 |= 8;
    D_0071A075[t->set * 0x60] &= 0xF7;
    jtbl_00726C40[t->act[2]](t);
}

void func_0067E3C0(Thing *t) {
    t->act[2]++;
    t->unkE = 20;
    func_006050D0(t);
    if (t->act[3] != 0) {
        func_00678E60(t, 0x13, 0);
    } else {
        func_00679370(t, 0x13, 0);
    }
}
