/* FILE 1 ONLY | game > enemies > zombie > zombie_slope_and_door_f1.c */
/* Zombie (type 1), File 1 only: the loops that go to a destination on a slope (Zombie_GoSlopePlusLoop,
   Zombie_GoSlopeMinusLoop), the start of going around an obstacle, the lying down action (Zombie_LieDowned) and the
   starts of coming in by a door. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "vu0.h"
#include "gamedecl.h"

f32 Math_SafeSqrt(f32 x);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void Enemy_TurnTowardPoint(Thing *t, f32 *pos, s16 a);
s32 Zombie_CanChaseTarget(Thing *t);
s32 Zombie_ChooseActionByTargetHeight(Thing *t);
void Enemy_EndAction(Thing *t);

typedef struct {
    u8 pad0[0x38];
    f32 x;
    f32 y;
    f32 z;
    u8 pad44[VER(0xBDA, 0xBDA) - VER(0x44, 0x44)];
    s16 turnStep;
    u8 padBDC[0xC44 - 0xBDC];
    f32 goal[3];
    u8 padC50[0xD45 - 0xC50];
    s8 exitDir;
} DestView;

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
    u8 pad44[VER(0xC37, 0xC37) - VER(0x44, 0x44)];
    u8 flag;
    u8 padC38[0xC44 - 0xC38];
    V3 route;
    u8 padC50[0xC9A - 0xC50];
    u8 prevNode;
    u8 node;
    u8 padC9C[0xD6C - 0xC9C];
    V3 dest;
} RouteView;

/* Starts walking to the destination: the route point is the destination itself when the straight line is clear, else the next navigation point. */
void Zombie_GoAroundObstacleStart(Thing *t);

extern u8 gEnemySetsDead[];
extern u8 gEnemySetTimer[];
typedef struct {
    s16 v;
    u8 pad[0x5E];
} Row60S;
extern Row60S D_0071A04E[];
extern u8 gFrameStep;
void Enemy_ForgetTargets(Thing *t);
void Zombie_SetMotion(Thing *t, s32 motion, s8 mode);
void Zombie_SetWait();
void Enemy_SetEventCode(Thing *t, s32 a);
void Enemy_EnterState(Thing *t, s32 act, s32 step);
s32 Enemy_IsRunByThisMachine(Thing *t);
s16 sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(Thing *t, u8 a);
u16 random_number(s32 n);
extern f32 kTwoPi;
extern u8 D_0071A054[];
extern Row60S D_0071A06E[];
extern s16 D_006E56E0[];
void create_three_model_works();
s32 dispatch_interaction_update_mode_zero_through_five_adapter_candidate(s32 mode, s32 id, Thing *t);
void choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(Thing *t, s32 id);
s32 classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(u8 id);
typedef struct {
    u8 pad0[0xAB8];
    u8 active;
    u8 kind;
    u8 padABA;
    u8 arg;
    Vec3 saved;
    s32 savedYaw;
} SavedView;
void Thing_RotateVector(Thing *t, f32 *v, f32 *out);
void Zone_Trigger(f32 r, f32 *pos, Thing *t, s32 kind);
s32 unpack_linked_interaction_proxy_endpoint_bank_and_id_candidate(s32 id, u8 *bank, u8 *out, u8 *unused);
s32 resolve_interaction_pose_through_two_id_banks_candidate(s32 id, Thing *t, Vec3 *pos, s32 *yaw, s32 z);

/* Action 1, step 0xF: steps its motion and turns toward its destination until it faces it.
   File 1 only. */
void Zombie_GoSlopePlusLoop(Thing *t) {
    DestView *v = (DestView *)t;
    f32 dx;
    f32 dz;

    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (Zombie_CanChaseTarget(t) == 0 || Zombie_ChooseActionByTargetHeight(t) == 0) {
        Enemy_TurnTowardPoint(t, v->goal, v->turnStep);
        dx = v->goal[0] - v->x;
        dz = v->goal[2] - v->z;
        if (Math_SafeSqrt(dx * dx + dz * dz) <= 50.0f || v->exitDir != 1) {
            Enemy_EndAction(t);
        }
    }
}

/* Action 1, step 0x10: steps its motion and turns toward its destination the other way until it faces it.
   File 1 only. */
void Zombie_GoSlopeMinusLoop(Thing *t) {
    DestView *v = (DestView *)t;
    f32 dx;
    f32 dz;

    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (Zombie_CanChaseTarget(t) == 0 || Zombie_ChooseActionByTargetHeight(t) == 0) {
        Enemy_TurnTowardPoint(t, v->goal, v->turnStep);
        dx = v->goal[0] - v->x;
        dz = v->goal[2] - v->z;
        if (Math_SafeSqrt(dx * dx + dz * dz) <= 50.0f || v->exitDir != -1) {
            Enemy_EndAction(t);
        }
    }
}

