// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_attack_steps_f2.c */
#define UPSTREAM_F2_PORT 1
/* Steps of File 2's enemies that attack or follow a target: types 16, 18, 32, 41 and 45, the dog and the zombie. */

#include "common.h"
#include "enemy_attack_steps_f2.h"

AttackChance D_00750090[2][16] = {
    {
        {{2, 0, 0, 0}},
        {{2, 0, 0, 0}},
        {{2, 0, 0, 0}},
        {{2, 0, 0, 0}},
        {{2, 0, 0, 0}},
        {{2, 0, 0, 0}},
        {{2, 0, 0, 0}},
        {{2, 0, 0, 0}},
        {{2, 1, 0, 0}},
        {{2, 1, 0, 0}},
        {{2, 1, 0, 0}},
        {{2, 1, 0, 0}},
        {{2, 1, 0, 0}},
        {{2, 1, 0, 0}},
        {{2, 1, 0, 0}},
        {{2, 1, 0, 0}},
    },
    {
        {{2, 1, 0, 0}},
        {{2, 1, 0, 0}},
        {{2, 1, 0, 0}},
        {{2, 1, 0, 0}},
        {{2, 1, 0, 0}},
        {{2, 1, 0, 0}},
        {{2, 1, 0, 0}},
        {{2, 1, 0, 0}},
        {{2, 1, 0, 0}},
        {{2, 1, 0, 0}},
        {{2, 1, 0, 0}},
        {{2, 1, 0, 0}},
        {{2, 1, 0, 0}},
        {{2, 1, 0, 0}},
        {{2, 1, 0, 0}},
        {{2, 1, 0, 0}},
    },
};

/* The row of attack chances: 0 within 150 units, else 1.
   File 2 only. */
static inline u8 Enemy_PickRow(ActorF2 *o) {
    if (o->targetDist > 150.0f) {
        return 1;
    }
    return 0;
}

