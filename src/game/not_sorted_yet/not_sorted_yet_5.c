// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > not sorted yet > not_sorted_yet_5.c */
/* Not sorted yet. */

#include "common.h"
#include "object.h"
#include "enemy.h"
#include "scene.h"
#include "ver.h"
#include "vu0.h"
#include "gamedecl.h"
#include "actor_step.h"
#include "actor_motion_step.h"
#include "batch_gameplay_step.h"
#include "doormot.h"
#include "options.h"
#include "game.h"
#include "model.h"
#include "thing.h"
#include "relation.h"
#include "zone.h"
#include "item.h"

/* A triangle: its kind (low byte), sub-kind and id, three vertices, the plane (normal, d). */
typedef struct {
    u32 info;
    f32 v[3][3];        /* 0x04 */
    f32 n[3];           /* 0x28 */
    f32 d;              /* 0x34 */
} CollTri;

s32 Coll_SegmentCrossTriangle(CollTri *t, const f32 *from, const f32 *to, f32 *hit, u8 *flag);
s32 Coll_FindNearestTriHit(CollTri **list, const f32 *from, const f32 *to, f32 *hitOut, f32 *nrmOut, u8 *kindOut);

StepVec3 D_006D79C0 = {
    7.0f, -7.0f, 0.0f,
};

/* Steps a keyframed RGB color fade into D_00470924 across 4-short entries in D_0023A908[bank].
   Both games. */
void Task_StepColorFade(void *task) {
    ColorFadeTask *t = (ColorFadeTask *)task;
    s16 *k;

    switch (t->step) {
    case 0:
        t->step++;
        t->keyIdx = 0;
        t->frame = 0;
        t->keys = D_0023A908[t->bank];
        if (t->keys == NULL) {
            t->step = 2;
        } else {
            D_00470924[0] = (t->keys[1] << 16) | 0xFF000000 | (t->keys[2] << 8) | t->keys[3];
        }
        break;
    case 1:
        t->frame++;
        k = &t->keys[t->keyIdx];
        if (t->frame >= k[4]) {
            if (k[8] < 0) {
                t->step++;
            } else {
                t->keyIdx += 4;
                t->frame = 0;
            }
            D_00470924[0] = (k[5] << 16) | 0xFF000000 | (k[6] << 8) | k[7];
        } else {
            D_00470924[0] = (((s16)(k[1] + ((k[5] - k[1]) * t->frame) / k[4])) << 16) | 0xFF000000 |
                            (((s16)(k[2] + ((k[6] - k[2]) * t->frame) / k[4])) << 8) |
                            ((s16)(k[3] + ((k[7] - k[3]) * t->frame) / k[4]));
        }
        break;
    case 2:
        Task_Free(t);
        break;
    }
}

/* Emits periodic bone-15 effects while the owner stays in action 1/0x24 or 1/0x40 on clip 0xD0.
   Both games. */
void Eff_StepBonePeriodicD0(Obj250L *fxIn) {
    D0JointFx *e = (D0JointFx *)fxIn;
    StepVec3 off;
    Mat16Block mtx;
    D0OwnerView *owner = e->owner;
    Mat16Block **bones;

    if (owner->act0 != 1 || (owner->act1 != 0x24 && owner->act1 != 0x40) || owner->clip != 0xD0) {
        e->step = 0xFF;
    }
    switch (e->step) {
    case 0:
        e->step++;
        e->timer = 0;
    case 1:
        if (--e->timer < 0) {
            bones = owner->model->bones;
            off = D_006D79C0;
            mtx = *bones[15];
            flmatGetTrans(e->pos, (f32 *)bones[15]);
            flvecApplyMat33(&off.x, &off.x, mtx.m);
            func_003404F0(e->pos, e->pos, &off.x);
            e->step++;
            e->timer = 0;
            spawn_random_resource_periodic_effect_and_update_packed_cycle_candidate(e->pos, &e->packed);
        }
        break;
    case 2:
        e->timer++;
        if (e->timer >= 4) {
            e->timer = e->packed & 0xFFF;
            e->step = 1;
        }
        break;
    default:
        Task_Free(e);
        break;
    }
}

/* Spawns a jittered burst of 0x7B child effects around pos with either random or offset delays.
   Both games. */
