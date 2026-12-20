/* FILE 1 ONLY | game > enemies > crowd > crowd_figures_f1.c */
/* Flat zombies that fill out crowds (enemy type 17), File 1 only: swaying the figures (Crowd_SwayFigures) and taking a
   free one (Crowd_TakeFigure). */

#include "common.h"
#include "ver.h"
#include "enemy_ai.h"

/* One flat figure of the crowd. */
typedef struct {
    s8 type;                /* 0x00: its row of D_006E3F30 */
    u8 unk1;
    s8 phase;               /* 0x02: where in its sway it is, in frames */
    u8 unk3;
    f32 pos[3];             /* 0x04 */
    f32 sway;               /* 0x10: how far along x it has swayed */
} CrowdPart;

/* The enemy that owns a run of figures. */
typedef struct {
    u8 pad0[VER(0xCD8, 0xCD8)];
    s8 firstPart;           /* 0xCD8 */
    s8 partCount;           /* 0xCD9 */
} CrowdOwner;

extern s8 D_0023BF40;               /* figures used */
extern CrowdPart D_003873D0[32];

f32 func_003400C0(s16 a);
void *memset(void *p, s32 c, u32 n);

/* Sways every figure of the crowd along x, by a sine of its phase.
   File 1 only. */
void Crowd_SwayFigures(u8 *t) {
    CrowdOwner *owner = (CrowdOwner *)t;
    s8 first = owner->firstPart;
    s8 i;
    s32 part;

    for (i = 0; (part = i) < owner->partCount; i++) {
        CrowdPart *s = &D_003873D0[first + part];
        u16 period = D_006E3F30[s->type][part].period;

        if (period != 0) {
            s->sway = D_006E3F30[s->type][part].amplitude * func_003400C0((s16)(0x10000 / period) * s->phase);
            s->phase++;
            if (s->phase >= D_006E3F30[s->type][part].period) {
                s->phase = 0;
            }
        }
    }
}

/* Takes the next of the 32 figures, cleared and with its type set; NULL when all are used.
   File 1 only. */
CrowdPart *Crowd_TakeFigure(s8 type) {
    CrowdPart *part;

    if (D_0023BF40 >= 32) {
        return NULL;
    }
    memset(&D_003873D0[D_0023BF40], 0, sizeof(CrowdPart));
    part = &D_003873D0[D_0023BF40];
    part->type = type;
    D_0023BF40++;
    return part;
}
