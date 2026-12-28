/* FILE 2 ONLY | game > enemies > zombie > zombie_14_f2.c */
/* Zombie (type 1). */

#include "thing.h"
#include "common.h"
#include "zonerec.h"

f32 Math_SafeSqrt(f32 x);

s16 func_00346C50(const f32 *from, const f32 *to);
s32 query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(Thing *t, f32 *off, s16 ang, f32 *hit, f32 *normal);
s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
s8 Nav_NextPoint(f32 *out, f32 *a, f32 *b);
void Zombie_SetMotionBlend(Thing *t, s32 motion, s8 mode);
void activate_actor_animation_track_banks(Thing *t);

typedef struct {
    f32 v[3];
} V3;

typedef struct {
    u8 pad0[0xA];
    u8 step;
    u8 padB[0x38 - 0xB];
    V3 pos;
    u8 pad44[0xC55 - 0x44];
    u8 flag;
    u8 padC38[0xC60 - 0xC56];
    V3 route;
    u8 padC50[0xCB6 - 0xC6C];
    u8 prevNode;
    u8 node;
    u8 padC9C[0xD84 - 0xCB8];
    V3 dest;
} RouteView;

/* Starts walking to the destination: the route point is the destination itself when the straight line is clear, else the next navigation point. */
void Zombie_GoAroundObstacleStart(Thing *t);

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

extern f32 kTwoPi;

/* match: the original leaves a second pointer in a1 when it calls flvecRotY, so this file declares it with one more
   argument and keeps its own declarations of the maths functions instead of including vu0.h. */
void flvecRotY(f32 angle, f32 *dst, f32 *src);

extern u8 gEnemySetTimer[];

void Enemy_EnterState(Thing *t, s32 act,
    s32 step);
void Zombie_DecayPushes(Thing *t);
void select_actor_action_one_variant_from_session_mode_zero_candidate(Thing *t);
s32 Enemy_TurnYawLimited(Thing *t, s32 error, s32 step);
typedef struct {
    u8 v;
    u8 pad[0x5F];
} Row60;
typedef struct {
    u8 state;
    u8 unk1;
    u16 yaw;
    s32 pos[3];
} RelocRecord;
extern u8 gRoomVariant[];
extern Row60 D_0071A073[];
extern Row60 gEnemySetsDead[];
RelocRecord *lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(u16 a, u16 b, u16 n);

/* Where File 2 keeps the relocation try count. */
typedef struct {
    u8 pad0[0xD93];
    u8 tries; /* 0xD93 */
} ThingF2Tries;

typedef struct {
    u8 pad0[0x10];
    s16 publishTimer;
    u8 pad12[0x115 - 0x12];
    u8 unk115;
    u8 pad116[0xAB8 - 0x116];
    u8 unkAB8;
    u8 unkAB9;
    u8 padABA[0xAC8 - 0xABA];
    s32 heading;
    u8 padACC[0xBB0 - 0xACC];
    u8 slot;
    u8 padB99[0xC9E - 0xBB1];
    s8 unkC82;
    u8 padC83[0xD60 - 0xC9F];
    f32 anchor[3];
} PoseActor;

typedef struct {
    u8 pad[0x60];
} PlayerRow;

extern PlayerRow D_0071A054[];
void dispatch_interaction_update_mode_zero_through_five_adapter_candidate(u8 a, s32 b, Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
s32 classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(s32 id);

Vec3 D_00726A90 = { 0.0f, 0.0f, -14.0f };

Vec3 D_00726AE0 = { 0.0f, 0.0f, -14.0f };

/* File 2 only. */
void Zombie_GoAroundObstacleStart(Thing *t) {
    RouteView *v = (RouteView *)t;
    s32 blocked;
    V3 hit;
    V3 normal;
    V3 off;
    V3 from;
    V3 to;
    f32 dx;
    f32 dz;
    s16 ang;

    v->step++;
    from = v->pos;
    to = v->dest;
    from.v[1] += 20.0f;
    to.v[1] += 20.0f;
    dx = to.v[0] - from.v[0];
    dz = to.v[2] - from.v[2];
    off.v[2] = Math_SafeSqrt(dx * dx + dz * dz);
    off.v[0] = 0.0f;
    off.v[1] = 20.0f;
    ang = func_00346C50(from.v, to.v);
    if (query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(t, off.v, ang, hit.v, normal.v) == 1 ||
        Coll_IsBlockedOnGrid0(from.v, to.v, 0x20FFFF, 0, &blocked) != 1) {
        v->route = v->dest;
    } else {
        v->prevNode = v->node;
        v->node = Nav_NextPoint(v->route.v, v->dest.v, v->pos.v);
    }
    Zombie_SetMotionBlend(t, 3, 0);
    activate_actor_animation_track_banks(t);
    v->flag = 1;
}

/* Snaps the actor to a spot beside its target while its animation plays, then starts motion 0x2E.
   File 2 only. */
void func_00679C40(Thing *t) {
    Thing *other = t->target;
    Vec3 off = D_00726A90;

    flvecRotY(kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f, &off.x, &off.x);
    t->pos[0] = other->pos[0] + off.x;
    t->pos[2] = other->pos[2] + off.z;
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        t->act[2] = 6;
        Zombie_SetMotionBlend(t, 0x2E, 0);
    }
}

/* Snaps the actor to a spot beside its target while its animation plays, then starts motion 0x2E.
   File 2 only. */
void func_0067A520(Thing *t) {
    Thing *other = t->target;
    Vec3 off = D_00726AE0;

    flvecRotY(kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f, &off.x, &off.x);
    t->pos[0] = other->pos[0] + off.x;
    t->pos[2] = other->pos[2] + off.z;
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        t->act[2] = 6;
        Zombie_SetMotionBlend(t, 0x2E, 0);
    }
}

