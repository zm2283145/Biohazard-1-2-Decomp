// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > guide_and_count_jobs_f2.c */
#define UPSTREAM_F2_PORT 1
/* Jobs of File 2 that wait for something in the room or count what is left. */

#include "common.h"
#include "enums/item_id.h"
#include "guide_and_count_jobs_f2.h"

Vec3 D_0074E0D0[4] = {
    {1956.0f, 190.0f, 1200.0f},
    {2555.0f, 190.0f, 1191.0f},
    {3157.0f, 190.0f, 1194.0f},
    {3757.0f, 190.0f, 1197.0f},
};

u8 D_00750550[48] = {
    0, 0,    0x7B, 0, 0, 0, 0xC8, 0xC3, 0, 7,    0x7B, 0, 0, 0, 0xC8, 0xC3, 0,    9, 0x7B, 0, 0, 0, 0xC8, 0xC3,
    0, 0x10, 0x7B, 0, 0, 0, 0xC8, 0xC3, 0, 0x16, 0x7B, 0, 0, 0, 0xC8, 0xC3, 0xFF, 0, 0,    0, 0, 0, 0,    0,
};

u8 D_00750580[80] = {
    0, 0,    0x7B, 0,    0,    0,    0xC8, 0xC3, 0, 7,    0x7B, 0,    0, 0,    0xC8, 0xC3, 0, 0x0A, 0x7B, 0,
    0, 0,    0xC8, 0xC3, 0,    0x0D, 0x7B, 0,    0, 0,    0xC8, 0xC3, 0, 0x10, 0x5E, 0,    0, 0,    0x96, 0xC3,
    0, 0x13, 0x5E, 0,    0,    0,    0x96, 0xC3, 0, 0x16, 0x5E, 0,    0, 0,    0x96, 0xC3, 0, 0x19, 0x5E, 0,
    0, 0,    0x96, 0xC3, 0xFF, 0,    0,    0,    0, 0,    0,    0,    0, 0,    0,    0,    0, 0,    0,    0,
};

u8 D_007505D0[48] = {
    0, 6, 0x7B, 0, 0, 0, 0xC8, 0xC3, 0, 7,    0x7B, 0, 0, 0, 0xC8, 0xC3, 0,    8, 0x7B, 0, 0, 0, 0xC8, 0xC3,
    0, 9, 0x7B, 0, 0, 0, 0xC8, 0xC3, 0, 0x0D, 0x7B, 0, 0, 0, 0xC8, 0xC3, 0xFF, 0, 0,    0, 0, 0, 0,    0,
};

u8 D_00750600[32] = {
    0, 1, 0x5E, 0, 0, 0, 0x96, 0xC3, 0,    2, 0x5E, 0, 0, 0, 0x96, 0xC3,
    0, 3, 0x5E, 0, 0, 0, 0x96, 0xC3, 0xFF, 0, 0,    0, 0, 0, 0,    0,
};

u8 D_00750620[48] = {
    0, 0, 0x7B, 0, 0, 0, 0xC8, 0xC3, 0, 1, 0x7B, 0, 0, 0, 0xC8, 0xC3, 0,    2, 0x7B, 0, 0, 0, 0xC8, 0xC3,
    0, 3, 0x7B, 0, 0, 0, 0xC8, 0xC3, 0, 7, 0x5E, 0, 0, 0, 0x96, 0xC3, 0xFF, 0, 0,    0, 0, 0, 0,    0,
};

u8 D_00750650[64] = {
    0,    1,    0x5E, 0,    0,    0, 0x96, 0xC3, 0,    2,    0x5E, 0, 0,    0, 0x96, 0xC3, 0,    4,    0x7B, 0, 0,    0,
    0xC8, 0xC3, 0,    5,    0x7B, 0, 0,    0,    0xC8, 0xC3, 0,    6, 0x7B, 0, 0,    0,    0xC8, 0xC3, 0,    7, 0x7B, 0,
    0,    0,    0xC8, 0xC3, 0xFF, 0, 0,    0,    0,    0,    0,    0, 0,    0, 0,    0,    0,    0,    0,    0,
};

