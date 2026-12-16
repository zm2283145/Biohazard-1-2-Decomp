// cc: mwcps2-3.0b38-030307 -O4,s -str readonly
/* FILE 1 ONLY | game > enemies > giant moth > moth_f1.c */
/* GAME.BIN: the giant moth (enemy type 9, model E09).
 *
 * It clings to a wall or flies. t->unkBA3 says which: 0 on the wall, 1 in the air. t->act[0] is its action, t->act[1]
 * the step of that action and t->act[2] where in the step it is:
 *
 *   action 0  Moth_Init
 *   action 1  Moth_Move    step 0 Moth_Idle, 1 Moth_LeaveWall, 2 Moth_FlyAndPerch, 3 Moth_SwoopAcrossPit, 4 Moth_Glide
 *   action 2  Moth_Attack  step 0 Moth_DiveAttack
 *   action 3  Moth_Hurt    steps 0 to 2 hit on the wall, 3 to 5 hit in the air, 6 Moth_DieInAir, 7 Moth_DieOnWall
 *   action 4  Moth_Gone
 *
 * The functions are in the game's order. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "enemy.h"
#include "game.h"
#include "object.h"
#include "gamedecl.h"
#include "vu0.h"
#include "giant_moth.h"

/* A thing as the moth uses it: its own fields start at 0xCD8. */
typedef struct {
    u8 thing[0xCD8];
    u8 slots[0x10];    /* 0xCD8 */
    s8 unkCE8;         /* 0xCE8 */
    u8 padCE9[0xCFC - 0xCE9];
    s8 unkCFC;         /* 0xCFC */
    u8 padCFD[3];
    f32 wallNormal[3]; /* 0xD00 */
    f32 wallPoint[3];  /* 0xD0C */
    f32 fallVel[3];    /* 0xD18 */
    Vec3 lastPos;      /* 0xD24 */
    u8 flyFlags;       /* 0xD30 */
    s8 effectTimer;    /* 0xD31 */
} Moth;

/* A point or direction. */
typedef struct {
    f32 x, y, z, w;
} V4;

/* Runs the moth for one frame. */
void Moth_Update(Enemy *t) {
    Moth *moth = (Moth *)t;

    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Vec4s *)t->prevRot = *(Vec4s *)t->rot;
    t->moveFlags = 0;
    t->unkBA5 = 1;
    t->unkC82 = 0;
    t->noHitTimer = 0;
    t->unkC36 = 0;
    Thing_UpdateTargetRelation((DrawObjFull *)t, t->target);
    decrement_actor_c2e_timer(t);
    if (t->unk13F != 0 && Moth_TakeHit(t) != 0) {
        Moth_StartTimers(t);
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 2);
    }
    t->unkC29 = t->posture;
    t->hitShape = D_0023AB58[0];
    t->unkC70 = *D_006F4CA4[0]->unk0;
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
    D_006D8B60[t->act[0]](t);
    if (t->unkC82 == 0) {
        build_rotated_actor_displacement_candidate_0062CA30((DrawObjFull *)t);
    }
    Moth_StayOutsideWalls(t);
    moth->lastPos = *(Vec3 *)t->pos;
    if (t->hp <= 0) {
        t->enemyFlags |= 0x201;
    } else {
        t->enemyFlags &= ~1;
        t->enemyFlags &= ~0x200;
    }
    Moth_TickEffect(t);
    enqueue_work_pointer_with_tags2_7(t);
    func_00577870((DrawObjFull *)t, D_006D8B50, moth->slots);
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->unkC36);
}

/* Action 0. Places the moth: hidden and dead when its record says so, else 300 above the floor, and on the wall ahead
   of it when there is one within 5000. */
void Moth_Init(Enemy *t) {
    Moth *moth = (Moth *)t;
    u8 floorKind;

    func_340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    t->visible = 1;
    t->unkF0 = 1.0f;
    t->unkC80 = 0;
    t->unk520 = -1;
    t->unkC89 = 0;
    t->unkC8A = 7;
    t->enemyFlags |= 0x201;
    t->unk1A8 = D_0023AB50[0];
    t->hitShape = D_0023AB58[0];
    t->unkC70 = *D_006F4CA4[0]->unk0;
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
    t->unk190 = 0x20FFFF;
    t->unk194 = 0;
    moth->unkCE8 = 0;
    moth->unkCFC = 0;
    memset(t->prevAct, 0, 4);
    memset(t->unkC, 0, 8);
    if (D_0071A030[t->set].dead & 3) {
        Moth_SetMotion(t, 0x1E);
        t->act[0] = 4;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        t->visible = 0;
        t->hp = 0;
        return;
    }
    t->act[0] = 1;
    if (t->posture == 0) {
        t->act[1] = 0;
    } else {
        t->act[1] = 2;
    }
    t->act[2] = 0;
    t->act[3] = 0;
    if (D_003065AA[0] == 0x23 && D_003065AA[1] == 0x18) {
        t->pos[1] = -900.0f;
    } else {
        t->pos[1] = 300.0f + Coll_GetFloorHeight(t->pos, &floorKind, 0xFF);
    }
    if (t->posture == 0) {
        if (Moth_ProbeWall(t, moth->wallNormal, moth->wallPoint, 0, 5000.0f) != 0) {
            t->moveFlags |= 1;
            func_3404F0(t->pos, moth->wallPoint, moth->wallNormal);
        }
    }
    t->unk552 = 0x16;
    t->unk551 = 0x19;
    moth->effectTimer = 15;
    Moth_StartTimers(t);
    t->unkC36 = 1;
}

/* Action 1. Looks at its target and runs the step. */
void Moth_Move(Enemy *t) {
    func_00604750(t, t->unkBCC, t->unkC8C, t->unkBD0, 0x16);
    D_006D8B80[t->act[1]](t);
}

