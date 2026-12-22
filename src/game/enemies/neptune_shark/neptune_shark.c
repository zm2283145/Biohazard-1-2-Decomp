/* BOTH GAMES | game > enemies > neptune shark > neptune_shark.c */
/* Mutant shark Neptune (type 26): the step that waits for a player to come into its trigger box. The shark's other
   steps are
   in neptune_shark_actions_f1.c and neptune_shark_hit_f1.c. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "job.h"
#include "savedtarget.h"

s32 Neptune_FindPlayerInTriggerBox(Thing *t);
void Neptune_PickStartPosition(Thing *t);

extern Thing *D_0023BFAC;
u16 random_number(s32 n);

#ifdef NON_MATCHING /* REG-ONLY, 9 words off: the original keeps the second roll in a1, this puts it in a0. Two variables,
                       one variable, an inline helper and other compilers all gave a0. */
/* Puts the shark at its start position: x 450 with the target's z, facing a quarter turn; two times in three it moves z
   to 5700 plus 100 times a roll of 0 to 19.
   File 1 only. */
void Neptune_PickStartPosition(Thing *t) {
    u16 n;
    u16 m;

    t->pos[0] = 450.0f;
    t->pos[2] = D_0023BFAC->pos[2];
    t->rot[1] = 0x4000;
    n = random_number(1) % 3u;
    if (n == 0) {
        return;
    }
    m = random_number(1) % 20u;
    t->pos[2] = 5700 + 100.0f * m;
}
#endif

/* Action 1, step 0. Stays hidden until its wait is over and a player stands in the trigger box, then puts the shark
   at its start position and starts its attack (action 2).
   File 1 only. */
void Neptune_WaitForPlayerStep(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->tellOthers = 0x1C;
    case 0:
        t->act[2] = 1;
        t->visible = 0;
        t->moveFlags = 7;
        break;
    case 1:
        if (FIELD(t, s16, VER(0xCE4, 0xD00)) == 0 && Neptune_FindPlayerInTriggerBox(t) != 0) {
            Neptune_PickStartPosition(t);
            t->act[0] = 2;
            t->act[1] = 0;
            t->act[2] = 0xFF;
            t->act[3] = 0;
        }
        break;
    }
}
