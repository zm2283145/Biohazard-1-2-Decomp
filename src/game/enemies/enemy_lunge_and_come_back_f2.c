// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_lunge_and_come_back_f2.c */
#define UPSTREAM_F2_PORT 1
/* Steps of File 2's enemies that wait for a player, come back after they died, fly in or cling to a wall. */

#include "common.h"
#include "enemy_lunge_and_come_back_f2.h"

f32 D_00715C70[4] = {
    6200.0f, 5880.0f, 5650.0f, 0.0f,
};

Vec3 D_00715C80 = {
    0.0f, -380.0f, 2800.0f,
};

/* Sets up an enemy that waits for a player to come near: its marks, how far it hears, which of three places it is at in
   two rooms, and its waiting motion.
   Runs as entry 0 of the table that Enemy_RunFrameByAction reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy_StartLurking(ActorF2 *o) {
    s32 i;
    s32 best;
    f32 near;
    f32 d;
    s32 motion;

    func_00340310(o->rot[0], o->rot[1], o->rot[2], (Mat44 *)o->mtx);
    o->visible = 1;
    o->castsShadow = 0;
    o->moveScale = 1.0f;
    o->unkC9C = 0;
    o->enemyFlags |= 0x40;
    o->enemyFlags |= 0x201;
    ((DrawObjFull *)o)->collMask = 0x20FFFF;
    ((DrawObjFull *)o)->collMask2 = 0;
    ((DrawObjFull *)o)->unk551 = 0xD;
    ((DrawObjFull *)o)->lookBone = 0xD;
    *(Vec3 *)o->prevPos = *(Vec3 *)o->pos;
    *(ShortVec4 *)o->prevRot = *(ShortVec4 *)o->rot;
    memset(&o->unkBFC, 0, 4);
    memset(&o->timer0, 0, 8);
    o->unkCA8 = 0x10000;
    o->unkBE4 = 10.0f * (f32)(u32)o->unkBC5;
    if ((gOptionsScenario[0] == 30 && gOptionsScenario[1] == 2) ||
        (gOptionsScenario[0] == 26 && gOptionsScenario[1] == 4)) {
        best = -1;
        near = 1000.0f;
        for (i = 0; i < 3; i++) {
            d = flAbs(o->pos[0] - D_00715C70[i]);
            if (near > d) {
                near = d;
                best = i;
            }
        }
        o->unkC56 = best;
    }
    func_00548D70(o, 1);
    motion = (random_number(1) & 1) + 100;
    select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740((DrawObjFull *)o, motion, random_number(1) % 120, 0.0f);
    activate_actor_animation_track_banks(o);
}

/* Lunges out from where it waits, with sounds and, in two rooms, a splash where it comes out; goes back to waiting when
   its motion ends.
   Runs as entry 2 of the table that Enemy_RunFrameByAction reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy_StepLungeOut(ActorF2 *o) {
    Vec3 at;

    Enemy_UpdatePlayerInterest((Thing *)o, o->unkBE4, o->unkCA8, o->unkBE8, 0xD);
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->contactFlags &= 0xFE;
        Actor_PlayOrContinueMotion(o, 0xFA);
        attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0xE, 1);
        attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0xB9, 1);
        request_spatial_actor_sound_bank12(o, 2, 0);
        o->unkC55 = 0;
        if ((gOptionsScenario[0] == 30 && gOptionsScenario[1] == 2) ||
            (gOptionsScenario[0] == 26 && gOptionsScenario[1] == 4)) {
            at = D_00715C80;
            o->unkC55 = 1;
            if (o->unkC56 >= 0) {
                at.x = D_00715C70[o->unkC56 % 3];
                Effect_SpawnScaled(0x31, 0, (f32 *)&at, 0, 2.0f);
            }
        } else if ((gOptionsScenario[0] == 30 && gOptionsScenario[1] == 7) ||
                   (gOptionsScenario[0] == 26 && gOptionsScenario[1] == 5)) {
            o->unkC55 = 2;
        }
        break;
    case 1:
        if ((s8)tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            func_00548D70(o, 1);
        }
        if (((SwarmModel *)o->model)->head->pos.y > 0.0f) {
            if (o->unkC55 == 1) {
                request_spatial_actor_sound_bank12(o, (random_number(1) & 1) + 3, 0);
            } else if (o->unkC55 == 2) {
                request_spatial_actor_sound_bank12(o, (random_number(1) & 1) + 8, 0);
            }
            o->unkC55 = 0;
        }
        break;
    }
}

/* Is dead: fades out, waits until its set's time is up, and comes back at a point of the room with full health.
   Runs through a table of functions; no code calls it by name.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Crow_StepFadeAndReturn(ActorF2 *o) {
    RespawnPoint *at;

    o->moveFlags = 4;
    o->enemyFlags |= 0x209;
    o->noHitTimer = 0xFF;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->timer1 = 20;
        Enemy_ForgetTargets(o);
        Crow_SetMotion((Thing *)o, 0x15, 0.0f);
        break;
    case 1:
        if (--o->timer1 <= 0) {
            o->act[2]++;
        }
        tick_actor_animation_tracks_candidate(o, 0.0f);
        break;
    case 2:
        if (o->unkCE4 < 8) {
            o->unkCE4 = 0;
            o->act[2]++;
            o->visible = 0;
            o->unkCE4 = 0xFF;
        } else {
            o->unkCE4 -= 8;
        }
        o->unkCE7 = o->unkCE5 = o->unkCE6 = o->unkCE4;
        tick_actor_animation_tracks_candidate(o, 0.0f);
        break;
    case 3:
        o->moveFlags |= 1;
        o->visible = 0;
        if (gEnemySetTimer[o->set] == 0xFF) {
            at = (RespawnPoint *)lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(o->room, gRoomVariant[o->room], o->unkBCD);
            if (at != NULL) {
                gEnemySetsDead[o->set].v = 0;
                D_0071A073[o->set].v = at->variant;
                o->pos[0] = at->pos[0];
                o->pos[1] = at->pos[1];
                o->pos[2] = at->pos[2];
                o->rot[1] = at->yaw;
                o->hp = o->maxHp;
                o->noFloor = 1;
                Crow_StartActionF2(o, 10, at->step);
            }
        }
        break;
    case 5:
        o->moveFlags |= 1;
        o->visible = 0;
        o->act[2] = 3;
        break;
    }
}

/* Crow_StepFadeAndReturn of enemy type 49.
   Runs through a table of functions; no code calls it by name.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy49_StepFadeAndReturn(ActorF2 *o) {
    RespawnPoint *at;

    o->moveFlags = 4;
    o->enemyFlags |= 0x209;
    o->noHitTimer = 0xFF;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->timer1 = 20;
        Enemy_ForgetTargets(o);
        Enemy_SetMotion((Thing *)o, 0x15, 0.0f);
        break;
    case 1:
        if (--o->timer1 <= 0) {
            o->act[2]++;
        }
        tick_actor_animation_tracks_candidate(o, 0.0f);
        break;
    case 2:
        if (o->unkCE4 < 8) {
            o->unkCE4 = 0;
            o->act[2]++;
            o->visible = 0;
            o->unkCE4 = 0xFF;
        } else {
            o->unkCE4 -= 8;
        }
        o->unkCE7 = o->unkCE5 = o->unkCE6 = o->unkCE4;
        tick_actor_animation_tracks_candidate(o, 0.0f);
        break;
    case 3:
        o->moveFlags |= 1;
        o->visible = 0;
        if (gEnemySetTimer[o->set] == 0xFF) {
            at = (RespawnPoint *)lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(o->room, gRoomVariant[o->room], o->unkBCD);
            if (at != NULL) {
                gEnemySetsDead[o->set].v = 0;
                D_0071A073[o->set].v = at->variant;
                o->pos[0] = at->pos[0];
                o->pos[1] = at->pos[1];
                o->pos[2] = at->pos[2];
                o->rot[1] = at->yaw;
                o->hp = o->maxHp;
                o->noFloor = 1;
                Enemy_EnterActionStep(o, 10, at->step);
            }
        }
        break;
    case 5:
        o->moveFlags |= 1;
        o->visible = 0;
        o->act[2] = 3;
        break;
    }
}

/* Comes back: flies in for one motion with full health, lands, and goes for its target.
   Runs as entry 1 of the table that dispatch_step_62D530 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Scissortail_StepFlyBack(ActorF2 *o) {
    f32 step[3];

    o->noFloor = 1;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->visible = 1;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, 0x14);
        ClearBytes(step, 12);
        step[2] = 21.875f * gFrameStep;
        flvecRotY(step, D_00239D30 * (f32)(s32)(u16)o->rot[1] / 65536.0f);
        *(Vec3 *)((DrawObjFull *)o)->forward = *(Vec3 *)step;
        o->unkCE7 = o->unkCE4 = o->unkCE5 = o->unkCE6 = 0xFF;
        o->unkC5C = 1.0f;
        o->hp = o->maxHp;
        conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 8);
        o->unkC4C = 0;
        gEnemySetsDead[o->set].v = 0;
        Enemy_ForgetTargets(o);
        break;
    case 1:
        o->pos[0] += ((DrawObjFull *)o)->forward[0];
        o->pos[2] += ((DrawObjFull *)o)->forward[2];
        if ((s8)tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
        }
        break;
    case 2:
        o->act[2]++;
        o->pos[1] = o->unkD40;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, 0x15);
        break;
    case 3:
        if ((s8)tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            select_actor_target_response_then_adjust_approach_turn_and_restore_phase(o);
            o->unkC48 = 0;
            D_0071A05A[o->set].v = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x32);
        }
        break;
    }
}

/* Sets up a dog or a hyena: its shapes, wider in two rooms, its marks, and its first step, or its death when its set
   was dead.
   Runs as entry 0 of the table that Dog_Update reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Dog_StartF2(ActorF2 *o) {
    func_00340310(o->rot[0], o->rot[1], o->rot[2], (Mat44 *)o->mtx);
    o->visible = 1;
    o->castsShadow = 1;
    o->moveScale = 1.0f;
    o->unkC9C = 0;
    o->motion = -1;
    o->shadowDef = D_00249CB0[0];
    *(FourFloats *)o->unkC8C = *D_00249CC0[0];
    if (o->kind == 0x41) {
        o->hitShape = D_00249CBC[0];
        if (gOptionsScenario[0] == 40 && gOptionsScenario[1] == 19) {
            o->unkC8C[3] = 63.0f;
        }
    } else {
        o->hitShape = D_00249CB8[0];
        if (gOptionsScenario[0] == 15 && gOptionsScenario[1] == 15) {
            o->unkC8C[3] = 64.0f;
        }
    }
    *(FourFloats *)o->sphere = *(FourFloats *)o->unkC8C;
    *(FourFloats *)o->prevSphere = *(FourFloats *)o->sphere;
    o->enemyFlags |= 0x201;
    ((DrawObjFull *)o)->collMask = 0x20FFFF;
    ((DrawObjFull *)o)->collMask2 = 0;
    ((DrawObjFull *)o)->unk551 = 4;
    ((DrawObjFull *)o)->lookBone = 0x11;
    o->unkD00 = 0;
    o->unkD14 = 0;
    Dog_StraightenUpperBody(o);
    memset(&o->unkBFC, 0, 4);
    memset(&o->timer0, 0, 8);
    if (o->unkC48 != 0) {
        o->act[0] = 5;
        o->act[1] = o->unkC48 - 1;
        o->act[2] = 0;
        o->act[3] = 0;
        o->visible = 0;
    } else if (gEnemySetsDead[o->set].v & 3) {
        o->act[0] = 4;
        o->act[1] = 1;
        o->act[2] = 5;
        o->act[3] = 0;
    } else {
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        if (o->hp <= 0) {
            o->hp = o->maxHp;
        }
        Dog_StartStepTimers(o);
    }
    o->unkC54 = 1;
    Dog_StartSetupMotion(o);
}