/* Action 1, step 0. Rests on the wall until its timer runs out, and looks for someone to attack meanwhile. */
void Moth_Idle(Enemy *t) {
    t->moveFlags |= 5;
    t->hitShape = D_0023AB5C[0];
    t->unkC70 = *D_006F4CA4[0]->unk4;
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Moth_SetMotion(t, 0);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) == 2) {
            if (--t->timer1 < 0) {
                Moth_ChangeAction(t);
            }
        }
        break;
    case 2:
        if (--*(s16 *)t->unkC < 0) {
            if (Thing_PickTarget(t, 250) != 0) {
                Moth_FinishIdle(t);
            } else {
                t->act[2] = 1;
            }
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        break;
    }
}

/* Action 1, step 1. Drops sideways off the wall, turns round and starts to fly. */
void Moth_LeaveWall(Enemy *t) {
    t->hitShape = D_0023AB5C[0];
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Moth_SideStep(t, 0);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) == 1) {
            /* match: written as a plain sum; += compiles to one add of -0x8000. */
            t->rot[1] = t->rot[1] + 0x8000;
            t->posture = 1;
            Moth_KeepMotion(t, 5);
            activate_actor_animation_track_banks((DrawObjFull *)t);
            Moth_SetAction(t, 1, 2);
        }
        break;
    }
}


/* Action 1, step 2. Flies, bobbing in height and turning until it perches on a wall or picks its next action. */
void Moth_FlyAndPerch(Thing *t) {
    Moth *moth = (Moth *)t;
    f32 zero[3] = { 0.0f, 0.0f, 0.0f };
    u8 kind;
    f32 floorY;
    f32 scale;
    u8 bit;
    u8 choice;
    u8 turnBit;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Moth_SetMotion(t, 5);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        t->timer3 = 0;
        t->timer2 = 0;
        t->timer1 = 60 / (s32)D_0023BF7C;
        moth->flyFlags = 0;
        /* fallthrough */
    case 1:
        if (--t->timer3 <= 0) {
            if (D_003065AA[0] == 0x23 && D_003065AA[1] == 0x18) {
                floorY = -1200.0f;
            } else {
                floorY = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
            }
            moth->flyFlags &= ~0xC;
            if (t->pos[1] <= floorY + 220.0f) {
                bit = 4;
            } else if (t->pos[1] >= floorY + 300.0f) {
                bit = 8;
            } else {
                bit = 1 << ((random_number(1) & 1) + 2);
            }
            t->timer3 = (random_number(1) & 7) + 4;
            moth->flyFlags |= bit;
        }
        if (((u8)(moth->flyFlags & 0xC)) & 4) {
            t->pos[1] += 8.0f;
            scale = t->moveScale + D_00239D14;
            t->moveScale = scale;
            if (scale >= D_00239E50) {
                t->moveScale = D_00239E50;
            }
        } else {
            t->pos[1] -= 8.0f;
            scale = t->moveScale - D_00239D14;
            t->moveScale = scale;
            if (scale <= 1.0f) {
                t->moveScale = 1.0f;
            }
        }
        if (--t->timer2 <= 0) {
            moth->flyFlags &= ~3;
            choice = D_23A960[random_number(1) & 7];
            switch (choice) {
            case 0:
            case 1:
                turnBit = 1 << choice;
                break;
            case 2:
                if (t->target == NULL) {
                    turnBit = 1 << (random_number(1) & 1);
                } else if (t->targetAngle > 0x38E || t->targetAngle < -0x38E) {
                    if (t->targetAngle > 0) {
                        turnBit = 1;
                    } else {
                        turnBit = 2;
                    }
                } else {
                    turnBit = 0;
                }
                break;
            default:
                turnBit = 0;
                break;
            }
            t->timer2 = 2;
            moth->flyFlags |= turnBit;
        }
        if (moth->flyFlags & 1) {
            t->rot[1] += 0x600;
        } else if (moth->flyFlags & 2) {
            t->rot[1] -= 0x600;
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        if (Moth_ProbeWall(t, moth->wallNormal, moth->wallPoint, 0, 100.0f) != 0) {
            if (D_003065AA[0] == 0x23 && D_003065AA[1] == 0x18) {
                floorY = -1200.0f;
            } else {
                floorY = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
            }
            if (t->pos[1] >= floorY + 250.0f) {
                t->act[2]++;
                t->moveFlags |= 1;
                func_3404F0(t->pos, moth->wallPoint, moth->wallNormal);
                t->posture = 0;
                t->rot[1] = func_346C50(moth->wallNormal, zero);
                t->moveScale = 1.0f;
                Moth_SetMotion(t, 4);
                activate_actor_animation_track_banks((DrawObjFull *)t);
                t->hitShape = D_0023AB5C[0];
            }
        } else if (--t->timer1 < 0) {
            Moth_ChooseAction(t);
        }
        break;
    case 2:
        t->hitShape = D_0023AB5C[0];
        t->unkC70 = *D_006F4CA4[0]->unk4;
        *(Vec4f *)t->sphere = t->unkC70;
        *(Vec4f *)t->prevSphere = *(Vec4f *)t->sphere;
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) == 1) {
            t->moveFlags |= 1;
            Moth_SetAction(t, 1, 0);
        }
        break;
    }
}

