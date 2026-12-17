/* BOTH GAMES | game > enemies > licker > reactions.c */
/* Shared wall-alignment turn and airborne recoil-and-fall actions for the Licker (type 0). */
// cc: mwcps2-3.0b52-030722 -O4,s -str readonly

#include "licker.h"

/* Turns toward the nearest cardinal wall or the saved reference vector before advancing to wall climb. */
// src: BEHAVIOUR (wall-alignment turn)
void Licker_TurnToSurface(Thing *t) {
    LickerReactView *v = (LickerReactView *)t;
    s16 yawDiff;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        /* @bug: yawDiff is left uninitialized if alignStep is neither 0 nor 1. */
        if (v->alignStep == 0) {
            yawDiff = probe_four_cardinal_surfaces_and_return_selected_yaw_difference_candidate(t, NULL, NULL);
        } else if (v->alignStep == 1) {
            Vec3 origin = {0};

            yawDiff = func_00346C50(v->refVec, &origin.x) - t->rot[1];
        }
        if (yawDiff != 0) {
            if (yawDiff < 0) {
                Licker_RequestMotion(t, 0xC, 0.0f);
                t->unk9A = D_0023BF7C * -0x249;
            } else {
                Licker_RequestMotion(t, 0xD, 0.0f);
                t->unk9A = D_0023BF7C * 0x249;
            }
            activate_actor_animation_track_banks((DrawObjFull *)t);
            if (yawDiff < 0) {
                yawDiff *= -1;
            }
            v->fallTimer = yawDiff / 512;
        } else {
            Licker_SetAction(t, 1, VER(0x11, 0xE));
        }
        break;
    case 1:
        if (--v->fallTimer < 0) {
            Licker_SetAction(t, 1, VER(0x11, 0xE));
        } else {
            v->rootLock = 1;
            t->rot[1] += t->unk9A;
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        break;
    case 0xA:
    case 0xB:
        tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(t);
        break;
    }
}

