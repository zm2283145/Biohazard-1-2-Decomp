// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_type_44_hold_and_hurt_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's enemy type 44: holding its target, being hurt, dying, and what it does next. */

#include "common.h"
#include "enemy_type_44_hold_and_hurt_f2.h"

void func_0070D540();
void func_0070D670();

void (*D_00750830[4])(ActorF2 *) = {
    (void (*)(ActorF2 *))0x70d2d0, (void (*)(ActorF2 *))func_0070D540, (void (*)(ActorF2 *))func_0070D670, NULL,
};

u32 D_00750970[84] = {
    0x01000002U, 0x00640064U, 0x01000002U, 0x00650065U, 0x00000002U, 0x00670067U, 0x00000002U, 0x00660066U,
    0x01000002U, 0x00680068U, 0x01000002U, 0x00690069U, 0x00000002U, 0x00710071U, 0x00000002U, 0x00710071U,
    0x01000002U, 0x006A006AU, 0x01000002U, 0x006B006BU, 0x00000002U, 0x00780078U, 0x00000002U, 0x00790079U,
    0x00000002U, 0x007A007AU, 0x00000002U, 0x007B007BU, 0x01000002U, 0x007E007EU, 0x01000002U, 0x007F007FU,
    0x00000002U, 0x007A007AU, 0x00000002U, 0x007B007BU, 0x00000002U, 0x007C007CU, 0x00000002U, 0x007D007DU,
    0x01000002U, 0x00800080U, 0x01000002U, 0x00810081U, 0x00000002U, 0x00820082U, 0x00000002U, 0x00830083U,
    0x01000002U, 0x006C006CU, 0x01000002U, 0x006D006DU, 0x00000002U, 0x006E006EU, 0x00000002U, 0x006E006EU,
    0x01000002U, 0x006F006FU, 0x01000002U, 0x006F006FU, 0x00000002U, 0x00C800C8U, 0x00000002U, 0x00C900C9U,
    0x00000002U, 0x00CA00CAU, 0x00000002U, 0x00CB00CBU, 0x00000002U, 0x012C012CU, 0x00000002U, 0x012D012DU,
    0x00000002U, 0x012C012CU, 0x00000002U, 0x01900190U, 0x00000002U, 0x01910191U, 0x00000002U, 0x01920192U,
    0x00000002U, 0x01930193U, 0x00000002U, 0x006A006AU,
};

Vec3 D_00750850 = {
    6595.0f, 1600.0f, 7174.0f,
};

Vec3 D_00750880 = {
    0.0f, 0.0f, -50.0f,
};

