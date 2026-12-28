// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > type 58 > type_58_run_actions_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's enemy type 58 (a thing that can be broken): running the actions of being broken, by its variant. */

#include "common.h"
#include "type_58_run_actions_f2.h"

void func_006B5390();

void (*jtbl_0073F1B0[8])() = {
    func_006B5390, func_006B5390, (void (*)())0x6b5150, (void (*)())0x6b5150, func_006B5390, NULL, NULL, NULL,
};

void (*jtbl_0073F1D0[24])() = {
    func_006B5390, func_006B5390, (void (*)())0x6b5360, (void (*)())0x6b5360, func_006B5390, NULL, NULL, NULL,
    (void (*)())0x1e0000, (void (*)())0xffffff00, NULL, (void (*)())0x41f00000, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL,
};

/* Breaks: runs the function of its variant, and cannot be hit any more.

extern union {
    u8 _non_gp[16];
    struct { u8 _pad[0x20]; void (*v[1])(); } f_jtbl_0073F1B0;
    struct { u8 _pad[0x40]; void (*v[1])(); } f_jtbl_0073F1D0;
} D_0073F190;
#undef jtbl_0073F1B0
#define jtbl_0073F1B0 (D_0073F190.f_jtbl_0073F1B0.v)
#undef jtbl_0073F1D0
#define jtbl_0073F1D0 (D_0073F190.f_jtbl_0073F1D0.v)
   Runs as entry 2 of the table that Enemy_RunActionAndRestorePos reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy58_RunBreakAction(Thing *t) {
    ((ActorF2 *)t)->noHitTimer = 0xFF;
    jtbl_0073F1B0[((ActorF2 *)t)->unk4](t);
}

/* Is broken: runs the function of its variant, and cannot be hit.
   Runs as entry 3 of the table that Enemy_RunActionAndRestorePos reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy58_RunBrokenAction(Thing *t) {
    ((ActorF2 *)t)->noHitTimer = 0xFF;
    jtbl_0073F1D0[((ActorF2 *)t)->unk4](t);
}

/* Once: hides it and takes its health.
   Runs as entries 2 and 3 of the table that Enemy58_RunBrokenAction reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy58_HideOnceBroken(ActorF2 *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        t->hp = 0;
        break;
    }
}