/* Action 1, step 3. Picks an open route across the pit and swoops down and back up to the exit point. */
void Moth_SwoopAcrossPit(Thing *t) {
    Moth *moth = (Moth *)t;
    f32 from[3];
    f32 goal[3];
    f32 delta[3];
    f32 wallHit[3];
    f32 wallNormal[3];
    s16 yawOff;
    s16 i;
    s16 group;
    s16 best;
    s32 base;
    s32 idx;
    f32 bestDist;
    f32 dist;
    f32 scale;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        delta[0] = 0.0f;
        delta[2] = 0.0f;
        delta[1] = -3000.0f;
        func_3404F0(delta, delta, t->pos);
        if (Coll_IsLineBlocked(t->pos, delta, 0xFF, 0x81) == 1) {
            Moth_SetAction(t, 1, 2);
            return;
        }
        group = -1;
        for (i = 0; i < 3 && group < 0; i++) {
            from[0] = t->pos[0];
            from[1] = -1200.0f;
            from[2] = t->pos[2];
            goal[0] = D_006D8BA0[i * 4].x;
            goal[1] = -1200.0f;
            goal[2] = D_006D8BA0[i * 4].z;
            yawOff = (s16)func_346C50(from, goal) - t->rot[1];
            func_340560(goal, goal, from);
            dist = func_341860(goal[0] * goal[0] + goal[2] * goal[2]);
            from[1] = t->pos[1];
            t->pos[1] = -1200.0f;
            if (Moth_ProbeWall(t, wallNormal, wallHit, yawOff, dist) == 0) {
                group = i * 4;
            }
            t->pos[1] = from[1];
        }
        base = group;
        best = -1;
        if (base < 0) {
            Moth_SetAction(t, 1, 2);
            return;
        }
        for (i = 0; i < 4; i++) {
            idx = base + i;
            goal[0] = D_006D8BA0[idx].x - t->pos[0];
            goal[2] = D_006D8BA0[idx].z - t->pos[2];
            dist = func_341860(goal[0] * goal[0] + goal[2] * goal[2]);
            if (best < 0 || bestDist >= dist) {
                best = idx;
                bestDist = dist;
            }
        }
        if (best < 0) {
            Moth_SetAction(t, 1, 2);
            return;
        }
        t->timer2 = best;
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        break;
    case 1:
        if (t->pos[1] > -1050.0f) {
            t->pos[1] -= 5.0f;
        } else if (t->pos[1] < -1080.0f) {
            t->pos[1] += 5.0f;
        }
        goal[0] = D_006D8BA0[t->timer2].x;
        goal[1] = -1050.0f;
        goal[2] = D_006D8BA0[t->timer2].z;
        delta[0] = goal[0] - t->pos[0];
        delta[2] = goal[2] - t->pos[2];
        if (func_341860(delta[0] * delta[0] + delta[2] * delta[2]) <= 80.0f) {
            t->act[2]++;
            t->timer2 = D_006D8C00[t->timer2][random_number(1) & 1];
        }
        turn_actor_toward_xyz_via_signed_heading_error_and_bounded_step_candidate((DrawObjFull *)t, goal, 0xC00);
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        break;
    case 2:
        t->unkC82 = 1;
        if (t->pos[1] > -1050.0f) {
            t->pos[1] -= 5.0f;
        } else if (t->pos[1] < -1080.0f) {
            t->pos[1] += 5.0f;
        }
        goal[0] = D_006D8BA0[t->timer2].x;
        goal[1] = -1200.0f;
        goal[2] = D_006D8BA0[t->timer2].z;
        if (turn_actor_toward_xyz_via_signed_heading_error_and_bounded_step_candidate((DrawObjFull *)t, goal,
                                                                                      0xC00) != 0) {
            t->act[2]++;
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        break;
    case 3:
        t->moveFlags = 5;
        t->noHitTimer = 0xFF;
        t->act[2]++;
        t->unkC82 = 1;
        goal[0] = D_006D8BA0[t->timer2].x;
        goal[1] = -1200.0f;
        goal[2] = D_006D8BA0[t->timer2].z;
        delta[0] = goal[0] - t->pos[0];
        delta[2] = goal[2] - t->pos[2];
        scale = 18.0f / func_341860(delta[0] * delta[0] + delta[2] * delta[2]);
        moth->wallNormal[0] = delta[0] * scale;
        moth->wallNormal[2] = delta[2] * scale;
        moth->wallNormal[1] = 0.0f;
        t->accel[1] = -9.0f;
        t->accel[0] = 0.0f;
        t->accel[2] = 0.0f;
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        /* fallthrough */
    case 4:
        t->moveFlags = 5;
        t->noHitTimer = 0xFF;
        t->unkC82 = 1;
        func_3404F0(t->pos, t->pos, moth->wallNormal);
        func_3404F0(moth->wallNormal, moth->wallNormal, t->accel);
        if ((t->rot[0] += 0x400) >= 0x2000) {
            t->rot[0] = 0x2000;
        }
        if (t->pos[1] <= -1200.0f) {
            t->act[2]++;
            t->accel[1] = 5.0f;
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        break;
    case 5:
        t->moveFlags = 5;
        t->noHitTimer = 0xFF;
        t->unkC82 = 1;
        func_3404F0(t->pos, t->pos, moth->wallNormal);
        func_3404F0(moth->wallNormal, moth->wallNormal, t->accel);
        if ((t->rot[0] -= 0x400) <= 0) {
            t->rot[0] = 0;
        }
        if (t->pos[1] >= -1100.0f) {
            t->rot[0] = 0;
            Moth_SetAction(t, 1, 2);
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        break;
    }
}


/* Action 1, step 4. Glides to a stored place and heading over 20 frames, then goes back to what it was doing. */
void Moth_Glide(Enemy *t) {
    s32 frames;

    t->moveFlags = 5;
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkCBC = 20;
        t->unkCB0[0] = t->unkCB0[0] / (f32)t->unkCBC;
        t->unkCB0[1] = t->unkCB0[1] / (f32)t->unkCBC;
        t->unkCB0[2] = t->unkCB0[2] / (f32)t->unkCBC;
        t->unkCC0 /= t->unkCBC;
        Moth_SetMotion(t, 5);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        func_3404F0(t->pos, t->unkCB0, t->pos);
        t->rot[1] += t->unkCC0;
        frames = t->unkCBC - 1;
        t->unkCBC = frames;
        if ((s16)frames <= 0) {
            *(Vec3 *)t->pos = *(Vec3 *)t->unkCA4;
            t->rot[1] = t->unkCBE;
            t->act[0] = t->unkCC2[0];
            t->act[1] = t->unkCC2[1];
            t->act[2] = t->unkCC2[2];
            t->act[3] = t->unkCC2[3];
            *(s16 *)t->unkC = t->unkCC6;
            t->timer1 = t->unkCC8;
        }
        break;
    }
}

/* Action 2. Attacks. */
void Moth_Attack(Enemy *t) {
    (&jtbl_23A968)[t->act[1]](t);
}


/* Action 2, step 0. Turns toward its target and dives straight at bone 11 with contact 0x13. */
void Moth_DiveAttack(Thing *t) {
    Enemy *target = t->target;
    u8 kind;
    Vec3 dir;
    s16 ang[3];
    f32 dist;
    f32 floorY;
    f32 minY;

    if (target == NULL) {
        return;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->timer1 = 30 / (s32)D_0023BF7C;
        Moth_SetMotion(t, 6);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        t->rot[1] += S16_ClampAbs(t->targetAngle, t->turnSpeed2);
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        if (--t->timer1 < 0) {
            t->act[2]++;
            func_340410(&dir.x, ((Mat44 **)target->model->unk820)[11]->m[3], t->pos);
            dist = func_341860(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
            func_3405D0(t->accel, &dir.x, 40.0f / dist);
            t->timer1 = (s16)(dist / 40.0f) + 4;
            dir = *(Vec3 *)((Mat44 **)target->model->unk820)[11]->m[3];
            func_346CD0(ang, t->pos, &dir.x);
            t->rot[1] = ang[1];
            t->contactFlags &= ~1;
            attach_contact_descriptor_from_three_banks_to_owner_packet((SndOwner *)t, 0x13, 1);
            Moth_SetMotion(t, 7);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 2:
        t->moveFlags |= 4;
        t->unkC82 = 1;
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        func_3404F0(t->pos, t->pos, t->accel);
        if (D_003065AA[0] == 0x23 && D_003065AA[1] == 0x18) {
            floorY = -1100.0f;
        } else {
            floorY = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
        }
        minY = floorY + 20.0f;
        if (t->pos[1] <= minY) {
            t->pos[1] = minY;
        }
        if (test_entity_reference_descriptor_resolves_to_object_candidate(t) != 0) {
            t->contactFlags |= 1;
            request_spatial_actor_sound_bank12(t, 9, 0);
        }
        if (--t->timer1 <= 0) {
            t->act[2]++;
            t->contactFlags |= 1;
            Moth_SetMotion(t, 5);
            activate_actor_animation_track_banks((DrawObjFull *)t);
            Moth_SetAction(t, 1, 2);
        }
        break;
    }
}


/* Action 3. Answers a hit. */
void Moth_Hurt(Enemy *t) {
    D_0071A030[t->set].dead |= 0x10;
    jtbl_006D8C20[t->act[1]](t);
}

/* Action 3, step 0. A light hit on the wall: flinches away from the attacker, drops off and flies. */
void Moth_HurtOnWall(Enemy *t) {
    Enemy *attacker = t->partner;
    s16 side;

    t->hitShape = D_0023AB5C[0];
    t->unkC70 = *D_006F4CA4[0]->unk4;
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        side = (s16)func_00346C50(t->pos, attacker->pos) - t->rot[1];
        if (side >= 0) {
            Moth_SetMotion(t, 8);
        } else {
            Moth_SetMotion(t, 9);
        }
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) == 1) {
            if (t->hp < 0) {
                Moth_SetAction(t, 3, 6);
            } else {
                t->act[2]++;
                Moth_SideStep(t, 0);
            }
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) == 1) {
            t->rot[1] = t->rot[1] + 0x8000;
            t->posture = 1;
            Moth_KeepMotion(t, 5);
            activate_actor_animation_track_banks((DrawObjFull *)t);
            Moth_SetAction(t, 1, 2);
        }
        break;
    }
}

