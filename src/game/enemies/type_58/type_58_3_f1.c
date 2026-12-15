/* FILE 1 ONLY | game > enemies > type 58 > type_58_3_f1.c */
/* GAME.BIN (File 1 only): actor state steps and script helpers from 0x656F60 to 0x6C4DB0. */

#include "common.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
void func_003404F0(f32 *out, f32 *a, f32 *b);

void spawn_scaled_effect_by_table(f32 scale, f32 *pos, s32 a);
void construct_dual_pool_white_transient_light_from_point_surface_query_candidate(f32 *pos);
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, u8 sound, s32 a);
void EvFlag_PutAsOurs(s32 id, s32 on);

extern u8 D_006E0751[];
extern u8 D_0030659C[16];
extern Vec3 D_006FE4C8;
extern u32 D_0048AD90[];

/* Variant two of the 0x6D75D0 actor: on entry spawns its death effect and light, arms the timer of its contact
   descriptor and sets the event flag; then counts down and returns to state 3. */
void tick_variant_two_response(Thing *t) {
    Vec3 pos;
    u8 id;
    u32 *word;
    s32 bit;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->hp = 0;
        t->visible = 0;
        pos = D_006FE4C8;
        func_003404F0(&pos.x, &pos.x, t->pos);
        spawn_scaled_effect_by_table(2.0f, &pos.x, 1);
        construct_dual_pool_white_transient_light_from_point_surface_query_candidate(&pos.x);
        if (t->unkBAC[1] > 0) {
            t->parts[33] &= 0xFE;
            attach_contact_descriptor_from_three_banks_to_owner_packet(t, t->unkBAC[1], 1);
            t->unkE = D_006E0751[t->unkBAC[1] << 5];
            if (D_0030659C[0] != 0) {
                t->unkE /= 2;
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
}
