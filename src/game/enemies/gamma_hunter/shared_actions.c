/* BOTH GAMES | game > enemies > gamma hunter > shared_actions.c */
/* Shared idle, target chase, and knockdown recovery actions for the gamma hunter (type 23). */

#include "gamma_hunter_actions.h"

GammaMotionPair D_006D62F0 = { { { 1, 2 }, { 3, 3 } } };

Vec3 D_006D6350 = { 0.0f, 0.0f, -75.0f };

/* Cycles between the gamma hunter's base idle motion and the alternate motion pair in D_006D62F0 until its loop count
   runs out or it picks a target.
   Both games. */
void GammaHunter_IdleCycle(Thing *t) {
    GammaMotionPair pair;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->inWater != 0) {
            GammaHunter_PlayMotion(t, 3, 0.0f);
        } else {
            GammaHunter_PlayMotion(t, 0, 0.0f);
        }
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) == 2) {
            if (--t->timer1 <= 0) {
                GammaHunter_StartMoving(t);
            } else {
                t->act[2]++;
            }
        } else if (Thing_PickTarget(t, 0xFA)) {
            GammaHunter_ChooseAction(t);
        }
        break;
    case 2:
        t->act[2] = 1;
        pair = D_006D62F0;
        if (t->inWater != 0) {
            GammaHunter_PlayMotion(t, pair.m[1][t->act[3]],
                                                                                           0.0f);
        } else {
            GammaHunter_PlayMotion(t, pair.m[0][t->act[3]],
                                                                                           0.0f);
        }
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    }
}

/* Pursues the gamma hunter's target along route nodes in motion 6 (or 5 in water) until its timer expires, it closes
   within 120 units, or its water flag changes.
   Both games. */
void GammaHunter_ChaseTarget(Thing *t) {
    if (t->timer2 < 0x7FFF) {
        t->timer2++;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->inWater != 0) {
            GammaHunter_PlayMotion(t, 5, 0.0f);
        } else {
            GammaHunter_PlayMotion(t, 6, 0.0f);
        }
        activate_actor_animation_track_banks((DrawObjFull *)t);
        if (gNavNodeCount > 0) {
            if (t->prevAct[0] != 1 || t->prevAct[1] != 4) {
                Enemy_UpdateChaseGoal(t, 0);
            } else {
                Enemy_UpdateChaseGoal(t, 1);
            }
        }
        break;
    case 1:
        if (--t->timer1 < 0) {
            GammaHunter_ChooseAction(t);
        } else if (t->targetDist < 120.0f) {
            GammaHunter_ChooseAction(t);
        } else if ((t->motion == 6 && t->inWater != 0) || (t->motion == 5 && t->inWater == 0)) {
            t->act[2] = 0;
        } else if (gNavNodeCount > 0) {
            t->rot[1] += S16_ClampAbs(func_00346C50(t->pos, t->goalPos) - t->rot[1], t->turnSpeed2);
            Enemy_UpdateChaseGoal(t, 1);
            GammaHunter_CheckWaterEdge(t);
        } else {
            t->rot[1] += S16_ClampAbs(t->targetAngle, t->turnSpeed2);
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, gEnemySpeeds[t->speedRow][1]);
        break;
    }
}

/* Chooses the knockdown motion by hit side and whether the hunter is in water. Past frame 30 it aligns
   the hunter to the floor. When the motion ends, it enters the down or dead step of action 4.
   Both games. */
void GammaHunter_FinishFall(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->inWater != 0) {
            if (t->hitWhere == 0) {
                GammaHunter_PlayMotion(t, 0x27, 0.0f);
            } else {
                GammaHunter_PlayMotion(t, 0x28, 0.0f);
            }
        } else {
            if (t->hitWhere == 0) {
                GammaHunter_PlayMotion(t, 0x25, 0.0f);
            } else {
                GammaHunter_PlayMotion(t, 0x26, 0.0f);
            }
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            if (t->hp > 0) {
                if (t->inWater != 0) {
                    GammaHunter_StartAction(t, 4, 6);
                } else if (t->hitWhere == 0) {
                    GammaHunter_StartAction(t, 4, 0);
                } else {
                    GammaHunter_StartAction(t, 4, 3);
                }
            } else {
                if (t->inWater != 0) {
                    GammaHunter_StartAction(t, 4, 8);
                } else if (t->hitWhere == 0) {
                    GammaHunter_StartAction(t, 4, 2);
                } else {
                    GammaHunter_StartAction(t, 4, 5);
                }
            }
        } else if (t->motionTracks[0].frame > 30.0f) {
            GammaHunter_AlignToFloor(t, 1);
        }
        break;
    }
}

/* Action 3, step 3: launches the gamma hunter backward from its attacker along a ballistic arc until it reaches the
   floor or water bed, then plays its landing motion and enters action 4 (or action 1 in water when alive).
   Both games. */
