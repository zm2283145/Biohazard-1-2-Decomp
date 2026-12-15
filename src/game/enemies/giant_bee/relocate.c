/* BOTH GAMES | game > enemies > giant bee > relocate.c */
/* Giant bee. Disappear and return at the position chosen by the room. */

#include "common.h"
#include "ver.h"
#include "enemy.h"
#include "options.h"

typedef struct {
    u8 state; /* 0x00 */
    u8 unk1; /* 0x01 */
    u16 yaw; /* 0x02 */
    s32 pos[3]; /* 0x04 */
} RelocRecord; /* 0x10 */

typedef struct {
    u8 v;
    u8 pad[0x5F];
} Row60;

extern u8 D_00386310[];
extern u8 D_0048AEB0[];
extern Row60 D_0071A073[];
extern Row60 D_0071A075[];

struct Character;
void func_006050D0(Enemy *t);
RelocRecord *lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(u16 room, u16 variant, u16 slot);
void activate_actor_animation_track_banks(Enemy *t);
s8 tick_actor_animation_tracks_candidate(Enemy *t, f32 speed);

extern u16 D_003065AA[];
extern u16 D_003065AC[];

void select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(Enemy *t, s32 motion, f32 start);
void save_actor_6c_state_and_initialize_requested_action_candidate(Enemy *t, s32 act, s32 step);

/* Fade out, then wait for the room's relocation record before restoring health and resuming the action. */
void fade_actor_6c_then_wait_for_record_relocation_and_restore_health_candidate(Enemy *t) {
    RelocRecord *r;
    u8 shade;

    t->unk54A = 4;
    t->unkC94 |= 0x209;
    t->noHitTimer = 0xFF;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->timer1 = 20;
        func_006050D0(t);
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0x14, 0.0f);
        break;
    case 1:
        if (--t->timer1 <= 0) {
            t->act[2]++;
        }
        tick_actor_animation_tracks_candidate(t, 0.0f);
        break;
    case 2:
        if (t->color[0] < 8) {
            t->color[0] = 0;
            t->act[2]++;
            t->visible = 0;
            t->color[0] = 0xFF;
        } else {
            t->color[0] -= 8;
        }
        shade = t->color[0];
        t->color[2] = shade;
        t->color[1] = shade;
        t->color[3] = shade;
        tick_actor_animation_tracks_candidate(t, 0.0f);
        break;
    case 3:
        t->unk54A |= 1;
        t->visible = 0;
        if (D_00386310[t->set] == 0xFF) {
            r = lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(
                t->scenario, D_0048AEB0[t->scenario], t->unkBAC[9]);
            if (r != NULL) {
                D_0071A075[t->set].v = 0;
                D_0071A073[t->set].v = r->unk1;
                if (D_003065AA[0] != 0x29 || D_003065AC[0] != 0x3E) {
                    t->pos[0] = r->pos[0];
                    t->pos[1] = r->pos[1];
                    t->pos[2] = r->pos[2];
                    t->rot[1] = r->yaw;
                }
                t->hp = t->maxHp;
                t->unkBA5 = 1;
                save_actor_6c_state_and_initialize_requested_action_candidate(t, 0xA, r->state);
            }
        }
        break;
    case 5:
        t->act[2] = 3;
        t->visible = 0;
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0x14, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    }
}