/* Pushes the licker horizontally away from its attacker in motion 0x28 and drops it to the floor. */
// src: BEHAVIOUR (action 3 recoil and fall)
void Licker_RecoilAndFall(Thing *t) {
    LickerReactView *v = (LickerReactView *)t;
    Thing *src;
    Vec3 delta;
    f32 height;
    f32 len;

    src = v->hitBy;
    if (src == NULL) {
        return;
    }
    v->airborne = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_00340410(&delta.x, t->pos, src->pos);
        delta.y = 0.0f;
        len = flvecCalcLength(&delta.x);
        if (len != 0.0f) {
            func_003405D0(&delta.x, &delta.x, 10.0f / len);
        } else {
            delta.z = 0.0f;
            delta.x = 0.0f;
        }
        *(Vec3 *)v->recoilVel = delta;
        v->recoilTimer = 10;
        height = t->pos[1] - (D_00239E80 + v->surfaceOfs);
        v->dropHeight = height;
        if (height == 0.0f) {
            v->dropHeight = D_00239E14;
        }
        set_ballistic_timer(t, v->dropHeight, 0.0f);
        Licker_RequestMotion(t, 0x28, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        v->recoilVel[1] -= v->gravity;
        if (--v->recoilTimer > 0) {
            func_003404F0(t->pos, t->pos, v->recoilVel);
        } else {
            t->pos[1] += v->recoilVel[1];
        }
        if (--v->fallTimer < 0) {
            v->alignStep = 0;
            reflect_entity_yaw_across_horizontal_axis_derived_from_vector_candidate((HitThing *)t, v->refVec);
            t->pos[1] = v->surfaceOfs;
            Licker_SetAction(t, 4, 0);
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        break;
    }
}

/* Interpolates clamped head-track angles toward target and updates bone 15 and 21 transforms. */
// src: BEHAVIOUR (head-track bone step)
void Licker_StepHeadTrack(Thing *t, s16 *angles) {
    LickerTrackView *v = (LickerTrackView *)t;
    Slot1468 *mdl;
    FlBone **bones;

    if (angles[2] >= 0x1800) {
        angles[2] = 0x17FF;
    }
    if (angles[2] < -0x17FF) {
        angles[2] = -0x17FF;
    }
    if (angles[0] >= 0x1800) {
        angles[0] = 0x17FF;
    }
    if (angles[0] < -0x17FF) {
        angles[0] = -0x17FF;
    }
    if (v->trackTimer == 0) {
        v->trackTimer = 1;
    }
    v->stepX = (angles[0] - v->curX) / v->trackTimer;
    v->stepZ = (angles[2] - v->curZ) / v->trackTimer;
    v->trackTimer--;
    v->curX += v->stepX;
    v->curZ += v->stepZ;
    angles[0] = v->curX;
    angles[2] = v->curZ;
    mdl = (Slot1468 *)t->model;
    bones = (FlBone **)mdl->unk820;
    angles[0] += (s16)(u16)(s16)(s32)(0.5f + 65536.0f * ((FlBone **)mdl->unk820)[15]->cur[1][0] / D_00239E18);
    angles[1] += (s16)(u16)(s16)(s32)(0.5f + 65536.0f * ((FlBone **)mdl->unk820)[15]->cur[1][1] / D_00239E18);
    angles[2] += (s16)(u16)(s16)(s32)(0.5f + 65536.0f * ((FlBone **)mdl->unk820)[15]->cur[1][2] / D_00239E18);
    func_00340310(angles[0], angles[1], angles[2], (Mat44 *)((FlBone **)mdl->unk820)[15]->local);
    flCalcTransSISub(bones[21], (f32 *)bones[4], bones[20]->cur[0][0], bones[20]->cur[0][1], bones[20]->cur[0][2]);
}

/* Steps the licker's random two-axis head-look cycle (cmd 1 starts a look, cmd 2 returns to neutral, cmd 0 holds). */
void Licker_StepRandomHeadTrack(Thing *t, s32 cmd) {
    LickerHeadCycleView *v = (LickerHeadCycleView *)t;
    s16 angles[3];
    s16 delta;

    if ((s8)cmd == 2) {
        v->trackStep = 0;
    }
    if (cmd != 0 && v->trackStep != 0) {
        return;
    }
    switch (v->trackStep) {
    case 0:
        if ((s8)cmd == 1) {
            v->trackStep++;
            v->goalX = (s16)(random_number(1) & 0xFFF) + 0xFFF;
            if (v->curZ != 0) {
                delta = ((s16)(random_number(1) & 0x1FFF)) << 1;
                v->goalZ = (v->curZ > 0) ? -delta : delta;
            } else {
                v->goalZ = ((s16)((random_number(1) & 0x1FFF) - 0xFFF)) << 1;
            }
            v->trackTimer = 4;
            angles[0] = -v->goalX;
            angles[1] = 0;
            angles[2] = v->goalZ;
            Licker_StepHeadTrack(t, angles);
        } else if ((s8)cmd == 2) {
            v->goalX = 0;
            v->goalZ = 0;
            v->trackTimer = 10;
            angles[2] = 0;
            angles[1] = 0;
            angles[0] = 0;
            Licker_StepHeadTrack(t, angles);
        } else {
            angles[0] = -v->goalX;
            angles[1] = 0;
            angles[2] = v->goalZ;
            Licker_StepHeadTrack(t, angles);
        }
        break;
    case 1:
        if (v->trackTimer == 0) {
            v->trackStep++;
            if (v->stepX > 0) {
                v->goalX = -(v->curX - 0x111);
            } else if (v->stepX < 0) {
                v->goalX = -(v->curX + 0x111);
            }
            if (v->stepZ > 0) {
                v->goalZ = v->curZ - 0x111;
            } else if (v->stepZ < 0) {
                v->goalZ = v->curZ + 0x111;
            }
            v->trackTimer = 2;
            angles[0] = -v->goalX;
            angles[1] = 0;
            angles[2] = v->goalZ;
            Licker_StepHeadTrack(t, angles);
        } else {
            angles[0] = -v->goalX;
            angles[1] = 0;
            angles[2] = v->goalZ;
            Licker_StepHeadTrack(t, angles);
        }
        break;
    case 2:
        angles[0] = -v->goalX;
        angles[1] = 0;
        angles[2] = v->goalZ;
        Licker_StepHeadTrack(t, angles);
        if (v->trackTimer == 0) {
            v->trackStep = 0;
        }
        break;
    }
}
