// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_updates_and_starts_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's updates of the crow and type 49, the hit of type 48, how some enemies start, and what a hit takes off. */

#include "common.h"
#include "enums/actor_type.h"
#include "enemy_updates_and_starts_f2.h"

/* Updates a crow for one frame: hits, the step of its action, movement, knockbacks and the message of the frame.

extern union {
    u8 _non_gp[16];
    struct { u8 _pad[0x40]; u16 v[1][4][8]; } f_D_00737AD0;
} D_00737A90;
#undef D_00737AD0
#define D_00737AD0 (D_00737A90.f_D_00737AD0.v)
   Runs as entry 5 of the table that Placement_CreateRoomEnemies reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Crow_UpdateF2(ActorF2 *o) {
    *(Vec3 *)o->prevPos = *(Vec3 *)o->pos;
    *(ShortVec4 *)o->prevRot = *(ShortVec4 *)o->rot;
    o->moveFlags = 0;
    o->unkC9E = 0;
    o->noHitTimer = 0;
    o->unkC54 = 0;
    o->visible = 1;
    if (o->unk5 != 0) {
        o->moveFlags |= 0x21;
    }
    Thing_UpdateTargetRelation(o, o->target);
    Enemy_DecayKnockDown(o);
    if ((u8)o->hitPending != 0 && Crow_TakeHitF2(o) != 0) {
        Crow_StartStepTimersF2(o);
        conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 2);
    }
    o->unkC46 = o->unkBBB;
    o->unkD20[2] = o->floorY;
    if (o->hp <= 0) {
        o->enemyFlags |= 0x201;
    } else {
        o->enemyFlags &= ~1;
        o->enemyFlags &= ~0x200;
    }
    o->enemyFlags &= ~8;
    o->enemyFlags |= 0x40;
    D_0071A160[o->act[0]](o);
    Crow_ShowModelPartsF2(o);
    if (o->unkC9E == 0) {
        Char_RotatedDisplacement(o);
    }
    enqueue_work_pointer_with_tags2_7(o);
    Enemy_RunKnockbacks(o, D_0071A148, &o->unkCF0);
    Crow_ApplyVelocityAndPush(o);
    conditionally_encode_actor_action_and_flush_changed_record_candidate(o, (s8)o->unkC54);
}

/* Updates an enemy of type 49 for one frame, as Crow_UpdateF2 does a crow.
   Runs as entry 33 of the table that Placement_CreateRoomEnemies reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy49_Update(ActorF2 *o) {
    *(Vec3 *)o->prevPos = *(Vec3 *)o->pos;
    *(ShortVec4 *)o->prevRot = *(ShortVec4 *)o->rot;
    o->moveFlags = 0;
    o->unkC9E = 0;
    o->noHitTimer = 0;
    o->unkC54 = 0;
    o->visible = 1;
    if (o->unk5 != 0) {
        o->moveFlags |= 0x21;
    }
    Thing_UpdateTargetRelation(o, o->target);
    Enemy_DecayKnockDown(o);
    if ((u8)o->hitPending != 0 && Enemy49_TakeHit(o) != 0) {
        Enemy_InitStepTimer(o);
        conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 2);
    }
    o->unkC46 = o->unkBBB;
    o->unkD20[2] = o->floorY;
    if (o->hp <= 0) {
        o->enemyFlags |= 0x201;
    } else {
        o->enemyFlags &= ~1;
        o->enemyFlags &= ~0x200;
    }
    o->enemyFlags &= ~8;
    o->enemyFlags |= 0x40;
    D_0074EC20[o->act[0]](o);
    Char_SetPartVisibility(o);
    if (o->unkC9E == 0) {
        Char_RotatedDisplacement(o);
    }
    enqueue_work_pointer_with_tags2_7(o);
    Enemy_RunKnockbacks(o, D_0074EC10, &o->unkCF0);
    Actor_ApplyPush(o);
    conditionally_encode_actor_action_and_flush_changed_record_candidate(o, (s8)o->unkC54);
}

/* Takes the hit of an enemy of type 48: it lets go, loses health and starts action 3; the set is marked dead when it
   died of it. Always 1.
   Runs when Enemy48_Update calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Enemy48_TakeHit(ActorF2 *o) {
    ActorF2 *who = Enemy_FindAttacker(o);
    u8 r;

    o->unk11C = (s32)who;
    if (o->unkB36 == 1) {
        o->unkB36 = 0;
        if (who != NULL && (who->type == ACTOR_TYPE_PLAYER || who->type == ACTOR_TYPE_NPC)) {
            who->unkB36 = 6;
        }
    }
    if (who != NULL) {
        o->unkB37 = (u32)(u16)((u16)(func_00346C50(o->pos, who->pos) - o->rot[1]) + 0x4000) >> 15;
    } else {
        o->unkB37 = 0;
    }
    if (o->damage > 0) {
        clear_class_zero_actor_d2c_word_candidate(who);
    }
    r = Enemy_ApplyHitDamage(o, who, 1000);
    if (r == 2) {
        r = 0;
    }
    o->unkBFC = o->act[0];
    o->unkBFD = o->act[1];
    if (o->act[0] != 3 && o->act[0] != 4) {
        o->act[0] = 3;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
    }
    if (r == 1) {
        refresh_actor_control_and_store_explicit_substate_candidate(o, 0);
        gEnemySetsDead[o->set].v = 1;
        request_spatial_actor_sound_bank12(o, 7, 0);
    } else {
        request_spatial_actor_sound_bank12(o, 6, 0);
    }
    return 1;
}

/* Starts an enemy that stays hidden until its step shows it; one of a dead set has no health, and tells the script so.
   Runs as entry 0 of the table that Enemy_RunActionTableAndTell reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy_StartHidden(ActorF2 *o) {
    o->noHitTimer = 0xFF;
    o->visible = 0;
    o->castsShadow = 0;
    if (o->unk4 == 0) {
        o->hitShape = (s32)D_00717400;
        o->enemyFlags |= 0x201;
    } else {
        o->timer2 = (random_number(1) % 120 + 180) / gFrameStep;
        o->enemyFlags |= 0x309;
    }
    o->enemyFlags |= 0x1002;
    *(Vec3 *)o->prevPos = *(Vec3 *)o->pos;
    *(ShortVec4 *)o->prevRot = *(ShortVec4 *)o->rot;
    ((DrawObjFull *)o)->unk551 = 0;
    ((DrawObjFull *)o)->lookBone = 0;
    memset(&o->unkBFC, 0, 4);
    memset(&o->timer0, 0, 8);
    if (gEnemySetsDead[o->set].v & 1) {
        o->hp = 0;
        D_0071A04C[o->set].v = 0;
        if (!(gEventFlags[1] & 0x1000)) {
            EvFlag_PutAsOurs(0x2C, 1);
        }
    }
    o->act[0] = (o->unk4 & 1) + 1;
    o->act[1] = 0;
    o->unkC54 = 1;
}

/* Starts an enemy of type 35: standing, or dead or dying as its set says.
   Runs as entry 0 of the table that Enemy35_Update reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy35_Start(ActorF2 *o) {
    u8 dead;

    func_00340310(o->rot[0], o->rot[1], o->rot[2], o->mtx);
    o->visible = 1;
    o->castsShadow = 0;
    o->moveScale = 1.0f;
    o->unkC9C = 0;
    o->hitShape = (s32)D_00717E90;
    o->enemyFlags |= 0x1010;
    o->enemyFlags |= 0x201;
    ((DrawObjFull *)o)->collMask = 0x20FFFF;
    ((DrawObjFull *)o)->collMask2 = 0;
    ((DrawObjFull *)o)->unk551 = 4;
    ((DrawObjFull *)o)->lookBone = 4;
    o->unkD00 = 0;
    o->unkD14 = 0;
    *(Vec3 *)o->prevPos = *(Vec3 *)o->pos;
    *(ShortVec4 *)o->prevRot = *(ShortVec4 *)o->rot;
    ((DrawObjFull *)o)->partShown[1] = 0;
    memset(&o->unkBFC, 0, 4);
    memset(&o->timer0, 0, 8);
    o->unkC57 = 10;
    dead = gEnemySetsDead[o->set].v;
    if (dead & 1) {
        o->act[0] = 4;
        o->act[1] = 2;
        o->act[2] = 5;
        o->act[3] = 0;
        o->visible = 0;
    } else if (dead & 2) {
        o->act[0] = 4;
        o->act[1] = 0;
        o->act[2] = 5;
        o->act[3] = 0;
    } else {
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
    }
    Enemy_InitDifficultyTimer(o);
    o->unkC54 = 0x18;
    func_0057A730(o);
}

/* The damage of a hit: a chance row by weapon and difficulty, twice as much under rule 8, times the attacker's D_0023B790.
   Also adds to the target's stagger and gives the hit's kind.
   Runs when Hit_AddDamage calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Hit_RollDamage(HitTaker *o, HitterPower *by, HitRow *row, u8 *kind) {
    s32 n;
    f32 hit;

    hit = D_00737AD0[row->row][gGameDifficulty[0] & 3][random_number(1) & 7];
    if (D_0048C026[0] & 8) {
        hit *= 2.0f;
    }
    hit *= by->power;
    n = hit < -32767 ? -32767 : (hit > 32767 ? 32767 : hit);
    o->stagger = o->stagger + D_00739A10[row->row2][gGameDifficulty[0] & 3][random_number(1) & 7];
    *kind = row->kind;
    return n;
}

/* Starts an enemy of type 15 or 42: looks for the enemy of type 44 it belongs to, and goes dead when there is none.
   Runs as entry 0 of the table that Enemy_RunFrameUnhittable reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy_StartOnType44(ActorF2 *o) {
    ActorF2 *e = gEnemyList;
    ActorF2 *host = NULL;

    o->act[0]++;
    func_00340310(o->rot[0], o->rot[1], o->rot[2], o->mtx);
    o->visible = 1;
    o->castsShadow = 0;
    o->moveScale = 1.0f;
    o->unkC9C = 0;
    o->motion = -1;
    if (o->unk4 != 0) {
        o->unk4 = 2;
        o->act[0] = 3;
        o->act[1] = 0;
        o->act[3] = 0;
        o->act[2] = 0;
        return;
    }
    while (e != NULL) {
        if (e->active != 0 && e->kind == 0x2C) {
            host = e;
            break;
        }
        e = e->next;
    }
    o->target = host;
    if (host == NULL) {
        o->act[0] = 3;
        o->act[1] = 0;
        o->act[3] = 0;
        o->act[2] = 0;
        return;
    }
    if (o->kind == 0xF) {
        o->unk4 = 0;
    } else if (o->kind == 0x2A) {
        o->unk4 = 1;
    }
    if (gEnemySetsDead[host->set].v & 1) {
        o->act[0] = 4;
        o->act[1] = 1;
        o->act[3] = 0;
        o->act[2] = 0;
        func_00709C60((Thing *)o, 4, 136.0f);
    } else {
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[3] = 0;
        o->act[2] = 0;
        func_00709C60((Thing *)o, 0, 0.0f);
    }
}

/* Stays at one of three places at the head of its type 44, growing to its full size; hides once that enemy does
   something else.
   Runs as entry 3 of the table that Enemy_RunFrameSavingPlace reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy_StepGrowOnType44(ActorF2 *o) {
    ActorF2 *who = o->target;
    Vec3 at;

    if (who == NULL || who->act[0] != 2 || who->act[1] != 3) {
        o->act[1] = 0xFF;
    } else {
        flvecApplyMat33(&at, &D_00750360[o->unk4 % 3], ((ModelToHead *)who->model)->head);
        func_003404F0(o->pos, &at, &((ModelToHead *)who->model)->head->pos);
    }
    switch (o->act[1]) {
    case 0:
        o->act[1]++;
        o->visible = 1;
        o->castsShadow = 0;
        o->unkCE7 = 0xFF;
        ((DrawObjFull *)o)->scale[0] = ((DrawObjFull *)o)->scale[1] = ((DrawObjFull *)o)->scale[2] = D_00239E14;
        o->timer0 = o->timer1;
        select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740((DrawObjFull *)o, 0x66, 0.0f, 0.0f);
        break;
    case 1:
        if (--o->timer1 < 0) {
            o->act[1]++;
            ((DrawObjFull *)o)->scale[0] = ((DrawObjFull *)o)->scale[1] = ((DrawObjFull *)o)->scale[2] =
                read_category_resource_float_at_bba_index(o);
        } else {
            ((DrawObjFull *)o)->scale[0] = ((DrawObjFull *)o)->scale[1] = ((DrawObjFull *)o)->scale[2] =
                (f32)(o->timer0 - o->timer1) / o->timer0;
        }
        break;
    case 2:
        break;
    default:
        o->visible = 0;
        o->act[0] = 1;
        o->act[3] = 0;
        o->act[2] = 0;
        o->act[1] = 0;
        break;
    }
}

/* Goes on with every motion track; a track that ended starts motion 2 (or 0 after motion 3), blended over 8 frames.
   Returns whether track 1 ended.
   Runs when Actor_PlayThenHide, Enemy44_StepShrinkAndGrow and func_00709C00 call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s8 Enemy_AdvanceTracksAndLoop(DrawObjFull *o, f32 speed) {
    s8 r;
    s8 done;
    s32 i;
    f32 blend;

    for (i = 0; i < (u8)o->layerCount; i++) {
        done = (o->motionTracks[0].unk1A & 1) ? -1 : (s8)advance_actor_animation_track_and_extract_motion_candidate(o, i, speed);
        if (done == 1 && o->unk_4 <= 1) {
            blend = 8.0f * gFrameStep;
            if (o->motion == 1 || o->motion == 2) {
                Actor_StartTrackMotionSet2(o, func_00709D40(o, 2, i), i, 0.0f, blend);
                o->motionTracks[i].restart = 1;
                o->motionTracks2[i].restart = 1;
            } else if (o->motion == 3) {
                Actor_StartTrackMotionSet2(o, func_00709D40(o, 0, i), i, 0.0f, blend);
                o->motionTracks[i].restart = 1;
                o->motionTracks2[i].restart = 1;
            }
        }
        if (i == 1) {
            r = done;
        }
    }
    return r;
}
