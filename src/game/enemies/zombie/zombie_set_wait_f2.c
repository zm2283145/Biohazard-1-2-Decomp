// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > zombie > zombie_set_wait_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* How long File 2's zombies wait. */

#include "common.h"
#include "zombie_set_wait_f2.h"

/* Sets how long the zombie stays in its step, by its action. One that lies hurt or stands up again keeps the wait it
   had.
   File 2 only. */
void Zombie_SetWait(WaitingZombie *t) {
    s16 old = t->timer;

    t->timer = 0;
    t->run = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
        case 0x19:
            t->timer = Enemy_RandomWaitFrames();
            break;
        case 1:
        case 0x1A:
            t->timer = (random_number(1) % 600 + 300) / gFrameStep;
            break;
        case 0xD:
            t->timer = (random_number(1) & 1) + 2;
            t->timer |= (s16)((random_number(1) & 7) << 8);
            break;
        case 6:
            t->run = 60 / gFrameStep;
            t->timer = random_number(1) % 4 * 30 + 60;
            break;
        case 0x1C:
            t->run = 180 / gFrameStep;
            t->timer = random_number(1) % 5 * 30 + 120;
            break;
        case 4:
            t->run = random_number(1) & 7;
            t->timer = (random_number(1) & 1) + 2;
            break;
        case 0xA:
            t->run = random_number(1) & 7;
            t->timer = random_number(1) % 4 * 30 + 90;
            break;
        case 0x18:
            t->timer = 30;
            break;
        case 0x1D:
            t->run = t->way;
            break;
        case 0x1F:
            t->run = 120 / gFrameStep;
            t->timer = ((random_number(1) & 3) * 60 + 60) / gFrameStep;
            break;
        case 0x24:
            t->timer = 120 / gFrameStep;
            break;
        }
        break;
    case 2:
        switch (t->act[1]) {
        case 0:
        case 1:
            t->run = (random_number(1) & 3) + 4;
            break;
        }
        break;
    case 3:
        break;
    case 4:
        if (t->kind == 6) {
            t->timer = Enemy_RollWaitByDifficulty(t, t->waits);
        } else if ((t->bits & 1) && t->hp < 0 && (t->act[1] == 0 || t->act[1] == 2)) {
            t->act[2] = (u32)t->act[1] >> 1;
            t->act[1] = 7;
        } else if ((t->act[1] < 4 && (t->act[1] & 1) == 0) || t->act[1] == 9) {
            if ((t->other[0] == 4 && t->other[1] == 0) || t->other[1] == 2 || t->other[1] == 9) {
                t->timer = old;
            } else if (t->hp > 0) {
                t->timer = Enemy_RollWaitByDifficulty(t, t->waits);
            } else {
                t->timer = -1;
            }
        }
        break;
    case 5:
        break;
    }
    Zombie_RandomiseChaseWait(t);
}
