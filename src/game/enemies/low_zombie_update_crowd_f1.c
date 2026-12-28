// cc: mwcps2-3.0b38-030307 -O4,s -str readonly
/* FILE 1 ONLY | game > enemies > low_zombie_update_crowd_f1.c */
/* Low-detail zombie (type 37). */

#include "low_detail_zombie.h"

/* Position and heading for each of the twelve low-detail zombies in a group. */
LowZombiePlace D_006E3FF0[2][12] = {
    {
        {{14100.0f, 300.0f, 4590.0f}, 0xA000},
        {{14490.0f, 300.0f, 4570.0f}, 0x8000},
        {{14200.0f, 300.0f, 4240.0f}, 0x8000},
        {{13800.0f, 300.0f, 4200.0f}, 0x6900},
        {{14510.0f, 300.0f, 4310.0f}, 0x8000},
        {{14210.0f, 300.0f, 4470.0f}, 0x9400},
        {{14320.0f, 300.0f, 4710.0f}, 0x8000},
        {{14220.0f, 300.0f, 4590.0f}, 0x8C00},
        {{14070.0f, 300.0f, 4210.0f}, 0x6C00},
        {{13960.0f, 300.0f, 4320.0f}, 0x8E00},
        {{13630.0f, 300.0f, 4260.0f}, 0x6800},
        {{14540.0f, 300.0f, 4480.0f}, 0x8000},
    },
    {
        {{14380.0f, 300.0f, 4278.0f}, 0x9400},
        {{13930.0f, 300.0f, 4440.0f}, 0x6800},
        {{13980.0f, 300.0f, 4530.0f}, 0x9200},
        {{13630.0f, 300.0f, 4520.0f}, 0x8000},
        {{13560.0f, 300.0f, 4160.0f}, 0x7300},
        {{13580.0f, 300.0f, 4420.0f}, 0x8000},
        {{14410.0f, 300.0f, 4440.0f}, 0x9100},
        {{14320.0f, 300.0f, 4330.0f}, 0x7C00},
        {{13860.0f, 300.0f, 4340.0f}, 0x8000},
        {{13740.0f, 300.0f, 4380.0f}, 0x8000},
        {{14160.0f, 300.0f, 4660.0f}, 0x8000},
        {{14060.0f, 300.0f, 4420.0f}, 0x8000},
    },
};

/* Allocates and places the group's low-detail zombies on its first frame, then steps their curves and wandering.
   File 1 only. */
void LowZombie_UpdateCrowd(Enemy *t) {
    s8 i;
    s8 n;
    LowZombieRec *e;
#if defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
    NodeCurves *c;      /* match: the PAL and US discs keep the curve record in a register of its own */
#endif
    s32 part;

    switch (t->act[0]) {
    case 0:
        t->act[0]++;
        t->visible = 1;
        t->moveFlags = 7;
        t->hitShape = NULL;
        t->enemyFlags |= 1;
        t->crowdFirst = D_0023BF3C;
        for (i = 0; (part = i) < D_0023AD24[t->unkBA7]; i++) {
            if ((e = (LowZombieRec *)Crowd_TakeRecord(t->unkBA7)) == NULL) {
                break;
            }
            e->pos = D_006E3FF0[e->type][part].pos;
            e->homePos = e->pos;
            e->heading = D_006E3FF0[e->type][part].heading;
            e->behavior = (random_number(1) & 0xFFFF) % 5;
#if defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
            for (n = 0; n < 6; n++) {
                c = &D_006E4930[n];
                if (c->rx != NULL) {
                    e->key[n] = (random_number(1) & 0xFFFF) % 15;
                    e->frame[n] = 0;
                    e->frame[n] = c->rx[e->key[n]].t;
                }
            }
#else
            for (n = 0; n < 6; n++) {
                if (D_006E4930[n].rx != NULL) {
                    e->key[n] = (random_number(1) & 0xFFFF) % 15;
                    e->frame[n] = 0;
                    e->frame[n] = D_006E4930[n].rx[e->key[n]].t;
                }
            }
#endif
            D_00710900[t->crowdFirst + part] = e->pos;
            D_00710880[t->crowdFirst + part] = e->heading;
            e->timer = ((random_number(1) & 0xFFFF) % 10) * 20 + 300;
            Crowd_PickRandomPointAhead(e->heading, &e->goalPos.x, 250.0f);
            func_003404F0(&e->goalPos.x, &e->goalPos.x, &e->homePos.x);
        }
        t->crowdCount = i;
        break;
    case 1:
        tick_six_node_curve_phases_and_random_heading_wander(t);
        break;
    }
}

s32 func_00340140(f32 *from, f32 *to);
s16 S16_ClampAbs(s16 v, s16 lim);

/* The crowd's frame step: advances each of its low-detail zombies' six node curves (twice a frame at half rate,
   wrapping where a curve ends), and wanders them: when its timer runs out it picks a new behaviour and a new goal
   within 250 of home; while it has a behaviour it turns toward the goal (faster when over 300 from home and far off
   its heading) and otherwise steps half a unit along its heading. Then it publishes the zombie's place and heading.
   match: `turned` holds the target yaw before being cleared so both share s2, and both angles go through (s16)(u16).
   File 1 only. */
void tick_six_node_curve_phases_and_random_heading_wander(Enemy *t) {
    s8 j;
    s32 turned;
    LowZombieRec *e;
    s8 n;
    s32 steps;
    s32 k;
    s32 diff;
    f32 d;
    CurveKey *rx;
    f32 v[3];
    f32 m[16];
    f32 out[3];

    for (j = t->crowdFirst; j < t->crowdFirst + t->crowdCount; j++) {
        e = &D_00386BD0[j];
        steps = gOptionsHalfRate[0] ? 2 : 1;
        for (k = 0; k < steps; k++) {
            for (n = 0; n < 6; n++) {
                rx = D_006E4930[n].rx;
                if (rx != NULL) {
                    e->frame[n]++;
                    if (rx[e->key[n] + 1].t <= (f32)e->frame[n]) {
                        e->key[n]++;
                        if (rx[e->key[n] + 1].t == -1.0f) {
                            e->frame[n] = 0;
                            e->key[n] = 0;
                        }
                    }
                }
            }
        }
        if (--e->timer == 0) {
            e->timer = ((random_number(1) & 0xFFFF) % 10) * 20 + 300;
            e->behavior = (random_number(1) & 0xFFFF) % 5;
            Crowd_PickRandomPointAhead(random_number(1) & 0xFFFF, &e->goalPos.x, 250.0f);
            func_003404F0(&e->goalPos.x, &e->goalPos.x, &e->homePos.x);
        } else if (e->behavior != 0) {
            turned = func_00340140(&e->pos.x, &e->goalPos.x);
            d = flvecCalcDistance(&e->pos, &e->homePos);
            diff = (s16)(u16)turned - (s16)(u16)e->heading;
            turned = 0;
            if (!(d <= 300.0f)) {
                if ((u32)diff > 0x100) {
                    e->heading += S16_ClampAbs(diff, 0x200);
                    turned = 1;
                } else {
                    e->heading += S16_ClampAbs(diff, 0x80);
                }
            } else {
                e->heading += S16_ClampAbs(diff, 0x80);
            }
            if (!turned) {
                v[1] = 0.0f;
                v[0] = 0.0f;
                v[2] = 0.5f;
                func_00340310(0, e->heading, 0, (Mat44 *)m);
                flvecApplyMat33(out, v, m);
                func_003404F0(&e->pos.x, &e->pos.x, out);
            }
        }
        D_00710900[j] = e->pos;
        D_00710880[j] = e->heading;
    }
}
