/* FILE 1 ONLY | game > enemies > caterpillar > caterpillar_f1.c */
/* The giant caterpillar (enemy type 10): its update each frame, and gliding to the pose another machine sent. */

#include "common.h"
#include "thing.h"
#include "item.h"
#include "caterpillar_init_f1.h"

/* Four angles, copied at once. */
typedef struct {
    s16 v[4];
} Rot4;

extern Thing *D_0023BE64;               /* its target */
extern void (*D_006D7470[])(Thing *t);  /* its actions */

f32 Thing_GetPlayerDistance(Thing *t, s8 p);
void activate_actor_animation_track_banks(void *t);
void enqueue_work_pointer_with_tags2_7(Thing *t);
void forward_actor_6f18a0_transition_code_in_session_mode_one_candidate_005A37B0(Thing *t);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void func_005A3160(Thing *t, f32 start, f32 blend, s32 motion, s32 unused);
void func_00604750(Thing *t, f32 c, s32 a, f32 d, s32 b);
void func_00658630(Thing *t);
void *memset(void *p, int c, int n);
s8 tick_actor_animation_tracks_candidate(void *t, f32 speed);

/* Runs the caterpillar for a frame: remembers where it was, measures the distance to its target, answers a hit, runs
   its action and moves it, and tells the other players what it started. */
void update_category_nine_actor(Thing *t) {
    t->unk54A = 0x14;
    t->unk32 = 0;
    t->unkC82 = 0;
    t->unkC36 = 0;
    t->unkC94 &= ~0x201;
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->unk4E4[2] = 0;
    t->unk4E4[1] = 0;
    t->unk4E4[0] = 0;
    if ((D_0023BE64 = t->target) != NULL) {
        t->unkBD4 = Thing_GetPlayerDistance(t, D_0023BE64->kind);
    }
    if (t->act[0] == 1 || t->act[0] == 5) {
        func_00604750(t, t->unkBCC, t->unkC8C, t->unkBD0, 0);
    }
    if (t->unk13F != 0) {
        Caterpillar_TakeHit(t);
    }
    D_006D7470[t->act[0]](t);
    if (t->unkC82 == 0) {
        func_00658630(t);
    } else {
        memset((u8 *)t + 0xC0, 0, 0xC);
    }
    enqueue_work_pointer_with_tags2_7(t);
    forward_actor_6f18a0_transition_code_in_session_mode_one_candidate_005A37B0(t);
}

/* Action 7. Glides to the pose another machine sent over 20 frames, then takes its position, heading, action and
   timers. */
void interpolate_cached_actor_position_and_yaw_over_twenty_calls_then_restore_state(Thing *t) {
    t->unk54A = 5;
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkCBC = 20;
        t->unkCB0[0] /= t->unkCBC;
        t->unkCB0[1] /= t->unkCBC;
        t->unkCB0[2] /= t->unkCBC;
        t->unkCC0 /= t->unkCBC;
        func_005A3160(t, 0.0f, 10.0f, 4, 0);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        func_003404F0(t->pos, t->unkCB0, t->pos);
        t->rot[1] += t->unkCC0;
        if (--t->unkCBC <= 0) {
            *(Vec3 *)t->pos = *(Vec3 *)t->unkCA4;
            t->rot[1] = t->unkCBE;
            t->act[0] = t->unkCC2[0];
            t->act[1] = t->unkCC2[1];
            t->act[2] = t->unkCC2[2];
            t->act[3] = t->unkCC2[3];
            *(s16 *)t->unkC = t->unkCC6;
            t->unkE = t->unkCC8;
        }
        break;
    }
}

/* Action 0. Initializes the caterpillar's target, world matrix, waiting or active posture, collision spheres, and
   animation track state, or hides it in action 4 when spawned dead. */
void Caterpillar_Init(Thing *t) {
    u8 kind;

    if (t->hp <= 0) {
        t->act[0] = 4;
        t->act[1] = 0;
        t->act[2] = 0x63;
        t->act[3] = 0;
        t->visible = 0;
        t->noHitTimer = 0xFF;
        t->hitShape = D_0023A840[1];
        return;
    }
    if (t->act[1] != 0) {
        if (D_0071A030[t->set].released != 0) {
            func_005A32B0(t);
        }
        return;
    }
    memset(t->prevAct, 0, 4);
    memset(&t->timer0, 0, 8);
    t->target = D_0023BE64 = (Thing *)&D_00476DD0[find_first_active_player_index_from_actor_bb6_slot_list_candidate(t)];
    func_00340310(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx);
    switch (D_0071A030[t->set].unk2A) {
    case 0:
        t->act[1] = 1;
        func_005A3160(t, 0.0f, 0.0f, 0, 0);
        break;
    default:
        t->act[0] = 6;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        t->noFloor = 1;
        t->timer0 = (60 / D_0023BF7C) * D_0071A030[t->set].startDelay;
        t->floorY = Coll_GetFloorHeight(t->pos, &kind, 1);
        func_005A3160(t, 0.0f, 0.0f, 0xE, 0);
        break;
    }
    t->visible = 1;
    t->castsShadow = 1;
    t->moveScale = 1.0f;
    t->unkC80 = 0;
    t->unkC82 = 0;
    t->unkCE6 = 0;
    t->enemyFlags = 0;
    t->enemyFlags |= 0x201;
    t->nextNode = 0;
    t->node = 0;
    t->targetIndex = 0;
    t->maxHp = t->hp;
    for (D_0023BE70 = 0; D_0023BE70 < ((u8 *)t->anims)[1]; D_0023BE70++) {
        t->motionTracks[D_0023BE70].unk1B = 0;
    }
    t->shadowDef = NULL;
    t->hitShape = D_0023A840[0];
    *(Vec4f *)&t->unkC70 = **D_006F4CA8[0];
    *(Vec4f *)t->sphere = *(Vec4f *)&t->unkC70;
    *(Vec4f *)t->prevSphere = *(Vec4f *)t->sphere;
    t->collMask = 0x20FFFF;
    t->collMask2 = 0;
    t->unk551 = 0;
    t->lookBone = 0;
}
