// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > plate_puzzle_job_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's puzzle with four plates and five places. */

#include "common.h"
#include "plate_puzzle_job_f2.h"

u8 D_00750D90[9][5] = {
    {2, 1, 3, 0xFF, 4}, {1, 3, 2, 0xFF, 4}, {2, 1, 3, 4, 0xFF}, {1, 3, 2, 4, 0xFF}, {1, 0xFF, 3, 4, 2},
    {2, 3, 0xFF, 4, 1}, {1, 4, 0xFF, 3, 2}, {2, 0xFF, 4, 3, 1}, {0, 0, 0, 0, 0},
};

Vec3 D_00750DC0[5] = {
    {6962.0f, -648.75f, 1340.0f}, {6962.0f, -650.75f, 1333.5f}, {6962.0f, -648.75f, 1327.0f},
    {6962.0f, -650.75f, 1320.5f}, {6962.0f, -648.75f, 1314.0f},
};

Vec3 D_00750E00[5] = {
    {6962.5f, -650.0f, 1340.0f}, {6962.5f, -652.0f, 1333.5f}, {6962.5f, -650.0f, 1327.0f},
    {6962.5f, -652.0f, 1320.5f}, {6962.5f, -650.0f, 1314.0f},
};

u8 D_00750E40[6][5] = {
    {0xFF, 1, 2, 0xFF, 4}, {0, 0xFF, 0xFF, 3, 0xFF}, {0, 0xFF, 0xFF, 3, 0xFF},
    {0xFF, 1, 2, 0xFF, 4}, {0, 0xFF, 0xFF, 3, 0xFF}, {0, 0, 0, 0, 0},
};

/* Whether event flag n is set.
   File 2 only. */
static inline s32 EvFlag_IsSet(u32 n) {
    u32 word = gEventFlags[n >> 5];
    return word & (1 << (n & 0x1F));
}

/* Lets the player move plates to the one free place, along the ways that a table allows, until each is in its own.
   Runs as entry 8 of the table that Job_DispatchB reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_RunPlatePuzzle(Job *j) {
    PlatePuzzleWork *w = (PlatePuzzleWork *)j;
    s32 i;
    PuzzlePlate **plates;
    u8 *pick;
    s16 *held;
    PuzzlePlate *p;
    s32 n;
    s32 at;
    s32 cam;

    if (test_selected_player_BA0_mask20000() != 0) {
        w->step = 6;
    } else {
        D_00491359[0] = 3;
    }
    if (EvFlag_IsSet(j->args[0]) && w->step != 5) {
        w->step = 6;
    }
    plates = w->plates;
    switch (w->step) {
    case 0:
        w->step = 1;
        pick = D_00750D90[gGameDifficulty[0] * 2 + (random_number(1) & 1)];
        for (i = 0; i < 5; i++) {
            held = &w->held[i];
            *held = pick[i];
            if (*held != 0xFF) {
                p = (PuzzlePlate *)Effect_FindByKind((u8)*held);
                plates[*held] = p;
                if (p != NULL) {
                    gScriptGlobalMask[0] |= 1 << *held;
                    p->base = D_00750DC0[i];
                    p->pos = p->base;
                    p->alpha = 1.0f;
                }
            } else {
                plates[*held] = NULL;
            }
        }
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 5);
        publish_selected_notification_ID_duration_and_active_record_candidate(j->args[2], 0xFFFF);
        initialize_confirmation_selection_and_register_draw_callback_candidate(j, 1);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[3], 1);
        break;
    case 1:
        tick_confirmation_input_and_route_parent_task_phase_candidate(j, 2, 5);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[3], 1);
        if (w->step == 2) {
            w->at = 0;
            p = (PuzzlePlate *)Effect_FindByKind(6);
            plates[8] = p;
            p->base = D_00750E00[0];
            p->pos = p->base;
            gScriptGlobalMask[0] |= 0x40;
        }
        break;
    case 2:
        at = w->at;
        if (gMenuPad.pressed & 0xC) {
            request_bank2_sound_remapped(0, 0x8B);
        }
        if (gMenuPad.pressed & 4) {
            w->at = 0 >= at ? 4 : at - 1;
        } else if (gMenuPad.pressed & 8) {
            w->at = at >= 4 ? 0 : at + 1;
        } else if (D_00491360[0] & 0x20) {
            request_bank2_sound_remapped(0, 0x8A);
            for (i = 0; i < 5; i++) {
                n = D_00750E40[w->at][i];
                if (n != 0xFF && w->held[n] == 0xFF) {
                    w->step = 3;
                    w->sub = 0;
                    w->slot = n;
                }
            }
        } else if (D_00491360[0] & 0x10) {
            w->step = 6;
        }
        p = plates[8];
        p->base = D_00750E00[w->at];
        p->pos = p->base;
        display_indexed_task_message_without_extra_parameter_candidate(j->args[4], 1);
        break;
    case 3:
        switch (w->sub) {
        case 0:
            w->sub = 1;
            w->held[w->slot] = w->held[w->at];
            w->held[w->at] = 0xFF;
        case 1:
            p = plates[w->held[w->slot]];
            p->alpha -= 0.06666667f;
            if (p->alpha <= 0.0f) {
                p->alpha = 0.0f;
                w->sub = 2;
                p->pos = D_00750DC0[w->slot];
            }
            break;
        case 2:
            p = plates[w->held[w->slot]];
            p->alpha += 0.06666667f;
            if (!(p->alpha < 1.0f)) {
                p->alpha = 1.0f;
                w->sub = 3;
            }
            break;
        case 3:
            n = 0;
            for (i = 0; i < 5; i++) {
                if (w->held[i] == i) {
                    n++;
                }
            }
            if (n >= 4) {
                w->step = 4;
            } else {
                w->step = 2;
            }
            break;
        }
        display_indexed_task_message_without_extra_parameter_candidate(j->args[4], 1);
        break;
    case 4:
        w->step = 5;
        w->at = 30;
        EvFlag_PutAsOurs(j->args[0], 1);
        set_or_clear_auxiliary_spk_bit(0x92, 1);
        break;
    case 5:
        if (--w->at > 0) {
            break;
        }
    case 6:
        D_0048AC10.flagBanks[0][(u32)j->args[1] >> 5] &= ~(1 << (j->args[1] & 31));
        cam = gRoomCamerasCurrent[0];
        if (cam == j->args[2]) {
            D_003AEF56[0] = 0;
            D_003AEF84[cam].v = 0;
        }
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 0);
        Job_Clear(j);
        break;
    }
}
