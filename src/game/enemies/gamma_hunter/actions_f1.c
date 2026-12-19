/* FILE 1 ONLY | game > enemies > gamma hunter > actions_f1.c */
/* Route-walk and water-edge transition helpers for the File 1 gamma hunter (type 23). */

#include "gamma_hunter_actions.h"

/* Walks or swims along the gamma hunter's route in motion 4 or 5 until its timer expires, a target comes in range, its
   water flag changes, or it touches a wall when the room has no routes.
   File 1 only. */
void GammaHunter_WalkRoute(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->inWater != 0) {
            GammaHunter_PlayMotion(t, 5, 0.0f);
        } else {
            GammaHunter_PlayMotion(t, 4, 0.0f);
        }
        activate_actor_animation_track_banks((DrawObjFull *)t);
        if (gNavNodeCount > 0) {
            if (t->prevAct[0] != 1 || t->prevAct[1] != 1) {
                Enemy_UpdateRouteGoal(t, 0, t->routeGroup);
            } else {
                Enemy_UpdateRouteGoal(t, 1, t->routeGroup);
            }
        }
        break;
    case 1:
        if (--t->timer1 < 0) {
            GammaHunter_StartMoving(t);
        } else if (Thing_PickTarget(t, 0xFA)) {
            GammaHunter_ChooseAction(t);
        } else if ((t->motion == 4 && t->inWater != 0) || (t->motion == 5 && t->inWater == 0)) {
            t->act[2] = 0;
        } else if (gNavNodeCount > 0) {
            Enemy_UpdateRouteGoal(t, 1, t->routeGroup);
            t->rot[1] += S16_ClampAbs(func_00346C50(t->pos, t->goalPos) - t->rot[1], 0xB6);
            GammaHunter_CheckWaterEdge(t);
        } else if (t->wallFlags != 0) {
            GammaHunter_StartAction(t, 1, 2);
            return;
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, gEnemySpeeds[t->speedRow][0]);
        break;
    }
}

/* When the gamma hunter touches a wall while following a route, probes the floor ahead and at its route goal and
   switches to step 6 (or step 7 at node 0xC in scenario 0x29, room 0xA) to cross into or out of water.
   File 1 only. */
void GammaHunter_CheckWaterEdge(Thing *t) {
    Vec3 probe;
    Vec3 off = D_006D63B0;
    u8 kindGoal;
    u8 kindAhead;
    s16 diff;

    if (t->wallFlags == 0) {
        return;
    }
    probe = t->goalPosVec;
    probe.y += 500.0f;
    Coll_GetFloorHeight(&probe.x, &kindGoal, 0x81);
    flvecRotY(&off.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
    func_003404F0(&probe.x, &off.x, t->pos);
    Coll_GetFloorHeight(&probe.x, &kindAhead, 0x81);
    diff = func_00346C50(t->pos, t->goalPos) - t->rot[1];
    if (gOptionsScenario[0] == 0x29 && gOptionsScenario[1] == 0xA && t->inWater != 0 && t->nextNode == 0xC) {
        GammaHunter_StartAction(t, 1, 7);
        return;
    }
    if (t->inWater == 0 && kindGoal == 0x81 && kindAhead == 0x81) {
        if (!(diff >= 0x2000 || diff <= -0x2000)) {
            GammaHunter_StartAction(t, 1, 6);
        }
    } else if (t->inWater != 0 && kindGoal != 0x81 && kindAhead != 0x81) {
        if (!(diff >= 0x2000 || diff <= -0x2000)) {
            GammaHunter_StartAction(t, 1, 6);
        }
    }
}

/* match: inline return keeps py/pz temporaries ordered identically to the retail register allocation.
   File 1 only. */
static inline f32 Gamma_F32Val(f32 v) {
    return v;
}

/* Scales and rotates rootMove into vel for the active action/step and advances pos.
   File 1 only. */
// src: BEHAVIOUR (root-motion step)
void GammaHunter_ApplyRootMotion(Thing *t) {
    f32 py;
    f32 pz;
    GammaScaleTable scaleTbl = D_006D6360;
    f32 rotMat[16];
    f32 scaleMat[16];

    flmatInit(rotMat);
    func_00340310(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)rotMat);
    if (t->act[0] == 1 && t->act[1] == 6) {
        flmatMakeScale(scaleMat, 1.0f, scaleTbl.s[t->unkC37][0], scaleTbl.s[t->unkC37][1]);
        flmatMul33_2(rotMat, scaleMat);
    } else if (t->act[0] == 1 && t->act[1] == 7) {
        flmatMakeScale(scaleMat, 1.0f, 2.5f, 1.0f);
        flmatMul33_2(rotMat, scaleMat);
    } else if (t->act[0] == 2 && t->act[1] == 0) {
        flmatMakeScale(scaleMat, 1.0f, t->unkC40, 1.0f);
        flmatMul33_2(rotMat, scaleMat);
    } else if (!(t->moveFlags & 8)) {
        flmatMakeScale(scaleMat, t->scale[0], t->scale[1], t->scale[2]);
        flmatMul33_2(rotMat, scaleMat);
    }
    t->moveFlags &= ~8;
    flvecApplyMat33(t->vel, t->rootMove, rotMat);
    t->vel[0] *= t->moveScale;
    t->vel[1] *= t->moveScale;
    t->vel[2] *= t->moveScale;
    t->pos[0] += t->vel[0];
    py = Gamma_F32Val(t->pos[1]);
    t->pos[1] = py + t->vel[1];
    pz = Gamma_F32Val(t->pos[2]);
    t->pos[2] = pz + t->vel[2];
}

