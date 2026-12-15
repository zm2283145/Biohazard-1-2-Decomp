/* FILE 1 ONLY | game > enemies > crowd > crowd_2_f1.c */
/* Flat zombies that fill out crowds (enemy type 17): the enemy that places them. */

#include "common.h"
#include "thing.h"

#ifdef NON_MATCHING   /* 77 words: the original keeps the loop's counter in two registers */
/* One flat figure of the crowd. */
typedef struct {
    s8 type;                /* 0x00: its row of D_006E3F30 */
    u8 unk1;
    s8 phase;               /* 0x02: where in its sway it is, in frames */
    u8 unk3;
    f32 pos[3];             /* 0x04 */
    f32 sway;               /* 0x10: how far along x it has swayed */
} CrowdPart;

/* Where a figure stands and how it sways. */
typedef struct {
    f32 pos[3];             /* 0x00 */
    s16 amplitude;          /* 0x0C */
    u16 period;             /* 0x0E: in frames (0: it stands still) */
} CrowdPlace;

extern CrowdPlace D_006E3F30[][4];
extern f32 D_00710A80[][3];
extern s8 D_0023AD20[];
extern s8 D_0023AD18;

u16 random_number(s32 n);
CrowdPart *func_00663240(s8 type);
void tick_simple_component_sinusoidal_x_displacements(Thing *t);

/* Runs the enemy for a frame: the first time it takes a figure for each place in its row of D_006E3F30 and starts
   them at random points of their sway; after that it only sways them. */
void tick_table_sway_actor(Thing *t) {
    CrowdPart *c;
    CrowdPlace *place;
    s32 n;
    s32 k;

    switch (t->act[0]) {
    case 0:
        n = 0;
        t->act[0]++;
        t->visible = 1;
        t->unk54A = 7;
        t->unk1D8 = NULL;
        t->unkC94 |= 1;
        ((s8 *)t->unkCD8)[0] = D_0023AD18;
        while ((s8)n < D_0023AD20[t->unkBA7]) {
            k = (s8)n;
            c = func_00663240(t->unkBA7);
            if (c == NULL) {
                break;
            }
            place = &D_006E3F30[c->type][k];
            *(Vec3 *)c->pos = *(Vec3 *)place->pos;
            if (place->period != 0) {
                c->phase = (random_number(1) & 0xFFFF) % D_006E3F30[c->type][k].period;
            }
            n = (s8)(n + 1);
            *(Vec3 *)D_00710A80[((s8 *)t->unkCD8)[0] + k] = *(Vec3 *)c->pos;
        }
        ((s8 *)t->unkCD8)[1] = n;
        break;
    case 1:
        tick_simple_component_sinusoidal_x_displacements(t);
        break;
    }
}
#endif
