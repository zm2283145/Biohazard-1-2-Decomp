// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > blink_lamp_job_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* A job of File 2 that lets a lamp blink for one character. */

#include "common.h"
#include "blink_lamp_job_f2.h"
#include "enums/character.h"

/* When its flag is set, lets a lamp of the room come on, go dim and come on again, with a sound and a word from the
   character. Only for character 5, and once for each of four players' marks.
   File 2 only. */
void Job_BlinkLampForCharacter(void *who) {
    DrawObjFull *p;
    BlinkingLamp **lamp;
    f32 *bright;
    f32 *glow;
    BlinkingLamp *e;
    Job *j;
    BlinkingLamp *lit;
    BlinkJob *f;
    s32 i;
    BlinkArgs *w;

    j = who;
    f = (BlinkJob *)j;
    w = (BlinkArgs *)j->args;
    if (D_47C8E8[gGame.playerNo].v & 0x4000000) {
        j->step = 8;
    }
    j->unk3 = 8;
    lamp = &f->lamp;
    switch (j->step) {
    case 0: {
        for (i = 0; i < 8; i++) {
            p = &gPlayers[i];
            if (p->active != 0 && p->kind == gGame.playerNo) {
                if (p->character == CHARACTER_ALYSSA) {
                    if (w->who == 4) {
                        if (gWorldState.flagBanks[0][2] & 0x400) {
                            j->step = 7;
                        } else {
                            j->step = 1;
                        }
                    }
                    if (w->who == 5) {
                        if (gWorldState.flagBanks[0][2] & 0x800) {
                            j->step = 7;
                        } else {
                            j->step = 1;
                        }
                    }
                    if (w->who == 0x12) {
                        if (gWorldState.flagBanks[0][2] & 0x1000) {
                            j->step = 7;
                        } else {
                            j->step = 1;
                        }
                    }
                    if (w->who == 0x15) {
                        if (gWorldState.flagBanks[0][2] & 0x2000) {
                            j->step = 7;
                        } else {
                            j->step = 1;
                        }
                    }
                } else {
                    j->step = 7;
                }
            }
        }
        j->unkC = 30;
        f->rate = 1.0f / j->unkC;
        lamp[0] = NULL;
        for (e = D_0024AF94; e != NULL; e = e->next) {
            if (e->id == w->lamp) {
                lamp[0] = e;
            }
        }
        if (lamp[0] != NULL) {
            lamp[0]->bright = 0.0f;
        }
        break;
    }
    case 1:
        if (gWorldState.flagBanks[0][(u32)w->flag >> 5] & (1 << (w->flag & 31))) {
            request_bank2_sound_remapped(NULL, 0x77);
            Actor_QueueReaction(&gPlayers[gGame.playerNo], 0x28);
            D_47C804[gGame.playerNo].v = 2;
            Prompt_ShowMessage(17, 1);
            ((u8 *)D_00491359)[0] |= 4;
            j->step++;
            for (i = 0; i < 8; i++) {
                p = &gPlayers[i];
                if (p->active != 0 && p->kind == gGame.playerNo && p->character == CHARACTER_ALYSSA) {
                    if (w->who == 4) {
                        PlayerFlag_Put(74, 1, j->player);
                    }
                    if (w->who == 5) {
                        PlayerFlag_Put(75, 1, j->player);
                    }
                    if (w->who == 0x12) {
                        PlayerFlag_Put(76, 1, j->player);
                    }
                    if (w->who == 0x15) {
                        PlayerFlag_Put(77, 1, j->player);
                    }
                }
            }
        }
        break;
    case 2:
        e = lamp[0];
        if (e != NULL) {
            bright = &e->bright;
            e->unk214 = 1.0f;
            *bright += f->rate;
            if (!(*bright <= 1.0f)) {
                *bright = 1.0f;
                PlayerFlag_Put(w->done, 1, j->player);
                j->step++;
            }
        }
        ((u8 *)D_00491359)[0] |= 4;
        break;
    case 3:
        lit = lamp[0];
        if (lit != NULL) {
            glow = &lit->bright;
            lit->unk214 = 1.0f;
            *glow += 3.0f * -f->rate;
            if (*glow < 0.0f) {
                *glow = 0.0f;
                j->step++;
            }
        }
        ((u8 *)D_00491359)[0] |= 4;
        break;
    case 4:
        if (--w->left == 0) {
            j->step++;
        }
        ((u8 *)D_00491359)[0] |= 4;
        break;
    case 5:
        lit = lamp[0];
        if (lit != NULL) {
            bright = &lit->bright;
            lit->unk214 = 1.0f;
            *bright += 3.0f * f->rate;
            if (!(*bright <= 1.0f)) {
                *bright = 1.0f;
                j->step++;
            }
        }
        ((u8 *)D_00491359)[0] |= 4;
        break;
    case 6:
        lit = lamp[0];
        if (lit != NULL) {
            bright = &lit->bright;
            lit->unk214 = 1.0f;
            *bright -= f->rate;
            if (*bright < 0.0f) {
                *bright = 0.0f;
                Actor_QueueReaction(&gPlayers[gGame.playerNo], 0);
                j->step++;
            }
        }
        ((u8 *)D_00491359)[0] |= 4;
        break;
    case 7:
        break;
    case 8:
        Job_Clear(j);
        break;
    }
}