/* Holds its target while it is in motion kind 0xB0, with sound 9 at times; lets go 2.5 seconds after it got free.
   Runs as entry 2 of the table that func_0058C570 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy16_StepHoldTarget(ActorF2 *o) {
    ActorF2 *who = o->target;

    if (who == NULL) {
        return;
    }
    o->moveFlags |= 0x24;
    o->enemyFlags |= 0x2000;
    o->unkC9E = 1;
    switch (o->act[2]) {
    case 0:
        if (who->motionKind != 0xB0) {
            Enemy16_ChooseStep(o);
        } else {
            o->act[2]++;
            o->timer1 = 14 / gFrameStep;
            o->unkBBB = 1;
        }
        break;
    case 1:
        if (o->unkB36 == 4 || who->motionKind != 0xB0) {
            o->act[2]++;
            o->timer1 = 150 / gFrameStep;
            if (who->hp < 2) {
                request_spatial_actor_sound_bank12(o, 2, 0);
            }
        } else if (who->unk1F2 == 2) {
            if (--o->timer1 <= 0) {
                o->timer1 = 66 / gFrameStep;
                request_spatial_actor_sound_bank12(o, 9, 0);
            }
        }
        break;
    case 2:
        if (--o->timer1 < 0) {
            func_0058D5F0(o, 1, 6);
        }
        break;
    }
}

/* Chooses the next step of type 18: an attack by chance when it may reach its target, else by how far the target is, to
   the side and up or down.
   Runs as entry 1 of the table that hand_actor_over_to_target reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy18_PickStepByDistance(ActorF2 *o, ActorF2 *who) {
    s16 r;

    if (test_and_apply_related_actor_interaction_admission_candidate(o, who, 0x8000, 0x11, o->chaseRange) != 0) {
        r = random_number(1) % 8;
        if (r <= 0) {
            o->act[0] = 2;
            o->act[1] = 2;
        } else if (r <= 5) {
            o->act[0] = 2;
            o->act[1] = 3;
        } else {
            o->act[0] = 2;
            o->act[1] = 4;
        }
    } else if (o->targetAngle < -0x4000 || o->targetAngle > 0x4000) {
        o->act[0] = 1;
        o->act[1] = 4;
    } else if (o->targetDist < o->unkBD8) {
        if (flAbs(who->pos[1] - o->pos[1]) > 25.0f) {
            o->act[0] = 1;
            o->act[1] = 4;
        } else if (o->targetDist < o->chaseRange) {
            o->act[0] = 1;
            o->act[1] = 3;
        } else {
            o->act[0] = 1;
            o->act[1] = 5;
        }
    } else if (random_number(1) % 3 == 0) {
        o->act[0] = 1;
        o->act[1] = 6;
    } else {
        o->act[0] = 1;
        o->act[1] = 4;
    }
}

/* Plays motion 2 twice, then attacks with motion 0xD and its sounds.
   Runs as entry 0 of the table that func_005D6D30 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy32_StepWindUpAttack(ActorF2 *o) {
    switch (o->act[2]) {
    case 2:
        o->motion = -1;
    case 0:
        o->act[2]++;
        Actor_ChangeMotionSlow((ActorD *)o, 2, 0.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 1:
    case 3:
        if ((s8)tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
        }
        break;
    case 4:
        o->act[2]++;
        if (o->motion != 2) {
            request_spatial_actor_sound_bank12(o, 0x33, 0);
        }
        o->contactFlags &= 0xFE;
        Actor_ChangeMotionSlow((ActorD *)o, 0xD, 0.0f);
        attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0x2C, 1);
        attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0x2D, 1);
        attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0x42, 1);
        attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0x43, 1);
        attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0x44, 1);
        attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0x45, 1);
        break;
    case 5:
        if ((s8)tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->contactFlags |= 1;
            Enemy32_ChooseNextAction(o);
        }
        break;
    }
}

/* Turns towards a goal along the room's nav points and tells the others of each new point. Returns how far the goal is.
   Runs when Enemy32_StepGoToOpenSpot, Enemy32_StepWalkToPerch and Enemy32_StepWalkToSpot call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
f32 Enemy32_SteerAlongNav(ActorF2 *o, f32 *to, s32 going) {
    f32 dx = to[0] - o->pos[0];
    f32 dz = to[2] - o->pos[2];
    f32 far = Math_SafeSqrt(dx * dx + dz * dz);

    if (gNavNodeCount <= 0) {
        return far;
    }
    if (going == 0) {
        o->unkCB6 = 0xFF;
        o->unkCB7 = Nav_NextPoint(o->unkC60, to, o->pos);
        if (o->unkCB7 != 0xFF) {
            conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x38);
        }
    } else {
        if (o->unkCB7 != 0xFF && o->unkCB6 != o->unkCB7) {
            dx = o->unkC60[0] - o->pos[0];
            dz = o->unkC60[2] - o->pos[2];
            if (Math_SafeSqrt(dx * dx + dz * dz) < 100.0f) {
                o->unkCB6 = o->unkCB7;
                o->unkCB7 = Nav_NextPoint(o->unkC60, to, o->pos);
                if (o->unkCB7 != 0xFF) {
                    conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x38);
                }
            }
        } else {
            *(Vec3 *)o->unkC60 = *(Vec3 *)to;
        }
        o->rot[1] += S16_ClampAbs(func_00346C50(o->pos, o->unkC60) - o->rot[1], o->unkBF6);
    }
    return far;
}

/* Chooses an attack by chance for a target within 200 units, another row of chances within 150. Returns 0 when it is
   too far or may not attack.
   Runs when Enemy41_StepChase, Enemy41_StepStalk, Enemy41_StepWander and 2 more call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Enemy41_PickCloseAttack(ActorF2 *o) {
    u8 far;

    if (o->targetDist > 200.0f) {
        return 0;
    }
    if ((u8)func_00701F00(o) == 0) {
        return 0;
    }
    far = Enemy_PickRow(o);
    D_0024B2C8 = random_number(1) & 0xF;
    for (D_0024B2D0 = 0; D_0024B2D0 < 3; D_0024B2D0++) {
        o->act[D_0024B2D0] = D_00750090[far][D_0024B2C8].v[D_0024B2D0];
    }
    o->act[2] = 0xFF;
    if (o->act[1] == 1) {
        D_0024B2C8 = random_number(1) & 0xF;
        if (D_0024B2C8 < 4) {
            o->act[1] = 2;
        }
    }
    o->unkD6B = D_00750093[far][D_0024B2C8][0];
    o->timer1 = D_24A598[random_number(1) & 3];
    o->timer1 = o->timer1 / gFrameStep;
    o->timer3 = draw_signed_byte_row_value_divide_clock(o->unkCA4);
    return 1;
}

/* Goes to the nav point nearest its target while the target is held, turns to its old heading and plays motion 5.
   Runs as entry 6 of the table that Enemy45_Move reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy45_StepGoToTargetNode(ActorF2 *o) {
    ActorF2 *who = o->target;

    o->visible = 1;
    o->moveFlags |= 5;
    switch (o->act[2]) {
    case 0:
        if (who == NULL) {
            Enemy45_ChooseNextStep(o);
        } else {
            o->act[2]++;
            o->unk9A = o->timer0;
            Nav_GetNodePos(o->unkC60, (u8)flGetHierarchySI(who->pos, 8));
            Enemy45_GoOnWithMotion(o, 0, 0);
            activate_actor_animation_track_banks(o);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (who == NULL || !(who->unkBB8 & 0x800)) {
            Enemy45_ChooseNextStep(o);
        } else {
            move_actor_by_rotated_offset((Actor *)o, 10.0f, o->unkC60, (f32 *)D_0071CD50);
            if (Enemy_TurnYawLimited((Actor *)o, (s16)(o->unk9A - o->rot[1]), 0x400) != 0) {
                o->act[2]++;
                Enemy45_GoOnWithMotion(o, 5, 0);
            }
        }
        break;
    case 2:
        if ((s8)tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->contactFlags |= 1;
            Enemy45_ChooseNextStep(o);
        }
        break;
    }
}

/* The dog leaps (motion 0x25) and turns to its target in the air; when it touches someone it falls with motion 0x26.
   Runs as entry 3 of the table that Dog_RunAttackActionF2 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Dog_StepLeap(ActorF2 *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->contactFlags &= 0xFE;
        Dog_ChangeMotion((Thing *)o, 0x25, 0.0f);
        attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0xD1, 1);
        o->shadowDef = D_00249CB4[0];
        o->timer0 = 18 / gFrameStep;
        break;
    case 1:
        if ((s8)tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->contactFlags |= 1;
            Dog_ChooseNextAction(o);
        } else if (Enemy_HasTouchedCharacter(o) != 0) {
            o->act[2]++;
        } else if (o->motionTracks > 18.0f) {
            if (--o->timer0 > 0) {
                o->rot[1] += S16_ClampAbs(o->targetAngle, 0x5B0);
            }
        }
        break;
    case 2:
        o->act[2]++;
        Dog_ChangeMotion((Thing *)o, 0x26, 0.0f);
        o->unkC5C = o->floorY;
        break;
    case 3:
        o->noFloor = 1;
        if ((s8)tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            Dog_ChooseNextAction(o);
            o->noFloor = 0;
        }
        break;
    }
}

/* Chooses the zombie's next step: an attack on a target it notices, back to its spot when it is too far from it, else
   after a target it knows well or to wait.
   Runs as entry 7 of the table that Zombie_StartWander reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void Zombie_ChooseHomeAction(ActorF2 *o) {
    ActorF2 *who = o->target;
    f32 dx;
    f32 dz;
    f32 far;

    o->unkBFC = o->act[0];
    o->unkBFD = o->act[1];
    o->act[2] = 0;
    o->act[3] = 0;
    if (Zombie_CanAttackTarget(o) != 0 && Thing_Notices((Thing *)o, who, 0x10000, o->unkD6D, 150.0f) != 0) {
        Enemy_EnterState(o, 2, 0xC);
        return;
    }
    dx = D_006E5380[o->unkBBF].x - o->pos[0];
    dz = D_006E5380[o->unkBBF].z - o->pos[2];
    far = D_006E5380[o->unkBBF].dist;
    if (!(far < Math_SafeSqrt(dx * dx + dz * dz))) {
        if (who != NULL && ((s16 (*)[10])o->unkC00)[o->unkC42][o->targetIndex] >= 4000) {
            o->act[0] = 1;
            o->act[1] = 0x13;
        } else {
            o->act[0] = 1;
            o->act[1] = 0;
        }
    } else {
        o->act[0] = 1;
        o->act[1] = 0x14;
    }
    Zombie_SetWait(o);
    Enemy_SetEventCode(o, 0);
}
#endif