/* Action 3, step 1. A harder hit on the wall: slides down it, then drops off and flies, or dies. */
void Moth_KnockedOffWall(Enemy *t) {
    t->hitShape = D_0023AB5C[0];
    t->unkC70 = *D_006F4CA4[0]->unk4;
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Moth_SetMotion(t, 0xA);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) == 1) {
            t->act[2]++;
            Moth_SetMotion(t, 0xC);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 2:
        t->pos[1] = t->pos[1] - 4.0f;
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) == 1) {
            if (t->hp < 0) {
                Moth_SetAction(t, 3, 6);
            } else {
                t->act[2]++;
                Moth_SideStep(t, 1);
            }
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) == 1) {
            t->rot[1] = t->rot[1] + 0x7FFF + 1;
            t->posture = 1;
            Moth_KeepMotion(t, 5);
            activate_actor_animation_track_banks((DrawObjFull *)t);
            Moth_SetAction(t, 1, 2);
        }
        break;
    }
}

/* Action 3, step 2. The hardest hit on the wall: as Moth_KnockedOffWall, sliding twice as fast. */
void Moth_KnockedOffWallFast(Enemy *t) {
    t->hitShape = D_0023AB5C[0];
    t->unkC70 = *D_006F4CA4[0]->unk4;
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Moth_SetMotion(t, 0xB);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) == 1) {
            t->act[2]++;
            Moth_SetMotion(t, 0xC);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 2:
        t->pos[1] = t->pos[1] - 8.0f;
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) == 1) {
            if (t->hp < 0) {
                Moth_SetAction(t, 3, 6);
            } else {
                t->act[2]++;
                Moth_SideStep(t, 1);
            }
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) == 1) {
            t->rot[1] = t->rot[1] + 0x7FFF + 1;
            t->posture = 1;
            Moth_KeepMotion(t, 5);
            activate_actor_animation_track_banks((DrawObjFull *)t);
            Moth_SetAction(t, 1, 2);
        }
        break;
    }
}