/* Action 1, step 0x11, sub-step 0: checks whether the straight way to its destination is blocked; if it is, it
   picks the next point on the way round, then starts walking.
   File 1 only. */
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
    Zombie_SetMotionBlend(t, 8, 0);
    activate_actor_animation_track_banks(t);
    v->flag = 1;
}

/* Action 4, lying down: starts the motion, counts its timers down (starting action 4 again once the room's owner
   allows it) and, at step 3, refills its health and goes back to its saved state.
   File 1 only. */
void Zombie_LieDowned(Thing *t) {
    t->enemyFlags |= 0x201;
    t->moveFlags = 4;
    if (t->hp <= 0) {
        t->noHitTimer = 0xFF;
    }
    gEnemySetsDead[t->set * 0x60] &= 0xF7;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->posture = 2;
        Enemy_ForgetTargets(t);
        if (t->act[3] != 0) {
            Zombie_SetMotionBlend(t, 0x32, 0);
        } else {
            Zombie_SetMotion(t, 0x32, 0);
        }
        activate_actor_animation_track_banks(t);
        if (t->hp <= 0) {
            t->act[2] = 3;
        }
        break;
    case 1:
        if (t->timer1 >= 0) {
            t->timer1--;
        }
        if (Enemy_IsRunByThisMachine(t) && t->timer1 < 0) {
            gEnemySetsDead[t->set * 0x60] = 0;
            Enemy_EnterState(t, 4, 1);
        } else {
            if (--t->timer0 < 0) {
                t->act[2] = 2;
            }
        }
        tick_actor_animation_tracks_candidate(t, 0.0f);
        return;
    case 2:
        if (t->timer1 >= 0) {
            t->timer1--;
        }
        if (Enemy_IsRunByThisMachine(t)) {
            if (t->timer1 < 0) {
                gEnemySetsDead[t->set * 0x60] = 0;
                Enemy_EnterState(t, 4, 1);
                break;
            }
        }
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->act[2] = 1;
            t->timer0 = (random_number(1) % 120 + 0x3C) / gFrameStep;
        }
        break;
    case 3:
        if (Enemy_IsRunByThisMachine(t)) {
            if (gEnemySetTimer[t->set] == 0xFF) {
                gEnemySetsDead[t->set * 0x60] = 0;
                t->hp = D_0071A04E[t->set].v;
                t->prevAct[0] = t->act[0];
                t->prevAct[1] = t->act[1];
                t->act[0] = 4;
                t->act[1] = 1;
                t->act[2] = 0;
                Zombie_SetWait(t);
                Enemy_SetEventCode(t, 3);
            }
        }
        tick_actor_animation_tracks_candidate(t, 0.0f);
        break;
    case 5:
        t->act[2] = 3;
        Zombie_SetMotionBlend(t, 0x32, 0);
        t->posture = 2;
        break;
    case 6:
        t->act[2] = 1;
        t->timer1 = sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(t, t->unkC2A);
        t->timer0 = (random_number(1) % 120 + 0x3C) / gFrameStep;
        Zombie_SetMotionBlend(t, 0x32, 0);
        t->posture = 2;
        break;
    }
}

/* Action 7: places the zombie at its saved place (plus a random sideways offset), then picks its step from the door
   request waiting for it.
   File 1 only. */
