/* FILE 1 ONLY | game > enemies > type 58 > type_58_2_f1.c */
/* Enemy type 58, not identified. Its actions and variants are explained at the top of type_58_f1.c. */

#include "common.h"
#include "thing.h"
#include "vu0.h"

/* Four angles copied as one value. */
typedef struct {
    s16 v[4];
} Rot4;

extern void (*D_006FE380[])(Thing *t);
extern void *D_006FE498[];
extern void *D_0023B1A0[2];
extern u8 D_006E0751[];
extern u8 D_0030659C[16];
extern Vec3 D_006FE4B8;
extern u32 D_0048AD90[];
extern u8 D_00470930[];

void func_00340310(s32 x, s32 y, s32 z, f32 *m);
void *memset(void *p, s32 c, u32 n);
void func_003404F0(f32 *out, f32 *a, f32 *b);
void spawn_scaled_effect_by_table(f32 scale, f32 *pos, s32 a);
void construct_dual_pool_white_transient_light_from_point_surface_query_candidate(f32 *pos);
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, u8 sound, s32 a);
void EvFlag_PutAsOurs(s32 id, s32 on);
u8 resolve_resource_byte_id_table32(u8 model);

/* Action 0, setting up: its matrix, flags and timers, then its variant's own part, its shadow and collision sphere by
   two bytes of its set; it starts destroyed (action 3) without health and whole (action 1) with it. */
void func_006A4F80(Thing *t) {
    flmatInit(t->mtx);
    func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    flmatSetTrans(t->mtx, t->pos[0], t->pos[1], t->pos[2]);
    t->unk32 = 0xFF;
    t->unkC94 |= 0x1707;
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->unk551 = 0;
    t->unk552 = 0;
    memset(t->unkBE8, 0, 4);
    memset(t->unkC, 0, 8);
    if (t->unk4 >= 3) {
        t->unk4 = 3;
    }
    D_006FE380[t->unk4](t);
    t->unk1A8 = D_0023B1A0[t->unkBAC[3]];
    t->unk1D8 = D_006FE498[t->unkBAC[2]];
    if (t->hp <= 0) {
        t->act[0] = 3;
        t->act[3] = 0;
        t->act[2] = 0;
        t->act[1] = 0;
    } else {
        t->act[0] = 1;
        t->act[3] = 0;
        t->act[2] = 0;
        t->act[1] = 0;
    }
}

/* Variant 1, being destroyed: an effect, a light, the sound of byte 0xBAD and its event flag, then action 3 once the
   sound's time is over (half as many frames when D_0030659C is set). All the while it keeps the room's object model 0
   at 0 and model 1 at 1 in D_00470930. */
void tick_variant_one_response(Thing *t) {
    Vec3 pos;
    s16 half;
    u8 id;
    u32 *word;
    s32 bit;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->hp = 0;
        t->visible = 0;
        pos = D_006FE4B8;
        func_003404F0((f32 *)&pos, (f32 *)&pos, t->pos);
        spawn_scaled_effect_by_table(2.0f, (f32 *)&pos, 1);
        construct_dual_pool_white_transient_light_from_point_surface_query_candidate((f32 *)&pos);
        if (t->unkBAC[1] > 0) {
            t->parts[33] &= 0xFE;
            attach_contact_descriptor_from_three_banks_to_owner_packet(t, t->unkBAC[1], 1);
            t->unkE = D_006E0751[t->unkBAC[1] << 5];
            if (D_0030659C[0] != 0) {
                half = t->unkE;
                t->unkE = half / 2;
            }
        } else {
            t->unkE = 0;
        }
        id = t->unkBAC[9];
        if (id != 0) {
            word = &D_0048AD90[id >> 5];
            bit = 1 << (id & 0x1F);
            if (!(*word & bit)) {
                EvFlag_PutAsOurs(id, 1);
            }
        }
        t->unkBAC[4] = resolve_resource_byte_id_table32(0);
        t->unkBAC[5] = resolve_resource_byte_id_table32(1);
        break;
    case 1:
        if (--t->unkE < 0) {
            t->act[0] = 3;
            t->act[3] = 0;
            t->act[2] = 0;
            t->act[1] = 0;
            t->parts[33] |= 1;
        }
        break;
    }
    if (t->unkBAC[4] != 0xFF) {
        D_00470930[t->unkBAC[4]] = 0;
    }
    if (t->unkBAC[5] != 0xFF) {
        D_00470930[t->unkBAC[5]] = 1;
    }
}
