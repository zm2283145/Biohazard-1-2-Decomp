// cc: mwcps2-3.0b38-030307 -O4,s -str readonly
/* FILE 1 ONLY | game > enemies > low_detail_zombie_f1.c */
/* Low-detail zombie (type 37). */

#include "low_detail_zombie.h"

/* Takes the next of the crowd's 32 records, clears it and puts an id in it. Returns NULL when all are in use. */
s8 *func_006632D0(s8 id) {
    s8 *e;

    if (D_0023BF3C >= 32) {
        return NULL;
    }
    memset(&D_00386BD0[D_0023BF3C], 0, 0x40);
    e = (s8 *)&D_00386BD0[D_0023BF3C];
    *e = id;
    D_0023BF3C++;
    return e;
}

/* Sets out to a random distance, 0.3 to 0.99 of radius, in the direction heading. */
void generate_random_radius_heading_offset_with_uninitialized_local_y(s32 heading, f32 *out, f32 radius) {
    f32 v[3]; /* @bug: v[1] is never set, so out gets whatever was on the stack. */
    f32 m[16];

    v[2] = 0.0f;
    v[0] = 0.0f;
    v[2] = (radius * (f32)(random_number(1) % 70 + 30)) / 100.0f;
    func_00340310(0, heading, 0, (Mat44 *)m);
    flvecApplyMat33(out, v, m);
}

/* Allocates and places the group's low-detail zombies on its first frame, then steps their curves and wandering. */
void LowZombie_UpdateCrowd(Enemy *t) {
    s8 i;
    s8 n;
    LowZombieRec *e;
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
            if ((e = (LowZombieRec *)func_006632D0(t->unkBA7)) == NULL) {
                break;
            }
            e->pos = D_006E3FF0[e->type][part].pos;
            e->homePos = e->pos;
            e->heading = D_006E3FF0[e->type][part].heading;
            e->behavior = (random_number(1) & 0xFFFF) % 5;
            for (n = 0; n < 6; n++) {
                if (D_006E4930[n].rx != NULL) {
                    e->key[n] = (random_number(1) & 0xFFFF) % 15;
                    e->frame[n] = 0;
                    e->frame[n] = D_006E4930[n].rx[e->key[n]].t;
                }
            }
            D_00710900[t->crowdFirst + part] = e->pos;
            D_00710880[t->crowdFirst + part] = e->heading;
            e->timer = ((random_number(1) & 0xFFFF) % 10) * 20 + 300;
            generate_random_radius_heading_offset_with_uninitialized_local_y(e->heading, &e->goalPos.x, 250.0f);
            func_003404F0(&e->goalPos.x, &e->goalPos.x, &e->homePos.x);
        }
        t->crowdCount = i;
        break;
    case 1:
        tick_six_node_curve_phases_and_random_heading_wander(t);
        break;
    }
}