/* Action 3, step 3. A light hit in the air: reels, then flies on or dies. */
void Moth_HurtInAir(Enemy *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Moth_SetMotion(t, Moth_HurtMotion(t));
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) == 1) {
            if (t->hp < 0) {
                Moth_SetAction(t, 3, 6);
            } else {
                Moth_SetMotion(t, 5);
                activate_actor_animation_track_banks((DrawObjFull *)t);
                Moth_SetAction(t, 1, 2);
            }
        }
        break;
    }
}

/* Action 3, step 4. The game has a separate, identical function for a harder hit in the air. */
void Moth_HurtInAir2(Enemy *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Moth_SetMotion(t, Moth_HurtMotion(t));
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) == 1) {
            if (t->hp < 0) {
                Moth_SetAction(t, 3, 6);
            } else {
                Moth_SetMotion(t, 5);
                activate_actor_animation_track_banks((DrawObjFull *)t);
                Moth_SetAction(t, 1, 2);
            }
        }
        break;
    }
}

/* Action 3, step 5. And another for the hardest. */
void Moth_HurtInAir3(Enemy *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Moth_SetMotion(t, Moth_HurtMotion(t));
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) == 1) {
            if (t->hp < 0) {
                Moth_SetAction(t, 3, 6);
            } else {
                Moth_SetMotion(t, 5);
                activate_actor_animation_track_banks((DrawObjFull *)t);
                Moth_SetAction(t, 1, 2);
            }
        }
        break;
    }
}


/* Action 3, step 6. Turns away from walls until over open floor, then falls dead to the ground. */
void Moth_DieInAir(Thing *t) {
    Moth *moth = (Moth *)t;
    u8 kind;
    f32 wallHit[3];
    f32 wallNormal[3];
    f32 below[3];
    f32 away[3];
    f32 floorY;
    u8 bit;

    t->moveFlags |= 4;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->timer1 = 3;
        t->timer2 = 0;
        t->moveScale = D_00239D80;
        Moth_SetMotion(t, 5);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        if (Moth_ProbeWall(t, wallNormal, wallHit, 0, 300.0f) != 0) {
            func_3405D0(away, wallNormal, 300.0f);
            func_3404F0(away, away, wallHit);
            if ((s16)((s16)func_346C50(t->pos, away) - t->rot[1]) >= 0) {
                t->spin[1] = (s32)D_0023BF7C * 0x200;
            } else {
                t->spin[1] = (s32)D_0023BF7C * -0x200;
            }
            t->timer2 = 4 / (s32)D_0023BF7C;
        }
        if (t->timer2 != 0) {
            if (--t->timer2 <= 0) {
                t->timer2 = 0;
            }
            t->rot[1] += t->spin[1];
        }
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) == 1) {
            if (--t->timer1 <= 0) {
                t->act[2]++;
                t->timer1 = 0;
            }
        }
        if (--t->timer3 <= 0) {
            if (D_003065AA[0] == 0x23 && D_003065AA[1] == 0x18) {
                floorY = -1200.0f;
            } else {
                floorY = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
            }
            moth->flyFlags &= ~0xC;
            if (t->pos[1] <= floorY + 280.0f) {
                bit = 4;
            } else if (t->pos[1] >= floorY + 420.0f) {
                bit = 8;
            } else {
                bit = 1 << ((random_number(1) & 1) + 2);
            }
            t->timer3 = (random_number(1) & 7) + 4;
            moth->flyFlags |= bit;
        }
        if (((u8)(moth->flyFlags & 0xC)) & 4) {
            f32 scale;
            t->pos[1] += 8.0f;
            scale = t->moveScale + D_00239D14;
            t->moveScale = scale;
            if (scale >= D_00239E50) {
                t->moveScale = D_00239E50;
            }
        } else {
            f32 scale;
            t->pos[1] -= 8.0f;
            scale = t->moveScale - D_00239D14;
            t->moveScale = scale;
            if (scale <= 1.0f) {
                t->moveScale = 1.0f;
            }
        }
        break;
    case 2:
        if (Moth_ProbeWall(t, wallNormal, wallHit, 0, 300.0f) != 0) {
            func_3405D0(away, wallNormal, 300.0f);
            func_3404F0(away, away, wallHit);
            if ((s16)((s16)func_346C50(t->pos, away) - t->rot[1]) >= 0) {
                t->spin[1] = (s32)D_0023BF7C * 0x200;
            } else {
                t->spin[1] = (s32)D_0023BF7C * -0x200;
            }
            t->timer2 = 4 / (s32)D_0023BF7C;
        }
        if (t->timer2 != 0) {
            if (--t->timer2 <= 0) {
                t->timer2 = 0;
            }
            t->rot[1] += t->spin[1];
        }
        if (--t->timer3 <= 0) {
            if (D_003065AA[0] == 0x23 && D_003065AA[1] == 0x18) {
                floorY = -1200.0f;
            } else {
                floorY = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
            }
            moth->flyFlags &= ~0xC;
            if (t->pos[1] <= floorY + 280.0f) {
                bit = 4;
            } else if (t->pos[1] >= floorY + 420.0f) {
                bit = 8;
            } else {
                bit = 1 << ((random_number(1) & 1) + 2);
            }
            t->timer3 = (random_number(1) & 7) + 4;
            moth->flyFlags |= bit;
        }
        if (((u8)(moth->flyFlags & 0xC)) & 4) {
            f32 scale;
            t->pos[1] += 8.0f;
            scale = t->moveScale + D_00239D14;
            t->moveScale = scale;
            if (scale >= D_00239E50) {
                t->moveScale = D_00239E50;
            }
        } else {
            f32 scale;
            t->pos[1] -= 8.0f;
            scale = t->moveScale - D_00239D14;
            t->moveScale = scale;
            if (scale <= 1.0f) {
                t->moveScale = 1.0f;
            }
        }
        below[0] = 0.0f;
        below[2] = 0.0f;
        below[1] = -3000.0f;
        func_3404F0(below, below, t->pos);
        if (Coll_IsLineBlocked(t->pos, below, 0xFF, 0x81) == 1) {
            t->timer1 = 0;
        } else if (++t->timer1 >= 5) {
            t->act[2]++;
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        break;
    case 3:
        t->act[2]++;
        moth->fallVel[0] = 0.0f;
        moth->fallVel[1] = 3.0f;
        moth->fallVel[2] = 0.0f;
        t->accel[0] = 0.0f;
        t->accel[1] = D_00239D54;
        t->accel[2] = 0.0f;
        if (D_003065AA[0] == 0x23 && D_003065AA[1] == 0x18) {
            below[0] = 0.0f;
            below[2] = 0.0f;
            below[1] = -3000.0f;
            func_3404F0(below, below, t->pos);
            Coll_IsLineBlocked(t->pos, below, 0xFF, 0x81);
            moth->wallPoint[1] = -3200.0f;
        } else {
            moth->wallPoint[1] = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
        }
        Moth_SetMotion(t, 0x1E);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 4:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        func_3404F0(t->pos, t->pos, moth->fallVel);
        func_3404F0(moth->fallVel, moth->fallVel, t->accel);
        if (t->motionTracks[0].frame >= 60.0f) {
            t->act[2]++;
            t->accel[1] = D_00239E54;
        }
        break;
    case 5:
        floorY = moth->wallPoint[1];
        func_3404F0(t->pos, t->pos, moth->fallVel);
        func_3404F0(moth->fallVel, moth->fallVel, t->accel);
        if (moth->fallVel[1] <= -30.0f) {
            moth->fallVel[1] = -30.0f;
        }
        if (t->pos[1] <= floorY) {
            t->pos[1] = floorY;
            Moth_SetAction(t, 4, 0);
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        break;
    }
}


