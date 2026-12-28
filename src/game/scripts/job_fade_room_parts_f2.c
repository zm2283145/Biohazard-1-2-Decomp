// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > scripts > job_fade_room_parts_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* A job of File 2 that fades up to four room models. */

#include "common.h"
#include "job_fade_room_parts_f2.h"

FadeRow D_0074EEB0[16] = {
    {4, {28, 29, 30, -1}},  {5, {29, 30, 31, -1}},  {7, {26, 27, 28, -1}},  {9, {26, 27, 28, -1}},
    {10, {13, 14, 15, 16}}, {11, {10, 11, 12, -1}}, {12, {17, 18, 19, -1}}, {13, {23, 24, 25, -1}},
    {14, {9, 10, 11, -1}},  {15, {3, 4, 5, -1}},    {16, {20, 21, 22, -1}}, {20, {12, 13, 14, -1}},
    {21, {10, 11, 12, -1}}, {23, {21, 22, 23, -1}}, {27, {29, 30, 31, -1}}, {-1, {0, 0, 0, 0}},
};

/* Fades up to four models of the room in while an event flag is set, and out while it is not.
   File 2 only. */
void Job_FadeRoomParts(Job *j) {
    FadeWork *w = (FadeWork *)j;
    Obj250L *e;
    FadeRow *row;
    s32 i;
    Obj250L **part;

    if (((ActorF2 *)&gPlayers[j->player])->unkBB4 != 0) {
        Job_Clear(j);
        return;
    }
    for (row = D_0074EEB0; gOptionsScenario[1] != row->room; row++) {
        if (row->room == -1) {
            Job_Clear(j);
            return;
        }
    }
    part = w->part;
    switch (j->step) {
    case 0:
        j->step = 1;
        j->unkC = 60;
        w->step = 1.0f / (f32)j->unkC;
        part[0] = part[1] = part[2] = part[3] = NULL;
        for (e = D_0024AF94; e != NULL; e = e->next) {
            if (e->unk30 == row->model[0]) {
                part[0] = e;
            } else if (e->unk30 == row->model[1]) {
                part[1] = e;
            } else if (e->unk30 == row->model[2]) {
                part[2] = e;
            } else if (e->unk30 == row->model[3]) {
                part[3] = e;
            }
        }
        for (i = 0; i < 4; i++) {
            if (part[i] != NULL) {
                if (j->args[0] != 0) {
                    part[i]->shown = 1.0f;
                } else {
                    part[i]->shown = 0.0f;
                }
            }
        }
        break;
    case 1:
        for (i = 0; i < 4; i++) {
            e = part[i];
            if (e != NULL) {
                f32 change =
                    (gWorldState.flagBanks[0][(u32)j->args[1] >> 5] & (1 << (j->args[1] & 0x1F))) ? w->step : -w->step;
                f32 *shown = &e->shown;

                *shown += change;
                if (*shown < 0.0f) {
                    *shown = 0.0f;
                }
                if (*shown > 1.0f) {
                    *shown = 1.0f;
                }
            }
        }
        break;
    case 2:
        Job_Clear(j);
        break;
    }
}