/* Steps the animation and, from frame 12 on, moves to the next phase and starts motion 0x1C.
   File 2 only. */
void Zombie_TurnGrabSettle(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (!(t->layers[0].frame < 12.0f)) {
        t->act[2]++;
        Zombie_SetMotionBlend(t, 0x1C, 0);
    }
}

/* Steps the animation and, from frame 12 on, moves to the next phase and starts motion 0x1A.
   File 2 only. */
void Zombie_TurnAttackSettle(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (!(t->layers[0].frame < 12.0f)) {
        t->act[2]++;
        Zombie_SetMotionBlend(t, 0x1A, 0);
    }
}

/* Steps the animation and turns the actor toward its saved facing, moving on when the turn is done.
   File 2 only. */
void Zombie_TurnAttackFace(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (Enemy_TurnYawLimited(t, (s16)(t->timer2 - t->rot[1]), 0x800) != 0) {
        t->act[2]++;
    }
}

/* When the animation reaches its end, sets the actor's stop bit and picks its next action for the session mode.
   File 2 only. */
void Zombie_TurnAttackEnd(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->parts[33] |= 1;
        select_actor_action_one_variant_from_session_mode_zero_candidate(t);
    }
}

/* Steps the animation at 1.5 speed and turns the actor toward its saved facing, moving on when the turn is done.
   File 2 only. */
void func_0067C340(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.5f);
    if (Enemy_TurnYawLimited(t, (s16)(t->timer2 - t->rot[1]), 0x800) != 0) {
        t->act[2]++;
    }
}

/* When the animation (run at 1.5 speed) reaches its end, sets the actor's stop bit and picks its next action for
   the session mode.
   File 2 only. */
void func_0067C3A0(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.5f) > 0) {
        t->parts[33] |= 1;
        select_actor_action_one_variant_from_session_mode_zero_candidate(t);
    }
}

/* Starts motion 0x14 and clears the actor's owner mark, then returns it to action 1 when the animation ends.
   File 2 only. */
void f2_func_0067D8B0(Thing *t) {
    t->moveFlags = 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->posture = 1;
        Zombie_SetMotion(t, 0x14, 0);
        tick_actor_animation_tracks_candidate(t, 0.0f);
        gEnemySetTimer[t->set] = 0xFF;
        t->knockDown = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->posture = 0;
            Enemy_EnterState(t, 1, 0);
        } else if (t->unkD45 != 0 && !(t->layers[0].frame <= 90.0f)) {
            Zombie_DecayPushes(t);
        }
        break;
    }
}

/* Flags the actor as relocating and hides it; when its roster row has no owner (0xFF) it looks up the room
   relocation record, restores position, heading and health from it and enters action 0xA with the record's state.
   File 2 only. */
void Zombie_RespawnAtRoomPoint(Thing *t) {
    RelocRecord *r;

    t->moveFlags |= 1;
    t->visible = 0;
    if (gEnemySetTimer[t->set] == 0xFF) {
        r = lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(t->scenario, gRoomVariant[t->scenario],
                t->params[9]);
        if (r != NULL) {
            gEnemySetsDead[t->set].v = 0;
            D_0071A073[t->set].v = r->unk1;
            t->pos[0] = r->pos[0];
            t->pos[1] = r->pos[1];
            t->pos[2] = r->pos[2];
            t->rot[1] = r->yaw;
            t->hp = t->maxHp;
            ((ThingF2Tries *)t)->tries = 0;
            t->noFloor = 1;
            Enemy_EnterState(t, 0xA, r->state);
        }
    }
}

/* Starts motion 0x14 and clears the actor's owner mark, then returns it to action 1 when the animation ends.
   File 2 only. */
void func_0067E430(Thing *t) {
    t->moveFlags = 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->posture = 1;
        Zombie_SetMotionBlend(t, 0x14, 0);
        tick_actor_animation_tracks_candidate(t, 0.0f);
        gEnemySetTimer[t->set] = 0xFF;
        t->knockDown = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->posture = 0;
            Enemy_EnterState(t, 1, 0);
        } else if (t->unkD45 != 0 && !(t->layers[0].frame <= 90.0f)) {
            Zombie_DecayPushes(t);
        }
        break;
    }
}

/* Holds the interaction pose, republishes the record every 60 frames and moves on when the interaction ends.
   File 2 only. */
void Zombie_WaitInDoorway(Thing *t) {
    PoseActor *actor = (PoseActor *)t;
    s32 status;
    s16 left;

    actor->unkC82 = 1;
    tick_actor_animation_tracks_candidate(t, 1.0f);
    actor->unkAB8 = 0;
    actor->unkAB9 = 0;
    dispatch_interaction_update_mode_zero_through_five_adapter_candidate(1, *(u8 *)&D_0071A054[actor->slot], t);
    t->rot[1] = actor->heading;
    *(Vec3 *)t->pos = *(Vec3 *)actor->anchor;
    if (actor->publishTimer >= 0x3D) {
        actor->publishTimer = 0x3C;
    }
    left = actor->publishTimer - 1;
    actor->publishTimer = left;
    if (left <= 0) {
        actor->publishTimer = 0x3C;
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x22);
    }
    status = classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(
        *(u8 *)&D_0071A054[actor->slot]);
    if (status == 1 || status == 6 || status == 5) {
        t->act[2]++;
        actor->unk115 |= 1;
        Zombie_SetMotionBlend(t, 0x34, 0);
        return;
    }
    if (actor->unkAB8 != 0) {
        switch (actor->unkAB9) {
        case 7:
            t->act[2]++;
            actor->unk115 |= 1;
            Zombie_SetMotionBlend(t, 0x34, 0);
            break;
        }
    }
}