/* Action 3, step 7. Dies on the wall: slides down, drops off, then dies as it does in the air. */
void Moth_DieOnWall(Enemy *t) {
    t->hitShape = D_0023AB5C[0];
    t->unkC70 = *D_006F4CA4[0]->unk4;
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Moth_SetMotion(t, 0xA);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++;
            Moth_SetMotion(t, 0xC);
        }
        break;
    case 2:
        t->pos[1] -= 4.0f;
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++;
            Moth_SideStep(t, 1);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) == 1) {
            t->rot[1] = t->rot[1] + 0x7FFF + 1;
            t->posture = 1;
            Moth_KeepMotion(t, 5);
            activate_actor_animation_track_banks((DrawObjFull *)t);
            t->act[0] = 3;
            t->act[1] = 6;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        break;
    }
}

/* Action 4. Dead and gone. */
void Moth_Gone(Enemy *t) {
    (&jtbl_23A96C)[t->act[1]](t);
}

/* Action 4, step 0. Hides the moth and takes it out of play. */
void Moth_Hide(Enemy *t) {
    t->visible = 0;
    t->moveFlags = 0x1F;
    t->noHitTimer = 0xFF;
    t->unkBA5 = 1;
    t->enemyFlags |= 0x201;
    t->enemyFlags |= 8;
}

/* Remembers the action and starts action 1: leaving the wall if it was idle, else idling. */
void Moth_ChangeAction(Enemy *t) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->prevAct[1] == 0) {
        t->unkBA0 = 1;
    } else {
        t->unkBA0 = 0;
    }
    t->act[0] = 1;
    t->act[1] = t->unkBA0;
    Moth_StartTimers(t);
    t->unkC36 = 1;
}

/* Moth_ChangeAction, once it has seen a target. */
void Moth_FinishIdle(void *t) {
    Moth_ChangeAction(t);
}

/* Chooses what a flying moth does next: attacks a target in reach, else flies on (step 2 or 3, at random). */
void Moth_ChooseAction(Enemy *t) {
    Enemy *target = t->target;
    s32 code;

    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (target == NULL || t->unkBF8[(u8)t->unkC25][t->unkC26] < 250) {
        if (!(random_number(1) & 3)) {
            t->act[0] = 1;
            t->act[1] = 3;
        } else {
            t->act[0] = 1;
            t->act[1] = 2;
        }
    } else {
        code = (s8)select_interaction_response_code_from_actor_policy_and_contact_candidate(t, 0x2AA8, 0x16, 400.0f);
        switch (code) {
        case 1:
        case 2:
            if (random_number(1) & 3) {
                t->act[0] = 1;
                t->act[1] = 2;
            } else {
                t->act[0] = 1;
                t->act[1] = 3;
            }
            break;
        case 3:
            if ((((DrawObjFull *)target)->unkBA0 & 0x02000178) || target->act[0] == 5) {
                t->act[0] = 1;
                t->act[1] = 2;
            } else if (t->hp <= t->maxHp / 5) {
                t->act[0] = 2;
                t->act[1] = 0;
            }
            break;
        case 4:
            if ((((DrawObjFull *)target)->unkBA0 & 0x02000178) || target->act[0] == 5) {
                t->act[0] = 1;
                t->act[1] = 2;
            } else {
                t->act[0] = 2;
                t->act[1] = 0;
            }
            break;
        }
    }
    Moth_StartTimers(t);
    t->unkC36 = 1;
}

