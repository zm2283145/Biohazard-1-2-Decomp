/* FILE 2 ONLY | game > enemies > enemy_hits_and_checks_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's short steps of several enemies: how they take a hit, whether they face their target, the sounds they make
   when touched, and the start of their death. */

#include "common.h"
#include "options.h"
#include "game.h"
#include "world_state.h"
#include "vu0.h"
#include "enemy_hits_and_checks_f2.h"

void Enemy48_StepFlyRoute();
void Enemy48_StepFlyToSpot();
void Enemy48_StepSpinAndDrift();

void (*D_0074E938[3])(ActorF2 *o) = {
    (void (*)(ActorF2 *o))Enemy48_StepSpinAndDrift, (void (*)(ActorF2 *o))Enemy48_StepFlyToSpot,
    (void (*)(ActorF2 *o))Enemy48_StepFlyRoute,
};

/* Takes the damage waiting on an enemy of kind 0x33: sound, hit effect, damage; marks its set dead when it dies.
   Returns 0 with no damage, else what the damage did (1 it died).
   File 2 only. */
s32 Enemy_TakeHitAndMarkDead(ActorF2 *o) {
    s32 result;
    void *by;

    if (o->damage <= 0) {
        return 0;
    }
    request_spatial_actor_sound_bank12(o, 0, 0);
    gHitEffects[o->hitKind](o, 0x33);
    by = Enemy_FindAttacker(o);
    o->unk11C = (s32)by;
    clear_class_zero_actor_d2c_word_candidate(by);
    Enemy_ResetKindBAndEDelays();
    Enemy_PickShotSpots(o);
    func_00595390(0, 0, 2.0f, 6, 0);
    result = (s8)Enemy_ApplyHitDamage(o, by, 1000);
    if (result == 1) {
        gEnemySetsDead[o->set].v = 1;
    }
    o->unkC54 = 2;
    return result;
}

/* Starts an enemy's death at sub-step 0: health to -1 (its set's too), no more hits, three sounds and flag 0x800 of
   the room; sub-step 0xFF, already dead when the room loads, only sets the health.
   File 2 only. */
void Enemy_StartDeathWithSounds(ActorF2 *o) {
    switch (o->act[2]) {
    case 0xFF:
        o->act[2] = 0;
        o->hp = -1;
        D_0071A04C[o->set].hp = -1;
        o->unkC54 = 0x36;
        break;
    case 0:
        o->act[0] = 4;
        o->act[1] = 0;
        o->noHitTimer = 0xFF;
        o->hp = -1;
        D_0071A04C[o->set].hp = -1;
        attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0x98, 1);
        attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0x25, 1);
        Effect_SpawnForEnemy(o, 0);
        request_spatial_actor_sound_bank12(o, 0, 0);
        D_0048AC10.flags[1] |= 0x800;
        break;
    }
}

/* Reacts to a hit on an enemy of kind 0xC: whoever hit it is remembered, a grab on it is let go, the hit effect and
   sound play, a character it holds is released, and it is pushed back. Always returns 2.
   File 2 only. */
s32 Enemy_ReactToHitAndRelease(ActorF2 *o) {
    ActorF2 *by = Enemy_FindAttacker(o);

    o->unk11C = (s32)by;
    if (o->unkB36 == 1) {
        o->unkB36 = 0;
        by->unkB36 = 6;
    }
    gHitEffects[o->hitKind](o, 0xC);
    request_spatial_actor_sound_bank12(o, 6, 0);
    if (o->act[0] == 2) {
        if (o->act[1] == 1) {
            ActorF2 *held = o->held;
            if (held != NULL) {
                held->unkB36 = 6;
            }
            Net_ReportHit(o);
        } else {
            o->contactFlags |= 1;
        }
    } else if (o->act[0] == 1) {
        if (o->act[1] == 0) {
            o->timer1 = 480 / gFrameStep;
        }
    }
    Knockback_StartRandomPair(&D_249748, &o->unkCF0);
    return 2;
}

/* Picks the side (act[3], 0 ahead or 1 behind) for the turn an enemy is about to make: from its turn so far in step 4,
   from the way to the nearest item in step 7. In action 2, step 1 act[3] is made of two saved half-bytes instead.
   File 2 only. */
void Enemy_ChooseTurnSide(ActorF2 *o) {
    s16 turn;
    f32 item[3];

    if (o->act[0] == 1) {
        if (o->act[1] == 4) {
            turn = o->targetAngle;
            if (turn > -0x4000 && turn <= 0x4000) {
                o->act[3] = 0;
            } else {
                o->act[3] = 1;
            }
        } else if (o->act[1] == 7) {
            if (ItemObj_FindNearestPickup(o->pos, item) != 0) {
                turn = func_00346C50(o->pos, item) - o->rot[1];
                if (turn > -0x4000 && turn <= 0x4000) {
                    o->act[3] = 0;
                } else {
                    o->act[3] = 1;
                }
            }
        }
    } else if (o->act[0] == 2) {
        if (o->act[1] == 1) {
            o->act[3] = ((o->unkD24 & 0xF) << 4) | (o->unkD25 & 0xF);
        }
    }
}

/* Goes on with the zombie's motion, and picks its next sub-step from the state of the switch of its door: 11 when that
   is 1 or 6, 7 when it is 2, 3 or 4. Motion 0x34 goes back to standing when it ends.
   File 2 only. */
