/* BOTH GAMES | game > not sorted yet > not_sorted_yet_3.c */
/* Not sorted yet. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "batch_gameplay_step.h"
#include "item.h"
#include "vu0.h"
#include "game.h"
#include "zonerec.h"
#include "job.h"
#include "relation.h"
#include "talkcond.h"
#include "savedtarget.h"
#include "options.h"
#include "enemy.h"
#include "map_state.h"

void PlayerFlag_Put(s32 id, s32 on, u8 player);
void Job_Clear(void *j);
u16 random_number(s32 n);

#ifndef VERSION_F2
ScenarioFlagQuad D_006D5E80[16] = {
    {{0, 0, 0, 1}}, {{0, 0, 1, 1}}, {{0, 1, 1, 1}}, {{0, 1, 1, 1}}, {{0, 0, 1, 0}}, {{0, 1, 0, 1}},
    {{1, 1, 0, 1}}, {{1, 0, 1, 0}}, {{0, 1, 0, 0}}, {{1, 0, 0, 1}}, {{1, 0, 1, 1}}, {{0, 1, 0, 1}},
    {{1, 0, 0, 0}}, {{0, 1, 1, 0}}, {{1, 1, 1, 0}}, {{1, 1, 1, 0}},
};

ScenarioFlagQuad D_006D5EC0[16] = {
    {{1, 0, 0, 0}}, {{0, 0, 0, 1}}, {{1, 0, 0, 0}}, {{0, 0, 0, 0}}, {{1, 1, 0, 0}}, {{0, 0, 1, 1}},
    {{1, 1, 0, 0}}, {{0, 1, 0, 1}}, {{1, 1, 1, 0}}, {{0, 1, 1, 1}}, {{1, 1, 1, 0}}, {{1, 0, 1, 0}},
    {{1, 1, 1, 1}}, {{1, 1, 1, 1}}, {{1, 1, 1, 1}}, {{1, 1, 1, 1}},
};
#endif

/* Picks one of 22 8-flag scenario presets (0x1F2..0x1F9), sets player flag 0x5E, and sets one of 0x20..0x23.
   File 1 only. */
void Job_RandomizeEightFlags(Job *j) {
    s32 *args = j->args;
    s16 pick;
    s16 pick4;

    pick = random_number(0) % 22;
    args[0] = 0x1F2;
    EvFlag_PutAsOurs(args[0], D_006D5E80[pick].b[0]);
    args[0] = 0x1F3;
    EvFlag_PutAsOurs(args[0], D_006D5E80[pick].b[1]);
    args[0] = 0x1F4;
    EvFlag_PutAsOurs(args[0], D_006D5E80[pick].b[2]);
    args[0] = 0x1F5;
    EvFlag_PutAsOurs(args[0], D_006D5E80[pick].b[3]);
    args[0] = 0x1F6;
    EvFlag_PutAsOurs(args[0], D_006D5EC0[pick].b[0]);
    args[0] = 0x1F7;
    EvFlag_PutAsOurs(args[0], D_006D5EC0[pick].b[1]);
    args[0] = 0x1F8;
    EvFlag_PutAsOurs(args[0], D_006D5EC0[pick].b[2]);
    args[0] = 0x1F9;
    EvFlag_PutAsOurs(args[0], D_006D5EC0[pick].b[3]);
    args[0] = 0x5E;
    PlayerFlag_Put(args[0], 1, j->player);
    pick4 = (random_number(0) >> 6) % 4;
    if (pick4 == 0) {
        PlayerFlag_Put(0x20, 1, j->player);
    }
    if (pick4 == 1) {
        PlayerFlag_Put(0x21, 1, j->player);
    }
    if (pick4 == 2) {
        PlayerFlag_Put(0x22, 1, j->player);
    }
    if (pick4 == 3) {
        PlayerFlag_Put(0x23, 1, j->player);
    }
    Job_Clear(j);
}
