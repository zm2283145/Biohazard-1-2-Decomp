// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > enemies > zombie > actions.c */
/* Detour approach, enemy-set offset hold, stand-up, and slope idle actions for the File 1 zombie (types 0 and 1). */

#include "zombie_f1.h"

#ifdef VERSION_F2
/* File 2's own name for this. */
#define Thing_TakeCandidateTarget func_0057E600
#endif

#ifndef VERSION_F2
ZombieShortVec D_006E4D20[5] = {
    { 8675, 25, 12345 },
    { 8688, 25, 12443 },
    { 8867, 0, 12945 },
    { 8943, 0, 12950 },
    { 8960, 0, 12950 },
};

ZombieShortVec D_006E4D40[5] = {
    { 9818, 500, 13167 },
    { 9818, 500, 13167 },
    { 9818, 500, 13167 },
    { 9818, 500, 13167 },
    { 9818, 500, 13167 },
};

ZombieShortVec D_006E4D60[5] = {
    { 9766, 500, 13331 },
    { 9514, 500, 13246 },
    { 9592, 500, 13375 },
    { 9709, 500, 13277 },
    { 9720, 500, 13277 },
};

ZombieShortVec D_006E4D80[5] = {
    { 8406, 500, 13029 },
    { 8578, 500, 13048 },
    { 8627, 500, 13135 },
    { 8423, 500, 13162 },
    { 8423, 500, 13162 },
};

ZombieShortVec D_006E4DA0[5] = {
    { 9362, 900, 12799 },
    { 9362, 900, 12799 },
    { 9362, 900, 12799 },
    { 9362, 900, 12799 },
    { 9362, 900, 12799 },
};

ZombieShortVec D_006E4DC0[5] = {
    { 9488, 900, 12434 },
    { 9616, 900, 12409 },
    { 9587, 900, 12549 },
    { 9711, 900, 12504 },
    { 9711, 900, 12504 },
};

ZombieShortVec D_006E4DE0[5] = {
    { 7867, 900, 12750 },
    { 7971, 900, 12796 },
    { 7898, 900, 12961 },
    { 7974, 900, 12925 },
    { 7974, 900, 12925 },
};

ZombieShortVec D_006E4E00[5] = {
    { 9363, 1500, 12987 },
    { 9342, 1500, 13131 },
    { 9252, 1500, 13012 },
    { 9186, 1500, 13128 },
    { 9186, 1500, 13128 },
};

ZombieShortVec D_006E4E20[5] = {
    { 9536, 1500, 12556 },
    { 9826, 1500, 12594 },
    { 9661, 1500, 12727 },
    { 9773, 1500, 12813 },
    { 9773, 1500, 12813 },
};

ZombieShortVec D_006E4E40[5] = {
    { 8325, 1500, 12722 },
    { 8448, 1500, 12591 },
    { 8442, 1500, 12874 },
    { 8329, 1500, 12959 },
    { 8329, 1500, 12959 },
};

ZombieShortVec *D_006E4E60[] = {
    D_006E4D20, D_006E4D40, D_006E4D60, D_006E4D80, D_006E4DA0,
    D_006E4DC0, D_006E4DE0, D_006E4E00, D_006E4E20, D_006E4E40,
};
#endif

#ifdef VERSION_F1
/* Steps along its detour goal until facing a close target, timing out, arriving within 50 units, losing target lock, or
   switching to a slope step (7 or 8).
   File 1 only. */
void Zombie_ApproachDetourGoal(Thing *t) {
    f32 goalDist;
    s16 halfCone;

    if (Zombie_CanChaseTarget(t) != 0 &&
        Zombie_ChooseActionByTargetHeight(t) != 0) {
        return;
    }
    if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, t->unkC40 * gEnemySpeeds[t->speedRow][1]) == 1) {
        t->timer1--;
        if (t->motion == 8) {
            Zombie_SetMotionBlend(t, t->timer0, 0);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
    }
    if (t->unkC39 != 0) {
        f32 dx = t->goalPos[0] - t->pos[0];
        f32 dz = t->goalPos[2] - t->pos[2];

        goalDist = Math_SafeSqrt(dx * dx + dz * dz);
    } else {
        goalDist = 51.0f;
    }
    halfCone = (u32)t->unkC8C >> 1;
    if ((t->unkBD8 >= -halfCone && t->unkBD8 <= halfCone && t->unkBD4 < 100.0f) ||
        t->timer1 <= 0 || goalDist <= 50.0f) {
        t->act[2]++;
    } else if (!(t->enemyFlags & 0x800)) {
        t->act[2]++;
    } else if (t->unkD45 == 1) {
        Enemy_EnterState(t, 1, 7);
    } else if (t->unkD45 == -1) {
        Enemy_EnterState(t, 1, 8);
    }
}
#endif

