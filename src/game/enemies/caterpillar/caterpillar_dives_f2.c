// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > caterpillar > caterpillar_dives_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's caterpillar: how it turns round, dives and comes up, waits in hiding, and rises to lunge. */

#include "common.h"
#include "enums/act_caterpillar.h"
#include "caterpillar_dives_f2.h"

/* Turns round on the spot, to one side in step 7 and to the other in step 8.
   Runs as entries 7 and 8 of the table that Caterpillar_Attack reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Caterpillar_TurnRound(ActorF2 *o) {
    s32 motion;

    switch (o->act[2]) {
    case 0xFF:
    case 0:
        o->contactFlags |= 1;
        if (o->act[1] == 7) {
            motion = 20;
            o->unk98 = 0x888;
            o->unk98 = -o->unk98;
        } else {
            motion = 21;
            o->unk98 = 0x888;
        }
        Caterpillar_SetMotion(o, motion, 0, 0.0f, 10.0f);
        clear_active_byte_zero_for_both_actor_animation_track_banks(o);
        *(FourFloats *)o->unkC8C = *D_007350C4[0][o->def + 3];
        *(FourFloats *)o->sphere = *(FourFloats *)o->unkC8C;
        *(FourFloats *)o->prevSphere = *(FourFloats *)o->sphere;
        if (o->act[2] == 0xFF) {
            o->unkC54 = 60;
        }
        o->act[2] = 1;
        o->unk9A = o->rot[1];
        break;
    case 1:
        if (o->motionTracks < 30.0f) {
            o->unk9A += o->unk98;
        }
        if (tick_actor_animation_tracks_candidate(o, 1.0f) != 0) {
            o->act[2]++;
            o->timer0 = 4 / gFrameStep;
            o->timer1 = 60 / gFrameStep;
            o->rot[1] ^= 0x8000;
            Caterpillar_SetMotion(o, 0, 0, 0.0f, 0.0f);
            *(FourFloats *)o->unkC8C = *D_007350C4[0][o->def];
            *(FourFloats *)o->sphere = *(FourFloats *)o->unkC8C;
            *(FourFloats *)o->prevSphere = *(FourFloats *)o->sphere;
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (--o->timer0 <= 0) {
            o->timer0 = 0x7FFF;
        }
        if (--o->timer1 <= 0) {
            o->unkD7E = 30;
            Caterpillar_ChooseNextF2(o, 0);
        }
        break;
    }
}

/* Dives into the floor where it stands, then comes up ahead, turning towards its goal on the way.
   Runs as entry 5 of the table that Caterpillar_RunMoveActionF2 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Caterpillar_DiveAndComeUp(ActorF2 *o) {
    Mat44 m;
    Vec3 to;
    Vec3 ahead;
    s16 turn;

    o->moveFlags = 7;
    o->noHitTimer = 0xFF;
    switch (o->act[2]) {
    case 0xFF:
        o->unkC54 = 64;
    case 0:
        o->act[2] = 1;
        o->unkD82 = 0;
        o->contactFlags |= 1;
        o->timer0 = 60 / gFrameStep;
        ahead.x = 0.0f;
        ahead.y = 0.0f;
        ahead.z = 27.0f;
        func_00340310(o->rot[0], o->rot[1], o->rot[2], &m);
        flvecApplyMat33(&to, &ahead, &m);
        *(Vec3 *)&o->unkD20[1] = to;
        o->unkD20[2] = 0.0f;
        *(f32 *)&o->unkCC = -(to.x / 50.0f);
        o->unkD0 = -1.5f;
        *(f32 *)&o->unkD4 = -(to.z / 50.0f);
        Caterpillar_SetMotion(o, 14, 0, 0.0f, 10.0f);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (--o->timer0 < 0) {
            o->act[2]++;
            Caterpillar_SetMotion(o, 17, 0, 0.0f, 10.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(o);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (o->unk1F1 & 0x40) {
            o->unkD82 = 0;
            switch (o->unkD82) {
            case 3:
                o->act[0] = CATERPILLAR_ACT_RUN_HURT_ACTION;
                o->act[1] = 3;
                o->act[2] = 0xFF;
                o->act[3] = 0;
                Enemy_SwitchTargetToAttacker(o, o->unkC41);
                break;
            case 1:
                o->noHitTimer = 0xFF;
                o->act[0] = CATERPILLAR_ACT_DIE;
                o->act[1] = 0;
                o->act[2] = 0xFF;
                o->act[3] = 0;
                o->unkC4C = 0;
                Player_CountHit(gCaterpillarAttacker);
                break;
            case 2:
                o->act[0] = CATERPILLAR_ACT_RUN_HURT_ACTION;
                o->act[1] = 4;
                o->act[2] = 0xFF;
                o->act[3] = 0;
                o->noHitTimer = 0xFF;
                Enemy_SwitchTargetToAttacker(o, o->unkC41);
                break;
            default:
                o->act[2]++;
                o->pos[1] = 0.0f;
                Caterpillar_SetMotion(o, 16, 0, 0.0f, 0.0f);
                clear_active_byte_zero_for_both_actor_animation_track_banks(o);
                break;
            }
        }
        o->noFloor = 1;
        o->moveFlags = 1;
        if (o->motionTracks >= 18.0f && o->motionTracks <= 32.0f) {
            turn = Enemy_TurnTowardPosF2(o, o->unkC60, (s16)(o->unkBF6 * 25), 0x9FF6, 1);
            o->rot[1] += turn;
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) != 0 || Caterpillar_IsPlayerNearAfterFrame(o, 24.0f) != 0) {
            Caterpillar_ChooseNextF2(o, 0);
        }
        break;
    }
}

/* Hides until its set is let out and its wait is over, then comes out into the room.
   match: a goto here, as the original jumps the same way.
   Runs through a table of functions; no code calls it by name.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Caterpillar_WaitThenComeOut(ActorF2 *o) {
    Vec3 to;
    Vec3 ahead;
    Mat44 m;

    o->moveFlags = 7;
    o->enemyFlags |= 0x201;
    o->noHitTimer = 0xFF;
    o->contactFlags |= 1;
    o->unkD89 = 1;
    switch (o->act[2]) {
    case 0xFF:
        if ((u8)Caterpillar_IsRoomOwner(o) == 0) {
            tick_actor_animation_tracks_candidate(o, 1.0f);
            break;
        }
        if (gEnemySetsReleased[o->set].v == 0) {
            goto wait;
        }
    case 0:
        o->timer0 = 60 / gFrameStep * gEnemySetsStartDelay[o->set].v;
        ahead.x = 0.0f;
        ahead.y = 0.0f;
        ahead.z = 27.0f;
        func_00340310(o->rot[0], o->rot[1], o->rot[2], &m);
        flvecApplyMat33(&to, &ahead, &m);
        *(Vec3 *)&o->unkD20[1] = to;
        o->unkD20[2] = 0.0f;
        *(f32 *)&o->unkCC = -(to.x / 50.0f);
        o->unkD0 = -2.0f;
        *(f32 *)&o->unkD4 = -(to.z / 50.0f);
        D_0071A05A[o->set].v = 0;
        o->unkC48 = 0;
        Nav_GetNodePos(o->unkC60, (u8)flGetHierarchySI(o->pos, -1));
        conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x5A);
        o->act[2] = 1;
    wait:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (--o->timer0 < 0) {
            o->act[2]++;
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (o->motionTracks >= 20.0f) {
            o->act[2]++;
            Caterpillar_SetMotion(o, 11, 0, 0.0f, 10.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(o);
        }
        break;
    case 3:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (--o->timer0 < 0) {
            o->act[2]++;
        }
        break;
    case 4:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (o->motionTracks >= 16.0f) {
            o->noFloor = 1;
            o->pos[1] += o->unkD20[2];
            o->unkD20[2] += o->unkD0;
            if (o->unkD20[2] < 0.0f) {
                o->act[2]++;
                o->timer0 = 20 / gFrameStep;
            }
        }
        break;
    case 5:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (o->unk1F1 & 0x40) {
            o->act[2]++;
        }
    case 6:
        o->noFloor = 1;
        o->moveFlags = 1;
        o->pos[1] += o->unkD20[2];
        o->unkD20[2] += o->unkD0;
        if (--o->timer0 < 0) {
            o->timer0 = 0;
            if (o->pos[1] < o->floorY) {
                o->act[2] = 7;
                o->pos[1] = o->floorY;
                Caterpillar_SetMotion(o, 16, 0, 0.0f, 10.0f);
                clear_active_byte_zero_for_both_actor_animation_track_banks(o);
            }
        }
        break;
    case 7:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) != 0 || Caterpillar_IsPlayerNearAfterFrame(o, 24.0f) != 0) {
            Caterpillar_ChooseNextF2(o, 0);
        }
        break;
    }
}

/* Rises before its target and throws itself at it.
   Runs as entry 2 of the table that Caterpillar_Attack reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Caterpillar_RiseAndLunge(ActorF2 *o) {
    o->moveFlags |= 4;
    switch (o->act[2]) {
    case 0xFF:
    case 0:
        o->unkD82 = 0;
        o->timer0 = 1;
        Caterpillar_SetMotion(o, 14, 0, 0.0f, 10.0f);
        if (o->act[2] == 0xFF) {
            o->unkC54 = 60;
        }
        o->act[2] = 1;
        o->contactFlags |= 1;
        break;
    case 1:
        o->noHitTimer = 0xFF;
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (--o->timer0 <= 0) {
            o->act[2]++;
            Caterpillar_SetMotion(o, 15, 0, 0.0f, 10.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(o);
        }
        break;
    case 2:
        o->noHitTimer = 0xFF;
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (o->unk1F1 & 0x40) {
            o->unkD82 = 0;
            switch (o->unkD82) {
            case 3:
                o->act[0] = CATERPILLAR_ACT_RUN_HURT_ACTION;
                o->act[1] = 2;
                o->act[2] = 0xFF;
                o->act[3] = 0;
                Enemy_SwitchTargetToAttacker(o, o->unkC41);
                break;
            case 1:
                o->noHitTimer = 0xFF;
                o->act[0] = CATERPILLAR_ACT_DIE;
                o->act[1] = 0;
                o->act[2] = 0xFF;
                o->act[3] = 0;
                o->unkC4C = 0;
                Player_CountHit(gCaterpillarAttacker);
                break;
            case 2:
                o->act[0] = CATERPILLAR_ACT_RUN_HURT_ACTION;
                o->act[1] = 4;
                o->act[2] = 0xFF;
                o->act[3] = 0;
                o->noHitTimer = 0xFF;
                Enemy_SwitchTargetToAttacker(o, o->unkC41);
                break;
            default:
                o->act[2]++;
                Caterpillar_SetMotion(o, 16, 0, 0.0f, 0.0f);
                clear_active_byte_zero_for_both_actor_animation_track_banks(o);
                break;
            }
        }
        break;
    case 3:
        o->noHitTimer = 0xFF;
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (o->motionTracks >= 22.0f) {
            o->act[2]++;
            o->timer0 = 30 / gFrameStep;
            or_primary_animation_track_flags_82(o);
            Caterpillar_SetMotion(o, 3, 0, 12.0f, 20.0f);
            if (o->def == 0) {
                o->contactFlags = 0;
                attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0x92, 1);
            }
        }
        break;
    case 4:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (--o->timer0 <= 0) {
            o->act[2]++;
            o->timer0 = 90 / gFrameStep;
        }
        return;
    case 5:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (o->wallFlags != 0 || --o->timer0 <= 0) {
            o->act[2]++;
            o->contactFlags |= 1;
            Caterpillar_SetMotion(o, 4, 0, 0.0f, 10.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(o);
        }
        break;
    case 6:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) != 0 || Caterpillar_IsPlayerNearAfterFrame(o, 34.0f) != 0) {
            Caterpillar_ChooseNextF2(o, 0);
        }
        break;
    }
}
