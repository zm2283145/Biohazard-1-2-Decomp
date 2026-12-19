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
