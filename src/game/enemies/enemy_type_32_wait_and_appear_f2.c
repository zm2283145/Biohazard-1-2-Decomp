// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_type_32_wait_and_appear_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's enemy type 32: how it lies in wait, appears and leaves. */

#include "common.h"
#include "enums/actor_type.h"
#include "enemy_type_32_wait_and_appear_f2.h"

/* Whether event flag n is set.
   File 2 only. */
static inline s32 EvFlag_IsSet(s32 n) {
    u32 word = gEventFlags[n >> 5];

    return word & (1 << (n & 0x1F));
}

/* Turns to face the way of the nearest spot, goes through its motion there, fades out within two seconds and goes on
   with action 5, step 6.
   Runs as entry 10 of the table that func_005D4E30 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy32_StepLeaveAtSpot(ActorF2 *o) {
    o->noFloor = 1;
    o->noHitTimer = 0xFF;
    o->enemyFlags |= 0x201;
    o->moveFlags |= 1;
    if (o->act[2] > 1 && o->unkBC7 != 0 && test_registry_entity_owned_by_current_local_actor(2, o->set) != 0 && o->room == D_0071A052[o->set].v) {
        func_005DA620(o);
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unkBC5 = func_005DA710(o, o->pos);
        o->rot[1] = D_007530B2[o->unkBC5].turn;
        Actor_ChangeMotionSlow((ActorD *)o, 9, 0.0f);
        Enemy_ForgetTargets(o);
        o->unkBC7 = 0;
        break;
    case 1:
        if ((s8)tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
            func_005DA620(o);
            break;
        }
        if (o->motionTracks < 180.0f) {
            o->rot[1] += S16_ClampAbs(D_007530B2[o->unkBC5].turn - o->rot[1], o->unkBF6);
        }
        break;
    case 2:
        o->act[2]++;
        Actor_ChangeMotionSlow((ActorD *)o, 3, 0.0f);
        activate_actor_animation_track_banks(o);
        o->timer1 = o->timer0 = 120 / gFrameStep;
        break;
    case 3:
        if (--o->timer1 <= 0) {
            o->unkBFC = o->act[0];
            o->unkBFD = o->act[1];
            o->act[0] = 5;
            o->act[1] = 6;
            o->act[2] = 0;
            o->act[3] = 0;
        } else {
            o->unkCE7 = o->timer1 * 255 / o->timer0;
        }
        tick_actor_animation_tracks_candidate(o, gEnemySpeeds[((u8 *)&o->unkBB8)[1]].speed);
        break;
    }
}

/* Lies in wait for eight seconds where nobody can touch it, with a sound; it comes out sooner when it is touched or
   when somebody is within 450 units.
   Runs as entry 3 of the table that func_005D6D30 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy32_StepLieInWait(ActorF2 *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Actor_ChangeMotionSlow((ActorD *)o, 10, 0.0f);
        activate_actor_animation_track_banks(o);
        o->contactFlags &= ~1;
        attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0x33, 1);
        attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0x34, 1);
        ((u8 *)o)[0x11B] = 0;
        request_spatial_actor_sound_bank12(o, 0x33, 0);
        o->timer1 = 480 / gFrameStep;
        if (o->unkBB2 != 0 && o->unk4 == 0) {
            o->timer0 = 40;
            o->unk9A = 182;
            ((u8 *)&o->unkBB8)[3] = 1;
            func_005DA710(o, &o->unkD18);
            Nav_NextPoint(o->unkC60, &o->unkD18, o->pos);
        }
        break;
    case 1:
        if (--o->timer1 < 0) {
            o->act[2]++;
        } else if (((u8 *)o)[0x11B] & 1) {
            o->contactFlags |= 1;
            Actor_SetAction(o, 1, 8);
        } else if ((s8)Enemy32_CheckWallAhead(o, 1, 450.0f) != 0) {
            o->contactFlags |= 1;
            Actor_SetAction(o, 1, 8);
        }
        if (--o->timer0 >= 0) {
            Nav_NextPoint(o->unkC60, &o->unkD18, o->pos);
            o->rot[1] += S16_ClampAbs((s16)func_00346C50(o->pos, o->unkC60) - o->rot[1], o->unk9A);
        }
        tick_actor_animation_tracks_candidate(o, gEnemySpeedsColumn1[((u8 *)&o->unkBB8)[1]].speed);
        break;
    case 2:
        o->act[2]++;
        o->contactFlags |= 1;
        Actor_ChangeMotionSlow((ActorD *)o, 11, 0.0f);
        break;
    case 3:
        if ((s8)tick_actor_animation_tracks_candidate(o, gEnemySpeedsColumn1[((u8 *)&o->unkBB8)[1]].speed) > 0) {
            Enemy32_ChooseNextAction(o);
        }
        break;
    }
}

/* Enemy32_StepLieInWait for 15 seconds, facing one of two spots: it comes out when that spot's event flag is set or
   when somebody is within 350 units.
   Runs as entry 5 of the table that func_005D6D30 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy32_StepLieInWaitForFlag(ActorF2 *o) {
    PlayerFlag_Put(0x3D, 1, 0);
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Actor_ChangeMotionSlow((ActorD *)o, 10, 0.0f);
        activate_actor_animation_track_banks(o);
        o->contactFlags &= ~1;
        attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0x33, 1);
        attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0x34, 1);
        o->timer1 = 900 / gFrameStep;
        o->unkC55 = o->act[3] & 1;
        o->unk9A = 36;
        request_spatial_actor_sound_bank12(o, 0x33, 0);
        break;
    case 1:
        if (--o->timer1 < 0) {
            o->act[2]++;
        } else if (EvFlag_IsSet(o->unkC55 + 0x7B)) {
            o->contactFlags |= 1;
            Actor_SetAction(o, 1, 8);
        } else if ((s8)Enemy32_CheckWallAhead(o, 1, 350.0f) != 0) {
            o->contactFlags |= 1;
            Actor_SetAction(o, 1, 8);
        } else {
            o->rot[1] += S16_ClampAbs((s16)func_00346C50(o->pos, &D_0071C4B0[o->unkC55].x) - o->rot[1], o->unkBF6);
        }
        tick_actor_animation_tracks_candidate(o, gEnemySpeedsColumn1[((u8 *)&o->unkBB8)[1]].speed);
        break;
    case 2:
        o->act[2]++;
        o->contactFlags |= 1;
        Actor_ChangeMotionSlow((ActorD *)o, 11, 0.0f);
        break;
    case 3:
        if ((s8)tick_actor_animation_tracks_candidate(o, gEnemySpeedsColumn1[((u8 *)&o->unkBB8)[1]].speed) > 0) {
            Enemy32_ChooseNextAction(o);
        }
        break;
    }
}

/* Shows itself at one of four spots: fades in unless it was seen there already, goes through its motion, and fades out
   again.
   Runs as entry 3 of the table that dispatch_step_5D7DE0 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy32_StepShowItself(ActorF2 *o) {
    s32 n;

    o->moveFlags |= 1;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motion = -1;
        o->visible = 1;
        n = o->act[3] & 3;
        if (n >= 0) {
            Enemy_SetSpawnSpot(o, n);
            conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x35);
            if (!EvFlag_IsSet(n + 0x41)) {
                EvFlag_PutAsOurs(n + 0x41, 1);
                o->unkCE7 = 255;
                o->timer0 = 0;
            } else {
                o->unkCE7 = 0;
                o->timer1 = o->timer0 = 30 / gFrameStep;
            }
        }
        request_spatial_actor_sound_bank12(o, 0x34, 0);
        Actor_ChangeMotionSlow((ActorD *)o, 24, 0.0f);
        o->contactFlags &= ~1;
        attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0x35, 1);
        break;
    case 1:
        if ((s8)tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
            o->contactFlags |= 1;
        }
        if (o->timer0 > 0 && --o->timer1 >= 0) {
            o->unkCE7 = (o->timer0 - o->timer1) * 255 / o->timer0;
        }
        break;
    case 2:
        o->act[2]++;
        Actor_ChangeMotionSlow((ActorD *)o, 0, 0.0f);
        activate_actor_animation_track_banks(o);
        o->timer1 = o->timer0 = 60 / gFrameStep;
        break;
    case 3:
        if (--o->timer1 <= 0) {
            o->unkC48 = 3;
            D_0071A05A[o->set].v = 3;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x32);
            Actor_SetAction(o, 5, 2);
        } else {
            o->unkCE7 = o->timer1 * 255 / o->timer0;
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Appears at one of its spots, fading in only the first time, and fades out again, to appear elsewhere; when our player
   was the one who touched it, it goes to its last place instead.
   Runs as entry 4 of the table that dispatch_step_5D7DE0 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy32_StepAppearAtSpot(ActorF2 *o) {
    s32 n;
    ActorF2 *by;

    o->moveFlags |= 1;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motion = -1;
        o->visible = 1;
        n = o->act[3] & 3;
        if (n >= 0) {
            Enemy_SetSpawnSpot(o, n);
            conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x35);
            if (!EvFlag_IsSet(n + 0x41)) {
                EvFlag_PutAsOurs(n + 0x41, 1);
                o->unkCE7 = 255;
                o->timer0 = 0;
            } else {
                o->unkCE7 = 0;
                o->timer1 = o->timer0 = 30 / gFrameStep;
            }
        }
        request_spatial_actor_sound_bank12(o, 0x34, 0);
        Actor_ChangeMotionSlow((ActorD *)o, 0x19, 0.0f);
        o->contactFlags &= ~1;
        attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0x36, 1);
        o->unkC56 = 0;
        break;
    case 1:
        if ((s8)tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            if (o->unkC56 != 0) {
                o->act[2] = 5;
            } else {
                o->act[2] = 2;
            }
            o->contactFlags |= 1;
        }
        if (o->unkC56 == 0 && o->touched != 0) {
            if (o->touch2Index != 0xFF) {
                by = Char_Get(o->touch2Type, o->touch2Index);
            } else {
                by = Char_Get(o->touch1Type, o->touch1Index);
            }
            if (by != NULL && by->type == ACTOR_TYPE_PLAYER && by->kind == gGame.playerNo) {
                o->unkC56 = 1;
            }
        }
        if (o->timer0 > 0 && --o->timer1 >= 0) {
            o->unkCE7 = (o->timer0 - o->timer1) * 255 / o->timer0;
        }
        break;
    case 2:
        o->act[2]++;
        Actor_ChangeMotionSlow((ActorD *)o, 0, 0.0f);
        activate_actor_animation_track_banks(o);
        o->timer1 = o->timer0 = 60 / gFrameStep;
        break;
    case 3:
        if (--o->timer1 <= 0) {
            o->unkC48 = 3;
            D_0071A05A[o->set].v = 3;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x32);
            Actor_SetAction(o, 5, 2);
        } else {
            o->unkCE7 = o->timer1 * 255 / o->timer0;
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    case 5:
        o->act[2]++;
        o->pos[0] = 8607;
        o->pos[1] = -82.0f;
        o->pos[2] = 5764;
        o->rot[1] = 0;
        Actor_ChangeMotionSlow((ActorD *)o, 0x12, 0.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 6:
        o->unkC9E = 1;
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}
