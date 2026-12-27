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
extern void *D_0023B1A0[2];
extern u8 D_006E0751[];
extern u8 gOptionsHalfRate[16];
extern u32 gEventFlags[];
extern u8 D_00470930[];

void func_00340310(s32 x, s32 y, s32 z, f32 *m);
void *memset(void *p, s32 c, u32 n);
void func_003404F0(f32 *out, f32 *a, f32 *b);
void spawn_scaled_effect_by_table(f32 scale, f32 *pos, s32 a);
void construct_dual_pool_white_transient_light_from_point_surface_query_candidate(f32 *pos);
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, u8 sound, s32 a);
void EvFlag_PutAsOurs(s32 id, s32 on);
u8 resolve_resource_byte_id_table32(u8 model);

extern unsigned char D_006FE410[];
extern unsigned char D_006FE440[];
extern unsigned char D_006FE470[];

void *D_006FE498[] = {D_006FE410, D_006FE440, D_006FE470};

Vec3 D_006FE4B8 = {200.0f, 50.0f, -50.0f};

unsigned char D_006FE410[40] = {
    0, 0, 0, 0, 0, 0, 0x48, 0xC2, 0, 0, 0, 0, 0, 0, 0x48, 0x42, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0x80, 0xBF, 0, 0, 0, 0,
};

unsigned char D_006FE440[40] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xC8, 0x42, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x80,
    0xBF, 0, 0, 0, 0,
};

unsigned char D_006FE470[40] = {
    0, 0, 0, 0, 0, 0, 0x96, 0x42, 0, 0, 0, 0, 0, 0, 0x48, 0x42, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0x80, 0xBF, 0, 0, 0, 0,
};

void Enemy_HideAndZeroHealth();
void initialize_actor_6d75d0_variant_one();
void initialize_actor_6d75d0_variant_two_flag();
void initialize_actor_6d75d0_variant_zero();

/* Initialization by variant. */
void (*D_006FE380[4])(Enemy *t) = {
    (void (*)(Enemy *t))initialize_actor_6d75d0_variant_zero, (void (*)(Enemy *t))initialize_actor_6d75d0_variant_one,
    (void (*)(Enemy *t))initialize_actor_6d75d0_variant_two_flag, (void (*)(Enemy *t))Enemy_HideAndZeroHealth,
};

/* Action 0, setting up: its matrix, flags and timers, then its variant's own part, its shadow and collision sphere by
   two bytes of its set; it starts destroyed (action 3) without health and whole (action 1) with it.
   File 1 only. */
void Enemy58_Init(Thing *t) {
    flmatInit(t->mtx);
    func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    flmatSetTrans(t->mtx, t->pos[0], t->pos[1], t->pos[2]);
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x1707;
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->unk551 = 0;
    t->lookBone = 0;
    memset(t->prevAct, 0, 4);
    memset(t->unkC, 0, 8);
    if (t->unk4 >= 3) {
        t->unk4 = 3;
    }
    D_006FE380[t->unk4](t);
    t->shadowDef = D_0023B1A0[t->params[3]];
    t->hitShape = D_006FE498[t->params[2]];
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
   sound's time is over (half as many frames when gOptionsHalfRate is set). All the while it keeps the room's object
   model 0
   at 0 and model 1 at 1 in D_00470930.
   File 1 only. */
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
        if (t->params[1] > 0) {
            t->parts[33] &= 0xFE;
            attach_contact_descriptor_from_three_banks_to_owner_packet(t, t->params[1], 1);
            t->timer1 = D_006E0751[t->params[1] << 5];
            if (gOptionsHalfRate[0] != 0) {
                half = t->timer1;
                t->timer1 = half / 2;
            }
        } else {
            t->timer1 = 0;
        }
        id = t->params[9];
        if (id != 0) {
            word = &gEventFlags[id >> 5];
            bit = 1 << (id & 0x1F);
            if (!(*word & bit)) {
                EvFlag_PutAsOurs(id, 1);
            }
        }
        t->params[4] = resolve_resource_byte_id_table32(0);
        t->params[5] = resolve_resource_byte_id_table32(1);
        break;
    case 1:
        if (--t->timer1 < 0) {
            t->act[0] = 3;
            t->act[3] = 0;
            t->act[2] = 0;
            t->act[1] = 0;
            t->parts[33] |= 1;
        }
        break;
    }
    if (t->params[4] != 0xFF) {
        D_00470930[t->params[4]] = 0;
    }
    if (t->params[5] != 0xFF) {
        D_00470930[t->params[5]] = 1;
    }
}
