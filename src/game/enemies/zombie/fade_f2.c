/* FILE 2 ONLY | game > enemies > zombie > fade_f2.c */
/* File 2 enemy fade and relocation. Steps 0 and 4 select the motion. The other steps share handlers. */

#include "common.h"
#include "enemy.h"

extern u8 D_0071A075[];
extern void (*jtbl_00726C20[])(Enemy *);
extern void (*jtbl_00726C40[])(Enemy *);

void func_006050D0(Enemy *t);
void func_00678E60(Enemy *t, s32 motion, s8 mode);
void func_00679370(Enemy *t, s32 motion, s8 mode);

void func_0067E090(Enemy *t) {
    t->unk54A = 4;
    t->unkC94 |= 0x201;
    t->noHitTimer = 0xFF;
    t->unkC94 |= 8;
    D_0071A075[t->set * 0x60] &= 0xF7;
    jtbl_00726C20[t->act[2]](t);
}

void func_0067E100(Enemy *t) {
    t->act[2]++;
    t->timer1 = 20;
    func_006050D0(t);
    if (t->act[3] != 0) {
        func_00678E60(t, 0x12, 0);
    } else {
        func_00679370(t, 0x12, 0);
    }
}

void func_0067E350(Enemy *t) {
    t->unk54A = 4;
    t->unkC94 |= 0x201;
    t->noHitTimer = 0xFF;
    t->unkC94 |= 8;
    D_0071A075[t->set * 0x60] &= 0xF7;
    jtbl_00726C40[t->act[2]](t);
}

void func_0067E3C0(Enemy *t) {
    t->act[2]++;
    t->timer1 = 20;
    func_006050D0(t);
    if (t->act[3] != 0) {
        func_00678E60(t, 0x13, 0);
    } else {
        func_00679370(t, 0x13, 0);
    }
}
