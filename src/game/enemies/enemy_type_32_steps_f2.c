// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_type_32_steps_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's enemy type 32: whether a wall is ahead, how it chases, turns to its route and walks to its spot, and what
   it does near its target. */

#include "common.h"
#include "enums/scenario.h"
#include "enemy_type_32_steps_f2.h"

Vec3 D_0071C490 = {
    10750.0f, 0.0f, 3400.0f,
};

u32 D_0071C4B0[48] = {
    0x44638000U, 0x00000000U, 0x44C94000U, 0x4591A000U, 0x00000000U, 0x44D20000U, 0x00000000U, 0x41A00000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x42C80000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00320000U, 0xFFFFFF01U, 0x00000000U, 0x42700000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x42700000U, 0x00000000U, 0x42480000U, 0x00000001U, 0x00000000U, 0x00000000U, 0x00000000U,
    0xBF800000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x42700000U, 0x00000000U, 0x42480000U,
};

/* What is in its way within `far` units: 0 nothing, 1 a wall, 2 a wall it stands against, 3 something of the room
   (variant 4 only).
   Runs when Thing_RunDash, Enemy32_StepLieInWait and Enemy32_StepLieInWaitForFlag call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
/* match: Coll_IsBlockedOnGrid0 is not declared here, so that the call gives an int, which the original tests whole. */
s8 Enemy32_CheckWallAhead(ActorF2 *o, f32 far) {
    s32 hit;
    Vec3 ahead = D_0071C4C8;
    Vec3 back;
    s16 turn;

    ahead.z = far;
    flvecRotY(&ahead, kTwoPi * (f32)(s32)(u16)o->rot[1] / 65536.0f);
    func_003404F0(&ahead, &ahead, o->pos);
    if (Coll_IsBlockedOnGrid0(o->pos, &ahead.x, 0x20FFFF, 0, &hit) != 0) {
        if (o->unk4 == 4 && (hit & 0xF0000000)) {
            return 3;
        }
        return 1;
    }
    if (o->act[0] == 2 && o->act[1] == 5) {
        return 0;
    }
    if (o->wallFlags & 1) {
        back = D_0071C4D8;
        flvecRotY(&back, kTwoPi * (f32)(s32)(u16)o->rot[1] / 65536.0f);
        func_003404F0(&back, &back, o->pos);
        turn = func_00346C50(&back.x, o->wallNormal) - o->rot[1];
        if (turn > -0x2000 && turn <= 0x1FFF) {
            return 2;
        }
    }
    return 0;
}

