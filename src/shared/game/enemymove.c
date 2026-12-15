/* GAME.BIN: enemy movement driven by the current motion's root translation. */

#include "common.h"
#include "ver.h"
#include "thing.h"

typedef struct {
    f32 x, y, z;
} Vec3f;

typedef struct {
    s16 v[4];
} Rot4;

typedef struct {
    u8 pad0[0xC0];
    f32 speed[3]; /* 0xC0 */
    u8 padCC[VER(0xCD8, 0xCF0) - 0xCC];
    u8 keys[0x10]; /* 0xCD8 in File 1, 0xCF0 in File 2 */
} KeyView;

extern void (*D_006DA8A0[])(Thing *t);
extern u8 D_006DA968[];

void *memset(void *p, s32 c, u32 n);
void clear_and_seed_actor_state_countdowns_then_choose_action_variant_candidate(Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s8 n);
void decrement_actor_c2e_timer(Thing *t);
void enqueue_work_pointer_with_tags2_7(Thing *t);
void func_00577870(Thing *t, void *defs, void *ks);
s32 func_005D8920(Thing *t);
void func_005D9380(Thing *t);
void Thing_UpdateTargetRelation(Thing *t, void *target);
void accumulate_root_translation(Thing *t);

/* The action can suppress movement for this frame. In that case discard the speed from the previous frame. */
void tick_enemy_with_animated_move(Thing *t) {
    KeyView *v = (KeyView *)t;
    s32 result;

    *(Vec3f *)t->prevPos = *(Vec3f *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->unk54A = 0x10;
    t->unkBA5 = 0;
    t->unkC82 = 0;
    t->unk32 = 0;
    t->unkC36 = 0;
    t->unkC38 = t->unkC26;
    t->unkC94 &= ~VER(0x100, 0x2100);
    Thing_UpdateTargetRelation(t, t->target);
    decrement_actor_c2e_timer(t);
    if (t->unk13F != 0) {
        result = func_005D8920(t) & 0xFF;
        if (result != 0) {
            if (result == 1) {
                clear_and_seed_actor_state_countdowns_then_choose_action_variant_candidate(t);
            }
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 2);
        }
    }
    if (t->hp <= 0) {
        t->unkC94 |= 0x201;
    } else {
        t->unkC94 &= ~0x201;
    }
    t->unkC29 = t->unkBA3;
    D_006DA8A0[t->act[0]](t);
    if (t->unkC82 == 0) {
        accumulate_root_translation(t);
    } else {
        memset(v->speed, 0, sizeof(v->speed));
    }
    func_005D9380(t);
    enqueue_work_pointer_with_tags2_7(t);
    func_00577870(t, D_006DA968, v->keys);
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->unkC36);
}