/* Holds the zombie at its enemy set's rotated D_006E5548 offset with periodic groans, and enters action 2, step 8 when
   grabAnswer 1 claims a candidate target.
   File 2 plays it at the speed of its speed row, and also sets status bit 0x2000 when it takes the target.
   Both games. */
void Zombie_HoldSetOffset(Thing *t) {
    Vec3 ofs;

    /* File 2 plays it at the speed of its speed row */
    tick_actor_animation_tracks_candidate((DrawObjFull *)t, VER(1.0f, gEnemySpeeds[t->speedRow][0]));
    if (--t->timer2 <= 0) {
        t->timer2 = 360 / gFrameStep;
        request_spatial_actor_sound_bank12((DrawObjFull *)t, (random_number(1) % 16) + 0x48, 0);
    }
    if (t->grabAnswer == 1) {
        if (Thing_TakeCandidateTarget(t) != 0) {
            request_spatial_actor_sound_bank12((DrawObjFull *)t, 0xE, 0);
            Enemy_EnterState(t, 2, 8);
#ifdef VERSION_F2
            t->unkC94 |= 0x2000;
#endif
        }
    }
    ofs = D_006E5548;
    flvecRotY(&ofs.x, kTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
    t->pos[0] = ofs.x + gEnemySets[t->set].pos[0];
    t->pos[2] = ofs.z + gEnemySets[t->set].pos[2];
}

#ifdef VERSION_F1
/* Plays recovery motion 0x25 (unkBA3 == 2) or 0x26, adjusts slope posture past frame 100, and routes to the matching
   step of action 4 by health and enemy-set status.
   File 1 only. */
void Zombie_StandUp(Thing *t) {
    t->enemyFlags |= 0x201;
    gEnemySets[t->set].unk45 &= 0xF7;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->unkBA3 == 2) {
            Zombie_SetMotionBlend(t, 0x25, 0);
        } else {
            Zombie_SetMotionBlend(t, 0x26, 0);
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            if (t->unkBA3 == 2) {
                if (Enemy_HasNoHealthAndSetFlagged(t) != 0) {
                    Enemy_EnterState(
                        t, 4, 0xA);
                } else {
                    Enemy_EnterState(
                        t, 4, 0);
                }
            } else {
                if (Enemy_HasNoHealthAndSetFlagged(t) != 0) {
                    Enemy_EnterState(
                        t, 4, 0xB);
                } else {
                    Enemy_EnterState(
                        t, 4, 2);
                }
            }
        } else if (t->unkD45 != 0 && !(t->motionTracks[0].frame <= 100.0f)) {
            Zombie_AlignPoseToSlope(t, (s8)(t->act[3] & 1));
        }
        break;
    }
}

/* Counts down t->timer1 before entering action 1, step 1, switching between flat (8), uphill (0xC), and downhill (0xE)
   idle motions as t->unkD45 changes.
   File 1 only. */
