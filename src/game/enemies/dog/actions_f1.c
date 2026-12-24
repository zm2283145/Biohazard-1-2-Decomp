/* FILE 1 ONLY | game > enemies > dog > actions_f1.c */
/* Pinned bite, ballistic recoil, downed twitching, target action choice, and hit reaction for Cerberus (type 2). */

#include "dog_f1.h"

/* Action 2, step 2. Pins its target at a character-scaled offset in motion 0x18, takes 500 damage if shaken off with
   grabAnswer 5, or releases after 4 bite cycles into motion 0x19 before exiting by slope pitch.
   File 1 only. */
void Dog_BiteHeldTarget(Thing *t) {
    Thing *target = t->target;
    Vec3 ofs;

    if (target == NULL) {
        return;
    }
    t->moveFlags |= 4;
    switch (t->act[2]) {
    case 0:
        t->moveFlags |= 1;
        if (target->motionKind != 0xB0) {
            choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(t);
        } else {
            t->act[2]++;
            Dog_ChangeMotion(t, 0x18, 0.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
            t->timer1 = 4;
            ofs = D_006DA988;
            if (target->set == 1) {
                ofs.z = -166.0f;
            } else if (target->set == 6) {
                ofs.z = -178.0f;
            }
            Vec3_Scale(&ofs.x, &ofs.x, target->scale[2]);
            flvecRotY(&ofs.x, kTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
            t->pos[0] = target->pos[0] + ofs.x;
            t->pos[2] = target->pos[2] + ofs.z;
        }
        break;
    case 1:
        t->moveFlags |= 1;
        if (t->grabAnswer == 5) {
            t->act[2] = 3;
            t->hp -= 500;
            Dog_ChangeMotion(t, 0x1B, 0.0f);
        } else if (t->grabAnswer == 4 || target->motionKind != 0xB0) {
            t->act[2] = 3;
            t->unkC82 = 1;
            Dog_ChangeMotion(t, 0x19, 0.0f);
        } else if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) == 2 && --t->timer1 <= 0) {
            t->act[2]++;
            target->grabAnswer = 0x63;
        }
        break;
    case 2:
        t->act[2]++;
        t->unkC82 = 1;
        Dog_ChangeMotion(t, 0x19, 0.0f);
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            if (t->rot[0] != 0) {
                Dog_StartAction(t, 3, 5);
            } else {
                Dog_StartDown(t);
            }
        }
        break;
    }
}

/* Action 3, step 4. Launches backward away from its attacker in motion 0x22 along a ballistic arc, lands in motion
   0x23, and transitions to step 5 on slopes or its health-dependent downed state on level ground.
   File 1 only. */
void Dog_StepBallisticRecoil(Thing *t) {
    DogRecoilView *dog = (DogRecoilView *)t;
    Thing *hit = t->partner;
    f32 dir[3];
    f32 len;
    f32 dy;

    if (hit == NULL) {
        return;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->noFloor = 1;
        t->rot[1] = Enemy_GetBearingToPlayer(t, (s8)hit->kind);
        t->pos[1] = ((DogModelBones *)t->model)->jointMtx->m[3][1];
        Dog_ChangeMotion(t, 0x22, 0.0f);
        PointToPoint(dir, t->pos, hit->pos);
        dir[1] = 0.0f;
        len = flvecCalcLength(dir);
        if (len != 0.0f) {
            Vec3_Scale(dir, dir, 10.0f / len);
        } else {
            dir[0] = dir[2] = 0.0f;
        }
        *(Vec3 *)dog->recoilVel = *(Vec3 *)dir;
        dy = t->pos[1] - t->floorY;
        if (dy == 0.0f) {
            dy = D_00239E14;
        }
        Dog_StartJumpTimer(t, dy, 0.0f);
        if (t->timer1 <= 0) {
            t->act[2]++;
            Dog_ChangeMotion(t, 0x23, 0.0f);
        }
        break;
    case 1:
        t->noFloor = 1;
        dog->recoilVel[1] -= t->accel[1];
        func_003404F0(t->pos, t->pos, dog->recoilVel);
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 18.0f / (f32)t->timer1) > 0) {
            t->act[2]++;
            Dog_ChangeMotion(t, 0x23, 0.0f);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            t->pos[1] = t->floorY;
            if (t->rot[0] != 0) {
                Dog_StartAction(t, 3, 5);
            } else {
                Dog_StartDown(t);
            }
        }
        break;
    }
}

/* Action 4, step 1. Lies downed in motion 0x2B with periodic motion-0x27 twitches until timer1 expires (living) or the
   enemy-set respawn timer clears (dead), then enters action 4, step 2.
   File 1 only. */