/* Probes floor and water surfaces below the hunter and updates its water posture and collision sphere.
   File 1 only. */
// src: BEHAVIOUR (water/floor probe)
void GammaHunter_UpdateWaterFloor(Thing *t) {
    GammaHunterView *gh = (GammaHunterView *)t;
    Vec3 probe;
    u8 waterKind;

    if (t->act[0] != 0 && (t->act[0] != 2 || t->act[2] == 0)) {
        t->floorY = Coll_GetFloorHeight(t->pos, &t->floorKind, 0xFF);
        probe = *(Vec3 *)t->pos;
        probe.y += 500.0f;
        t->waterY = Coll_GetFloorHeight(&probe.x, &waterKind, 0x81);
        if (waterKind == 0x81 && t->floorKind == 3) {
            t->noFloor = 1;
            t->inWater = 1;
            if (t->act[0] == 1 && (t->act[1] == 6 || t->act[1] == 7)) {
                return;
            }
            if (t->act[0] == 3 && t->act[1] == 3) {
                return;
            }
            t->pos[1] = t->waterY - 135.0f;
            t->castsShadow = 0;
            t->unkC38 = 0x81;
        } else if ((waterKind != 0x81 && t->floorKind == 3) || t->floorKind == 0xFF) {
            t->noFloor = 1;
            t->pos[1] = gh->savedFloorY;
        } else {
            t->inWater = 0;
            t->castsShadow = 1;
            t->unkC38 = 0;
        }
        t->unkC70 = *(ThingVec4 *)D_0023AB70[t->inWater];
        *(ThingVec4 *)t->sphere = t->unkC70;
        *(ThingVec4 *)t->prevSphere = *(ThingVec4 *)t->sphere;
    }
}

/* Runs the 5-step standing grab-and-swallow sequence in motions 0x14..0x17.
   File 1 only. */