void Zombie_ComeInDoorStart(Thing *t) {
    SavedView *v = (SavedView *)t;
    Vec3 off;
    s32 id;

    t->visible = 1;
    t->shadow = 0;
    if (gEnemySetsDead[t->set * 0x60] & 8) {
        create_three_model_works(t, 3);
    }
    v->active = 0;
    v->kind = 0;
    id = D_0071A054[t->set * 0x60];
    dispatch_interaction_update_mode_zero_through_five_adapter_candidate(1, id, t);
    t->rot[1] = v->savedYaw;
    *(Vec3 *)t->pos = v->saved;
    off.x = (f32)(random_number(1) % 60 - 0x1E);
    off.z = 0.0f;
    off.y = 0.0f;
    flvecRotY(&off.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
    t->pos[0] += off.x;
    t->pos[2] += off.z;
    FIELD(t, Vec3, VER(0xD48, 0xD48)) = *(Vec3 *)t->pos;
    if (v->active != 0) {
        switch (v->kind) {
        default:
            return;
        case 0:
            break;
        case 7:
            t->act[2] = 1;
            t->shadow = 1;
            FIELD(t, u8, VER(0xD7A, 0xD7A)) = 1;
            t->timer1 = D_006E56E0[D_0071A06E[t->set].v];
            Zombie_SetMotionBlend(t, 8, 0);
            activate_actor_animation_track_banks(t);
            choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(t, id);
            break;
        case 0x1A:
        case 0x29:
            switch (classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(id)) {
            case 1:
            case 6:
                t->act[2] = 1;
                t->shadow = 1;
                FIELD(t, u8, VER(0xD7A, 0xD7A)) = 1;
                t->timer1 = D_006E56E0[D_0071A06E[t->set].v];
                Zombie_SetMotionBlend(t, 8, 0);
                activate_actor_animation_track_banks(t);
                choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(t, id);
                break;
            case 5:
                t->act[2] = 2;
                Zombie_SetMotionBlend(t, 0, 0);
                activate_actor_animation_track_banks(t);
                break;
            case 4:
                t->act[2] = 3;
                FIELD(t, u8, VER(0xD7A, 0xD7A)) = 1;
                t->timer1 = 0x1E;
                Actor_StartDoorModelProgram(t, v->arg);
                Zombie_SetMotionBlend(t, 0, 0);
                activate_actor_animation_track_banks(t);
                break;
            default:
                t->act[2] = 4;
                Zombie_SetMotionBlend(t, 0x57, 0);
                break;
            }
            break;
        case 1:
        case 3:
        case 2:
        case 4:
        case 5:
        case 6:
        case 0x27:
        case 0x28:
            t->act[2] = 4;
            Zombie_SetMotionBlend(t, 0x57, 0);
            break;
        }
    }
}

f32 func_003400C0(s16 a);
f32 func_00340100(s16 a);
typedef struct {
    u8 pad0[0xAB8];
    u8 active;
    u8 kind;
    u8 padABA;
    u8 arg;
    u8 padABC[0x14];
    u8 door;
    u8 padAD1[ENM(0xD48) - 0xAD1];
    f32 goal[3];
} DoorStepView;

/* Action 7 (door): tests the zone 70 units ahead of it and picks its next step from the door request found there
   (or from the door's state when none is), then moves five units a frame toward the stored point.
   File 1 only. */
void Zombie_ChooseDoorStep(Thing *t) {
    DoorStepView *v = (DoorStepView *)t;
    Vec3 pt;
    Vec3 rot;
    f32 dx;
    f32 dz;
    s16 yaw;
    s32 status;

    FIELD(t, s8, ENM(0xC82)) = 1;
    FIELD(t, s16, 0x54A) = 4;
    pt.x = 0.0f;
    pt.y = 0.0f;
    pt.z = 70.0f;
    Thing_RotateVector(t, &pt.x, &rot.x);
    pt.x = t->pos[0] + rot.x;
    pt.y = t->pos[1] + rot.y;
    pt.z = t->pos[2] + rot.z;
    v->active = 0;
    v->kind = 0;
    Zone_Trigger(50.0f, &pt.x, t, 4);
    if (v->active != 0) {
        switch (v->kind) {
        case 0:
            Enemy_EnterState(t, 7, 3);
            return;
        case 7:
            t->act[2] = 3;
            FIELD(t, u8, ENM(0xD7A)) = 1;
            t->timer1 = 0x78 / gFrameStep;
            FIELD(t, u8, 0x32) = 0xFF;
            Zombie_SetMotionBlend(t, 8, 0);
            activate_actor_animation_track_banks(t);
            choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(t, v->door);
            break;
        case 0x1A:
        case 0x29:
            switch (classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(v->door)) {
            case 1:
            case 6:
                t->act[2] = 3;
                FIELD(t, u8, ENM(0xD7A)) = 1;
                t->timer1 = 0x78 / gFrameStep;
                FIELD(t, u8, 0x32) = 0xFF;
                Zombie_SetMotionBlend(t, 8, 0);
                activate_actor_animation_track_banks(t);
                choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(t, v->door);
                break;
            case 5:
                t->act[2] = 4;
                Zombie_SetMotionBlend(t, 0, 0);
                activate_actor_animation_track_banks(t);
                break;
            case 4:
                t->act[2] = 5;
                FIELD(t, u8, ENM(0xD7A)) = 1;
                t->timer1 = 0x1E;
                FIELD(t, u8, 0x32) = 0xFF;
                Actor_StartDoorModelProgram(t, v->arg);
                Zombie_SetMotionBlend(t, 0, 0);
                activate_actor_animation_track_banks(t);
                break;
            default:
                t->act[2] = 6;
                Zombie_SetMotionBlend(t, 0x57, 0);
                break;
            }
            break;
        case 1:
        case 3:
        case 2:
        case 4:
        case 5:
        case 6:
        case 0x27:
        case 0x28:
            t->act[2] = 6;
            Zombie_SetMotionBlend(t, 0x57, 0);
            break;
        }
    } else {
        status = classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(v->door);
        if (status == 1 || status == 6) {
            t->act[2] = 3;
            FIELD(t, u8, ENM(0xD7A)) = 1;
            t->timer1 = 0x78 / gFrameStep;
            FIELD(t, u8, 0x32) = 0xFF;
            Zombie_SetMotionBlend(t, 8, 0);
            activate_actor_animation_track_banks(t);
            choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(t, v->door);
        }
    }
    dx = v->goal[0] - t->pos[0];
    dz = v->goal[2] - t->pos[2];
    if (!(Math_SafeSqrt(dx * dx + dz * dz) <= 5.0f)) {
        yaw = func_00346C50(t->pos, v->goal);
        t->pos[0] = t->pos[0] + 5.0f * func_003400C0(yaw);
        t->pos[2] = t->pos[2] + 5.0f * func_00340100(yaw);
    }
}

/* Action 7: like Zombie_ComeInDoorStart for a linked door: first resolves where the door leads and, for the first
   kind of link, tests a zone 60 units ahead of the door pose.
   File 1 only. */
void Zombie_ComeInLinkedDoorStart(Thing *t) {
    SavedView *v = (SavedView *)t;
    u8 bank;
    u8 unused1;
    u8 unused2;
    Vec3 pt;
    Vec3 rot;
    Vec3 off;
    s32 id;

    t->visible = 1;
    t->shadow = 0;
    id = D_0071A054[t->set * 0x60];
    if (unpack_linked_interaction_proxy_endpoint_bank_and_id_candidate(id, &bank, &unused1, &unused2)) {
        if (bank != 0) {
            dispatch_interaction_update_mode_zero_through_five_adapter_candidate(1, id, t);
            t->rot[1] = v->savedYaw;
            *(Vec3 *)t->pos = v->saved;
        } else {
            if (resolve_interaction_pose_through_two_id_banks_candidate(id, t, &v->saved, &v->savedYaw, 0) == 0) {
                return;
            }
            t->rot[1] = v->savedYaw;
            *(Vec3 *)t->pos = v->saved;
            pt.x = 0.0f;
            pt.y = 0.0f;
            pt.z = 60.0f;
            Thing_RotateVector(t, &pt.x, &rot.x);
            pt.x = t->pos[0] + rot.x;
            pt.y = t->pos[1] + rot.y;
            pt.z = t->pos[2] + rot.z;
            v->active = 0;
            v->kind = 0;
            Zone_Trigger(50.0f, &pt.x, t, 4);
        }
        off.x = (f32)(random_number(1) % 60 - 0x1E);
        off.z = 0.0f;
        off.y = 0.0f;
        flvecRotY(&off.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
        t->pos[0] += off.x;
        t->pos[2] += off.z;
        FIELD(t, Vec3, VER(0xD48, 0xD48)) = *(Vec3 *)t->pos;
        if (v->active != 0) {
            switch (v->kind) {
            default:
                return;
            case 0:
                break;
            case 7:
                t->act[2] = 1;
                t->shadow = 1;
                FIELD(t, u8, VER(0xD7A, 0xD7A)) = 1;
                t->timer1 = D_006E56E0[D_0071A06E[t->set].v];
                Zombie_SetMotionBlend(t, 8, 0);
                activate_actor_animation_track_banks(t);
                choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(t, id);
                break;
            case 0x1A:
            case 0x29:
                switch (classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(id)) {
                case 1:
                case 6:
                    t->act[2] = 1;
                    t->shadow = 1;
                    FIELD(t, u8, VER(0xD7A, 0xD7A)) = 1;
                    t->timer1 = D_006E56E0[D_0071A06E[t->set].v];
                    Zombie_SetMotionBlend(t, 8, 0);
                    activate_actor_animation_track_banks(t);
                    choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(t, id);
                    break;
                case 5:
                    t->act[2] = 2;
                    Zombie_SetMotionBlend(t, 0, 0);
                    activate_actor_animation_track_banks(t);
                    break;
                case 4:
                    t->act[2] = 3;
                    FIELD(t, u8, VER(0xD7A, 0xD7A)) = 1;
                    t->timer1 = 0x1E;
                    Actor_StartDoorModelProgram(t, v->arg);
                    Zombie_SetMotionBlend(t, 0, 0);
                    activate_actor_animation_track_banks(t);
                    break;
                default:
                    t->act[2] = 4;
                    Zombie_SetMotionBlend(t, 0x57, 0);
                    break;
                }
                break;
            case 1:
            case 3:
            case 2:
            case 4:
            case 5:
            case 6:
            case 0x27:
            case 0x28:
                t->act[2] = 4;
                Zombie_SetMotionBlend(t, 0x57, 0);
                break;
            }
        }
    }
}