void Dog_LieDownAndTwitch(Thing *t) {
    t->enemyFlags |= 0x201;
    t->moveFlags |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->motion == 0x1F) {
            t->rot[1] -= 0x4000;
        } else if (t->motion == 0x23) {
            t->rot[1] += 0x16C1;
        } else if (t->motion == 0x25) {
            t->rot[1] -= 0x24F9;
        } else if (t->motion == 0x19 || t->motion == 0x1B) {
            t->rot[0] = -t->rot[0];
            t->rot[1] += -0x8000;
        }
        Dog_ChangeMotion(t, 0x2B, 102.0f);
        Enemy_ForgetTargets(t);
        if (t->timer1 < 0) {
            refresh_actor_control_and_snapshot_current_substate_candidate(t);
            t->act[2] = 2;
            t->hp = 0;
        }
        t->timer3 = ((random_number(1) % 30) + 30) / gFrameStep;
        break;
    case 1:
        if (--t->timer1 < 0) {
            Dog_StartAction(t, 4, 2);
        } else if (--t->timer3 < 0) {
            t->act[2] = 3;
            Dog_ChangeMotion(t, 0x27, 0.0f);
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 0.0f);
        break;
    case 2:
        if (--t->timer3 < 0) {
            t->act[2] = 4;
            Dog_ChangeMotion(t, 0x27, 0.0f);
        }
        if (gEnemySetTimer[t->set] == 0xFF) {
            Dog_StartAction(t, 4, 2);
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 0.0f);
        break;
    case 3:
    case 4:
        t->timer1--;
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2] -= 2;
            t->timer3 = ((random_number(1) % 120) + 60) / gFrameStep;
            Dog_ChangeMotion(t, 0x2B, 102.0f);
        }
        break;
    case 5:
        t->act[2] = 2;
        Dog_ChangeMotion(t, 0x2B, 102.0f);
        t->timer3 = ((random_number(1) % 120) + 60) / gFrameStep;
        break;
    }
}

/* Chooses the dog's next chase, circle, or leap-attack step from target status, distance, relative facing, and RNG.
   File 1 only. */
void Dog_ChooseTargetAction(Thing *t) {
    s16 diff;
    s32 r;
    Thing *target = t->target;

    if (target == NULL) {
        return;
    }
    if (((DogTargetFlags *)target)->targetFlags & 0x02000000) {
        t->act[0] = 1;
        if (random_number(1) & 1) {
            t->act[1] = 10;
        } else {
            t->act[1] = 11;
        }
        return;
    }
    diff = Enemy_GetRawPlayerAngle(t, (s8)target->kind) - target->rot[1];
    if (!(t->targetDist < 300.0f) &&
        test_and_apply_related_actor_interaction_admission_candidate(
            t, (DrawObjFull *)target, 0x1554, 0x11, 500.0f) != 0) {
        t->act[0] = 2;
        t->act[1] = 0;
    } else if (test_and_apply_related_actor_interaction_admission_candidate(
                   t, (DrawObjFull *)target, 0x2AA8, 0x11, 200.0f) != 0) {
        t->act[0] = 2;
        if (test_actor_and_related_flag176_bit_zero_candidate(t) == 0) {
            t->act[1] = 0;
        } else if (t->rot[0] == 0 && diff < 0x4000 && diff > -0x4000) {
            t->act[1] = 1;
        } else {
            t->act[1] = 0;
        }
    } else {
        t->act[0] = 1;
        if (target->motionKind == 3) {
            t->act[1] = 5;
        } else if (!(t->targetDist <= 800.0f)) {
            if ((random_number(1) & 0xF) < 6) {
                t->act[1] = 4;
            } else {
                t->act[1] = 5;
            }
        } else if (!(t->targetDist <= 500.0f)) {
            t->act[1] = 4;
        } else {
            r = random_number(1) & 7;
            if (r < 2) {
                t->act[1] = 12;
                t->timer3 = 1;
                if (test_actor_and_related_flag176_bit_zero_candidate(t) == 0) {
                    t->act[1] = 0;
                } else if (t->targetDist < 300.0f && diff < 0x4000 && diff > -0x4000) {
                    t->act[3] = 1;
                } else {
                    t->act[3] = 0;
                }
            } else if (r < 5) {
                t->act[1] = 10;
            } else {
                t->act[1] = 11;
            }
        }
    }
}

s32 select_interaction_response_code_from_actor_policy_and_contact_candidate(Thing *t, s32 range, s32 a, f32 far);
f32 flAbs(f32 x);
void Dog_PickIdleStep(Thing *t);
void Dog_StartStepTimers(Thing *t);