void Eff_SpawnJitterBurst7B(void *owner, f32 *pos, s32 baseDelay, s32 fast) {
    f32 spawnPos[3];
    Burst7BChild *c;
    s32 delayBase;
    s32 count;
    s32 r;

    r = random_number(1);
    if (fast == 0) {
        count = (r % 6) + 5;
    } else {
        count = (r & 3) + 3;
    }
    delayBase = (s16)baseDelay + 20;
    do {
        spawnPos[0] = pos[0] + (f32)((random_number(1) % 200) - 100);
        spawnPos[1] = pos[1];
        spawnPos[2] = pos[2] + (f32)((random_number(1) % 200) - 100);
        c = (Burst7BChild *)Effect_Spawn(
            NULL, spawnPos, 0, 0x7B, 0, 0x1A193, Effect_UpdateWithSound);
        if (c == NULL) {
            break;
        }
        c->kind = 0xD;
        c->sub = 2;
        c->life = 7;
        c->owner = owner;
        if (fast == 0) {
            c->wait = random_number(1) % 6;
        } else {
            c->wait = delayBase + (random_number(1) & 3);
        }
        c->waitCopy = c->wait;
        count--;
    } while (count > 0);
}

/* Finds the nearest two-sided triangle hit along from..to in list, writing hit, normal, and kind.
   Both games. */
s32 Coll_FindNearestTriHit(CollTri **list, const f32 *from, const f32 *to, f32 *hitOut, f32 *nrmOut, u8 *kindOut) {
    u8 flip;
    f32 hit[3];
    s32 i = 0;
    s32 hits = 0;
    CollTri *tri;
    f32 bestDist = 0.0f;

    *kindOut = 0xFF;
    while ((tri = list[i]) != (CollTri *)-1) {
        flip = 1;
        if (Coll_SegmentCrossTriangle(tri, from, to, hit, &flip) != 0) {
            if (hits != 0) {
                f32 dist = flvecCalcDistance((f32 *)from, hit);
                if (!(bestDist <= dist)) {
                    if (flip != 0) {
                        nrmOut[0] = -1.0f * tri->n[0];
                        nrmOut[1] = -1.0f * tri->n[1];
                        nrmOut[2] = -1.0f * tri->n[2];
                    } else {
                        nrmOut[0] = tri->n[0];
                        nrmOut[1] = tri->n[1];
                        nrmOut[2] = tri->n[2];
                    }
                    bestDist = dist;
                    hitOut[0] = hit[0];
                    hitOut[1] = hit[1];
                    hitOut[2] = hit[2];
                    *kindOut = tri->info;
                }
            } else {
                if (flip != 0) {
                    nrmOut[0] = -1.0f * tri->n[0];
                    nrmOut[1] = -1.0f * tri->n[1];
                    nrmOut[2] = -1.0f * tri->n[2];
                } else {
                    nrmOut[0] = tri->n[0];
                    nrmOut[1] = tri->n[1];
                    nrmOut[2] = tri->n[2];
                }
                hitOut[0] = hit[0];
                hitOut[1] = hit[1];
                hitOut[2] = hit[2];
                bestDist = flvecCalcDistance((f32 *)from, hitOut);
                *kindOut = tri->info;
            }
            hits++;
        }
        i++;
    }
    return hits;
}

/* NOT USED BY FILE 2: its own is in game/weapons/aim_pose_and_combo_f2.c. */
/* Evaluates all four directional pose track combinations and blends primary and secondary nodes.
   File 1 only. */
u8 Char_StepDirectionalPose(DrawObjFull *actor, f32 speed) {
    DirPoseActor *o = (DirPoseActor *)actor;
    u32 i;
    u8 done;
    f32 *blend;
    f32 w;

    dispatch_actor_category_cleanup_candidate(actor, speed);
    for (i = 0; i < o->layerCount; i++) {
        o->curRoot = o->prevRoot;
        blend = &o->layers[i].blend;
        o->layers[i].flags = 2;
        o->layers[i].zero = 0;
        w = flAbs((f32)(s16)(o->angB + o->angA) / 8192.0f);
        *blend = w;
        if (w > 1.0f) {
            w = 1.0f;
        }
        *blend = 1.0f - w;
    }
    advance_and_evaluate_actor_animation_channel_in_bank_candidate(actor, 1, speed, 1);
    advance_and_evaluate_actor_animation_channel_in_bank_candidate(actor, 0, speed, 1);
    advance_and_evaluate_actor_animation_channel_in_bank_candidate(actor, 1, speed, 0);
    done = advance_and_evaluate_actor_animation_channel_in_bank_candidate(actor, 0, speed, 0);
    blend_actor_primary_and_secondary_channel_nodes_candidate(actor, 1, o->layers[1].blend, 1.0f - o->layers[1].blend);
    blend_actor_primary_and_secondary_channel_nodes_candidate(actor, 0, o->layers[0].blend, 1.0f - o->layers[0].blend);
    consume_model_root_translation_delta(actor, *o->model);
    for (i = 0; i < o->layerCount; i++) {
        o->layers[i].flags = 0;
    }
    return done;
}