// src: BEHAVIOUR (action 2, step 4 standing swallow)
void GammaHunter_GrabSwallowFront(Thing *t) {
    Thing *target = t->target;
    Vec3 ofs;

    if (target == NULL) {
        return;
    }
    t->moveFlags |= 0xC;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        GammaHunter_PlayMotion(t, 0x14, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        ofs = D_006D6330;
        flvecRotY(&ofs.x, kTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
        t->pos[0] = target->pos[0] + ofs.x;
        t->pos[2] = target->pos[2] + ofs.z;
        t->timer1 = 4;
        break;
    case 1:
        if (t->grabAnswer == 6) {
            t->act[2] = 4;
            GammaHunter_PlayMotion(t, 0x17, 10.0f);
        } else if (t->grabAnswer == 4 || target->motionKind != 0xB0) {
            t->act[2] = 3;
            GammaHunter_PlayMotion(t, 0x16, 0.0f);
        } else if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) == 2 && --t->timer1 <= 0) {
            t->act[2]++;
            target->grabAnswer = 99;
        }
        break;
    case 2:
        t->act[2]++;
        GammaHunter_PlayMotion(t, 0x15, 0.0f);
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            GammaHunter_StartAction(t, 1, 3);
        }
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            GammaHunter_StartAction(t, 4, 1);
        }
        break;
    }
    if (t->act[0] != 2) {
        t->timer0 = 360 / gFrameStep;
    }
}

/* Runs the 5-step leaping grab-and-swallow sequence in motions 0x19..0x1C.
   File 1 only. */
// src: BEHAVIOUR (action 2, step 6 leaping swallow)
void GammaHunter_GrabSwallowJump(Thing *t) {
    Thing *target = t->target;
    Vec3 ofs;

    if (target == NULL) {
        return;
    }
    t->moveFlags |= 0xC;
    t->noFloor = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        GammaHunter_PlayMotion(t, 0x19, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        ofs = D_006D6340;
        flvecRotY(&ofs.x, kTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
        t->pos[0] = target->pos[0] + ofs.x;
        t->pos[2] = target->pos[2] + ofs.z;
        t->timer1 = 4;
        break;
    case 1:
        if (t->grabAnswer == 6) {
            t->act[2] = 4;
            GammaHunter_PlayMotion(t, 0x1C, 10.0f);
        } else if (t->grabAnswer == 4 || target->motionKind != 0xB0) {
            t->act[2] = 3;
            GammaHunter_PlayMotion(t, 0x1B, 0.0f);
        } else if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) == 2 && --t->timer1 <= 0) {
            t->act[2] = 2;
            target->grabAnswer = 99;
        }
        break;
    case 2:
        t->act[2]++;
        GammaHunter_PlayMotion(t, 0x1A, 0.0f);
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            GammaHunter_StartAction(t, 1, 3);
        }
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            GammaHunter_StartAction(t, 4, 7);
        }
        break;
    }
    if (t->act[0] != 2) {
        t->timer0 = 180 / gFrameStep;
    }
}

/* Action 2, step 2. Traces wall clearance behind its target, pulls into alignment over 5 ticks in motion 0x11, then
   retreats into the water in motion 0x12 before resuming action 1 or 3 by health.
   File 1 only. */
void GammaHunter_StepSwallowPull(Thing *t) {
    GammaPullView *gh = (GammaPullView *)t;
    Thing *target = t->target;
    f32 hitPos[3];
    f32 normal1[4];
    f32 probe[4];
    f32 normal2[4];
    union {
        Vec3 v;
        f32 q[4];
    } ofs;
    s32 hitFlags;

    if (target == NULL) {
        return;
    }
    t->moveFlags |= 0xC;
    t->noFloor = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        GammaHunter_PlayMotion(t, 0x11, 18.0f);
        if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(
                t->pos, target->pos, hitPos, normal1, -1, 0, &hitFlags) == 0) {
            return;
        }
        Vec3_Scale(probe, normal1, 200.0f);
        func_003404F0(probe, probe, target->pos);
        if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(
                target->pos, probe, hitPos, normal2, -1, 0, &hitFlags) == 0) {
            return;
        }
        Vec3_Scale(probe, normal1, 50.0f);
        gh->pullVel[0] = (hitPos[0] + probe[0] - t->pos[0]) / 5.0f;
        gh->pullVel[2] = (hitPos[2] + probe[2] - t->pos[2]) / 5.0f;
        t->timer1 = 5;
        break;
    case 1:
        t->moveFlags |= 1;
        if (--t->timer1 >= 0) {
            t->pos[0] += gh->pullVel[0];
            t->pos[2] += gh->pullVel[2];
        }
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++;
        }
        break;
    case 2:
        t->act[2]++;
        t->timer1 = 16 / gFrameStep;
        ofs.v = D_006D6320;
        flvecRotY(&ofs.v.x, kTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
        gh->pullVel[0] = ofs.v.x / (f32)t->timer1;
        gh->pullVel[2] = ofs.v.z / (f32)t->timer1;
        gh->pullVel[1] = (t->waterY - 135.0f - t->pos[1]) / (f32)t->timer1;
        GammaHunter_PlayMotion(t, 0x12, 0.0f);
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            if (t->hp > 0) {
                GammaHunter_StartAction(t, 1, 3);
            } else {
                GammaHunter_StartAction(t, 3, 2);
            }
        }
        if (--t->timer1 >= 0) {
            func_003404F0(t->pos, t->pos, gh->pullVel);
        }
        break;
    }
}

