/* BOTH GAMES | game > enemies > gamma hunter > actions.c */
/* Route-walk and water-edge transition helpers for the File 1 gamma hunter (type 23). */

#include "gamma_hunter_actions.h"

Vec3 D_006D6320 = { 0.0f, 0.0f, -75.0f };

Vec3 D_006D6330 = { 0.0f, 0.0f, -117.6f };

Vec3 D_006D6340 = { 0.0f, 0.0f, -117.6f };

/* Y and Z scales selected by the movement variant. */
GammaScaleTable D_006D6360 = { {
    { 1.0f, 1.0f },
    { 0.75f, 5.0f / 3.0f },
    { 1.8f, 1.0f },
    { 1.55f, 5.0f / 3.0f },
    { 2.5f, 1.0f },
    { 2.5f, 5.0f / 3.0f },
} };

#ifndef VERSION_F2
Vec3 D_006D6390 = { 0.0f, 20.0f, -50.0f };

Vec3 D_006D63A0 = { 0.0f, 20.0f, 50.0f };
#endif

Vec3 D_006D63B0 = { 0.0f, 500.0f, 200.0f };

#ifndef VERSION_F2
typedef struct {
    s16 unk0;
    s16 unk2;
    s16 frame;
} ThingMotion6;
#endif

#ifndef VERSION_F2
/* Caterpillar, type 10. */
ThingMotion6 D_006D6430[16] = {
    { 0, 0, 100 }, { 0, 0, 101 }, { 0, 0, 102 }, { 0, 0, 103 },
    { 0, 0, 110 }, { 0, 0, 200 }, { 0, 0, 300 }, { 0, 0, 301 },
    { 0, 0, 302 }, { 0, 0, 303 }, { 0, 0, 304 }, { 0, 0, 305 },
    { 0, 0, 306 }, { 0, 0, 307 }, { 0, 0, 111 }, { 0, 0, 112 },
};
#endif

#ifndef VERSION_F2
typedef struct {
    f32 off[3];
    f32 radius;
    s32 bone;
} ActorHitSphere;
#endif

#ifndef VERSION_F2
ActorHitSphere D_006D63C0[] = {
    { { 0.0f, 20.0f, 0.0f }, 30.0f, 0 },
    { { 0.0f,  0.0f, 0.0f }, -1.0f, 0 },
};

ActorHitSphere D_006D63F0[] = {
    { { 0.0f, 0.0f, 0.0f },  0.0f, 0 },
    { { 0.0f, 0.0f, 0.0f }, -1.0f, 0 },
};

Vec4f D_006D6420 = { { 0.0f, 0.0f, 0.0f, 30.0f } };
#endif

/* When the gamma hunter touches a wall while following a route, probes the floor ahead and at its route goal and
   switches to step 6 (or step 7 at node 0xC in scenario 0x29, room 0xA) to cross into or out of water.
   File 2 has no special case for room 10 of scenario 0x29.
   Both games. */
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
#ifdef VERSION_F1 /* File 2 has no special case for this room of scenario 0x29 */
    if (gOptionsScenario[0] == 0x29 && gOptionsScenario[1] == 0xA && t->inWater != 0 && t->nextNode == 0xC) {
        GammaHunter_StartAction(t, 1, 7);
        return;
    }
#endif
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


#ifdef VERSION_F1
extern Vec3 D_006D6390;         /* the floor probe behind it */
extern Vec3 D_006D63A0;         /* the floor probe in front */
extern f32 kTinyX;

/* Pitches the gamma hunter to the floor under it while it is hurt or down (actions 3 and 4) out of the water: the
   floor height behind and in front gives the slope. Mode 0 sets the pitch at once; mode 1 turns it 200 a frame
   towards the slope and mode 2 turns it 200 a frame back to level. Level when either probe misses the floor, or the
   heights differ by under 10 or over 99 without a slope (kind 1) under it.
   File 1 only. */
