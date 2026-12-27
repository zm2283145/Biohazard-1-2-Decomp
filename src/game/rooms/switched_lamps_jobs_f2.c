// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > switched_lamps_jobs_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's room with switches and lamps: which lamps are on, and how its models move. */

#include "common.h"
#include "switched_lamps_jobs_f2.h"

SixLampModels D_0074EF30 = {
    {4, 5, 3, 7, 8, 6},
};

TwoSwitchPlaces D_0074EF40 = {
    {{3500.0f, 131.0f, 10713.0f}, {1649.0f, 101.0f, 10431.0f}},
};

SixLampPlaces D_0074EF60 = {
    {
        {3500.0f, 180.0f, 10720.0f},
        {3500.0f, 30.0f, 10720.0f},
        {3500.0f, 130.0f, 10720.0f},
        {1650.0f, 170.0f, 10435.0f},
        {1650.0f, 15.0f, 10435.0f},
        {1650.0f, 100.0f, 10435.0f},
    },
};

u32 D_0074FE20[12] = {
    0x00000000U, 0x00000000U, 0xC0400000U, 0x00000001U, 0x40400000U, 0x00000004U,
    0x00000000U, 0x00000006U, 0x00000000U, 0xFFFFFFFFU, 0x00000000U, 0x00000000U,
};

u32 D_0074FE50[12] = {
    0x00000000U, 0x00000000U, 0x3D0EFAA4U, 0x00000002U, 0xBD0EFAA4U, 0x00000005U,
    0x00000000U, 0x00000007U, 0x00000000U, 0xFFFFFFFFU, 0x00000000U, 0x00000000U,
};

u32 D_0074FE80[12] = {
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000002U, 0xC0600000U, 0x00000004U,
    0x3FD48D76U, 0x00000006U, 0x00000000U, 0x00000007U, 0x00000000U, 0xFFFFFFFFU,
};

SwayKey *D_0074FEB0[4] = {
    (SwayKey *)D_0074FE20,
    (SwayKey *)D_0074FE50,
    (SwayKey *)D_0074FE80,
    NULL,
};

TwoPlaces D_0074FEC0 = {
    {{3500.0f, 131.0f, 10713.0f}, {1649.0f, 101.0f, 10431.0f}},
};