void Zombie_SwitchIdleByIncline(Thing *t) {
    ZombieInclineView *z = (ZombieInclineView *)t;

    t->moveFlags = 0xC;
    tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
    if (--t->timer1 <= 0) {
        Enemy_EnterState(t, 1, 1);
        return;
    }
    switch (z->slopeStep) {
    case 0:
        if (t->unkD45 == 1) {
            z->slopeStep = 1;
            Zombie_SetMotionBlend(t, 0xC, 0);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        } else if (t->unkD45 == -1) {
            z->slopeStep = 2;
            Zombie_SetMotionBlend(t, 0xE, 0);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 1:
        if (t->unkD45 == 0) {
            z->slopeStep = 0;
            Zombie_SetMotionBlend(t, 8, 0);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        } else if (t->unkD45 == -1) {
            z->slopeStep = 2;
            Zombie_SetMotionBlend(t, 0xE, 0);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 2:
        if (t->unkD45 == 0) {
            z->slopeStep = 0;
            Zombie_SetMotionBlend(t, 8, 0);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        } else if (t->unkD45 == 1) {
            z->slopeStep = 1;
            Zombie_SetMotionBlend(t, 0xC, 0);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    }
}
#endif

/* match: inline return keeps probe.z reload order identical to the retail register schedule.
   File 1 only. */
static inline f32 Z_F32(f32 v) {
    return v;
}

#ifdef VERSION_F1
/* Executes one decoded op (0..7) from the zombie's scripted command stream.
   File 1 only. */
// src: BEHAVIOUR (kind 1 scripted command execution)
s32 Zombie_RunScriptOp(Thing *t) {
    ZombieStreamView *v = (ZombieStreamView *)t;
    ZombieShortVec *tbl;
    ZombieShortVec *pt;
    s32 ok = 1;

    switch (v->op) {
    case 0:
        v->cmdTarget = v->arg0;
        break;
    case 1:
        v->cmdTarget = v->arg0;
        v->cmdSub = v->arg1;
        break;
    case 2:
        tbl = D_006E4E60[v->arg0];
        v->cmdGoal.x = (f32)tbl[t->unkBA7].x;
        v->cmdGoal.y = (f32)tbl[t->unkBA7].y;
        v->cmdGoal.z = (f32)tbl[t->unkBA7].z;
        break;
    case 3:
        v->cmdLatch = 0;
        v->link = v->arg0;
        if (resolve_interaction_pose_through_two_id_banks_candidate(
                (u8)v->arg0, (Character *)t, &v->spotPos.x, &t->standHeading, 0) == 0) {
            Zombie_RunScriptCommand(t);
        } else {
            v->cmdGoal = v->spotPos;
        }
        break;
    case 4:
        v->cmdLatch = 0;
        v->link = v->arg0;
        if (resolve_interaction_pose_through_two_id_banks_candidate(
                (u8)(v->arg0 + 16), (Character *)t, &v->spotPos.x, &t->standHeading, 0) == 0) {
            Zombie_RunScriptCommand(t);
        } else {
            v->cmdGoal = v->spotPos;
        }
        break;
    case 5:
        v->cmdTarget = v->arg0;
        break;
    case 6:
        pt = D_0023AD48[v->arg0];
        v->cmdGoal.x = (f32)pt->x;
        v->cmdGoal.y = (f32)pt->y;
        v->cmdGoal.z = (f32)pt->z;
        break;
    case 7:
        ok = 0;
        t->unk_4 = v->arg0;
        break;
    }
    return ok;
}

/* Holds motion 0x58 until the door opens or triggers, stepping toward spotPos.
   File 1 only. */
// src: BEHAVIOUR (door wait and approach)
void Zombie_HoldDoorAndStepToSpot(Thing *t) {
    ZombieStreamView *v = (ZombieStreamView *)t;
    s32 status;
    Vec3 probe;
    Vec3 rot;
    f32 dz;
    f32 dx;
    s16 yaw;

    t->moveFlags = 5;
    t->unkC82 = 1;
    tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
    status = classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(v->link);
    if (status == 1 || status == 6 || status == 5) {
        t->act[2]++;
        t->contactFlags |= 1;
        Zombie_SetMotionBlend(t, 0x59, 0);
        return;
    }
    probe.x = 0.0f;
    probe.y = 0.0f;
    probe.z = 25.0f;
    Thing_RotateVector(t, &probe.x, &rot.x);
    probe.x = t->pos[0] + rot.x;
    probe.y = t->pos[1] + rot.y;
    probe.z = t->pos[2] + rot.z;
    t->doorPending = 0;
    t->doorAction = 0;
    Zone_Trigger(50.0f, &probe.x, (DrawObjFull *)t, 4);
    if (t->doorPending != 0) {
        switch (t->doorAction) {
        case 7:
            t->act[2]++;
            t->contactFlags |= 1;
            Zombie_SetMotionBlend(t, 0x59, 0);
            break;
        }
    } else {
        Enemy_EndAction(t);
    }
    probe = v->spotPos;
    probe.x += t->accel[0];
    probe.z += t->accel[2];
    dx = probe.x - t->pos[0];
    dz = Z_F32(probe.z) - t->pos[2];
    if (Math_SafeSqrt(dx * dx + dz * dz) > 5.0f) {
        yaw = func_00346C50(t->pos, &probe.x);
        t->pos[0] += 5.0f * func_003400C0(yaw);
        t->pos[2] += 5.0f * func_00340100(yaw);
    }
}

/* Plays slope-matched wait motions until timer1 expires and crosses the linked door.
   File 1 only. */
// src: BEHAVIOUR (directional slope wait)
void Zombie_WaitSlopeAndCrossDoor(Thing *t) {
    ZombieStreamView *v = (ZombieStreamView *)t;
    u8 active;
    u8 bank;
    u8 id;

    t->moveFlags = 0xF;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
    if (--t->timer1 <= 0) {
        if (unpack_linked_interaction_proxy_endpoint_bank_and_id_candidate(v->link + 16, &active, &bank, &id) == 0) {
            Enemy_EnterState(t, 7, 2);
            return;
        }
        if (active == 0) {
            Enemy_EndAction(t);
        } else {
            Zombie_FinishRouteToDoor(t, bank, (u8)(v->link + 16));
        }
    } else {
        switch (t->act[3]) {
        case 0:
            if (t->unkD45 == 1) {
                t->act[2] = 1;
                Zombie_SetMotionBlend(t, 0xC, 0);
                activate_actor_animation_track_banks((DrawObjFull *)t);
            } else if (t->unkD45 == -1) {
                t->act[2] = 2;
                Zombie_SetMotionBlend(t, 0xE, 0);
                activate_actor_animation_track_banks((DrawObjFull *)t);
            }
            break;
        case 1:
            if (t->unkD45 == 0) {
                t->act[2] = 0;
                Zombie_SetMotionBlend(t, 8, 0);
                activate_actor_animation_track_banks((DrawObjFull *)t);
            } else if (t->unkD45 == -1) {
                t->act[2] = 2;
                Zombie_SetMotionBlend(t, 0xE, 0);
                activate_actor_animation_track_banks((DrawObjFull *)t);
            }
            break;
        case 2:
            if (t->unkD45 == 0) {
                t->act[2] = 0;
                Zombie_SetMotionBlend(t, 8, 0);
                activate_actor_animation_track_banks((DrawObjFull *)t);
            } else if (t->unkD45 == 1) {
                t->act[2] = 1;
                Zombie_SetMotionBlend(t, 0xC, 0);
                activate_actor_animation_track_banks((DrawObjFull *)t);
            }
            break;
        }
    }
}

/* Selects category-0 idle, wall-probe, or pursuit step from target distance and probes.
   File 1 only. */
// src: BEHAVIOUR (category 0 action choice)
void Zombie_ChooseBaseAction(Thing *t) {
    Thing *target = t->target;
    Vec3 hit;
    Vec3 nrm;
    Vec3 ofs;
    Vec3 origin = {0};
    f32 dx;
    f32 dz;

    if (target == NULL) {
        return;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->interest[t->targetIsNpc][t->targetIndex] < 4000) {
        Enemy_EnterState(t, 1, 0);
        return;
    }
    if ((((ZombieTargetFlagsView *)target)->targetFlags & 0x20000000) && t->targetDist <= 150.0f) {
        ofs.x = 0.0f;
        ofs.y = 110.0f;
        ofs.z = 120.0f;
        if (query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(
                (u8 *)t, &ofs.x, (s16)func_00346C50(t->pos, target->pos), &hit.x, &nrm.x) == 2) {
            t->spin[1] = func_00346C50(&nrm.x, &origin.x);
            Enemy_EnterState(t, 1, 0x1D);
            return;
        }
    }
    if (Zombie_CanChaseTarget(t) != 0 &&
        Zombie_ChooseActionByTargetHeight(t) != 0) {
        return;
    }
    ofs.x = 0.0f;
    ofs.y = 110.0f;
    ofs.z = 150.0f;
    if (query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(
            (u8 *)t, &ofs.x, t->rot[1], &hit.x, &nrm.x) == 1) {
        Enemy_EnterState(t, 1, 0x12);
        return;
    }
    dx = target->pos[0] - t->pos[0];
    dz = target->pos[2] - t->pos[2];
    {
        f32 dist = Math_SafeSqrt(dx * dx + dz * dz);
        t->act[0] = 1;
        if (dist > 150.0f) {
            Zombie_ChooseGoToTargetStep(t);
        } else {
            t->act[1] = 6;
        }
    }
    Zombie_SetWait((WaitThing *)t);
    Enemy_SetEventCode(t, 0);
}
#endif

/* match: inline event-flag test loads the gEventFlags word before shifting the bit mask.
   File 1 only. */
static inline s32 Zombie_FlagSet(s16 id) {
    u32 word = gEventFlags[id >> 5];

    return word & (1 << (id & 0x1F));
}

#ifdef VERSION_F1
/* Evaluates the active scripted command's completion condition (countdown, event flag, goal proximity, or door latch)
   and advances the zombie's script cursor through Zombie_RunScriptCommand when satisfied.
   File 1 only. */
void Zombie_TickScriptWait(Thing *t) {
    ZombieStreamView *v = (ZombieStreamView *)t;
    f32 dx;
    f32 dz;
    s32 flag;

    if (gEnemySets[t->set].unk39 > v->scriptSeq) {
        Zombie_RunScriptCommand(t);
        return;
    }
    switch (v->op) {
    case 0:
        if (--v->cmdTarget <= 0) {
            Zombie_RunScriptCommand(t);
        }
        break;
    case 1:
        if (v->cmdTarget >= 0 && --v->cmdTarget <= 0) {
            Zombie_RunScriptCommand(t);
            break;
        }
        flag = v->arg2;
        if (flag >= 0 && v->flagLatched == 0 && Zombie_FlagSet(flag)) {
            if (!(v->arg3 < v->cmdTarget)) {
                Zombie_RunScriptCommand(t);
            } else {
                v->cmdTarget = v->arg3;
                v->flagLatched = 1;
            }
        }
        break;
    case 2:
        dx = v->cmdGoal.x - t->pos[0];
        dz = v->cmdGoal.z - t->pos[2];
        if (Math_SafeSqrt(dx * dx + dz * dz) <= 50.0f) {
            Zombie_RunScriptCommand(t);
        }
        break;
    case 3:
    case 4:
        if (v->cmdLatch != 0) {
            Zombie_RunScriptCommand(t);
        }
        break;
    case 5:
        if (v->cmdTarget >= 0 && --v->cmdTarget <= 0) {
            Zombie_RunScriptCommand(t);
            break;
        }
        flag = v->arg1;
        if (flag >= 0 && v->flagLatched == 0 && Zombie_FlagSet(flag)) {
            if (!(v->arg2 < v->cmdTarget)) {
                Zombie_RunScriptCommand(t);
            } else {
                v->cmdTarget = v->arg2;
                v->flagLatched = 1;
            }
        }
        break;
    case 6:
        dx = v->cmdGoal.x - t->pos[0];
        dz = v->cmdGoal.z - t->pos[2];
        if (Math_SafeSqrt(dx * dx + dz * dz) <= 50.0f) {
            Zombie_RunScriptCommand(t);
        }
        break;
    case 7:
    case 8:
        break;
    }
}

/* Waits out the enemy set's initial D_006E5650 start delay while matching flat (8), uphill (0xC), or downhill (0xE)
   idle posture, then enters the zombie's initial authority bank.
   File 1 only. */
void Zombie_WaitInitialIncline(Thing *t) {
    ZombieInitInclineView *z = (ZombieInitInclineView *)t;

    t->moveFlags = 0xD;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        if (t->unkD45 == 1) {
            z->slopeStep = 1;
            Zombie_SetMotion(t, 0xC, 0);
        } else if (t->unkD45 == -1) {
            z->slopeStep = 2;
            Zombie_SetMotion(t, 0xE, 0);
        } else {
            z->slopeStep = 0;
            Zombie_SetMotion(t, 8, 0);
        }
        activate_actor_animation_track_banks((DrawObjFull *)t);
        D_0071A06E[t->set].waitIdx = gEnemySets[t->set].startDelay % 8;
        t->timer1 = D_006E5650[D_0071A06E[t->set].waitIdx];
        if (t->unk_4 == 1) {
            z->scriptReset = 0;
            gEnemySets[t->set].unk39 = 0;
        }
        Enemy_ResetColour(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        if (--t->timer1 <= 0) {
            Enemy_SaveStateAndEndAction(t);
            break;
        }
        switch (z->slopeStep) {
        case 0:
            if (t->unkD45 == 1) {
                z->slopeStep = 1;
                Zombie_SetMotionBlend(t, 0xC, 0);
                activate_actor_animation_track_banks((DrawObjFull *)t);
            } else if (t->unkD45 == -1) {
                z->slopeStep = 2;
                Zombie_SetMotionBlend(t, 0xE, 0);
                activate_actor_animation_track_banks((DrawObjFull *)t);
            }
            break;
        case 1:
            if (t->unkD45 == 0) {
                z->slopeStep = 0;
                Zombie_SetMotionBlend(t, 8, 0);
                activate_actor_animation_track_banks((DrawObjFull *)t);
            } else if (t->unkD45 == -1) {
                z->slopeStep = 2;
                Zombie_SetMotionBlend(t, 0xE, 0);
                activate_actor_animation_track_banks((DrawObjFull *)t);
            }
            break;
        case 2:
            if (t->unkD45 == 0) {
                z->slopeStep = 0;
                Zombie_SetMotionBlend(t, 8, 0);
                activate_actor_animation_track_banks((DrawObjFull *)t);
            } else if (t->unkD45 == 1) {
                z->slopeStep = 1;
                Zombie_SetMotionBlend(t, 0xC, 0);
                activate_actor_animation_track_banks((DrawObjFull *)t);
            }
            break;
        }
        break;
    }
}
#endif