u8 D_00750690[160] = {
    0,    1,    0x5E, 0, 0, 0, 0xC8, 0xC3, 0, 2,    0x5E, 0, 0, 0, 0xC8, 0xC3, 0, 3,    0x5E, 0, 0, 0, 0xC8, 0xC3,
    0,    0x1B, 0x5E, 0, 0, 0, 0x96, 0xC3, 0, 6,    0x7B, 0, 0, 0, 0xC8, 0xC3, 0, 7,    0x7B, 0, 0, 0, 0xC8, 0xC3,
    0,    8,    0x7B, 0, 0, 0, 0xC8, 0xC3, 0, 9,    0x7B, 0, 0, 0, 0xC8, 0xC3, 2, 0x0D, 0x81, 1, 0, 0, 0x8C, 0x42,
    2,    0x0E, 0x81, 1, 0, 0, 0x8C, 0x42, 2, 0x0F, 0x81, 1, 0, 0, 0x8C, 0x42, 2, 0x10, 0x81, 1, 0, 0, 0x8C, 0x42,
    2,    0x11, 0x81, 1, 0, 0, 0x8C, 0x42, 2, 0x12, 0x81, 1, 0, 0, 0x8C, 0x42, 2, 0x13, 0x81, 1, 0, 0, 0x8C, 0x42,
    2,    0x14, 0x81, 1, 0, 0, 0x8C, 0x42, 2, 0x15, 0x81, 1, 0, 0, 0x8C, 0x42, 2, 0x16, 0x81, 1, 0, 0, 0x8C, 0x42,
    0xFF, 0,    0,    0, 0, 0, 0,    0,    0, 0,    0,    0, 0, 0, 0,    0,
};

u8 D_00750730[48] = {
    0, 0, 0x7B, 0, 0, 0, 0xC8, 0xC3, 0,    1, 0x7B, 0, 0, 0, 0xC8, 0xC3, 0, 2, 0x7B, 0, 0, 0, 0xC8, 0xC3,
    0, 3, 0x7B, 0, 0, 0, 0xC8, 0xC3, 0xFF, 0, 0,    0, 0, 0, 0,    0,    0, 0, 0,    0, 0, 0, 0,    0,
};

u8 D_00750760[112] = {
    0,    0x16, 0x7B, 0,    0,    0,    0xC8, 0xC3, 0,    0x17, 0x7B, 0,    0,    0, 0xC8, 0xC3, 0,    0x18, 0x7B,
    0,    0,    0,    0xC8, 0xC3, 0,    0x19, 0x7B, 0,    0,    0,    0xC8, 0xC3, 0, 0x1A, 0x7B, 0,    0,    0,
    0xC8, 0xC3, 0,    0x1B, 0x7B, 0,    0,    0,    0x2F, 0xC4, 0,    0x1C, 0x7B, 0, 0,    0,    0x2F, 0xC4, 0,
    0x1D, 0x7B, 0,    0,    0,    0x2F, 0xC4, 0xFF, 0,    0,    0,    0,    0,    0, 0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0, 0x0C, 0x42, 0x14, 0,    0,
    0,    0,    0,    0,    0,    0xFF, 0xFF, 0xFF, 0xFF, 0,    0,    0,    0,    0, 0,    0,    0,
};

ZonePickTable D_00750BF0 = {
    {
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0x83, 0x83},
        {1, 1, 1, 1, 1, 1, 0x86, 0x86},
        {0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80},
        {0, 0, 0, 0, 0, 0, 0x82, 0x82},
        {0, 0, 0, 0, 0, 0, 0x82, 0x82},
        {0, 0, 0, 0, 0, 0, 0x84, 0x84},
        {1, 1, 1, 1, 1, 1, 0x87, 0x87},
        {2, 2, 2, 2, 2, 2, 0x8A, 0x8A},
        {0, 0, 0, 0, 0, 0, 0x82, 0x82},
        {0, 0, 0, 0, 0, 0, 0x82, 0x82},
        {0, 0, 0, 0, 0, 0, 0x82, 0x82},
    },
};

ZonePickTable D_00750C50 = {
    {
        {0, 0, 0, 0, 0, 0, 0, 0},
        {2, 2, 2, 2, 2, 2, 2, 0x83},
        {5, 5, 5, 5, 5, 5, 5, 0x86},
        {0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80},
        {0, 0, 0, 0, 0, 0, 0, 0x82},
        {0, 0, 0, 0, 0, 0, 0, 0x82},
        {0, 0, 0, 0, 0, 0, 0, 0x84},
        {6, 6, 6, 6, 6, 6, 6, 0x87},
        {9, 9, 9, 9, 9, 9, 9, 0x8A},
        {1, 1, 1, 1, 1, 1, 1, 0x82},
        {0, 0, 0, 0, 0, 0, 0, 0x82},
        {1, 1, 1, 1, 1, 1, 1, 0x82},
    },
};