#ifdef NON_MATCHING   /* 12 of 315 words, all register choice: the original keeps the contact code in s2 and the
                         angle difference in s0 (here the other way round) */
/* Starts the dog's next action: idles while it wants its target less than 250 (unless it was in action 1, step 5),
   else by what its target's contact asks: circles (1), side steps (2), bites, leaps or circles by distance and facing
   (3), the target action choice (4); when it was circling (step 9) or stalking (step 5) it turns to its target first
   (step 12, or step 6). It then starts the step's timers and tells the other machines.
   File 1 only. */
void choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(Thing *t) {
    s32 code;
    s8 near;
    s16 diff;
    Thing *target = t->target;

    if (target == NULL) {
        return;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->interest[t->targetIsNpc][t->targetIndex] < 0xFA && t->act[1] != 5) {
        Dog_PickIdleStep(t);
        return;
    }
    code = select_interaction_response_code_from_actor_policy_and_contact_candidate(t, 0x2AA8, 0x11, 500.0f);
    switch (code = (s8)code) {
    case 1:
        t->act[0] = 1;
        if (target->motionKind == 3) {
            t->act[1] = 5;
        } else if (!(t->targetDist <= 800.0f)) {
            if ((random_number(1) & 0xF) < 6) {
                t->act[1] = 4;
            } else {
                t->act[1] = 5;
            }
        } else {
            t->act[1] = 4;
        }
        break;
    case 2:
        t->act[0] = 1;
        if (random_number(1) & 1) {
            t->act[1] = 7;
        } else {
            t->act[1] = 8;
        }
        break;
    case 3:
        if (!(((DogTargetFlags *)target)->targetFlags & 0x02000000)) {
            diff = Enemy_GetRawPlayerAngle(t, (s8)target->kind) - target->rot[1];
            if (t->targetDist < 200.0f && flAbs(target->pos[1] - t->pos[1]) < 20.0f &&
                !(FIELD(target, u32, 0xBA0) & 0x800000) &&
                (near = test_actor_and_related_flag176_bit_zero_candidate(t)) != 0 && t->targetAngle > -0x4000 &&
                t->targetAngle < 0x4000 && diff > -0x4000 && diff < 0x4000) {
                t->act[0] = 2;
                t->act[1] = 1;
            } else if (t->targetDist < 500.0f && t->targetAngle > -0x3000 && t->targetAngle < 0x3000) {
                t->act[0] = 2;
                t->act[1] = 0;
            } else {
                t->act[0] = 1;
                if (random_number(1) & 1) {
                    t->act[1] = 10;
                } else {
                    t->act[1] = 11;
                }
            }
        } else {
            t->act[0] = 1;
            if (random_number(1) & 1) {
                t->act[1] = 10;
            } else {
                t->act[1] = 11;
            }
        }
        break;
    case 4:
        Dog_ChooseTargetAction(t);
        break;
    default:
        if (t->unkC27 == 0) {
            Dog_ChooseTargetAction(t);
            break;
        }
        t->act[0] = 1;
        if (random_number(1) & 1) {
            t->act[1] = 10;
        } else {
            t->act[1] = 11;
        }
        break;
    }
    if (t->prevAct[0] == 1 && t->prevAct[1] == 9 && ((s8)code == 3 || (s8)code == 4) && t->act[1] != 9 && t->act[1] != 8) {
        if (t->targetAngle >= 0x1556 || t->targetAngle < -0x1555) {
            if (t->act[0] == 2) {
                t->timer3 = 1;
            } else {
                t->timer3 = 0;
            }
            t->act[3] = t->act[1];
            t->act[0] = 1;
            t->act[1] = 12;
        }
    } else if (t->prevAct[0] == 1 && t->prevAct[1] == 5 && t->act[0] == 1 && t->act[1] != 5) {
        t->act[3] = t->act[1];
        t->act[0] = 1;
        t->act[1] = 6;
    } else if (((s8)code == 3 || (s8)code == 4) && t->act[1] != 9 && t->act[1] != 8 &&
               (t->targetAngle >= 0x1001 || t->targetAngle < -0x1000)) {
        if (t->act[0] == 2) {
            t->timer3 = 1;
        } else {
            t->timer3 = 0;
        }
        t->act[3] = t->act[1];
        t->act[0] = 1;
        t->act[1] = 12;
    }
    Dog_StartStepTimers(t);
    t->tellOthers = 1;
}
#endif
/* Applies incoming hit damage, sound, and enemy-set death state to the dog and selects its recoil, knockdown, or
   knockback slot response.
   File 1 only. */
