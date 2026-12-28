// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > type 58 > enemy58_break_with_light_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* How File 2's enemy type 58 breaks. */

#include "common.h"
#include "enemy58_break_with_light_f2.h"

const Vec3 D_006FE4C8 = {
    0.0f, 100.0f, 0.0f,
};

/* Whether event flag n is set.
   File 2 only. */
static inline u32 EvFlag_IsSet(u8 n) {
    u32 *w = &gEventFlags[n >> 5];
    return *w & (1 << (n & 0x1F));
}

/* Breaks with a flash: the burst and the light, the shots that go off, its event flag, and a wait before it is gone.
   File 2 only. */
void Enemy58_BreakWithLightB(BreakingEnemy58 *t) {
    Vec3 pos;
    void *by;
    BurstShot *s;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->hp = 0;
        t->visible = 0;
        pos = D_006FE4C8;
        Vec3_Add((f32 *)&pos, (f32 *)&pos, t->pos);
        spawn_scaled_effect_by_table((f32 *)&pos, 1, 2.0f);
        Light_SpawnWhiteAt((f32 *)&pos);
        if (t->params[1] > 0) {
            by = Enemy_FindAttacker(t);
            t->contactFlags &= 0xFE;
            s = (BurstShot *)Shot_CreateAt(by, t->mtx, t->pos, 10);
            if (s != NULL) {
                s->kind = 5;
            } else {
                Sound_StartFromBank(t, t->params[1], 1);
            }
            s = (BurstShot *)Shot_CreateAt(by, t->mtx, t->pos, 11);
            if (s != NULL) {
                s->kind = 5;
            }
            t->wait = D_006E0751[t->params[1] * 32];
            if (D_003137AC[0] != 0) {
                t->wait = t->wait / 2;
            }
        } else {
            t->wait = 0;
        }
        if (t->params[9] != 0 && !EvFlag_IsSet(t->params[9])) {
            EvFlag_PutAsOurs(t->params[9], 1);
        }
        break;
    case 1:
        if (--t->wait < 0) {
            t->act[0] = 3;
            t->act[3] = 0;
            t->act[2] = 0;
            t->act[1] = 0;
            t->contactFlags |= 1;
        }
        break;
    }
}