/* Applies incoming hit damage, hit-quadrant flag, sound, target rebind, and recoil or knockback slot state to the
   gamma hunter.
   File 1 only. */
s32 GammaHunter_TakeHit(Thing *t) {
    Thing *hit;
    s8 res;
    u8 act0;

    hit = Enemy_FindAttacker(t);
    t->partner = hit;
    if (t->grabAnswer == 1) {
        t->grabAnswer = 0;
        hit->grabAnswer = 6;
    }
    t->hitWhere = ((u32)(u16)(Thing_GetPlayerAngleFromFacing(t, (s8)hit->kind) + 0x4000)) >> 15;
    gHitEffects[t->hitKind](t, 0x17);
    request_spatial_actor_sound_bank12(t, 6, 0);
    if (t->damage > 0) {
        clear_class_zero_actor_d2c_word_candidate((DrawObjFull *)hit);
    }
    res = Enemy_ApplyHitDamage(t, hit, 1000);
    if (res == 1) {
        gEnemySets[t->set].dead = 1;
    } else if (res == 2) {
        gEnemySets[t->set].dead = 2;
    }
    if (res != 0) {
        t->hitStrength = 2;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    if (t->hp > 0) {
        Enemy_SwitchTargetToAttacker(t, t->unkC24);
    }
    act0 = t->act[0];
    if (act0 == 2) {
        t->contactFlags |= 1;
        if (t->act[1] == 2 || t->act[1] == 4 || t->act[1] == 6) {
            if (t->act[2] < 2) {
                if (t->found != NULL) {
                    ((Thing *)t->found)->grabAnswer = 6;
                }
                t->grabAnswer = 6;
                Net_ReportHit((DrawObjFull *)t);
                return 0;
            }
            Knockback_StartRandomPair(D_0023A830, (Knock *)t->unkCD8);
            return 2;
        }
        if (t->act[1] == 0) {
            t->act[0] = 3;
            t->act[1] = 3;
        } else {
            t->act[0] = 3;
            t->act[1] = t->hitStrength;
        }
    } else if (act0 == 3) {
        if (res != 0 && (t->act[1] == 0 || t->act[1] == 1)) {
            t->act[0] = 3;
            t->act[1] = 2;
        } else {
            Knockback_StartRandomPair(D_0023A830, (Knock *)t->unkCD8);
            return 2;
        }
    } else if (act0 == 4) {
        if (res == 1 && (t->act[1] == 0 || t->act[1] == 3 || t->act[1] == 6)) {
            t->act[0] = 4;
            t->act[1] += 2;
        } else if (res == 1 && (t->act[1] == 1 || t->act[1] == 4 || t->act[1] == 7)) {
            t->act[0] = 3;
            t->act[1] = 2;
        } else {
            Knockback_StartRandomPair(D_0023A830, (Knock *)t->unkCD8);
            return 2;
        }
    } else if (t->act[1] == 6 || t->act[1] == 7) {
        t->act[0] = 3;
        t->act[1] = 3;
    } else {
        t->act[0] = 3;
        t->act[1] = t->hitStrength;
    }
    t->act[2] = 0;
    t->act[3] = 0;
    return 1;
}