ZonePickTable D_00750CB0 = {
    {
        {0, 0, 0, 0, 2, 2, 2, 2},
        {0, 0, 0, 2, 2, 2, 4, 0x83},
        {1, 1, 1, 5, 5, 5, 7, 0x86},
        {0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80},
        {0, 0, 0, 1, 1, 1, 3, 0x82},
        {0, 0, 0, 1, 1, 1, 3, 0x82},
        {0, 0, 0, 3, 3, 3, 5, 0x84},
        {1, 1, 1, 6, 6, 6, 8, 0x87},
        {2, 2, 2, 9, 9, 9, 0x0B, 0x8A},
        {0, 0, 0, 1, 1, 1, 3, 0x82},
        {0, 0, 0, 1, 1, 1, 3, 0x82},
        {0, 0, 0, 1, 1, 1, 3, 0x82},
    },
};

ZonePickTable D_00750D10 = {
    {
        {0, 0, 0, 2, 2, 2, 2, 0x83},
        {0, 0, 2, 2, 4, 4, 4, 0x83},
        {1, 1, 5, 5, 7, 7, 7, 0x86},
        {0x80, 0x80, 1, 1, 2, 2, 3, 3},
        {0, 0, 1, 1, 3, 3, 3, 4},
        {0, 0, 1, 1, 3, 3, 3, 4},
        {0, 0, 3, 3, 5, 5, 5, 0x84},
        {1, 1, 6, 6, 8, 8, 8, 0x87},
        {2, 2, 9, 9, 0x0B, 0x0B, 0x0B, 0x8A},
        {0, 0, 1, 1, 3, 3, 3, 4},
        {0, 0, 1, 1, 3, 3, 3, 4},
        {0, 0, 1, 1, 3, 3, 3, 4},
    },
};

ZonePickRooms D_00750D70 = {
    {
        {4, 0, 1},
        {7, 1, 2},
        {8, 3, 1},
        {0x0C, 4, 1},
        {0x0D, 5, 1},
        {0x16, 6, 3},
        {0x17, 9, 1},
        {0x18, 0x0A, 1},
        {0x19, 0x0B, 1},
        {0, 0, 0},
    },
};

const ShortList D_00750FE0 = {
    {{0, -16384, {-1, 0x461B7800, 0x43B40000, 0x46423000}}, {-1, 0, {0, 0, 0, 0}}},
};

/* Whether event flag n is set.

extern union {
    u8 _non_gp[16];
    struct { u8 _pad[0x4]; PlayerCounter v[1]; } f_D_491234;
} D_0048BF00;
#undef D_491234
#define D_491234 (D_0048BF00.f_D_491234.v)
   File 2 only. */
static inline s32 EvFlag_IsSet(u32 n) {
    u32 word = gEventFlags[n >> 5];
    u32 bit = 1 << (n & 0x1F);

    return (word & bit) != 0;
}

/* Whether flag n of all the world's flags is set.
   File 2 only. */
static inline s32 IsWorldFlagUp(u32 n) {
    u32 bit = 1 << (n & 0x1F);

    return (((u32 *)&D_0048AC10)[n >> 5] & bit) != 0;
}

/* Which row of a table by player is ours: our number alone, 0 when we play together.
   File 2 only. */
static inline s32 OwnRow(void) {
    if (is_session_offline() == 1) {
        return gGame.playerNo;
    }
    return 0;
}