void Zombie_ChooseStepByDoorStatus(ActorF2 *o) {
    o->unkC9E = 1;
    if (o->motion == 0x34) {
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f) > 0) {
            Zombie_SetMotionBlend(o, 0, 0);
        }
    } else {
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
    }
    switch (classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(D_0071A054[o->set].v)) {
    case 1:
    case 6:
        o->act[2] = 11;
        break;
    case 2:
    case 3:
    case 4:
        o->act[2] = 7;
        break;
    case 0:
    case 5:
        break;
    }
}

/* Once a second, while a caterpillar has a quarter of its health or less, spawns an effect on the floor below its bone
   0x14.
   File 2 only. */
void Caterpillar_SpawnEffectWhenWeak(ActorF2 *o) {
    f32 pos[3];
    Mat44 m;

    if (o->hp > 0 && o->hp <= o->maxHp / 4) {
        if (--o->unkD76 <= 0) {
            o->unkD76 = 60 / gFrameStep;
            m = *(Mat44 *)ACTOR_BONES(o)[0x14]->world;
            pos[0] = ((f32 *)&m)[12];
            pos[1] = ((f32 *)&m)[13];
            pos[2] = ((f32 *)&m)[14];
            Effect_SpawnAtFloorBelow(pos);
        }
    }
}

/* On the machine that runs the room: an actor hit by a weapon with flag 0x10 (or by no weapon, 0xFA and 0xFB) loses all
   its health at once; weapons 0x41 to 0x44 do not count.
   File 2 only. */
void Actor_DieFromFlaggedWeapon(ActorF2 *o) {
    if (gGame.playerNo == get_first_room_owner(o->room) && (u8)o->hitPending != 0 && o->damage > 0) {
        s32 weapon = o->hitWeapon;
        if ((weapon < 100 && (gWeapons[weapon].flags & 0x10)) || weapon == 0xFA || weapon == 0xFB) {
            if (weapon < 0x41 || weapon > 0x44) {
                o->hp = 0;
            }
        }
    }
}

/* Plays an enemy's sounds as it is touched: sound 0xB when a character touches it, then, two seconds later, one of two
   by chance. Shows it and runs the handler of its step.
   File 2 only. */
void Enemy_UpdateTouchSounds(ActorF2 *o) {
    if (o->contactFlags & 1) {
        if (--o->timer2 <= 0) {
            o->contactFlags &= 0xFE;
            if (random_number(1) & 1) {
                attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0x91, 1);
            } else {
                attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0xD0, 1);
            }
        }
    } else if (Enemy_HasTouchedCharacter(o)) {
        o->contactFlags |= 1;
        o->timer2 = 120 / gFrameStep;
        request_spatial_actor_sound_bank12(o, 0xB, 0);
    }
    o->visible = 1;
    D_0074E938[o->act[1]](o);
}

/* Runs an enemy that goes for a target; with no target it does what func_00701FE0 does instead. When it notices the
   target within 200 units during step 1 it starts action 2, step 4; else the handler of its step runs.
   File 2 only. */
void Enemy_RunWithTarget(ActorF2 *o) {
    if ((D_0024B2C4 = o->target) == NULL) {
        func_00701FE0(o);
        return;
    }
    if (func_00701F00(o) && gate_related_actor_admission_by_room_owner_authority_candidate((Thing *)o, D_0024B2C4, 0x8000, 0xE, 200.0f)) {
        if (o->act[1] == 1) {
            o->act[0] = 2;
            o->act[1] = 4;
            o->act[2] = 0xFF;
            o->act[3] = 0;
            o->contactFlags |= 1;
            tick_actor_animation_tracks_candidate((DrawObjFull *)o, gEnemySpeedsColumn1[((u8 *)&o->unkBB8)[1]].speed);
            return;
        }
        if (Enemy41_PickCloseAttack(o)) {
            return;
        }
    }
    D_0074FF80[o->act[1]](o);
}

/* Returns 1 when the enemy sees its saved point (within 0x6AA4 of straight ahead), 2 when it faces within a quarter
   turn of the heading it is to stand at, else 0.
   File 2 only. */
s32 Enemy_TestViewAndHeadingA(ActorF2 *o) {
    u16 yaw;
    u32 low;
    u32 high;

    if (Thing_IsInView(&o->actor, o->unkD20, 0x6AA4)) {
        return 1;
    }
    low = (u16)(o->standHeading - 0x4000);
    high = (u16)(o->standHeading + 0x4000);
    yaw = o->rot[1];
    if (yaw >= low && yaw <= high) {
        return 2;
    }
    return 0;
}

/* The same test again, for another enemy.
   File 2 only. */
s32 Enemy_TestViewAndHeadingB(ActorF2 *o) {
    u16 yaw;
    u32 low;
    u32 high;

    if (Thing_IsInView(&o->actor, o->unkD20, 0x6AA4)) {
        return 1;
    }
    low = (u16)(o->standHeading - 0x4000);
    high = (u16)(o->standHeading + 0x4000);
    yaw = o->rot[1];
    if (yaw >= low && yaw <= high) {
        return 2;
    }
    return 0;
}

#undef D_0074FF80
extern u8 func_006FF7F0[];
extern u8 func_006FFD50[];
extern u8 func_007000E0[];
void (*D_0074FF80[4])() = { (void (*)())func_006FF7F0, (void (*)())func_006FFD50, (void (*)())func_007000E0, NULL };
