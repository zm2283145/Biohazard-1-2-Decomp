// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > effects > effect_update_thrown_casing_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* A casing that File 2 lets fly out of a weapon. */

#include "common.h"
#include "effect_update_thrown_casing_f2.h"

f32 D_00717BC0[8] = {
    -0.1f, -0.2f, -0.3f, 0.0f, 0.0f, 0.1f, 0.2f, 0.3f,
};

/* Lets a casing fly out of a weapon, turn, and bounce off walls and the floor, with a sound each time.
   File 2 only. */
void Effect_UpdateThrownCasing(ThrownCasing *e) {
    u8 floor;
    s32 kind;
    Vec3 at;
    Vec3 normal;
    Vec3 to;
    Vec3 from;
    Vec3 normal2;
    Vec3 to2;
    Vec3 from2;
    s32 hit;
    u8 *who;

    switch (e->act[0]) {
    case 0:
        e->act[0]++;
        e->visible = 1;
        e->set = e->sets->casing;
        e->timer0 = 45;
        e->timer1 = 0;
        e->quiet = 0;
        e->pos = D_00717AD0[e->place];
        e->speed.x = 2.0f;
        e->speed.y = 3.0f;
        e->gain.y = -0.5f;
        e->spin = 0x2000;
        if (e->id == 0x14) {
            e->speed.x *= 3.0f;
        } else if (e->id == 0x16) {
            e->speed.x *= 2.0f;
        } else if (e->id == 0x1B) {
            e->speed.x *= 2.0f;
            e->spin = 0xC00;
        }
        e->seed = random_number(1);
        e->speed.x += D_00717BC0[e->seed & 7];
        e->speed.y += D_00717BC0[(e->seed & 0x70) >> 4];
    case 1:
        if (--e->timer0 < 0) {
            e->act[0]++;
            break;
        }
        if (e->timer1 != 0) {
            e->timer1--;
            if (e->timer1 < 0) {
                e->timer1 = 0;
            }
        }
        e->way.x = (f32)e->way.x + e->speed.x;
        e->speed.x += e->gain.x;
        e->way.y = (f32)e->way.y + e->speed.y;
        e->speed.y += e->gain.y;
        e->before = e->pos;
        flvecApplyMat33(&e->pos, &e->way, &e->mtx);
        e->rot[0] += e->spin;
        hit = 0;
        flmatGetTrans(&at, &e->mtx);
        to.x = e->pos.x + at.x;
        to.y = e->pos.y + at.y;
        to.z = e->pos.z + at.z;
        from.x = e->before.x + at.x;
        from.y = e->before.y + at.y;
        from.z = e->before.z + at.z;
        if (Grid_ShortenSegment(&from, &to, &at, &normal, 0x2FFFF, 0, &kind)) {
            hit = 1;
            e->pos.x = at.x - e->pos.x;
            e->pos.y = at.y - e->pos.y;
            e->pos.z = at.z - e->pos.z;
            e->speed.x = -e->speed.x;
        }
        flmatGetTrans(&at, &e->mtx);
        to2.x = e->pos.x + at.x;
        to2.y = e->pos.y + at.y;
        to2.z = e->pos.z + at.z;
        from2.x = e->before.x + at.x;
        from2.y = e->before.y + at.y;
        from2.z = e->before.z + at.z;
        if (Grid_FirstTriangleHit(&from2, &to2, &at, &normal2, 0, 0, &floor)) {
            if (floor != 0x81) {
                e->pos.x += to2.x - at.x;
                e->pos.y += to2.y - at.y;
                e->pos.z += to2.z - at.z;
                e->speed.x = Angle_Sin16(e->seed);
                e->gain.x = 0.0f;
                e->speed.y = 3.0f;
                e->gain.y = -0.5f;
                hit = 1;
            } else {
                e->quiet = 1;
            }
        }
        if (hit && e->timer1 == 0) {
            e->timer1 = 4;
            who = e->who;
            if (e->quiet == 0) {
                if (who[2] == 0) {
                    attenuate_spatial_sound_and_request(who[3] + 8, 4, who[3], &at, 1, 0, 0);
                } else {
                    request_class1_actor_sound_bank13(who, 7);
                }
            }
        }
        break;
    default:
        Effect_Free(e);
        break;
    }
}