/* Whether step `step` of what the players are guided through is done: an item, a partner, a flag or the zombies.
   Returns the step, or 0.
   Runs when Job_RunFirstUnsetStep calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Job_CheckGuideStep(GuideWork *j, s32 step) {
    u16 *ids = j->ids;
    DrawObjFull *me = gPlayers;
    s32 done = 0;
    u32 i;
    u32 k;
    s32 found;

    if (step != 9 && func_006AC490()) {
        return 0;
    }
    switch (step) {
    case 1:
        switch (j->step) {
        case 0:
            if (((ActorF2 *)&gPlayers[1])->unkBB2 == 2) {
                j->step++;
                j->wait = gOptions.halfRate ? 90 : 180;
            }
            break;
        case 1:
            if (j->wait != 0) {
                j->wait--;
            }
            if (j->wait == 0 || ((ActorF2 *)&gPlayers[1])->motionKind != 0x3B) {
                j->step++;
                ((PartnerStops *)&gPlayers[1])->ctl |= 0x400;
            }
            break;
        case 2:
            if (((ActorF2 *)&gPlayers[1])->motionKind != 0x3B) {
                j->step = 0;
                done = step;
            }
            break;
        }
        break;
    case 2:
        if (Char_FindItemSlot(&gPlayers[1], ITEM_FIRST_AID_SPRAY) == 0) {
            done = step;
        }
        break;
    case 3:
        if (Char_FindItemSlot(me, ITEM_IRON_PIPE) != 0) {
            done = step;
        }
        break;
    case 4:
        if (Char_FindItemSlot(&gPlayers[1], ITEM_IRON_PIPE) != 0) {
            done = step;
        }
        break;
    case 5:
        switch (j->step) {
        case 0:
            if (D_0048AC10.bankIds[2][0] != 0) {
                j->step++;
                memset(ids, 0, 16);
                for (i = 0; i < 8; i++) {
                    if (D_0048AC10.bankIds[2][i] == 0) {
                        break;
                    }
                    ids[i] = gRoomItems[D_0048AC10.bankIds[2][i]].itemId + 1;
                }
            }
            break;
        case 1:
            if (D_0048AC10.bankIds[2][0] == 0) {
                j->step = 0;
                done = step;
            } else {
                for (i = 0; i < 8; i++) {
                    if (ids[i] == 0) {
                        break;
                    }
                    found = 0;
                    for (k = 0; k < 8; k++) {
                        if (D_0048AC10.bankIds[2][k] == 0) {
                            break;
                        }
                        if (ids[i] - 1 == gRoomItems[D_0048AC10.bankIds[2][k]].itemId) {
                            found = 1;
                            break;
                        }
                    }
                    if (found == 0) {
                        j->step = 0;
                        done = step;
                        break;
                    }
                }
            }
            break;
        }
        break;
    case 6:
        if (Char_FindItemSlot(me, ITEM_FIRST_AID_SPRAY) != 0) {
            done = step;
        }
        break;
    case 7:
        if (EvFlag_IsSet(D_00751088[0])) {
            if (((ActorF2 *)me)->unkBB2 < 3) {
                done = step;
            }
        }
        break;
    case 8:
        found = 0;
        for (i = 0; i < gGame.enemySetCount; i++) {
            if (gEnemySets[i].type == 1 && gEnemySets[i].hp > 0 && !(gEnemySets[i].unk45 & 1)) {
                found = 1;
            }
        }
        if (found == 0) {
            done = step;
        }
        break;
    case 9:
        switch (j->step) {
        case 0:
            if (((ActorF2 *)me)->motionKind == 0x1C) {
                j->step++;
            }
            break;
        case 1:
            if (func_006AC490() == 0 && ((ActorF2 *)me)->motionKind != 0x1C) {
                j->step = 0;
                done = step;
            }
            break;
        }
        break;
    case 10:
        if (*(s32 *)&D_0048AC10 & 0x40) {
            if (((PartnerStops *)me)->talk == 0) {
                done = step;
            }
        }
        break;
    }
    return done;
}

/* Watches the health of a door: makes a sound and an effect at each blow, sets a flag at half of it and another when it
   breaks.
   Runs as entry 21 of the table that dispatch_guest_callback_category reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_WatchDoorDamage(Job *j) {
    DoorWatchArgs *a = (DoorWatchArgs *)j->args;
    s32 left;

    j->unk3 = j->step;
    if (EvFlag_IsSet(a->flag)) {
        D_004776E0[a->room][a->slot] = 0;
    }
    switch (j->step) {
    case 0:
        j->step++;
        a->half = D_004776E0[a->room][a->slot] / 2;
        a->last = D_004776E0[a->room][a->slot];
        break;
    case 1:
        left = D_004776E0[a->room][a->slot];
        if (left <= 0) {
            j->step = 3;
            request_bank2_sound_remapped(&D_0074E0D0[a->at].x, 0x56);
            EvFlag_PutAsOurs(a->flag, 1);
            func_005B2C80(&D_0074E0D0[a->at].x, 1.0f, 0, 2, 1);
        } else if (left < a->half) {
            j->step = 2;
            request_bank2_sound_remapped(&D_0074E0D0[a->at].x, 0x57);
            EvFlag_PutAsOurs(a->halfFlag, 1);
            func_005B2C80(&D_0074E0D0[a->at].x, 1.0f, 0, 2, 2);
        } else {
            if (a->last != left) {
                request_bank2_sound_remapped(&D_0074E0D0[a->at].x, 0x58);
                func_005B2C80(&D_0074E0D0[a->at].x, 1.0f, 0, 2, 0);
            }
            a->last = D_004776E0[a->room][a->slot];
        }
        break;
    case 2:
        left = D_004776E0[a->room][a->slot];
        if (left <= 0) {
            j->step = 3;
            request_bank2_sound_remapped(&D_0074E0D0[a->at].x, 0x56);
            EvFlag_PutAsOurs(a->flag, 1);
            func_005B2C80(&D_0074E0D0[a->at].x, 1.0f, 0, 2, 1);
        } else {
            if (a->last != left) {
                request_bank2_sound_remapped(&D_0074E0D0[a->at].x, 0x58);
                func_005B2C80(&D_0074E0D0[a->at].x, 1.0f, 0, 2, 0);
            }
            a->last = D_004776E0[a->room][a->slot];
        }
        break;
    case 3:
        Job_Clear(j);
        break;
    }
}

/* Sets the flag of player 1 or 2 when he is below 30 units in one of three rooms, and ends when both are set.
   Runs as entry 16 of the table that dispatch_scenario_task_by_session_owner reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_FlagPlayersLowInRooms(Job *job) {
    s32 i;

    for (i = 1; i < 3; i++) {
        u32 *word = &((u32 *)&D_0048AC10)[(u32)job->args[i] >> 5];
        u32 bit = 1 << (job->args[i] & 0x1F);

        if (!(bit & *word) && gPlayers[i].pos[1] < 30.0f &&
            (gPlayers[i].room == 0x1E || gPlayers[i].room == 0x20 || gPlayers[i].room == 0x27)) {
            *word |= bit;
        }
    }
    if (IsWorldFlagUp(job->args[1]) && IsWorldFlagUp(job->args[2])) {
        Job_Clear(job);
    }
}

/* Counts the enemy sets of the kinds that count: `all` of them and those that are `gone`. Returns 1 while one is alive.
   Runs when Job_SetFlagsWhenListedGone and render_registered_timer_digits_or_pulsing_status_glyph_candidate call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
u8 EnemySets_CountListed(s32 *all, s32 *gone) {
    u16 i;
    u8 alive;
    s32 total;
    s32 dead;
    EnemySet *set;

    alive = 0;
    total = 0;
    dead = 0;
    for (i = 0; i < D_0049135E[0]; i++) {
        if (Enemy_IsInListedTypes(i) == 0) {
            set = &gEnemySets[i];
            if (set->hp > 0 && !(set->unk45 & 1)) {
                alive = 1;
            } else {
                dead++;
            }
            total++;
        }
    }
    *all = total;
    *gone = dead;
    return alive ? 1 : 0;
}

/* Sets as many flags as there are players, and one more when no enemy that counts is left.
   Runs as entry 0 of the table that ScenarioTask_RunTypeHandlerB reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_SetFlagsWhenListedGone(Job *j) {
    s32 all;
    s32 gone;
    u16 i;
    s32 alive;
    u32 n;

    if (((ActorF2 *)&gPlayers[j->player])->unkBB4 != 0) {
        Job_Clear(j);
        return;
    }
    alive = EnemySets_CountListed(&all, &gone);
    n = D_49010C[gGame.playerNo];
    for (i = 0; i < n; i++) {
        PlayerFlag_Put(j->args[1] + i, 1, j->player);
    }
    if (alive == 0) {
        PlayerFlag_Put(j->args[0], 1, j->player);
    }
    Job_Clear(j);
}

/* Works out how many frames of the half hour are left and keeps them; the last three minutes set a flag.
   Runs as entry 4 of the table that ScenarioTask_RunTypeHandlerB reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_CountTimeLeft(void *who) {
    s32 left;
    Job *j = who;

    if (((ActorF2 *)&gPlayers[j->player])->unkBB4 != 0) {
        Job_Clear(j);
        return;
    }
    left = D_0048BF78[0] >= 0xD2F0 ? 0 : 0xD2F0 - D_0048BF78[0];
    D_0048BF00[OwnRow()].v = left;
    if (left <= 0x1518) {
        left = 0;
        PlayerFlag_Put(j->args[0], 1, j->player);
    } else {
        left -= 0x1518;
    }
    D_491234[OwnRow()].v = left;
    Job_Clear(j);
}

/* Turns on zones of this room, one of each eight by chance, by the difficulty.
   Runs as entry 4 of the table that Job_DispatchB reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_EnableZonesOfRoom(Job *j) {
    s32 id;
    ZonePickTable a = D_00750BF0;
    ZonePickTable b = D_00750C50;
    ZonePickTable c = D_00750CB0;
    ZonePickTable d = D_00750D10;
    u8 *tables[4] = {a.v[0], b.v[0], c.v[0], d.v[0]};
    ZonePickRooms rows = D_00750D70;
    ZonePickRoom *r;

    r = rows.v;
    do {
        if (r->room == gOptionsRoom[0]) {
            break;
        }
        r++;
    } while (r != NULL);
    if (r->room != 0) {
        s32 n = r->count;
        u8 *set = &tables[gGameDifficulty[0]][r->first * 8];

        do {
            id = set[random_number(1) & 7];
            if (((ActorF2 *)&gPlayers[gGame.playerNo])->unkBC8 != 0 && (id & 0x80)) {
                if (gOptionsRoom[0] == 8) {
                    id = 3;
                } else {
                    id = set[0];
                }
            }
            id &= 0x7F;
            func_0065CD90(&id);
            set += 8;
        } while (--n);
    }
    Job_Clear(j);
}

/* Starts the sounds that go with the room, then ends.
   Runs as entry 0 of the table that resolve_scenario_callback_pointer reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Task_StartRoomSounds(Job *j) {
    switch (gOptions.room) {
    case 6:
        Sound_StartEffectTasks(D_00750550);
        break;
    case 7:
        Sound_StartEffectTasks(D_00750580);
        break;
    case 12:
        Sound_StartEffectTasks(D_007505D0);
        break;
    case 14:
        Sound_StartEffectTasks(D_00750600);
        break;
    case 15:
        if (gOptions.roomVariant == 0) {
            Sound_StartEffectTasks(D_00750620);
        } else {
            Sound_StartEffectTasks(D_00750650);
        }
        break;
    case 16:
        Sound_StartEffectTasks(D_00750690);
        break;
    case 22:
        Sound_StartEffectTasks(D_00750730);
        break;
    case 26:
        Sound_StartEffectTasks(D_00750760);
        break;
    }
    Task_Free(j);
}

/* Goes through the list that its argument names, and does nothing with it.
   Runs as entry 2 of the table that ScenarioTask_RunTypeHandlerB reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_WalkThroughList(Job *j) {
    ShortList rows = D_00750FE0;
    ShortListRow *lists[1] = {rows.rows};
    ShortListRow *list = lists[j->args[0]];
    s16 i;

    for (i = 0; list[i].v >= 0; i++) {
    }
}

/* Makes effect 0x1F at the head of every player who is in the room.
   Runs as entry 3 of the table that ScenarioTask_RunTypeHandlerB reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_SpawnEffectOnRoomPlayers(Job *j) {
    Vec3 at;
    DrawObjFull *p;
    Mat44 *bone;
    Obj250L *e;
    s32 i;
    f32 *py = &at.y;
    f32 *pz = &at.z;
    s16 *t;

    for (i = 0; i < 4; i++) {
        p = &gPlayers[i];
        if (p->room != gOptionsRoom[0]) {
            continue;
        }
        if (p->status & 0x1C0) {
            continue;
        }
        t = &(&j->unkC)[i];
        if (--*t >= 0) {
            continue;
        }
        bone = ((BonesOfModel *)p->model)->bones[21];
        at.x = 0.0f;
        *py = -10.0f;
        *pz = 20.0f;
        flvecApplyMat33_2(&at, bone->m);
        at.x += bone->m[3][0];
        *py += bone->m[3][1];
        *pz += bone->m[3][2];
        if ((e = Effect_SpawnStandard(0, &at, 0, 0x1F, 0, 0x1A193)) != NULL) {
            e->target = p;
            e->kind = 0x16;
            *t = e->unk240 / 2 + (random_number(1) & 0xF);
        }
    }
}