/* Moves or turns a model of the room by its keys each time its job is switched on, with a sound.
   Runs as entry 1 of the table that resolve_scenario_callback_pointer reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void ModelTask_MoveWhenSwitched(SwitchedModelTask *t) {
    Vec3 at;
    Mat44 turn;
    TwoPlaces places = D_0074FEC0;
    SwayKey *k;
    f32 y;
    u16 n;
    RoomModelMats *room = &D_00470090;

    switch (t->act[0]) {
    case 0:
        t->act[0]++;
        t->mtx = room->at[t->slot];
        bind_model_slot_to_external_pose_and_copy_current_pose(t->slot, &t->mtx);
        break;
    case 1:
        if (t->job != NULL && t->job->on != 0) {
            t->act[0]++;
            t->timer0 = 0;
            t->timer1 = 0;
            if (t->kind == 0) {
                if (t->which == 0) {
                    at = places.at[0];
                    request_bank2_sound_remapped(&at, 0x62);
                } else {
                    at = places.at[1];
                    request_bank2_sound_remapped(&at, 0x61);
                }
            }
        }
        break;
    case 2:
        for (n = 0; n < gOptionsHalfRate[0] + 1; n++) {
            k = &D_0074FEB0[t->kind][t->timer1];
            switch (t->kind) {
            case 0:
            case 2:
                y = (k[1].y - k[0].y) * (f32)(t->timer0 - k[0].frame) / (f32)(k[1].frame - k[0].frame);
                y += k[0].y;
                t->timer0++;
                if (k[1].frame <= t->timer0) {
                    k++;
                    t->timer1++;
                }
                if (k[1].frame < 0) {
                    t->act[0]--;
                }
                t->mtx.m[3][0] = room->at[t->slot].m[3][0];
                t->mtx.m[3][1] = room->at[t->slot].m[3][1];
                t->mtx.m[3][2] = room->at[t->slot].m[3][2] + y;
                t->mtx.m[3][3] = room->at[t->slot].m[3][3];
                break;
            case 1:
                y = (k[1].y - k[0].y) * (f32)(t->timer0 - k[0].frame) / (f32)(k[1].frame - k[0].frame);
                y += k[0].y;
                t->timer0++;
                if (k[1].frame <= t->timer0) {
                    k++;
                    t->timer1++;
                }
                if (k[1].frame < 0) {
                    t->act[0]--;
                }
                func_00340310(0, (u16)flConvertRtoS(y), 0, &turn);
                flmatMul33(&t->mtx, &room->at[t->slot], &turn);
                t->mtx.m[3][0] = room->at[t->slot].m[3][0];
                t->mtx.m[3][1] = room->at[t->slot].m[3][1];
                t->mtx.m[3][2] = room->at[t->slot].m[3][2];
                t->mtx.m[3][3] = room->at[t->slot].m[3][3];
                break;
            }
        }
        break;
    }
}

/* Picks one of four patterns, by the difficulty, and sets the flags of its lamps for step `k`; alone, also the variants
   of the rooms it changes. Below 0 it puts all back.
   Runs when Job_TurnToNextFlag calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_SetLampPattern(Job *j, s32 k) {
    LampPattern **sets;
    LampPattern *rows;
    s32 base;
    s32 lamps;
    s32 n;
    u16 i;
    s8 *p;
    s8 *v;

    sets = (LampPattern **)D_0074FD30[gGameDifficulty[0]];
    rows = sets[random_number(0) & 3];
    for (i = 0; rows[i].room >= 0; i++) {
    }
    n = i;
    base = ((LampPatternArgs *)j)->first;
    lamps = ((LampPatternArgs *)j)->lamps;
    for (i = 0; i < n; i++) {
        s32 id = base + i;
        D_0048AC10.flagBanks[7][id >> 5] &= ~(1 << (id & 31));
    }
    for (i = 0; i < 28; i++) {
        s32 id = lamps + i;
        D_0048AC10.flagBanks[0][id >> 5] &= ~(1 << (id & 31));
        D_0048AC10.flagBanks[3][id >> 5] &= ~(1 << (id & 31));
    }
    if (k >= 0) {
        s32 id;

        D_0048AC10.flagBanks[0][((LampPatternArgs *)j)->flag >> 5] |= 1 << (((LampPatternArgs *)j)->flag & 31);
        id = base + k;
        gGlobalFlags[id >> 5] |= 1 << (id & 31);
        p = rows[k].flags;
        for (i = 0; p[i] >= 0; i++) {
            s32 id = lamps + p[i];
            D_0048AC10.flagBanks[0][id >> 5] |= 1 << (id & 31);
        }
        if (is_session_offline() == 1) {
            v = rows[k].variants;
            for (i = 0; i < D_0024B2A8; i++) {
                select_single_resource_variant(D_0076AE40[i].room, D_0076AE40[i].variant, D_0076AE40[i].before);
            }
            D_0024B2A8 = 0;
            for (i = 0; v[0] > 0; i++) {
                D_0076AE40[i].room = v[0];
                D_0076AE40[i].variant = v[1];
                D_0076AE40[i].before = func_7D63E0(v[0], v[1]);
                select_single_resource_variant(v[0], v[1], v[2]);
                v += 3;
                D_0024B2A8++;
            }
        }
    } else {
        if (is_session_offline() == 1) {
            for (i = 0; i < D_0024B2A8; i++) {
                select_single_resource_variant(D_0076AE40[i].room, D_0076AE40[i].variant, D_0076AE40[i].before);
            }
            D_0024B2A8 = 0;
        }
        k = 0;
    }
    D_00491278[0] = rows[k].room;
}

/* Makes the tasks of nine models, shows the lamps whose flags are set, and breaks those that are on when its flag
   comes.
   Runs as entry 9 of the table that ScenarioTask_RunTypeHandlerA reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_RunSwitchedLamps(Job *j) {
    SwitchLampsJob *w = (SwitchLampsJob *)j;
    SixLampModels slots = D_0074EF30;
    TwoSwitchPlaces spots = D_0074EF40;
    SixLampPlaces lamps = D_0074EF60;
    RoomModelsShown *room = (RoomModelsShown *)&D_00470090;
    Vec3 at;
    SwitchedModelTask *task;
    s32 base;
    u16 i;
    u16 k;
    u8 any;
    s32 id;
    s32 slot;

    if (((ActorF2 *)&gPlayers[j->player])->unkBB4 != 0) {
        Job_Clear(j);
        return;
    }
    switch (j->step) {
    case 0:
        j->step++;
        w->on = 0;
        w->wait = 150;
        for (i = 0; i < 9; i++) {
            if ((task = create_callback_task(j, ModelTask_MoveWhenSwitched)) == NULL) {
                break;
            }
            if (i <= 2) {
                task->slot = resolve_resource_byte_id_table32((u8)i);
                task->kind = i & 1;
                task->which = i;
            } else {
                task->slot = resolve_resource_byte_id_table32((u8)slots.v[i - 3]);
                task->kind = 2;
                task->which = j->args[0] + (i - 3);
            }
        }
    case 1:
        if (D_0048AC10.flagBanks[0][(u32)j->args[1] >> 5] & (1 << (j->args[1] & 31))) {
            j->step++;
            base = j->args[0];
            for (i = 0; i < 2; i++) {
                any = 0;
                for (k = 0; k < 3; k++) {
                    id = base + i * 3 + k;
                    if (D_0048AC10.flagBanks[6][id >> 5] & (1 << (id & 31))) {
                        any = 1;
                        at = lamps.at[i * 3 + k];
                        func_005B0DC0(&at, -0x8000, i);
                    }
                }
                if (any) {
                    at = spots.at[i];
                    request_bank2_sound_remapped(&at, 0x6A);
                }
            }
        } else {
            if (w->on != 0) {
                w->on = 0;
                w->wait = 150;
            } else if (--w->wait <= 0) {
                w->on = 1;
            }
            base = j->args[0];
            for (i = 0; i < 6; i++) {
                slot = resolve_resource_byte_id_table32((u8)slots.v[i]);
                id = base + i;
                if (D_0048AC10.flagBanks[6][id >> 5] & (1 << (id & 31))) {
                    room->shown[slot] &= 0x7F;
                } else {
                    room->shown[slot] |= 0x80;
                }
            }
        }
        break;
    case 2:
        Job_Clear(j);
        break;
    }
}