/* Runs after its target along the nav points until the step's time is up or it is within 600 units.
   Runs as entry 4 of the table that func_005D4E30 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy32_StepChase(ActorF2 *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Actor_ChangeMotionSlow((ActorD *)o, 3, 0.0f);
        activate_actor_animation_track_banks(o);
        o->unk9A = (gFrameStep << 14) / 154 / 2;
        if (gNavNodeCount > 0) {
            if (o->unkBFC != 1 || o->unkBFD != 4) {
                Enemy32_UpdateChaseGoal((Thing *)o, 0);
            } else {
                Enemy32_UpdateChaseGoal((Thing *)o, 1);
            }
        }
        break;
    case 1:
        if (--o->timer1 < 0 || o->targetDist < 600.0f) {
            Enemy32_ChooseNextAction(o);
        } else if (o->motionTracks > o->unk1EC) {
            if (gNavNodeCount > 0) {
                o->rot[1] += S16_ClampAbs(func_00346C50(o->pos, o->unkC60) - o->rot[1], o->unkBF8);
                Enemy32_UpdateChaseGoal((Thing *)o, 1);
            } else {
                o->rot[1] += S16_ClampAbs(o->targetAngle, o->unkBF8);
            }
        }
        tick_actor_animation_tracks_candidate(o, gEnemySpeeds[((ActorAltF2 *)o)->unkBB9].speed);
        break;
    }
}

/* Turns to the first point of its route, or to its target (variants 3 and 5), then goes on.
   Runs as entry 6 of the table that func_005D4E30 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy32_StepTurnToRoute(ActorF2 *o) {
    Vec3 to;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Actor_ChangeMotionSlow((ActorD *)o, 4, 0.0f);
        if (o->unk4 == 3 || o->unk4 == 5) {
            o->act[2] = 2;
        } else {
            o->unk9A = 0x2000 / (154 / gFrameStep);
            o->unkBBB = 1;
            func_005DA710(o, &to);
            Nav_NextPoint(o->unkC60, &to, o->pos);
        }
        break;
    case 1:
        if ((s8)tick_actor_animation_tracks_candidate(o, gEnemySpeeds[((ActorAltF2 *)o)->unkBB9].speed) > 0) {
            Enemy32_ChooseNextAction(o);
        } else if (o->motionTracks < 156.0f) {
            o->rot[1] += S16_ClampAbs(func_00346C50(o->pos, o->unkC60) - o->rot[1], o->unk9A);
        }
        break;
    case 2:
        if ((s8)tick_actor_animation_tracks_candidate(o, gEnemySpeeds[((ActorAltF2 *)o)->unkBB9].speed) > 0) {
            Enemy32_ChooseNextAction(o);
        } else {
            o->rot[1] += S16_ClampAbs(o->targetAngle, o->unkBF6);
        }
        break;
    }
}

/* Chooses its next step by where the target is: over the edge, behind it or near; a flag of the scenario sends it away.
   Runs when Enemy32_ChooseNextAction and func_005D8C20 call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy32_ChooseNearStep(ActorF2 *o) {
    ActorF2 *who = o->target;

    if (((gEventFlags[1] & 0x40000000) && !(gEventFlags[3] & 0x8000000)) ||
        ((gEventFlags[1] & 0x80000000) && !(gEventFlags[3] & 0x10000000))) {
        Actor_SetAction(o, 1, 0xE);
        return;
    }
    if (who->pos[1] >= 30.0f && who->pos[2] < 1200.0f && o->pos[0] > 1800.0f && o->pos[0] < 3900) {
        if (flAbs(o->pos[0] - who->pos[0]) > 200.0f) {
            Actor_SetAction(o, 1, 0x11);
            if (o->rot[1] <= 0x77FF && o->rot[1] > -0x7800) {
                o->act[2] = 10;
            }
        } else {
            Actor_SetAction(o, 1, 3);
        }
    } else if (o->targetAngle < -0x2000 || o->targetAngle > 0x2000) {
        Actor_SetAction(o, 1, 7);
    } else if (o->targetDist < 600.0f) {
        Actor_SetAction(o, 1, 3);
    } else {
        Actor_SetAction(o, 1, 4);
    }
}

/* Walks to its spot for at most 10 seconds and tells the others; a target in reach on the way is gone for.
   Runs as entry 11 of the table that func_005D4E30 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy32_StepWalkToSpot(ActorF2 *o) {
    f32 d;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Actor_ChangeMotionSlow((ActorD *)o, 3, 0.0f);
        activate_actor_animation_track_banks(o);
        Enemy32_SteerAlongNav(o, &D_0071C490, 0);
        o->timer1 = 600 / gFrameStep;
        o->timer0 = 60 / gFrameStep;
        D_0071A069[o->set].v = 1;
        conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x34);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(o, gEnemySpeeds[((ActorAltF2 *)o)->unkBB9].speed);
        d = Enemy32_SteerAlongNav(o, &D_0071C490, 1);
        if (d < 200.0f) {
            if (gEventFlags[2] & 0x40000000) {
                Actor_SetAction(o, 1, 0xC);
            } else {
                Actor_SetAction(o, 1, 9);
            }
        } else if (d > 500.0f && --o->timer0 < 0 && Thing_PickTarget(o, 0xFA) != 0) {
            Enemy32_ChooseAttack(o);
        } else if (--o->timer1 < 0) {
            func_005D8C20(o);
        }
        break;
    }
}

/* Where it goes in its chase: straight to its target while nothing is in between, else to the next nav point. 0 for
   `again` starts anew.
   Runs when Enemy32_StepChase calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy32_UpdateChaseGoal(Thing *t, s32 restart) {
    s32 hit;
    f32 from[3];
    f32 to[3];
    Thing *p = t->target;
    u8 blocked;
    s32 ray;
    f32 dx;
    f32 dz;

    if (restart == 0) {
        t->lookTimer = 4;
        t->hasGoal = 0;
        t->nextNode = Nav_NextPoint(t->goalPos, p->pos, t->pos);
        if (t->nextNode == 0xFF) {
            return;
        }
        if (t->scripted == 1) {
            return;
        }
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x38);
        return;
    }
    if (--t->lookTimer <= 0) {
        t->lookTimer = 4;
        *(Vec3 *)from = *(Vec3 *)t->pos;
        *(Vec3 *)to = *(Vec3 *)p->pos;
        from[1] += 20.0f;
        to[1] += 20.0f;
        blocked = 0;
        ray = Coll_IsBlockedOnGrid0(from, to, 0x20FFFF, 0, &hit);
        if (ray == 1) {
            if (func_005F3370(hit) != 2) {
                blocked = 1;
            }
        }
        if (blocked) {
            if (t->hasGoal) {
                t->hasGoal = 0;
                t->nextNode = Nav_NextPoint(t->goalPos, p->pos, t->pos);
                if (t->nextNode == 0xFF) {
                    return;
                }
                conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x38);
            }
        } else if (t->hasGoal == 0) {
            t->hasGoal = 1;
            t->goalPosVec = *(Vec3 *)p->pos;
        } else {
            t->goalPosVec = *(Vec3 *)p->pos;
        }
    }
    if (t->hasGoal == 0) {
        dx = (t->goalPos)[0] - t->pos[0];
        dz = (t->goalPos)[2] - t->pos[2];
        if (Math_SafeSqrt(dx * dx + dz * dz) <= 200.0f) {
            t->nextNode = Nav_NextPoint(t->goalPos, p->pos, t->pos);
            if (t->nextNode != 0xFF && t->scripted != 1) {
                conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x38);
            }
        }
    }
}

/* Chooses its attack on a target within reach, by how near that one is, on which side, and how much health it has
   left. Returns 1 when it did.
   Runs when Enemy32_ChooseNextAction, Enemy32_StepWalkToPerch and Enemy32_StepWalkToSpot call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s8 Enemy32_ChooseAttack(ActorF2 *o) {
    ActorF2 *who = o->target;
    Vec3 to;
    s16 roll;

    if (who == NULL) {
        return 0;
    }
    if (test_and_apply_related_actor_interaction_admission_candidate(o, who, 0x10000, 0xE, 600.0f) != 0) {
        if (o->targetAngle > -0x5000 && o->targetAngle < 0x5000) {
            if (gGame.playerNo != get_first_room_owner(o->room) && o->act[0] == 2) {
                Actor_SetAction(o, 1, 3);
                return 1;
            }
            if (who->hp < who->maxHp / 2 && random_number(1) % 3 == 0) {
                Actor_SetAction(o, 2, 2);
            } else {
            roll = random_number(1) % 5;
            if (roll < 3) {
                Actor_SetAction(o, 2, 0);
                if (o->unk4 == 3 || o->unk4 == 5) {
                    roll = random_number(1) % 3;
                    if (roll == 0) {
                        o->act[2] = 4;
                    } else if (roll == 1) {
                        o->act[2] = 2;
                    } else {
                        o->act[2] = 0;
                    }
                } else if (random_number(1) & 1) {
                    o->act[2] = 2;
                } else {
                    o->act[2] = 0;
                }
            } else {
                Actor_SetAction(o, 2, 1);
            }
            }
            return 1;
        }
        Vec3_Sub(&to, who->pos, o->pos);
        flvecRotY(&to, kTwoPi * (f32)(s32)(u16)-o->rot[1] / 65536.0f);
        if (to.x >= -250.0f && to.x <= 250.0f && to.z >= -420.0f && to.z <= 220.0f) {
            if (gGame.playerNo != get_first_room_owner(o->room) && o->act[0] == 2) {
                Actor_SetAction(o, 1, 3);
            } else {
                Actor_SetAction(o, 2, 7);
            }
            return 1;
        }
    } else if (o->unk4 != 4 && !(o->targetDist <= 750) &&
               test_and_apply_related_actor_interaction_admission_candidate(o, who, 0x2AA8, 0xE, o->chaseRange) != 0) {
        if (o->unkBB2 != 0 && o->unkBBB == 0 && o->room == 4) {
            return 0;
        }
        if (gGame.playerNo != get_first_room_owner(o->room) && o->act[0] == 2) {
            Actor_SetAction(o, 1, 3);
        } else {
            Actor_SetAction(o, 2, 3);
        }
        return 1;
    }
    return 0;
}

/* Chooses what it does next: goes on with an attack, steps to an edge, attacks, or a step by where it is; without a
   target it idles.
   match: a goto here, as the original jumps the same way.
   Runs when Thing_RunStrike, Enemy32_StepAlongEdge, Enemy32_StepChase and 14 more call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy32_ChooseNextAction(ActorF2 *o) {
    ActorF2 *who = o->target;

    if (who == NULL || ((s16 (*)[10])o->unkC00)[o->unkC42][o->targetIndex] < 250) {
        func_005D8C20(o);
        return;
    }
    o->unkBFC = o->act[0];
    o->unkBFD = o->act[1];
    o->act[2] = 0;
    o->act[3] = 0;
    if (o->unkBFC == 2 && o->targetDist < 600.0f) {
        o->act[0] = 1;
        o->act[1] = 3;
        goto roll;
    }
    if (o->unk4 == 3) {
        if (((gEventFlags[1] & 0x40000000) && !(gEventFlags[3] & 0x8000000)) ||
            ((gEventFlags[1] & 0x80000000) && !(gEventFlags[3] & 0x10000000))) {
            Actor_SetAction(o, 1, 0xE);
            return;
        }
    }
    if (o->unk4 == 3 && who->pos[1] >= 30.0f && who->pos[2] <= 1200.0f) {
        if (test_and_apply_related_actor_interaction_admission_candidate(o, who, 0x2AA8, 0xE, o->chaseRange) != 0 && !(o->pos[0] <= 1800.0f) &&
            o->pos[0] < 3900 && (o->rot[1] >= 0x7800 || o->rot[1] < -0x77FF)) {
            Actor_SetAction(o, 2, 6);
        } else {
            Enemy32_ChooseNearStep(o);
        }
        return;
    }
    if (Enemy32_ChooseAttack(o) == 0) {
        switch (o->unk4) {
        case 0:
            Enemy_ChooseApproach(o);
            break;
        case 4:
            func_005D9440(o);
            break;
        case 2:
            func_005D9490(o);
            break;
        case 3:
            Enemy32_ChooseNearStep(o);
            break;
        default:
            Enemy_PickAttackStep(o);
            break;
        }
        return;
    }
    goto end;
roll:
    Enemy_RollStepTimer(o);
    o->unkC54 = 1;
end:;
}

/* Steps sideways along the edge until it is level with its target.
   Runs as entry 17 of the table that func_005D4E30 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy32_StepAlongEdge(ActorF2 *o) {
    ActorF2 *who = o->target;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        if (o->targetAngle > 0) {
            Actor_ChangeMotionSlow((ActorD *)o, 6, 0.0f);
        } else {
            Actor_ChangeMotionSlow((ActorD *)o, 5, 0.0f);
        }
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        o->rot[1] += S16_ClampAbs((s16)(0x8000 - o->rot[1]), o->unkBF6);
        if (o->pos[2] < 1650 && o->rootMove[0] != 0.0f) {
            o->pos[2] += 1.0f;
        } else if (!(o->pos[2] <= 1700) && o->rootMove[0] != 0.0f) {
            o->pos[2] -= 1.0f;
        }
        {
        f32 d = flAbs(o->pos[0] - who->pos[0]);
        if (--o->timer1 < 0 || d < 100.0f) {
            Enemy32_ChooseNextAction(o);
        } else if (who != NULL && (who->pos[1] < 30.0f || !(who->pos[2] <= 1200.0f))) {
            Enemy32_ChooseNextAction(o);
        } else if ((o->motion == 6 && o->pos[0] < 1800.0f) || (o->motion == 5 && !(o->pos[0] <= 3900))) {
            Enemy32_ChooseNextAction(o);
        }
        }
        tick_actor_animation_tracks_candidate(o, gEnemySpeeds[((ActorAltF2 *)o)->unkBB9].speed);
        break;
    case 10:
        o->act[2]++;
        if (o->rot[1] >= 0 && o->rot[1] < 0x8000) {
            o->unk9A = (gFrameStep << 14) / 154;
            Actor_ChangeMotionSlow((ActorD *)o, 8, 0.0f);
        } else {
            o->unk9A = -(gFrameStep << 14) / 154;
            Actor_ChangeMotionSlow((ActorD *)o, 7, 0.0f);
        }
        activate_actor_animation_track_banks(o);
        break;
    case 11:
        o->rot[1] += o->unk9A;
        if (o->rot[1] < -0x7800 || o->rot[1] > 0x7800) {
            o->act[2] = 0;
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Takes a hit: twice the damage at the open moments of its attacks, a third of it where it is hard. Returns whether it
   goes to another action.
   Runs when Enemy32_Update calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
u8 Enemy32_TakeHit(ActorF2 *o) {
    s8 strong = 0;
    ActorF2 *by;
    s8 death;

    if (o->hp <= 0) {
        return 0;
    }
    by = Enemy_FindAttacker(o);
    o->unk11C = (s32)by;
    if (o->unkB36 == 1) {
        o->unkB36 = 0;
        by->unkB36 = 6;
    }
    gHitEffects[o->hitKind](o, 0x20);
    if (o->room == 7) {
        return 0;
    }
    if (o->hitMotion == 0) {
        switch (o->motion) {
        case 2:
            if (o->motionTracks >= 34.0f && o->motionTracks <= 154.0f) {
                strong = 1;
                o->damage *= 2;
            }
            break;
        case 0x11:
            if (o->motionTracks >= 60.0f && o->motionTracks <= 96.0f) {
                strong = 1;
                o->damage *= 2;
            }
            break;
        case 0x12:
            if (o->motionTracks >= 30.0f && o->motionTracks <= 112.0f) {
                strong = 1;
                o->damage *= 2;
            }
            break;
        case 0x13:
            if (o->motionTracks >= 30.0f && o->motionTracks <= 60.0f) {
                strong = 1;
                o->damage *= 2;
            }
            break;
        }
    } else {
        o->damage /= 3;
    }
    if (o->damage > 0) {
        request_spatial_actor_sound_bank12(o, (random_number(1) & 1) + 0x30, 0);
    }
    if (o->damage > 0) {
        clear_class_zero_actor_d2c_word_candidate(by);
    }
    death = Enemy_ApplyHitDamage(o, by, 1000);
    if (death == 1) {
        ((EnemyRowByte *)gEnemySetsDead)[o->set].v = 1;
    }
    if (o->hitStrength == 2) {
        strong = 1;
    } else if (death == 2) {
        strong = 1;
    }
    o->unkBFC = o->act[0];
    o->unkBFD = o->act[1];
    if (o->act[0] == 2) {
        if (death == 1) {
            o->act[0] = 3;
            o->act[1] = 1;
        } else if (strong != 0) {
            o->act[0] = 3;
            o->act[1] = 0;
        } else {
            return 2;
        }
    } else if (o->act[0] == 3) {
        if (death == 1) {
            o->act[0] = 3;
            o->act[1] = 1;
        } else if (strong != 0) {
            o->act[0] = 3;
            o->act[1] = 0;
        } else {
            return 2;
        }
    } else if (o->act[0] == 4) {
        return 2;
    } else if (death == 1) {
        o->act[0] = 3;
        o->act[1] = 1;
    } else if (strong != 0) {
        o->act[0] = 3;
        o->act[1] = 0;
    } else {
        return 2;
    }
    o->act[2] = 0;
    o->act[3] = 0;
    return 1;
}

/* Whether event flag n is set.
   File 2 only. */