/* Holds its target until that one gets free, is let go, or the time is up.
   Runs as entry 2 of the table that Enemy44_RunUntouchableAction reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy44_StepHoldTarget(ActorF2 *o) {
    ActorF2 *who = o->target;

    o->enemyFlags |= 0x2000;
    switch (o->act[2]) {
    case 0:
        if (who == NULL || who->motionKind != 0xB0) {
            Enemy44_ChooseStep(o);
            return;
        }
        if (gGame.playerNo != get_first_room_owner(o->room) && (o->motion == 14 || o->motion == 15)) {
            o->act[2] = 2;
            o->timer1 = 4;
            Enemy44_AdvanceMotions((Thing *)o, 1.0f);
        } else {
            o->act[2]++;
            o->unkB36 = 0;
            Enemy44_PickMotion(o, 2, 12);
        }
        break;
    case 1:
        if (!(o->motionTracks < 192.0f)) {
            o->act[2]++;
            who->unkB36 = 98;
            Enemy44_PickMotion(o, 2, 14);
            o->timer1 = 4;
        } else {
            Enemy44_AdvanceMotions((Thing *)o, 1.0f);
        }
        break;
    case 2:
        if (test_actor_and_related_flag176_bit_zero_candidate(o) == 0) {
            o->act[2] = 4;
            who->unkB36 = 99;
            Enemy44_PickMotion(o, 2, 16);
        } else if (o->unkB36 == 4 || who->motionKind != 0xB0) {
            o->act[2] = 4;
            Enemy44_PickMotion(o, 2, 16);
        } else if (Enemy44_AdvanceMotions((Thing *)o, 1.0f) == 2) {
            if (--o->timer1 <= 0) {
                o->act[2] = 3;
                who->unkB36 = 99;
                o->timer2 = 1800 / gFrameStep;
            }
        }
        break;
    case 3:
        if (o->unkB36 == 98) {
            o->act[2] = 5;
            Enemy44_PickMotion(o, 2, 18);
        } else if (o->unkB36 == 4) {
            o->act[2] = 4;
            Enemy44_PickMotion(o, 2, 16);
        } else {
            Enemy44_AdvanceMotions((Thing *)o, 1.0f);
            if (--o->timer2 < 0) {
                o->act[2] = 4;
                Enemy44_PickMotion(o, 2, 16);
            }
        }
        break;
    case 4:
        if (Enemy44_AdvanceMotions((Thing *)o, 1.0f) > 0) {
            Enemy44_ChooseStep(o);
        }
        break;
    case 5:
        o->noHitTimer = 0xFF;
        if (Enemy44_AdvanceMotions((Thing *)o, 1.0f) > 0 && (s8)Enemy_CheckDeathOrHit(o) == 0) {
            func_0070DE40(o, 1, 2);
        }
        break;
    }
}

/* The action of being hurt: at its start it gets its own shape back, then the step runs.
   Runs as entry 4 of the table that Enemy44_Update reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy44_RunHurtAction(ActorF2 *o) {
    if (o->act[2] == 0) {
        *(FourFloats *)o->unkC8C = *D_0024A608[0];
        *(FourFloats *)o->sphere = *(FourFloats *)o->unkC8C;
        *(FourFloats *)o->prevSphere = *(FourFloats *)o->sphere;
        o->contactFlags |= 1;
        o->unkBCA = 0;
    }
    D_00750830[o->act[1]](o);
}

/* Is hurt: plays the motion, loses a part when it was hit hard, tells the others, and goes on after a while.
   Runs as entry 0 of the table that Enemy44_RunHurtAction reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy44_StepHurt(ActorF2 *o) {
    Vec3 at;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Enemy44_PickMotion(o, 0, 24);
        gEnemySetsDead[o->set].v = 2;
        request_spatial_actor_sound_bank12(o, 50, 0);
        o->timer1 += (s16)((s16)(s32)o->unk1EC / gFrameStep);
        o->unkC48++;
        if (o->unkC48 > 10) {
            o->unkC48 = 10;
        }
        conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 50);
        if (o->act[3] != 0) {
            at = D_00750880;
            flvecApplyMat33_2(&at, ((PartsModel *)o->model)->part[45]);
            func_003404F0(&at, &at, ((PartsModel *)o->model)->part[45]->m[3]);
            spawn_scaled_effect_by_table((f32 *)&at, 2, D_00239CF0);
            o->unkD30 = Enemy44_HurtFirstPart(o, 0);
            Enemy44_StartGlowChange(o);
            o->timer0 = 120 / gFrameStep;
            Enemy44_StartTrackMotion((DrawObjFull *)o, 31, 2, 0.0f);
            request_spatial_actor_sound_bank12(o, (random_number(1) & 1) + 48, 0);
        }
        break;
    case 1:
        if (--o->timer1 < 0) {
            func_0070DE40(o, 4, 1);
        } else if (o->unk1F2 != 108 && o->unk1F2 != 109) {
            Enemy44_PickMotion(o, 0, 24);
        } else {
            Enemy44_AdvanceMotions((Thing *)o, 1.0f);
        }
        break;
    case 5:
        o->act[2] = 1;
        Enemy44_StartTrackMotion((DrawObjFull *)o, 24, 1, 136.0f);
        Enemy44_StartTrackMotion((DrawObjFull *)o, 24, 0, 136.0f);
        break;
    }
}

/* Chooses the next step by where its target is; without one it goes back or looks for another.
   Runs when Enemy44_StepChase, Enemy44_StepGrabMotion, Enemy44_StepHoldTarget and 4 more call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy44_ChooseStep(ActorF2 *o) {
    ActorF2 *who = o->target;
    s16 turn;

    if (who == NULL) {
        return;
    }
    if ((s8)Enemy_CheckDeathOrHit(o) != 0) {
        return;
    }
    o->unkBFC = o->act[0];
    o->unkBFD = o->act[1];
    o->act[2] = 0;
    o->act[3] = 0;
    if (gGame.playerNo == get_first_room_owner(o->room) && o->unkBCA > 0 && Enemy44_AnswerNearestPlayer(o) != 0) {
        return;
    }
    if (((InterestRow *)&((ActorAltF2 *)o)->unkC00)[o->unkC42][o->targetIndex] < 250) {
        if (o->unkBFC == 2 && o->unkBFD == 3) {
            func_0070D990(o);
        } else {
            Enemy_ChooseApproachStep(o);
        }
        return;
    }
    if (o->unkBFC == 2 && o->targetDist < 400.0f) {
        o->act[0] = 1;
        o->act[1] = 2;
    } else if (test_and_apply_related_actor_interaction_admission_candidate((Thing *)o, (DrawObjFull *)who, 0x8000, 37, 400.0f) != 0) {
        if ((s16)(random_number(1) % 5) < 2) {
            o->act[0] = 2;
            o->act[1] = 1;
        } else {
            o->act[0] = 2;
            o->act[1] = 0;
        }
    } else if (((ActorAltF2 *)o)->unkD24 <= 0) {
        if (Enemy44_AnswerNearestPlayer(o) == 0) {
            o->act[0] = 1;
            o->act[1] = 2;
        }
    } else if (o->targetDist < 400.0f) {
        o->act[0] = 1;
        o->act[1] = 2;
    } else if (!(flvecCalcDistance(o->pos, &D_00750850) <= 800.0f)) {
        Enemy_ChooseApproachStep(o);
        return;
    } else {
        o->act[0] = 1;
        o->act[1] = 3;
    }
    turn = Enemy44_GetTurnTo(o, who);
    if (o->act[0] == 1 && o->act[1] != 7 && (turn < -0x6000 || turn > 0x6000)) {
        o->act[3] = o->act[1];
        o->act[0] = 1;
        o->act[1] = 6;
    }
    if (gGame.playerNo != get_first_room_owner(o->room) && o->act[0] == 2) {
        o->act[0] = 1;
        o->act[1] = 2;
    }
    Enemy44_SetStepTimer(o);
    o->unkC54 = 1;
}

/* Dies: falls, sets its flag, and lies there.
   Runs as entry 2 of the table that Enemy44_RunHurtAction reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy44_StepDie(ActorF2 *o) {
    MaterialColours *m;

    o->noHitTimer = 0xFF;
    o->enemyFlags |= 0x301;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->hp = 0;
        gEnemySetsDead[o->set].v = 1;
        D_00760670[o->set].v = 0;
        conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 57);
        request_spatial_actor_sound_bank12(o, 50, 0);
        if ((o->motion == 24 || o->motion == 25) && !(o->motionTracks < o->unk1EC)) {
            o->act[2] = 2;
            o->timer0 = o->timer1 = 60 / gFrameStep;
            Enemy44_AdvanceMotions((Thing *)o, 1.0f);
        } else {
            Enemy44_PickMotion(o, 0, 24);
        }
        if (!(gEventFlags[2] & 0x80)) {
            EvFlag_PutAsOurs(71, 1);
        }
        ((FadeTimers *)o)->a = ((FadeTimers *)o)->b = 60 / gFrameStep;
        break;
    case 1:
        Enemy44_AdvanceMotions((Thing *)o, 1.0f);
        if (!(o->motionTracks <= o->unk1EC)) {
            o->act[2]++;
        }
        break;
    case 2:
        o->act[2]++;
        Enemy44_PickMotion(o, 0, 28);
        Enemy44_StartTrackMotion((DrawObjFull *)o, 33, 2, 0.0f);
        Enemy44_StartTrackMotion((DrawObjFull *)o, 36, 3, 0.0f);
        Enemy44_StartTrackMotion((DrawObjFull *)o, 40, 4, 0.0f);
        Enemy44_StartTrackMotion((DrawObjFull *)o, 40, 5, 0.0f);
        break;
    case 3:
        Enemy44_AdvanceMotions((Thing *)o, 1.0f);
        break;
    case 5:
        o->act[2] = 2;
        o->timer1 = 0;
        o->timer0 = 0;
        Enemy44_StartTrackMotion((DrawObjFull *)o, 28, 1, 136.0f);
        Enemy44_StartTrackMotion((DrawObjFull *)o, 28, 0, 136.0f);
        Enemy44_StartTrackMotion((DrawObjFull *)o, 33, 2, 156.0f);
        Enemy44_StartTrackMotion((DrawObjFull *)o, 36, 3, 8.0f);
        Enemy44_StartTrackMotion((DrawObjFull *)o, 40, 4, 166.0f);
        Enemy44_StartTrackMotion((DrawObjFull *)o, 40, 5, 162.0f);
        m = &gMaterials[((ModelMaterial *)o->model)->material];
        m->dif[0] = m->dif[1] = m->dif[2] = D_00239CF0;
        m->amb[2] = 0.0f;
        m->amb[1] = 0.0f;
        m->amb[0] = 0.0f;
        break;
    }
}
