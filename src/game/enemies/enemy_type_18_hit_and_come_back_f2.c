// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_type_18_hit_and_come_back_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's enemy type 18: how it is hit, jumps and falls, comes in again, and holds on to a target. */

#include "common.h"
#include "enemy_type_18_hit_and_come_back_f2.h"

TintQ D_007200E0 = {
    { 0.5f, 0.45f, 0.35f, 1.0f },
};

/* The second kind takes a hit: the effect and sound, the damage, and the hurt step or death that follows.
   Runs as entry 2 of the table that Enemy_OnHit reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
u8 Enemy18_TakeHitSecondKind(ActorF2 *o, ActorF2 *by) {
    s8 death;

    switch (o->hitMotion) {
    case 1:
        if ((o->motion == 0x1F && o->motionTracks >= 30.0f && o->motionTracks <= 120.0f) ||
            (o->motion == 0x1E && ((o->motionTracks >= 50.0f && o->motionTracks <= 90.0f) ||
                                   (o->motionTracks >= 150.0f && o->motionTracks <= 190.0f)))) {
        } else {
            o->damage /= 2;
        }
        break;
    default:
        o->damage /= 4;
        break;
    }
    request_spatial_actor_sound_bank12(o, 0x26, 0);
    death = Enemy_ApplyHitDamage(o, by, 1000);
    if (death == 1) {
        gEnemySetsDead[o->set].v = 1;
    }
    o->unkBFC = o->act[0];
    o->unkBFD = o->act[1];
    if (o->act[0] == 2) {
        if (gGame.playerNo == get_first_room_owner(o->room)) {
            o->unkD28 = 0;
        }
        if (death == 1) {
            o->act[0] = 4;
            o->act[1] = 4;
        } else if (o->hitStrength == 2) {
            o->act[0] = 3;
            o->act[1] = 6;
        } else {
            Knockback_StartRandomPair(D_249CF0, &o->unkCF0);
            return 2;
        }
        o->contactFlags |= 1;
    } else if (o->act[0] == 3) {
        if (death == 1) {
            o->act[0] = 4;
            o->act[1] = 4;
        } else {
            Knockback_StartRandomPair(D_249CF0, &o->unkCF0);
            return 2;
        }
    } else if (o->act[0] == 4) {
        Knockback_StartRandomPair(D_249CF0, &o->unkCF0);
        return 2;
    } else if (death == 1) {
        o->act[0] = 4;
        o->act[1] = 4;
    } else if (o->hitStrength == 2) {
        o->act[0] = 3;
        o->act[1] = 6;
    } else if (o->act[1] == 11 || o->act[1] == 12) {
        Knockback_StartRandomPair(D_249CF0, &o->unkCF0);
        return 2;
    } else {
        if (gGame.playerNo == get_first_room_owner(o->room)) {
            o->unkD28 = 0;
        }
        Knockback_StartRandomPair(D_249CF0, &o->unkCF0);
        return 2;
    }
    o->act[2] = 0;
    o->act[3] = 0;
    return 1;
}

/* Jumps toward the nearest item, to one of four sides, and picks it as its goal when it lands.
   Runs as entry 7 of the table that Enemy_Update reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy18_StepJumpToNearItem(ActorF2 *o) {
    Vec3 step;
    Vec3 next;
    s32 hit;

    switch (o->act[2]) {
    case 0:
        o->unkC56 = ItemObj_FindNearestPickup(o->pos, o->unkD54);
        if (o->unkC56 == 0) {
            hand_actor_over_to_target(o);
            break;
        }
        ClearBytes(&step, 12);
        o->act[2]++;
        Actor_ChangeMotion(o, o->act[3] + 6, 0.0f);
        activate_actor_animation_track_banks(o);
        if (Coll_IsBlockedOnGrid0(o->pos, o->unkD54, 0x20FFFF, 0, &hit) != 0) {
            Nav_NextPoint(o->unkC60, o->unkD54, o->pos);
        } else {
            *(Vec3 *)o->unkC60 = *(Vec3 *)o->unkD54;
        }
        o->unkC5C = 1.0f;
        step.z = gFrameStep * (o->timer1 / o->unk1EC);
        flvecRotY(&step, D_00239D30 * (f32)(s32)(u16)(o->rot[1] + (o->act[3] << 14)) / 65536.0f);
        *(Vec3 *)&o->unkD18 = step;
        *(Vec3 *)o->unkD54 = D_003967D8[o->unkC56].at;
        o->timer0 = 20 / gFrameStep;
        break;
    case 1:
        o->noFloor = 1;
        func_003404F0(o->pos, o->pos, &o->unkD18);
        tick_actor_animation_tracks_candidate(o, o->unkC5C);
        if ((s8)Enemy18_FallAndLand(o) != 0 && o->motionTracks >= o->unk1EC) {
            o->act[2]++;
        } else if (--o->timer0 >= 0) {
            ClearBytes(&next, 12);
            o->rot[1] += S16_ClampAbs(func_00346C50(o->pos, o->unkC60) - o->rot[1], 0x889);
            next.z = gFrameStep * (o->timer1 / o->unk1EC);
            flvecRotY(&next, D_00239D30 * (f32)(s32)(u16)(o->rot[1] + (o->act[3] << 14)) / 65536.0f);
            *(Vec3 *)&o->unkD18 = next;
        }
        break;
    case 2:
        o->act[2]++;
        o->prevPos[1] = o->pos[1] = o->floorY;
        if (o->unk5 == 0) {
            Actor_ChangeMotion(o, 8, 0.0f);
        } else {
            Actor_ChangeMotion(o, 9, 0.0f);
        }
        break;
    case 3:
        if ((s8)tick_actor_animation_tracks_candidate(o, 1.0f) > 0 && Enemy_GoToNearestItem(o) == 0) {
            hand_actor_over_to_target(o);
        }
        break;
    }
}

/* Falls out of its place or flies across the room, one after another, by the step of its action.
   Runs as entry 2 of the table that Actor_UpdateByTable reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy18_StepFallOutInTurn(ActorF2 *o) {
    ActorF2 *by = o->target;
    TintQ tint;

    if (by == NULL) {
        o->act[1] = 0xFF;
    }
    switch (o->act[1]) {
    case 0:
        o->act[1]++;
        o->visible = 0;
        o->unkC9E = 1;
        o->unkC58 = 1.0f;
        if (by->act[0] == 2 && by->act[1] == 6) {
            o->unkC55 &= 1;
            o->unkC54 = o->act[3] % 6;
            o->pos[0] = 0x3AFC;
            o->pos[1] = -0xA8C;
            o->pos[2] = 0x73A + 150.0f * o->unkC54;
            o->rot[1] = -0x4000;
            o->timer0 = gEnemySetsStartDelay[o->set].v * 10;
        } else {
            o->act[1] = 0xFF;
        }
        break;
    case 1:
        o->unkC9E = 1;
        if (--o->timer0 < 0) {
            o->act[1]++;
            o->visible = 1;
            or_primary_animation_track_flags_82(o);
            select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740((DrawObjFull *)o, 100, 0.0f, 0.0f);
            activate_actor_animation_track_banks(o);
            o->contactFlags &= ~1;
            attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0x23, 1);
            o->timer1 = 5;
            ((f32 *)&o->unkCC)[0] = 0;
            ((f32 *)&o->unkCC)[1] = 0;
            ((f32 *)&o->unkCC)[2] = 750 / o->unk1E8 * gFrameStep;
            *(Vec3 *)o->velocity = *(Vec3 *)&o->unkCC;
            flvecRotY(o->velocity, D_00239D30 * (f32)(s32)(u16)o->rot[1] / 65536.0f);
        }
        break;
    case 2:
        func_003404F0(o->pos, o->pos, o->velocity);
        if ((s8)tick_actor_animation_tracks_candidate(o, 1.0f) == 2 && --o->timer1 <= 0) {
            o->act[1]++;
            o->timer1 = 1;
            if (o->unkC55 == 0) {
                o->rot[1] = -0x4800;
            } else {
                o->rot[1] = -0x3800;
            }
            *(Vec3 *)o->velocity = *(Vec3 *)&o->unkCC;
            flvecRotY(o->velocity, D_00239D30 * (f32)(s32)(u16)o->rot[1] / 65536.0f);
        }
        break;
    case 3:
        func_003404F0(o->pos, o->pos, o->velocity);
        if ((s8)tick_actor_animation_tracks_candidate(o, 1.0f) == 2 && --o->timer1 <= 0) {
            o->act[1]++;
            o->rot[1] = -0x4000;
            *(Vec3 *)o->velocity = *(Vec3 *)&o->unkCC;
            flvecRotY(o->velocity, D_00239D30 * (f32)(s32)(u16)o->rot[1] / 65536.0f);
        }
        break;
    case 4:
        func_003404F0(o->pos, o->pos, o->velocity);
        if (o->pos[0] < 0x1996) {
            o->act[1] = 0xFF;
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    default:
        o->visible = 0;
        o->contactFlags |= 1;
        o->act[0] = 1;
        o->act[3] = 0;
        o->act[2] = 0;
        o->act[1] = 0;
        break;
    }
    if (o->visible != 0 && by != NULL) {
        if (animation_event_crosses_frame_candidate_00543460((DrawObjFull *)o, 0, 2.0f, 1.0f) != 0) {
            tint = D_007200E0;
            request_spatial_actor_sound_bank12(o, 0x1E, 0);
            Effect_StartScaledAndTinted(0x92, (Mat44 *)o->mtx, NULL, 0, D_00239E2C * o->scaleY, tint.v);
        }
        if (Enemy_HasTouchedCharacter(o) != 0) {
            request_spatial_actor_sound_bank12(o, 0x1D, 0);
        }
    }
    func_00653F50(o);
}

/* Waits out of the room, then jumps in again at one of its spots.
   Runs as entry 4 of the table that Enemy_RunAction reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy18_StepComeBackIn(ActorF2 *o) {
    Vec3 step;
    RespawnSpot *spot;

    o->moveFlags |= 5;
    Enemy_UpdatePlayerInterest((Thing *)o, o->unkBE4, o->unkCA8, o->unkBE8, 0x11);
    switch (o->act[2]) {
    case 0:
        o->hp = o->maxHp;
        conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 8);
        Enemy_ChangeShape(o, 1);
        o->unkBBB = o->unkBC4 + 1;
        spot = (RespawnSpot *)lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(gOptions.room, gOptions.roomVariant, o->unkBCD);
        if (spot != NULL) {
            o->pos[0] = spot->pos[0];
            o->pos[1] = spot->pos[1];
            o->pos[2] = spot->pos[2];
            o->rot[1] = spot->yaw;
        } else {
            o->act[2] = 0xFF;
            break;
        }
        Enemy_ForgetTargets(o);
    case 10:
        o->act[2] = 1;
        o->visible = 1;
        Actor_ChangeMotion(o, 6, 0.0f);
        ClearBytes(&step, 12);
        o->unkC5C = D_0024929C;
        {
            f32 frames = o->unk1EC / D_0024929C;
            if (frames > 0.0f) {
                step.z = gFrameStep * (o->timer1 / frames);
                flvecRotY(&step, D_00239D30 * (f32)(s32)(u16)(o->rot[1] + (o->act[3] << 14)) / 65536.0f);
            }
        }
        *(Vec3 *)&o->unkD18 = step;
        gEnemySetsDead[o->set].v = 0;
        break;
    case 1:
        o->noFloor = 1;
        func_003404F0(o->pos, o->pos, &o->unkD18);
        tick_actor_animation_tracks_candidate(o, o->unkC5C);
        Enemy18_FallAndLand(o);
        if (o->motionTracks >= 4.0f + o->unk1EC) {
            o->act[2]++;
        }
        break;
    case 2:
        o->act[2]++;
        o->prevPos[1] = o->pos[1] = o->floorY;
        Actor_ChangeMotion(o, 9, 0.0f);
        break;
    case 3:
        o->noFloor = 0;
        if ((s8)tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            if (o->pos[0] < 0x2C24) {
                o->unkC48 = 0;
                D_0071A05A[o->set].v = 0;
                conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x32);
                hand_actor_over_to_target(o);
            } else {
                Enemy_ChangeAction(o, 5, 4);
                o->act[2] = 10;
            }
        }
        break;
    default:
        o->visible = 0;
        break;
    }
}

/* Clings to its target and hurts it until it is shaken off or lets go.
   Runs as entry 1 of the table that Enemy_UpdateClassA reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy18_StepClingToTarget(ActorF2 *o) {
    ActorF2 *by = o->target;
    Vec3 push;
    f32 up;

    if (by == NULL) {
        return;
    }
    if (o->act[2] < 2) {
        o->moveFlags |= 5;
        o->enemyFlags |= 0x201;
        o->noHitTimer = 0xFF;
    }
    o->noFloor = 1;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Actor_ChangeMotion(o, 0x17, 0.0f);
        activate_actor_animation_track_banks(o);
        o->timer1 = 8;
        o->timer0 = 60;
        o->unkD24 = (o->act[3] >> 4) & 0xF;
        o->unkD25 = o->act[3] & 0xF;
        if ((s8)Enemy18_PlaceOnTarget(o) == 0) {
            o->act[2] = 2;
        }
        break;
    case 1:
        if (func_0065A490(o, by) != 0 || o->timer0 < 0) {
            o->act[2]++;
        } else if ((s8)tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            if (--o->timer1 < 0) {
                o->act[2]++;
            } else if (!(o->timer1 & 1)) {
                o->contactFlags &= ~1;
                if (o->unk4 == 1) {
                    attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0x37, 1);
                } else {
                    attach_contact_descriptor_from_three_banks_to_owner_packet(o, 9, 1);
                }
                o->unkBBB++;
                if (o->unk4 == 0 && o->unkBBB >= o->unkBC4 + 1) {
                    o->act[2]++;
                }
            }
        }
        o->timer0 -= calculate_actor_cdd_reduction_from_input_edges_or_owned_actor_gate_candidate(by);
        Enemy18_PlaceOnTarget(o);
        break;
    case 2:
        o->act[2]++;
        o->rot[0] = 0;
        Actor_ChangeMotion(o, 0x18, 0.0f);
        o->contactFlags |= 1;
        push = D_00720228;
        flvecRotY(&push, D_00239D30 * (f32)(s32)(u16)o->rot[1] / 65536.0f);
        *(Vec3 *)&o->unkD18 = push;
        up = o->pos[1] - o->floorY;
        if (up <= 0.001f) {
            up = 0.001f;
        }
        func_0065A050((Thing *)o, up, 0.0f);
        if (o->timer1 > 0) {
            o->unkC5C = 14.0f / gFrameStep / o->timer1;
        } else {
            o->unkC5C = 1.0f;
        }
        o->unkD24 = 0;
        o->unkD25 = 0;
        break;
    case 3:
        if (!(o->motionTracks <= 14.0f)) {
            o->unkC5C = 1.0f;
            o->prevPos[1] = o->pos[1] = o->floorY;
        } else if (!(o->pos[1] <= o->floorY)) {
            o->unkD1C -= o->unkD0;
            func_003404F0(o->pos, o->pos, &o->unkD18);
        }
        if ((s8)tick_actor_animation_tracks_candidate(o, o->unkC5C) > 0) {
            if (o->hp > 0) {
                Enemy_ChangeAction(o, 4, 1);
                o->act[2] = 10;
            } else {
                Enemy_ChangeAction(o, 4, 2);
            }
        }
        break;
    }
}