/* Starts an action at a step. */
void Moth_SetAction(Enemy *t, s32 act, s32 step) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    Moth_StartTimers(t);
    t->unkC36 = 1;
}

/* Does nothing: what is left of it only reads t->act[2]. */
/* match: volatile keeps the read; an empty switch or if on the step compiles to nothing. */
static void Moth_Unused(Enemy *t) {
    if (t->target != NULL) {
        if (t->act[0] == 1) {
            *(volatile u8 *)&t->act[2];
        }
    }
}

/* Sets the timers for the action it is starting: idling and leaving the wall take a random time. */
void Moth_StartTimers(Enemy *t) {
    t->timer1 = 0;
    *(s16 *)t->unkC = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
            t->timer1 = D_006D8C40[random_number(1) & 7];
            break;
        case 1:
            t->timer1 = func_00603480();
            break;
        }
        break;
    case 2:
    case 3:
    case 4:
        break;
    }
    Moth_Unused(t);
}


/* Answers a hit, starts the hurt or death step (or knockback slots), and raises event flag 0x4F on death. */
s32 Moth_TakeHit(Thing *t) {
    Moth *moth = (Moth *)t;
    Enemy *attacker;
    s32 res;

    attacker = Thing_GetHeldObject(t);
    t->partner = attacker;
    if (t->grabAnswer == 1) {
        t->grabAnswer = 0;
        if (attacker != NULL && (attacker->type == 0 || attacker->type == 1)) {
            attacker->grabAnswer = 6;
        }
    }
    if (return_cached_target_bearing_relative_to_source_yaw_minus4000_candidate((DrawObjFull *)t,
                                                                                (u8 *)attacker) > 0x8000) {
        t->hitWhere = 2;
    } else {
        t->hitWhere = 1;
    }
    if (attacker->pos[1] <= t->pos[1]) {
        t->hitWhere |= 8;
    } else {
        t->hitWhere |= 4;
    }
    D_006F74F0[t->hitKind](t, 9);
    if (t->damage > 0) {
        clear_class_zero_actor_d2c_word_candidate((DrawObjFull *)attacker);
    }
    res = (u8)apply_actor_damage_and_classify_authorized_death_or_accumulated_response_candidate(t, attacker, 100);
    if (res == 2) {
        res = 0;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->shadowDef = D_0023AB50[0];
    spawn_actor_effect82_with_mode_selected_multiplicity_candidate((DrawObjFull *)t, 2);
    if (t->act[0] == 2) {
        if (t->found != NULL) {
            ((Enemy *)t->found)->grabAnswer = 6;
        }
        Net_ReportHit((DrawObjFull *)t);
        t->contactFlags |= 1;
        if (res != 0) {
            Moth_ChooseDeathStep(t);
        } else {
            Moth_ChooseHurtStep(t);
        }
    } else if (t->act[0] == 3) {
        if (t->act[1] == 6 || t->act[1] == 7) {
            initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(D_23A958, (Knock *)moth->slots);
        } else if (res != 0) {
            Moth_ChooseDeathStep(t);
        } else {
            initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(D_23A958, (Knock *)moth->slots);
        }
    } else if (t->act[0] == 4) {
        if (res != 0) {
            Moth_ChooseDeathStep(t);
        } else {
            initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(D_23A958, (Knock *)moth->slots);
        }
    } else {
        if (res != 0) {
            Moth_ChooseDeathStep(t);
        } else {
            Moth_ChooseHurtStep(t);
        }
    }
    if ((u8)res == 1) {
        refresh_actor_control_and_store_explicit_substate_candidate((Thing *)t, 0);
        D_0071A030[t->set].dead = 1;
        EvFlag_PutAsOurs(0x4F, 1);
    }
    return 1;
}


/* Chooses the step of action 3 for a hit it survives, by how hard it was (parts2[0], 0 to 2). Returns 0. */
s32 Moth_ChooseHurtStep(Thing *t) {
    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    switch (t->parts2[0]) {
    case 0:
        if (t->unkBA3 == 1) {
            t->act[1] = 3;
        } else {
            t->act[1] = 0;
        }
        break;
    case 1:
        if (t->unkBA3 == 1) {
            t->act[1] = 4;
        } else {
            t->act[1] = 1;
        }
        break;
    case 2:
        if (t->unkBA3 == 1) {
            t->act[1] = 5;
        } else {
            t->act[1] = 2;
        }
        break;
    }
    return 0;
}

/* Chooses the step of action 3 for a hit that kills it: in the air or on the wall. */
void Moth_ChooseDeathStep(Thing *t) {
    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    switch (t->unkBA3) {
    case 1:
        t->act[1] = 6;
        break;
    case 0:
        t->act[1] = 7;
        break;
    }
}

/* Starts a motion unless it is playing already, blending into it when moving or gone. */
void Moth_SetMotion(Thing *t, s32 motion) {
    f32 blend = 0.0f;
    s16 cur = t->unk520;

    if (cur != motion) {
        if (t->act[0] == 1 || t->act[0] == 4) {
            blend = 5.0f * D_0023BF7C;
        }
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, motion, 0.0f, blend);
    }
}

/* Starts a motion without blending, or plays it on when it is playing already. */
void Moth_KeepMotion(Thing *t, s32 motion) {
    if (t->unk520 != motion) {
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, motion, 0.0f, 0.0f);
    } else {
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
    }
}

/* The motion for a hit in the air: by how hard it was, where it landed and which side the attacker is on. */
s32 Moth_HurtMotion(Thing *t) {
    Thing *attacker = t->attacker;
    s32 angle;
    s32 side;

    angle = ((u16)func_346C50(t->pos, attacker->pos) - t->rot[1]) & 0xFFFF;
    if (angle >= 0x1555 && angle < 0x6AAC) {
        side = 1;
    } else if (angle >= 0x9555 && angle < 0xEAAC) {
        side = 2;
    } else {
        side = 0;
    }
    switch (t->parts2[0]) {
    case 0:
        side += 0xF;
        break;
    case 1:
        if (t->unkB1F & 8) {
            side += 0x12;
        } else {
            side += 0x15;
        }
        break;
    case 2:
        if (t->unkB1F & 8) {
            side += 0x18;
        } else {
            side += 0x1B;
        }
        break;
    }
    return side;
}