static inline s32 EvFlag_IsSet(s32 n) {
    u32 word = D_0048AC10.flagBanks[6][n >> 5];

    return word & (1 << (n & 0x1F));
}

/* Walks to its perch and turns there until a target comes near.
   Runs as entry 9 of the table that func_005D4E30 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy32_StepWalkToPerch(ActorF2 *o) {
    Vec3 step;
    f32 d;
    f32 dx;
    f32 dz;
    s16 turn;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Actor_ChangeMotionSlow((ActorD *)o, 3, 0.0f);
        activate_actor_animation_track_banks(o);
        if (gOptions.scenario == SCENARIO_WILD_THINGS && o->room != 4) {
            o->unkBBB = 1;
        }
        o->act[3] = func_005DA710(o, &o->unkD18);
        o->timer1 = 300 / gFrameStep;
        o->timer0 = 60 / gFrameStep;
        d = Enemy32_SteerAlongNav(o, &o->unkD18, 0);
        if (gOptions.room == 12) {
            D_0071A069[o->set].v = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x34);
        }
        if (d < 500.0f) {
            s16 yaw = o->rot[1];
            turn = func_00346C50(o->pos, &o->unkD18) - yaw;
            if (turn < -0x4000 || turn > 0x4000) {
                turn = D_007530B2[o->act[3]].turn - yaw;
                if (turn > -0x4000 && turn < 0x4000) {
                    o->act[2] = 5;
                    Actor_ChangeMotionSlow((ActorD *)o, 4, 0.0f);
                }
            }
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(o, gEnemySpeeds[((ActorAltF2 *)o)->unkBB9].speed);
        if (Enemy32_SteerAlongNav(o, &o->unkD18, 1) < 200.0f) {
            o->act[2]++;
        } else if (--o->timer0 < 0 && Thing_PickTarget(o, 0xFA) != 0) {
            Enemy32_ChooseAttack(o);
        } else if (--o->timer1 < 0) {
            func_005D8C20(o);
        }
        break;
    case 2:
        o->unkC9E = 1;
        tick_actor_animation_tracks_candidate(o, gEnemySpeeds[((ActorAltF2 *)o)->unkBB9].speed);
        dx = o->unkD18 - o->pos[0];
        dz = o->unkD20[0] - o->pos[2];
        d = Math_SafeSqrt(dx * dx + dz * dz);
        if (!(d <= 10.0f)) {
            step.x = dx;
            step.y = 0.0f;
            step.z = dz;
            Vec3_Scale(&step.x, &step.x, 10.0f / d);
            o->pos[0] += step.x;
            o->pos[2] += step.z;
        }
        turn = D_007530B2[o->act[3]].turn - o->rot[1];
        o->rot[1] += S16_ClampAbs(turn, o->unkBF6);
        if (d <= 10.0f && turn < 0x100 && turn > -0x100) {
            o->moveFlags |= 1;
            o->noHitTimer = 0xFF;
            Actor_SetAction(o, 1, 10);
        }
        break;
    case 5:
        if ((s8)tick_actor_animation_tracks_candidate(o, gEnemySpeeds[((ActorAltF2 *)o)->unkBB9].speed) > 0) {
            o->act[2] = 2;
            Actor_ChangeMotionSlow((ActorD *)o, 3, 0.0f);
            activate_actor_animation_track_banks(o);
        } else {
            turn = func_00346C50(o->pos, &o->unkD18) - o->rot[1];
            o->rot[1] += S16_ClampAbs(turn + 0x8000, o->unkBF6);
        }
        break;
    }
}

/* Sets it up: its health and motions, where it stands and its first action, by the room and the event flags.
   Runs as entry 0 of the table that Enemy32_Update reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy32_Init(ActorF2 *o) {
    func_00340310(o->rot[0], o->rot[1], o->rot[2], (Mat44 *)o->mtx);
    o->visible = 1;
    o->castsShadow = 1;
    o->moveScale = 1.0f;
    o->unkC9C = 0;
    o->motion = -1;
    if (gOptions.scenario == SCENARIO_WILD_THINGS) {
        switch (gOptions.room) {
        case 4:
        case 5:
        case 6:
            o->unk4 = 0;
            break;
        case 7:
            o->unk4 = 1;
            o->scaleX = o->scaleY = o->scaleZ = 1.0f;
            break;
        case 12:
            if (o->unkBB2 == 0) {
                o->unk4 = 4;
                if (!(gEventFlags[3] & 0x10000)) {
                    EvFlag_PutAsOurs(0x70, 1);
                }
            } else {
                o->unk4 = 2;
            }
            break;
        case 0x1B:
            o->unk4 = 3;
            break;
        default:
            o->unk4 = 5;
            break;
        }
    } else {
        o->unk4 = 5;
    }
    if (o->unk4 == 1) {
        o->enemyFlags |= 0x50;
        o->shadowDef = D_0071E3CC[0];
        o->hitShape = D_00249CA4[0];
        if (o->unkC48 == 0 || o->unkC48 >= 6) {
            o->unkC48 = 3;
            D_0071A05A[o->set].v = 3;
        }
    } else {
        o->shadowDef = D_0071E3C8[0];
        o->hitShape = D_00249CA0[0];
    }
    *(FourFloats *)o->sphere = *D_00249CA8[0];
    *(FourFloats *)o->unkC8C = *(FourFloats *)o->sphere;
    *(FourFloats *)o->prevSphere = *(FourFloats *)o->unkC8C;
    o->enemyFlags |= 0x201;
    o->collMask = 0x20FFFF;
    o->collMask2 = 0;
    o->unk54D = 14;
    o->lookBone = 14;
    o->chaseRange = 5000;
    o->unkBD8 = 2000.0f;
    memset(&o->unkBFC, 0, 4);
    memset(&o->timer0, 0, 8);
    o->unkBF6 = 0xB6;
    o->unkBF8 = 0x16C;
    if (gOptions.room != D_0071A052[o->set].v) {
        o->act[0] = 5;
        o->act[1] = 6;
        o->act[2] = 0;
        o->act[3] = 0;
        o->visible = 0;
    } else if (o->unkBB2 != 0 && gEnemySetsReleased[o->set].v == 0) {
        o->act[0] = 5;
        o->act[1] = 6;
        o->act[2] = 0;
        o->act[3] = 0;
        o->visible = 0;
    } else if (o->unkC48 != 0) {
        o->act[0] = 5;
        o->act[1] = o->unkC48 - 1;
        o->act[2] = 0;
        o->act[3] = 0;
        o->visible = 0;
        if (o->act[1] == 3 || o->act[1] == 4) {
            if ((gEventFlags[1] & 0x100000) || (gEventFlags[1] & 0x10000000)) {
                o->unkC48 = 3;
                D_0071A05A[o->set].v = 3;
                conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x32);
                o->act[1] = 2;
            } else if ((gEventFlags[1] & 0x400000) && !(gEventFlags[1] & 0x800000)) {
                o->unkC48 = 3;
                D_0071A05A[o->set].v = 3;
                conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x32);
                o->act[1] = 2;
            }
        }
    } else if (((EnemyRowByte *)gEnemySetsDead)[o->set].v & 1) {
        o->act[0] = 4;
        o->act[1] = 0;
        o->act[2] = 5;
        o->act[3] = 0;
        if ((gEventFlags[1] & 0x400000) && !(gEventFlags[1] & 0x800000) && o->unk4 == 2 && !(o->pos[2] <= 3800)) {
            o->pos[0] = 10750;
            o->pos[2] = 3800;
        }
        if (o->room == 0x1B) {
            if (!EvFlag_IsSet(0x3C)) {
                EvFlag_PutAsOurs(0x3C, 1);
            }
        } else if (!EvFlag_IsSet(0x34)) {
            EvFlag_PutAsOurs(0x34, 1);
        }
        o->unkC54 = 1;
    } else if (o->unkBB2 != 0 && (gEventFlags[1] & 0x400000) && !(gEventFlags[1] & 0x800000)) {
        o->act[0] = 5;
        o->act[1] = 6;
        o->act[2] = 0;
        o->act[3] = 0;
        o->visible = 0;
    } else {
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        Enemy_RollStepTimer(o);
        o->unkC54 = 1;
    }
    func_005D9E40(o);
    if (o->unk4 != 1 && ((u8 *)&o->unkD30)[0] == 0) {
        Effect_SpawnForEnemy(o, 0);
    }
    o->unkBC6 = 10;
    if (o->visible) {
        o->unkBC4 = 1;
    } else {
        o->unkBC4 = 0;
    }
}

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

u32 D_0071E310[16] = {
    0x00AA0001U, 0x1A170B07U, 0x00000000U, 0x42480000U, 0x00000000U, 0x00000000U, 0x42480000U, 0x00000000U,
    0x00000000U, 0x42480000U, 0x00000000U, 0x00000000U, 0x42480000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_0071E350[16] = {
    0x00820000U, 0xFFFFFF00U, 0x00000000U, 0x43480000U, 0x433E0000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

s32 D_0071E3C8[2] = {
    (s32)D_0071E310, (s32)D_0071E350,
};
