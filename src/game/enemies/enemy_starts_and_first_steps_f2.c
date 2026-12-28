// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_starts_and_first_steps_f2.c */
#define UPSTREAM_F2_PORT 1
/* How File 2's enemies of types 12, 16, 48 and 58 start, and the steps in which types 12, 16, 18, 41 and 60 wait,
   chase, get up, drop in and spark. */

#include "common.h"
#include "enemy_starts_and_first_steps_f2.h"

void Enemy_HideAndZeroHealth();
void set_actor_visible_a();
void set_actor_visible_b();

void (*D_0073F170[8])() = {
    Enemy_HideAndZeroHealth,
    Enemy_HideAndZeroHealth,
    set_actor_visible_a,
    set_actor_visible_b,
    Enemy_HideAndZeroHealth,
    NULL,
    NULL,
    NULL,
};

StartLook D_0073F2D0[4] = {
    {5, 0x60, 0, 0},
    {0, 0x61, 1, 0},
    {0, 0x62, 2, 1},
    {0, 0x99, 2, 1},
};

extern u32 D_0073F290[];

u32 D_0073F230[12] = {
    0x00000000U, 0xC2480000U, 0x00000000U, 0x42480000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0xBF800000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_0073F260[12] = {
    0x00000000U, 0x00000000U, 0x00000000U, 0x42C80000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0xBF800000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_0073F290[16] = {
    0x00000000U, 0x42960000U, 0x00000000U, 0x42480000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0xBF800000U, 0x00000000U, (u32)D_0073F230, (u32)D_0073F260, (u32)D_0073F290, 0x00000000U, 0x00000000U,
    0x00000000U,
};

/* Starts an enemy of type 12: 400 units over the floor, with the hit shape of its type, every fifth one waiting.
   Runs as entry 0 of the table that Enemy12_Update reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy12_Start(ActorF2 *o) {
    u8 kind;

    func_00340310(o->rot[0], o->rot[1], o->rot[2], (Mat44 *)o->mtx);
    o->visible = 1;
    o->castsShadow = 1;
    o->moveScale = 1.0f;
    o->unkC9C = 0;
    o->hitShape = D_002496FC[0];
    *(FourFloats *)o->unkC8C = *D_00249700[0];
    *(FourFloats *)o->sphere = *(FourFloats *)o->unkC8C;
    *(FourFloats *)o->prevSphere = *(FourFloats *)o->sphere;
    o->enemyFlags |= 0x1040;
    o->enemyFlags |= 0x201;
    ((DrawObjFull *)o)->collMask = 0x20FFFF;
    ((DrawObjFull *)o)->collMask2 = 0;
    ((DrawObjFull *)o)->unk551 = 3;
    ((DrawObjFull *)o)->lookBone = 0x14;
    o->unkD00 = 0;
    o->unkD14 = 0;
    *(Vec3 *)o->prevPos = *(Vec3 *)o->pos;
    *(ShortVec4 *)o->prevRot = *(ShortVec4 *)o->rot;
    memset(&o->unkBFC, 0, 4);
    memset(&o->timer0, 0, 8);
    func_0056A330(o, 1, 0);
    o->act[3] = o->set % 5;
    o->act[2] = o->act[3] == 0 ? 0 : 2;
    o->pos[1] = 400.0f + Coll_GetFloorHeight(o->pos, &kind, 0xFF);
    select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740((DrawObjFull *)o, 0x64, 0.0f, 0.0f);
    activate_actor_animation_track_banks(o);
}

/* Plays its motions, and in between goes for a target it can reach: two times of three by the second way.
   Runs through a table of functions; no code calls it by name.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy12_StepWatchForTarget(ActorF2 *o) {
    void *who;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Actor_PlayMotionOnAllTracks(o, 0x64);
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        if ((s8)tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            if (--o->timer0 < 0) {
                o->act[2]++;
            }
        } else if (--o->timer1 < 0) {
            who = o->target;
            if (Thing_PickTarget(o, 0xFA) != 0 && who != NULL &&
                test_and_apply_related_actor_interaction_admission_candidate(o, who, 0x10000, 0x13, 150.0f) != 0) {
                if (random_number(1) % 3 != 0) {
                    func_0056A330(o, 2, 0);
                } else {
                    func_0056A330(o, 1, 1);
                }
            }
        }
        break;
    case 2:
        o->act[2]++;
        Actor_PlayMotionOnAllTracks(o, (random_number(1) & 3) + 0x65);
        break;
    case 3:
        if ((s8)tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2] = 0;
        }
        break;
    }
}

/* Starts an enemy of type 16, dead when its set is.
   Runs as entry 0 of the table that func_0058B640 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy16_Start(ActorF2 *o) {
    func_00340310(o->rot[0], o->rot[1], o->rot[2], (Mat44 *)o->mtx);
    o->visible = 1;
    o->castsShadow = 0;
    o->moveScale = 1.0f;
    o->unkC9C = 0;
    o->motion = -1;
    o->shadowDef = D_00249C34[0];
    o->hitShape = D_00249C38[0];
    *(FourFloats *)o->unkC8C = *D_00249C3C[0];
    *(FourFloats *)o->sphere = *(FourFloats *)o->unkC8C;
    *(FourFloats *)o->prevSphere = *(FourFloats *)o->sphere;
    o->enemyFlags |= 0x50;
    o->enemyFlags |= 0x201;
    ((DrawObjFull *)o)->collMask = 0x20FFFF;
    ((DrawObjFull *)o)->collMask2 = 0;
    ((DrawObjFull *)o)->unk551 = 12;
    ((DrawObjFull *)o)->lookBone = 12;
    o->unkD00 = 0;
    o->unkD14 = 0;
    memset(&o->unkBFC, 0, 4);
    memset(&o->timer0, 0, 8);
    o->unkC5C = o->unkBE4;
    o->chaseRange = 300.0f;
    o->unkBD8 = 400.0f;
    o->unkBF6 = 0x5B;
    o->unkBF8 = 0xB6;
    if (gEnemySetsDead[o->set].v & 3) {
        o->act[0] = 4;
        o->act[1] = 0;
        o->act[2] = 5;
        o->act[3] = 0;
        o->hp = 0;
    } else {
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        if (o->hp <= 0) {
            o->hp = o->maxHp;
        }
        Enemy16_SetStepTimer(o);
        o->unkC54 = 1;
    }
    func_0058DA60(o);
    construct_actor_attached_type32_effect_unless_definition_excludes_candidate(o, 4);
}

/* Runs after its target along the nav points; a target it has nearly caught up with is attacked.
   Runs as entry 3 of the table that func_0058B9D0 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy16_StepChase(ActorF2 *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Char_StartMotionIfNew((DrawObjFull *)o, 2, 0.0f);
        activate_actor_animation_track_banks(o);
        if (gNavNodeCount > 0) {
            if (o->unkBFC != 1 || o->unkBFD != 3) {
                Enemy_UpdateChaseGoal(o, 0);
            } else {
                Enemy_UpdateChaseGoal(o, 1);
            }
        }
        break;
    case 1:
        if (--o->timer1 < 0 || o->targetDist < 250.0f) {
            Enemy16_ChooseStep(o);
        } else {
            if (gNavNodeCount > 0) {
                o->rot[1] += S16_ClampAbs((s16)func_00346C50(o->pos, o->unkC60) - o->rot[1], o->unkBF8);
                Enemy_UpdateChaseGoal(o, 1);
            } else {
                o->rot[1] += S16_ClampAbs(o->targetAngle, o->unkBF8);
            }
            if (o->unkBBB != 0) {
                if ((((DrawObjFull *)o)->moveSum[2] > 400.0f && o->targetDist <= 400.0f) ||
                    (((DrawObjFull *)o)->moveSum[2] > 300.0f && o->targetDist <= 300.0f)) {
                    func_0058DBF0(o);
                }
            }
        }
        tick_actor_animation_tracks_candidate(o, gEnemySpeedsColumn1[((ActorAltF2 *)o)->unkBB9].speed);
        break;
    }
}

/* Starts an enemy of type 48, dead when its set is; in one room of scenario 40 by the scenario's flag and its place.
   Runs as entry 0 of the table that Enemy48_Update reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy48_Start(ActorF2 *o) {
    func_00340310(o->rot[0], o->rot[1], o->rot[2], (Mat44 *)o->mtx);
    o->visible = 1;
    o->moveScale = 1.0f;
    o->unkC9C = 0;
    o->motion = -1;
    o->unkC4C = 0;
    o->enemyFlags |= 0x201;
    o->unkCB6 = 0xFF;
    o->unkCB7 = 0xFF;
    ((DrawObjFull *)o)->collMask = 0x20FFFF;
    ((DrawObjFull *)o)->collMask2 = 0;
    o->shadowDef = 0;
    o->hitShape = D_0024A3F0;
    ((DrawObjFull *)o)->unk551 = 0;
    ((DrawObjFull *)o)->lookBone = 0;
    memset(&o->unkBFC, 0, 4);
    memset(&o->timer0, 0, 8);
    if (gEnemySetsDead[o->set].v & 3) {
        Enemy_PlayOrContinueMotion(o, 2);
        o->act[0] = 4;
        o->act[1] = o->deathStep;
        o->act[2] = 0;
        o->act[3] = 0;
        o->hp = 0;
        o->visible = 0;
    } else {
        o->act[0] = 1;
        o->act[2] = 0;
        o->act[3] = 0;
        if (gOptionsScenario[0] == 40 && gOptionsScenario[1] == 16) {
            if (gEventFlags[2] & 0x200000) {
                o->act[1] = 2;
            } else if (Enemy_IsPointWithinRange(&D_0074E948.x, o->pos, 70.0f) != 0) {
                o->act[1] = 0;
            } else {
                o->act[1] = 1;
            }
        } else {
            o->act[1] = 2;
        }
        Enemy_PlayOrContinueMotion(o, 0);
        activate_actor_animation_track_banks(o);
        Enemy_ResetTimersForAction(o);
    }
    o->timer2 = 0;
    o->contactFlags |= 1;
    o->unkC54 = 1;
}

/* Starts an enemy of type 58 with the shapes of its variant.
   Runs as entry 0 of the table that Enemy_RunActionAndRestorePos reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy58_Start(ActorF2 *o) {
    o->castsShadow = 0;
    o->noHitTimer = 0xFF;
    flmatInit((Mat44 *)o->mtx);
    func_00340310(o->rot[0], o->rot[1], o->rot[2], (Mat44 *)o->mtx);
    flmatSetTrans((Mat44 *)o->mtx, o->pos[0], o->pos[1], o->pos[2]);
    o->enemyFlags |= 0x170F;
    *(Vec3 *)o->prevPos = *(Vec3 *)o->pos;
    *(ShortVec4 *)o->prevRot = *(ShortVec4 *)o->rot;
    ((DrawObjFull *)o)->unk551 = 0;
    ((DrawObjFull *)o)->lookBone = 0;
    memset(&o->unkBFC, 0, 4);
    memset(&o->timer0, 0, 8);
    if (o->unk4 >= 4) {
        o->unk4 = 4;
    }
    o->unkBC4 = D_0073F2D0[o->unk4].a;
    o->unkBC5 = D_0073F2D0[o->unk4].b;
    o->unkBC6 = D_0073F2D0[o->unk4].shape;
    o->unkBC7 = D_0073F2D0[o->unk4].shadow;
    D_0073F170[o->unk4](o);
    o->shadowDef = D_24A1A8[o->unkBC7];
    o->hitShape = D_0073F2B8[o->unkBC6];
    if (o->hp <= 0) {
        o->act[0] = 3;
        o->act[1] = o->act[2] = o->act[3] = 0;
    } else {
        o->act[0] = 1;
        o->act[1] = o->act[2] = o->act[3] = 0;
    }
}

/* Turns round when it lies the other way and gets up; then it hands itself over to its target, moves on, or dies.
   Runs as entry 1 of the table that Enemy_UpdateClassC reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy18_StepGetUp(ActorF2 *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        if (o->motion == 0x18) {
            o->rot[1] += -0x8000;
            o->act[2] = 11;
        }
        Actor_ChangeMotion(o, 0x12, 0.0f);
        break;
    case 1:
        if ((s8)tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            if (o->hp > 0) {
                hand_actor_over_to_target(o);
            } else if (o->unk5 == 0) {
                Enemy_ChangeAction(o, 3, 0);
            } else {
                Enemy_ChangeAction(o, 3, 4);
            }
        }
        break;
    case 10:
        o->act[2]++;
        o->rot[1] += -0x8000;
        Actor_ChangeMotion(o, 0x12, 0.0f);
        break;
    case 11:
        if ((s8)tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            if (o->hp > 0) {
                if (o->unk5 == 0 && o->unk4 == 0 && o->unkBBB >= o->unkBC4 + 1) {
                    Enemy_ChangeAction(o, 1, 10);
                } else {
                    Enemy_ChangeAction(o, 1, 3);
                }
            } else if (o->unk5 == 0) {
                Enemy_ChangeAction(o, 3, 0);
            } else {
                Enemy_ChangeAction(o, 3, 4);
            }
        }
        break;
    }
}

/* Hidden until its set is let go; then it falls to the floor, shakes the screen with a cloud of dust, and goes on.
   Runs through a table of functions; no code calls it by name.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy41_StepDropIn(ActorF2 *o) {
    o->moveFlags = 0xB;
    o->noHitTimer = 0xFF;
    o->noFloor = 1;
    o->unkC55 = 0;
    switch (o->act[2]) {
    case 0:
        if (gEnemySetsReleased[o->set].v != 0) {
            o->act[2]++;
            o->act[3] = 0;
            o->visible = 1;
            o->castsShadow = 1;
            o->unkC48 = 0;
            o->unkD54[1] = -2.0f;
            o->unkD0 = -3.0f;
            func_00701F10((Thing *)o, 0x18, 0, 0.0f, 0.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(o);
            o->unkC54 = 0x1E;
        } else {
            o->visible = 0;
            o->castsShadow = 0;
        }
        break;
    case 1:
        o->pos[1] += o->unkD54[1];
        o->unkD54[1] += o->unkD0;
        if (o->pos[1] <= o->floorY) {
            o->act[2]++;
            o->pos[1] = o->floorY;
            o->contactFlags |= 1;
            func_00701F10((Thing *)o, 0x19, 0, 0.0f, 0.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(o);
            func_00595390(0, 0, 2.0f, 30 / gFrameStep, 0);
            Effect_SpawnWithCounter(0x81, o->mtx, 0, 0);
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) != 0) {
            o->unkC55 = 1;
            func_00701FE0(o);
        }
        break;
    }
}

/* Gives off a spark and a flash with one of two sounds by the scenario, then hums, and is ready again after 1.5
   seconds.
   Runs through a table of functions; no code calls it by name.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy60_StepSpark(ActorF2 *o) {
    Vec3 at;
    s32 sc;
    s32 which;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->timer1 = 90;
        o->timer0 = 10;
        at.x = 0.0f;
        at.y = 0.0f;
        at.z = 0.0f;
        Effect_Spawn54AtOffset(o->mtx, &at);
        Light_SpawnFollowFlash(o, o->pos);
        which = (s8)(random_number(1) & 1);
        sc = gOptionsScenario[0];
        if (sc == 27 || sc == 29 || sc == 30) {
            request_bank1_sound_no_owner(o->pos, which != 0 ? 0x49 : 0x48);
        } else {
            request_bank1_sound_no_owner(o->pos, which != 0 ? 0x19 : 0x18);
        }
        break;
    case 1:
        if (--o->timer1 <= 0) {
            o->timer1 = 0;
        }
        if (--o->timer0 <= 0) {
            o->act[2]++;
            o->unkB36 = 0;
            o->contactFlags &= 0xFE;
            if (o->unk5 == 0) {
                attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0x6F, 1);
            } else {
                attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0xC9, 1);
            }
        }
        break;
    case 2:
        if (--o->timer1 <= 0) {
            o->contactFlags |= 1;
            Enemy60_StartAction(o, 1, 0);
        }
        break;
    }
}