s32 Dog_TakeHit(Thing *t) {
    Thing *hit;
    s8 res;
    u8 act0;

    hit = Enemy_FindAttacker(t);
    t->partner = hit;
    if (t->grabAnswer == 1) {
        t->grabAnswer = 0;
        hit->grabAnswer = 6;
    }
    gHitEffects[t->hitKind](t, 2);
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
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    act0 = t->act[0];
    if (act0 == 2) {
        t->contactFlags |= 1;
        if (t->act[1] == 2) {
            if (t->act[2] < 2) {
                if (t->found != NULL) {
                    ((Thing *)t->found)->grabAnswer = 6;
                }
                Net_ReportHit((DrawObjFull *)t);
                return 0;
            }
            Knockback_StartRandomPair(D_0023AB10, (Knock *)t->unkCD8);
            return 2;
        }
        if (t->act[1] == 0) {
            t->act[0] = 3;
            t->act[1] = 4;
        } else {
            t->act[0] = 3;
            t->act[1] = 1;
        }
    } else if (act0 == 3) {
        if (res != 0) {
            t->act[0] = 3;
            t->act[1] = 1;
        } else {
            Knockback_StartRandomPair(D_0023AB10, (Knock *)t->unkCD8);
            return 2;
        }
    } else if (act0 == 4) {
        if (res == 1 && (t->act[1] == 2 || t->act[1] == 3)) {
            t->act[0] = 4;
            t->act[1] = 0;
        } else if (t->act[1] == 1 && res == 1) {
            t->act[0] = 4;
            t->act[1] = 0;
        } else {
            t->act[0] = 4;
            t->act[1] = 4;
        }
    } else if (act0 == 1 && t->act[1] == 5) {
        t->act[0] = 3;
        t->act[1] = 3;
    } else {
        t->act[0] = 3;
        if (t->hitStrength == 0) {
            t->act[1] = 0;
        } else {
            t->act[1] = 1;
        }
    }
    t->act[2] = 0;
    t->act[3] = 0;
    return 1;
}

typedef struct {
    f32 v[4];
} DogScaleRow;

extern u32 gEventFlags[];
extern u8 D_0071A05A[];
extern DogScaleRow D_006DA9A0;
void EvFlag_PutAsOurs(s32 id, s32 on);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);

/* Action 5, step 3: the dog appears (motion 0x14 from frame 18), raises event flag params[5] if it is clear and takes
   its size from D_006DA9A0 by params[6]. Then, with motion 0x15, it falls to the floor in at least 14 frames (a jump
   timer when there is a floor below, else the frame step as its pull), and goes to action 1, step 5 and tells the
   other machines.
   File 1 only. */
/* match: the flag word is read into a local first, and the floor height and the motion speed before the fall. */
void Dog_DropInStep(Thing *t) {
    DogRecoilView *dog = (DogRecoilView *)t;
    f32 dy;
    f32 floorY;
    u32 w;
    f32 rate;

    t->moveFlags |= 0xD;
    t->noFloor = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        Dog_ChangeMotion(t, 0x14, 18.0f);
        w = gEventFlags[t->params[5] >> 5];
        if (!(w & (1 << (t->params[5] & 0x1F)))) {
            EvFlag_PutAsOurs(t->params[5], 1);
        }
        {
            DogScaleRow sizes = D_006DA9A0;

            t->unkC40 = sizes.v[t->params[6] & 3] / 400.0f;
        }
        dog->recoilVel[1] = 0.0f;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++;
        }
        break;
    case 2:
        t->act[2]++;
        Dog_ChangeMotion(t, 0x15, 0.0f);
        if (t->floorKind != 0xFF) {
            dy = t->pos[1] - t->floorY;
            if (dy == 0.0f) {
                dy = D_00239E14;
            }
            Dog_StartJumpTimer(t, dy, 0.0f);
        } else {
            t->accel[1] = (u32)gFrameStep;
            t->timer1 = 14;
        }
        if (t->timer1 < 14) {
            t->timer1 = 14;
        }
        break;
    case 3:
        floorY = t->floorY;
        rate = 14.0f / (f32)t->timer1;
        dog->recoilVel[1] -= t->accel[1];
        t->pos[1] += dog->recoilVel[1];
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, rate) > 0) {
            t->pos[1] = floorY;
            Dog_StartAction(t, 1, 5);
            t->unkC2B = 0;
            D_0071A05A[t->set * 0x60] = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
        }
        if (t->pos[1] < floorY) {
            t->pos[1] = floorY;
        }
        break;
    }
}
