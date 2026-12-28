// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 1 ONLY | game > enemies > crowd > crowd_update_f1.c */
/* Flat zombies that fill out crowds (enemy type 17), File 1 only: Crowd_Update places the crowd's figures on its
   first frame and then sways them. */

#include "common.h"
#include "thing.h"
#include "enemy_ai.h"
void Crowd_Update(Thing *t);

/* One flat figure of the crowd. */
typedef struct {
    s8 type;                /* 0x00: its row of D_006E3F30 */
    u8 unk1;
    s8 phase;               /* 0x02: where in its sway it is, in frames */
    u8 unk3;
    f32 pos[3];             /* 0x04 */
    f32 sway;               /* 0x10: how far along x it has swayed */
} CrowdPart;

extern f32 D_00710A80[][3];
extern s8 D_0023AD20[8];
extern s8 D_0023BF40;

u16 random_number(s32 n);
CrowdPart *Crowd_TakeFigure(s8 type);
void Crowd_SwayFigures(Thing *t);

CrowdPlace D_006E3F30[3][4] = {
    {
        { { 13852.0f, 300.0f, 7965.0f }, 5, 96 },
        { { 13822.0f, 300.0f, 5735.0f }, 5, 80 },
        { { 14072.0f, 300.0f, 6865.0f }, 5, 64 },
        { { 13982.0f, 300.0f, 8355.0f }, 5, 48 },
    },
    {
        { { 13992.0f, 300.0f, 6765.0f }, 5, 96 },
        { { 14172.0f, 300.0f, 5595.0f }, 5, 80 },
        { { 14022.0f, 300.0f, 6065.0f }, 5, 64 },
        { { 13892.0f, 300.0f, 5675.0f }, 5, 48 },
    },
    {
        { { 13932.0f, 300.0f, 5925.0f }, 5, 0 },
        { { 14532.0f, 300.0f, 5565.0f }, 5, 0 },
        { { 13752.0f, 300.0f, 5995.0f }, 5, 0 },
        { { 14032.0f, 300.0f, 6035.0f }, 5, 0 },
    },
};

/* Runs the crowd enemy for a frame: the first time it takes a figure for each place in its row of the table and
   starts each at a random point of its sway; after that it only sways them.
   File 1 only. */
void Crowd_Update(Thing *t) {
    s8 n;
    CrowdPart *c;

    switch (t->act[0]) {
    case 0:
        t->act[0]++;
        t->visible = 1;
        t->moveFlags = 7;
        t->hitShape = NULL;
        t->enemyFlags |= 1;
        ((s8 *)t->unkCD8)[0] = D_0023BF40;
        for (n = 0; n < D_0023AD20[t->unkBA7]; n++) {
            if ((c = Crowd_TakeFigure(t->unkBA7)) == NULL) {
                break;
            }
            *(Vec3 *)c->pos = *(Vec3 *)D_006E3F30[c->type][n].pos;
            if (D_006E3F30[c->type][n].period != 0) {
                c->phase = (random_number(1) & 0xFFFF) % D_006E3F30[c->type][n].period;
            }
            *(Vec3 *)D_00710A80[((s8 *)t->unkCD8)[0] + n] = *(Vec3 *)c->pos;
        }
        ((s8 *)t->unkCD8)[1] = n;
        break;
    case 1:
        Crowd_SwayFigures(t);
        break;
    }
}