void GammaHunter_AlignToFloor(Thing *t, s32 mode) {
    u8 kindA;
    u8 kindB;
    Vec3 probeA;
    Vec3 probeB;
    Vec3 flat;
    Vec3 offA = D_006D6390;
    Vec3 offB = D_006D63A0;
    s16 pitch;

    if (t->inWater != 0 || (t->act[0] != 3 && t->act[0] != 4)) {
        t->rot[0] = 0;
        return;
    }
        flvecRotY(&offA.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
        func_003404F0(&probeA.x, &offA.x, t->pos);
        probeA.y = Coll_GetFloorHeight(&probeA.x, &kindA, 0xFF);
        flvecRotY(&offB.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
        func_003404F0(&probeB.x, &offB.x, t->pos);
        probeB.y = Coll_GetFloorHeight(&probeB.x, &kindB, 0xFF);
        if (kindA > 1 || kindB > 1) {
            t->rot[0] = 0;
            return;
        }
        {
            f32 diff = flAbs(probeA.y - probeB.y);

            if (kindA != 1 && kindB != 1 && (diff < 10.0f || !(diff <= 99.0f))) {
                t->rot[0] = 0;
                return;
            }
        }
        flat.x = probeB.x;
        flat.y = probeA.y;
        flat.z = probeB.z;
        {
            f32 horiz = flvecCalcDistance(&probeA.x, &flat.x);
            f32 hyp = flvecCalcDistance(&probeA.x, &probeB.x);
            f32 angle;

            if (hyp == 0.0f) {
                hyp = kTinyX;
            }
            angle = flArcCos(horiz / hyp);
            if (probeA.y <= probeB.y) {
                pitch = -(s16)((s16)(0.5f + 65536.0f * angle / kTwoPi) & 0xFFFF);
            } else {
                pitch = (s16)((s16)(0.5f + 65536.0f * angle / kTwoPi) & 0xFFFF);
            }
            if ((s8)mode == 1) {
                if (probeA.y < probeB.y) {
                    t->rot[0] -= 200;
                    if (t->rot[0] < pitch) {
                        t->rot[0] = pitch;
                    }
                } else if (!(probeA.y <= probeB.y)) {
                    t->rot[0] += 200;
                    if (t->rot[0] > pitch) {
                        t->rot[0] = pitch;
                    }
                } else {
                    t->rot[0] = 0;
                }
            } else if ((s8)mode == 2) {
                if (probeA.y < probeB.y) {
                    t->rot[0] += 200;
                    if (t->rot[0] > 0) {
                        t->rot[0] = 0;
                    }
                } else if (!(probeA.y <= probeB.y)) {
                    t->rot[0] -= 200;
                    if (t->rot[0] < 0) {
                        t->rot[0] = 0;
                    }
                } else {
                    t->rot[0] = 0;
                }
            } else {
                t->rot[0] = pitch;
            }
        }
}
#endif
/* match: inline return keeps py/pz temporaries ordered identically to the retail register allocation.
   Both games. */
static inline f32 Gamma_F32Val(f32 v) {
    return v;
}

/* Scales and rotates rootMove into vel for the active action/step and advances pos.
   Both games. */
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
#ifndef VERSION_F2 /* File 2 does not stretch step 7 */
    } else if (t->act[0] == 1 && t->act[1] == 7) {
        flmatMakeScale(scaleMat, 1.0f, 2.5f, 1.0f);
        flmatMul33_2(rotMat, scaleMat);
#endif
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
   Both games. */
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
#ifdef VERSION_F2
            if (t->act[0] == 1 && t->act[1] == 6) { /* File 2 has no swim step 7 */
#else
            if (t->act[0] == 1 && (t->act[1] == 6 || t->act[1] == 7)) {
#endif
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
            t->pos[1] = VER_LABEL(gh->savedFloorY, FIELD(t, f32, 0xD18));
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

#ifdef VERSION_F1
/* Checks where the gamma hunter and its target stand relative to the water and starts its jump out of the water
   (action 2, step 0 or 1) or into/across the room (action 1, step 6) when the geometry allows it.
   File 1 only. */
s32 GammaHunter_TryStartWaterJump(Thing *t) {
    Vec3 to;
    s32 hit;
    GammaTargetView *target = t->target;
    s32 started = 0;
    s8 targetWhere;
    s32 blockedRoom;

    if (target == NULL) {
        return 0;
    }
    if (t->targetAngle >= 0x4001 || t->targetAngle < -0x4000) {
        return 0;
    }
    if (target->climbKind == 0x31) {
        targetWhere = 2;
    } else if (target->c.inWater != 0 && target->c.floorKind == 3) {
        targetWhere = 1;
    } else {
        targetWhere = 0;
    }
    if (t->inWater != 0 && targetWhere != 1) {
        if (t->targetDist < 200.0f) {
            f32 dy = target->c.pos[1] - t->waterY;
            blockedRoom = 0;
            if (target->c.status & 0x2000000) {
                return 0;
            }
            if (gOptions.scenario == 0x29 && gOptions.room == 6) {
                blockedRoom = 1;
            }
            if (gOptions.scenario == 0x29 && gOptions.room == 0xA) {
                GammaHunter_StartAction(t, 2, 0);
                started = 1;
            } else if (dy > 50.0f && !blockedRoom) {
                GammaHunter_StartAction(t, 2, 0);
                started = 1;
            } else if (dy < 50.0f) {
                if (!(target->c.status & 0x800000)) {
                    GammaHunter_StartAction(t, 2, 1);
                    started = 1;
                }
            }
        } else if (t->timer2 > 360 / gFrameStep) {
            GammaHunter_StartAction(t, 1, 6);
            started = 1;
        }
    } else if (t->inWater == 0 && targetWhere == 1) {
        if (!(t->targetAngle >= 0x2000 || t->targetAngle <= -0x2000)) {
            to = *(Vec3 *)target->c.pos;
            to.y = t->pos[1];
            Coll_IsBlockedOnGrid0(t->pos, &to.x, 0x20FFFF, 0, &hit);
            if (hit & 0x848) {
                GammaHunter_StartAction(t, 1, 6);
                started = 1;
            }
        }
    } else if (t->inWater == 0) {
        if (t->timer2 > 120 / gFrameStep && t->targetDist > 200.0f && (random_number(1) & 1)) {
            GammaHunter_StartAction(t, 1, 6);
            started = 1;
        }
    } else if (t->inWater == 0 && targetWhere == 0 && ((GammaWaterJumpView *)t)->canJump != 0) {
        if (!(flAbs(target->c.pos[1] - t->pos[1]) < 50.0f) &&
            !(t->targetAngle >= 0x2000 || t->targetAngle <= -0x2000)) {
            GammaHunter_StartAction(t, 1, 6);
            started = 1;
        }
    }
    return started;
}
#endif


/* Runs the 5-step standing grab-and-swallow sequence in motions 0x14..0x17.
   File 2 also sets status bit 0x2000.
   Both games. */
// src: BEHAVIOUR (action 2, step 4 standing swallow)
void GammaHunter_GrabSwallowFront(Thing *t) {
    Thing *target = t->target;
    Vec3 ofs;

    if (target == NULL) {
        return;
    }
    t->moveFlags |= 0xC;
#ifdef VERSION_F2
    t->unkC94 |= 0x2000; /* File 2 also sets status bit 0x2000 */
#endif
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
   File 2 also sets status bit 0x2000.
   Both games. */
// src: BEHAVIOUR (action 2, step 6 leaping swallow)
void GammaHunter_GrabSwallowJump(Thing *t) {
    Thing *target = t->target;
    Vec3 ofs;

    if (target == NULL) {
        return;
    }
    t->moveFlags |= 0xC;
    t->noFloor = 1;
#ifdef VERSION_F2
    t->unkC94 |= 0x2000; /* File 2 also sets status bit 0x2000 */
#endif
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
   File 2 also sets status bit 0x2000.
   Both games. */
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
#ifdef VERSION_F2
    t->unkC94 |= 0x2000; /* File 2 also sets status bit 0x2000 */
#endif
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        GammaHunter_PlayMotion(t, 0x11, 18.0f);
        if (Grid_ShortenSegment(
                t->pos, target->pos, hitPos, normal1, -1, 0, &hitFlags) == 0) {
            return;
        }
        Vec3_Scale(probe, normal1, 200.0f);
        func_003404F0(probe, probe, target->pos);
        if (Grid_ShortenSegment(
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

#ifdef VERSION_F1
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
#endif