/* Drops off the wall to whichever side has more room (other motions when it is falling already). */
void Moth_SideStep(Thing *t, s32 falling) {
    f32 rightHit[3];
    f32 leftHit[3];
    f32 normal[3];
    f32 right;
    f32 left;
    f32 dx;
    f32 dz;

    right = left = 1000.0f;
    if (Moth_ProbeWall(t, normal, rightHit, 0x4000, 1000.0f) != 0) {
        dx = rightHit[0] - t->pos[0];
        dz = rightHit[2] - t->pos[2];
        right = func_00341860(dx * dx + dz * dz);
    }
    if (Moth_ProbeWall(t, normal, leftHit, -0x4000, 1000.0f) != 0) {
        dx = leftHit[0] - t->pos[0];
        dz = leftHit[2] - t->pos[2];
        left = func_00341860(dx * dx + dz * dz);
    }
    if (!(right < left)) {
        if (falling != 0) {
            Moth_SetMotion(t, 0xD);
        } else {
            Moth_SetMotion(t, 2);
        }
        activate_actor_animation_track_banks((DrawObjFull *)t);
        return;
    }
    if (falling != 0) {
        Moth_SetMotion(t, 0xE);
    } else {
        Moth_SetMotion(t, 3);
    }
    activate_actor_animation_track_banks((DrawObjFull *)t);
}

/* Looks for a wall within reach, at an angle to its heading. Returns 1 and where it is when there is one. */
s32 Moth_ProbeWall(Thing *t, f32 *normalOut, f32 *hitOut, s16 yawOffset, f32 reach) {
    s32 kind;
    f32 hit[3];
    f32 normal[3];
    f32 to[3];
    s16 yaw;

    yaw = t->rot[1] + yawOffset;
    to[0] = reach * func_3400C0(yaw);
    to[2] = reach * func_340100(yaw);
    to[1] = 0;
    func_3404F0(to, to, t->pos);
    if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(
            t->pos, to, hit, normal, 0x20FFFF, 0, &kind) != 0 && !(kind & 2)) {
        *(Vec3 *)normalOut = *(Vec3 *)normal;
        *(Vec3 *)hitOut = *(Vec3 *)hit;
        return 1;
    }
    return 0;
}

/* In scenario 0x23, room 0x18, pushes the moth back out when its step crossed one of three fixed walls. */
#ifdef NON_MATCHING /* 178 instructions, not 195: the original keeps its vectors' y and z addresses in registers */
void Moth_StayOutsideWalls(Thing *t) {
    QuadSet quads;
    V4 normal;
    V4 start;
    V4 hit;
    V4 rel;
    V4 dir;
    f32 at;
    f32 along;
    f32 den;
    u16 i;
    f32 *q;

    quads = D_006D8C60;
    if ((D_003065AA[0] != 0x23) || (D_003065AA[1] != 0x18)) {
        return;
    }
    start.x = ((Moth *)t)->lastPos.x;
    start.y = ((Moth *)t)->lastPos.y;
    start.z = ((Moth *)t)->lastPos.z;
    func_00340560(&dir.x, t->pos, &start.x);
    for (i = 0; i < 3; i++) {
        q = quads.v[i];
        if (func_003406C0(q, q + 3, q + 6, &normal.x) != 1) {
            continue;
        }
        if (!(flvecInnerProduct(&normal.x, &dir.x) < 0.0f)) {
            continue;
        }
        func_00340560(&rel.x, q, &start.x);
        along = flvecInnerProduct(&rel.x, &normal.x);
        den = flvecInnerProduct(&dir.x, &normal.x);
        hit.x = start.x + dir.x * along / den;
        hit.y = start.y + dir.y * along / den;
        hit.z = start.z + dir.z * along / den;
        if (dir.x != 0.0f) {
            at = (hit.x - start.x) / dir.x;
        } else if (!(dir.y != 0.0f)) {
            at = (hit.z - start.z) / dir.z;
        } else {
            at = (hit.y - start.y) / dir.y;
        }
        if (at <= 0.0f || !(at <= 1.0f)) {
            continue;
        }
        if (func_00340AE0(q, q + 3, q + 6, &hit.x) != 0 || func_00340AE0(q + 3, q + 9, q + 6, &hit.x) != 0) {
            func_003405D0(&normal.x, &normal.x, 20.0f);
            func_003404F0(t->pos, &hit.x, &normal.x);
            return;
        }
    }
}
#endif

/* Gives off an effect and a sound every so often: every 60 frames while idle, every 15 otherwise. */
void Moth_TickEffect(Thing *t) {
    Moth *moth = (Moth *)t;
    s32 mode;
    s32 timer;

    timer = t->act[0];
    switch (timer) {
    case 1:
        if (t->act[1] > 0) {
            mode = 0;
            timer = 15;
        } else {
            mode = 0;
            timer = 60;
        }
        break;
    case 2:
    case 3:
        mode = 1;
        timer = 15;
        break;
    default:
        return;
    }
    if (--moth->effectTimer <= 0) {
        moth->effectTimer = timer;
        spawn_actor_effect82_with_mode_selected_multiplicity_candidate((DrawObjFull *)t, mode);
        func_005524F0((DrawObjFull *)t, t->mtx, ((Mat44 **)t->model->unk820)[3]->m[3], t->rot, 5, 0);
        request_spatial_actor_sound_bank12(t, 8, 0);
    }
}