void GammaHunter_KnockbackFlyStep(GammaBallisticView *t) {
    Vec3 dir;
    Vec3 drift;
    Thing *src = t->e.attacker;
    f32 len;
    f32 floorY;
    u8 floorKind;

    if (src == NULL) {
        return;
    }
    t->e.noFloor = 1;
    switch (t->e.act[2]) {
    case 0:
        t->e.act[2]++;
        t->e.rot[1] = Enemy_GetBearingToPlayer((Thing *)t, src->kind);
        t->e.pos[1] += 70.0f;
        PointToPoint(&dir.x, t->e.pos, src->pos);
        dir.y = 0.0f;
        len = flvecCalcLength(&dir.x);
        if (len != 0.0f) {
            Vec3_Scale(&dir.x, &dir.x, 10.0f / len);
        } else {
            dir.z = 0.0f;
            dir.x = 0.0f;
        }
        *(Vec3 *)t->pullVel = dir;
        t->grav = gFrameStep;
        t->e.timer3 = 10;
        GammaHunter_PlayMotion((Thing *)t, 0x29, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        floorKind = t->e.floorKind;
        floorY = t->e.floorY;
        if (t->e.inWater != 0) {
            f32 waterFloor = t->e.waterY - 135.0f;

            if (floorKind == 0xFF) {
                floorY = waterFloor;
            } else {
                floorY = (floorY < waterFloor) ? waterFloor : floorY;
            }
        }
        t->pullVel[1] -= t->grav;
        if (--t->e.timer3 > 0) {
            func_003404F0(t->e.pos, t->e.pos, t->pullVel);
        } else {
            t->e.pos[1] += t->pullVel[1];
        }
        if (floorY < t->e.pos[1] + t->e.rootMove[1]) {
            break;
        }
        if (t->e.inWater != 0) {
            t->e.act[2] = 3;
            if (t->e.hp > 0) {
                drift = D_006D6350;
                t->e.pos[1] = floorY - 15.0f;
                t->e.timer1 = 16 / gFrameStep;
                flvecRotY(&drift.x, kTwoPi * (f32)(s32)(u16)t->e.rot[1] / 65536.0f);
                t->pullVel[0] = drift.x / (f32)t->e.timer1;
                t->pullVel[2] = drift.z / (f32)t->e.timer1;
                t->pullVel[1] = ((t->e.waterY - 135.0f) - t->e.pos[1]) / (f32)t->e.timer1;
                GammaHunter_PlayMotion((Thing *)t, 0x2B, 0.0f);
            } else {
                t->e.pos[1] = floorY;
                GammaHunter_PlayMotion((Thing *)t, 0x33, 142.0f);
            }
        } else {
            t->e.act[2] = 2;
            t->e.pos[1] = floorY;
            GammaHunter_PlayMotion((Thing *)t, 0x2A, 0.0f);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            if (t->e.hp > 0) {
                GammaHunter_StartAction((Thing *)t, 4, 0);
            } else {
                GammaHunter_StartAction((Thing *)t, 4, 2);
            }
        }
        GammaHunter_AlignToFloor((Thing *)t, 1);
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            if (t->e.hp > 0) {
                GammaHunter_StartAction((Thing *)t, 1, 0);
            } else {
                GammaHunter_StartAction((Thing *)t, 4, 6);
            }
        }
        if (t->e.hp > 0 && --t->e.timer1 > 0) {
            func_003404F0(t->e.pos, t->e.pos, t->pullVel);
        }
        break;
    }
}

/* Glides the gamma hunter over 20 frames to slideEnd/slideHeading while matching land or water motion.
   Both games. */
// src: BEHAVIOUR (action 0, network glide)
void GammaHunter_GlideToSavedSpot(Thing *t) {
    t->moveFlags = 5;
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->slideTime = 20;
        t->slideStep[0] /= t->slideTime;
        t->slideStep[1] /= t->slideTime;
        t->slideStep[2] /= t->slideTime;
        t->slideTurn /= t->slideTime;
        if (t->inWater != 0) {
            GammaHunter_PlayMotion(t, 5, 0.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        } else if (t->unkCCA[0] != 0) {
            GammaHunter_PlayMotion(t, 6, 0.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        } else {
            GammaHunter_PlayMotion(t, 4, 0.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        if ((t->motion == 4 || t->motion == 6) && t->inWater != 0) {
            GammaHunter_PlayMotion(t, 5, 0.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        } else if (t->motion == 5 && t->inWater == 0) {
            if (t->unkCCA[0] != 0) {
                GammaHunter_PlayMotion(t, 6, 0.0f);
                activate_actor_animation_track_banks((DrawObjFull *)t);
            } else {
                GammaHunter_PlayMotion(t, 4, 0.0f);
                activate_actor_animation_track_banks((DrawObjFull *)t);
            }
        }
        func_003404F0(t->pos, t->slideStep, t->pos);
        t->rot[1] += t->slideTurn;
        if (--t->slideTime <= 0) {
            *(Vec3 *)t->pos = *(Vec3 *)t->slideEnd;
            t->rot[1] = t->slideHeading;
            t->act[0] = t->slideAct[0];
            t->act[1] = t->slideAct[1];
            t->act[2] = t->slideAct[2];
            t->act[3] = t->slideAct[3];
            t->timer0 = t->unkCC6;
            t->timer1 = t->unkCC8;
        }
        break;
    }
}
