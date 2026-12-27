// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_hits_grabs_and_waits_f2.c */
#define UPSTREAM_F2_PORT 1
/* Steps of several of File 2's enemies: how they take a hit, choose what to do, grab, and wait for a character. */

#include "common.h"
#include "enums/enemy_type.h"
#include "enums/actor_type.h"
#include "enemy_hits_grabs_and_waits_f2.h"

Vec3 D_006DE790 = {0.0f, 50.0f, 60.0f};

/* Sets how the enemy's set stands, here and for the others.
   File 2 only. */
static inline void EnemySet_SetStepAndTell(ActorF2 *o, u8 n) {
    o->unkC48 = n;
    D_0071A05A[o->set].v = n;
    conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x32);
}

/* An angle in radians as one of 65,536 parts of a turn.
   File 2 only. */
static inline u16 Angle_FromRadians(f32 r) {
    s32 v = 0.5f + 65536.0f * r / D_00239D30;
    return (s16)v;
}

/* Takes a hit: who did it, its effect and the damage; goes to its death or a hurt step, or is only pushed when it is
   hurt already. Returns 1.
   Runs when Crow_UpdateF2 calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Crow_TakeHitF2(ActorF2 *o) {
    ActorF2 *by = Enemy_FindAttacker(o);
    s32 r;

    o->unk11C = (s32)by;
    if (o->unkB36 == 1) {
        o->unkB36 = 0;
        if (by != NULL && (by->type == ACTOR_TYPE_PLAYER || by->type == ACTOR_TYPE_NPC)) {
            by->unkB36 = 6;
        }
    }
    *(s32 *)&o->unkD24 = flip_cached_target_bearing_half_turn_and_return_signed16_candidate(o, by);
    gHitEffects[o->hitKind](o, 5);
    if (o->damage > 0) {
        clear_class_zero_actor_d2c_word_candidate(by);
    }
    r = (u8)Enemy_ApplyHitDamage(o, by, 100);
    if (r == 2) {
        r = 0;
    }
    o->unkBFC = o->act[0];
    o->unkBFD = o->act[1];
    o->shadowDef = D_00249C68[0];
    o->rot[2] = 0;
    o->rot[0] = 0;
    Crow_SpawnFeatherBurst(o, 0);
    if (o->act[0] == 2) {
        if (o->held != NULL) {
            ((ActorF2 *)o->held)->unkB36 = 6;
        }
        Net_ReportHit(o);
        o->contactFlags |= 1;
        if (r != 0) {
            Char_StartAction3ByFlag(o);
        } else {
            Crow_StartHurt(o, o->hitStrength);
        }
    } else if (o->act[0] == 3) {
        if (r != 0) {
            if (o->act[1] == 6 || o->act[1] == 7) {
                Knockback_StartRandomPair(D_249810, &o->unkCF0);
            } else {
                Char_StartAction3ByFlag(o);
            }
        } else {
            Knockback_StartRandomPair(D_249810, &o->unkCF0);
        }
    } else if (o->act[0] == 4) {
        Knockback_StartRandomPair(D_249810, &o->unkCF0);
    } else {
        if (r != 0) {
            Char_StartAction3ByFlag(o);
        } else {
            Crow_StartHurt(o, o->hitStrength);
        }
    }
    if ((u8)r == 1) {
        request_spatial_actor_sound_bank12(o, 7, 0);
        refresh_actor_control_and_store_explicit_substate_candidate(o, D_0071A074[o->set].v == 1);
        gEnemySetsDead[o->set].v = 1;
    }
    return 1;
}

/* Crow_TakeHitF2 of enemy type 49.
   Runs when Enemy49_Update calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Enemy49_TakeHit(ActorF2 *o) {
    ActorF2 *by = Enemy_FindAttacker(o);
    s32 r;

    o->unk11C = (s32)by;
    if (o->unkB36 == 1) {
        o->unkB36 = ACTOR_TYPE_PLAYER;
        if (by != NULL && (by->type == ACTOR_TYPE_PLAYER || by->type == ACTOR_TYPE_NPC)) {
            by->unkB36 = 6;
        }
    }
    *(s32 *)&o->unkD24 = flip_cached_target_bearing_half_turn_and_return_signed16_candidate(o, by);
    gHitEffects[o->hitKind](o, 0x31);
    if (o->damage > 0) {
        clear_class_zero_actor_d2c_word_candidate(by);
    }
    r = (u8)Enemy_ApplyHitDamage(o, by, 100);
    if (r == 2) {
        r = 0;
    }
    o->unkBFC = o->act[0];
    o->unkBFD = o->act[1];
    o->shadowDef = D_0024A3F4[0];
    o->rot[2] = 0;
    o->rot[0] = 0;
    Crow_SpawnFeatherBurst(o, 0);
    if (o->act[0] == 2) {
        if (o->held != NULL) {
            ((ActorF2 *)o->held)->unkB36 = 6;
        }
        Net_ReportHit(o);
        o->contactFlags |= 1;
        if (r != 0) {
            func_006F74C0(o);
        } else {
            Enemy_EnterDamageStep(o, o->hitStrength);
        }
    } else if (o->act[0] == 3) {
        if (r != 0) {
            if (o->act[1] == 6 || o->act[1] == 7) {
                Knockback_StartRandomPair(D_24A400, &o->unkCF0);
            } else {
                func_006F74C0(o);
            }
        } else {
            Knockback_StartRandomPair(D_24A400, &o->unkCF0);
        }
    } else if (o->act[0] == 4) {
        Knockback_StartRandomPair(D_24A400, &o->unkCF0);
    } else {
        if (r != 0) {
            func_006F74C0(o);
        } else {
            Enemy_EnterDamageStep(o, o->hitStrength);
        }
    }
    if ((u8)r == 1) {
        request_spatial_actor_sound_bank12(o, 7, 0);
        refresh_actor_control_and_store_explicit_substate_candidate(o, D_0071A074[o->set].v == 1);
        gEnemySetsDead[o->set].v = 1;
    }
    return 1;
}

/* Leans its body with the floor in one scenario: by the angle to the floor a little ahead of it.
   Runs when Scissortail_Update calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Scissortail_LeanWithFloor(ActorF2 *o) {
    u8 kind;
    Vec3 here;
    Vec3 there;
    Vec3 flat;
    Vec3 at;
    Vec3 ahead = D_006DE790;
    f32 a;
    f32 b;
    f32 r;

    if (gOptionsScenario[0] == 0x1E && D_0071A069[o->set].v != 1 && o->noFloor != 1) {
        if (o->unkBBB != 0) {
            o->rot[0] = 0;
            return;
        }
        flvecRotY(&ahead, D_00239D30 * (f32)(s32)(u16)o->rot[1] / 65536.0f);
        func_003404F0(&at, &ahead, o->pos);
        at.y = Coll_GetFloorHeight(&at, &kind, 0xFF);
        if (kind == 0xFF) {
            return;
        }
        r = flAbs(at.y - o->pos[1]);
        if (!(r <= 2.0f) && r < 99.0f) {
            there = at;
            here.x = o->pos[0];
            here.y = o->floorY;
            here.z = o->pos[2];
        } else {
            o->rot[0] = 0;
            return;
        }
        flat.x = there.x;
        flat.y = here.y;
        flat.z = there.z;
        a = flvecCalcDistance(&here, &flat);
        b = flvecCalcDistance(&here, &there);
        if (b == 0.0f) {
            b = kTinyX;
        }
        r = flArcCos(a / b);
        if (here.y <= there.y) {
            o->rot[0] = -(s16)Angle_FromRadians(r);
        } else {
            o->rot[0] = Angle_FromRadians(r);
        }
    }
}

/* Holds its target: bites it four times and lets go, or stops when the target gets free or is held no more.
   Runs through a table of functions; no code calls it by name.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy35_StepGrab(ActorF2 *o) {
    ActorF2 *who = o->target;
    ActorF2 *t;

    if (who == NULL) {
        return;
    }
    o->enemyFlags |= 0x2000;
    switch (o->act[2]) {
    case 0:
        if (who->motionKind != 0xB0) {
            f2_func_0057A480(o, 1, 0);
            return;
        }
        o->act[2]++;
        func_0057A6E0(o, 0x15F);
        activate_actor_animation_track_banks(o);
        o->unkC57 = 0;
        o->timer1 = 4;
        break;
    case 1:
        if (o->motionTracks == 6.0f) {
            t = create_callback_task(o, Task_HoldPartsAtChest);
            if (t != NULL) {
                o->unkC55 = 0;
                t->kind = ENEMY_GIANT_MOTH;
            }
        }
        if (o->unkB36 == 4 || who->motionKind != 0xB0) {
            o->act[2]++;
            func_0057A6E0(o, 0x160);
            return;
        }
        if ((s8)tick_actor_animation_tracks_candidate((ActorF2 *)o, 1.0f) == 2 && --o->timer1 <= 0) {
            o->act[2]++;
            who->unkB36 = 99;
            func_0057A6E0(o, 0x160);
        }
        break;
    case 2:
        if (o->motionTracks == 6.0f) {
            o->unkC55 = 1;
        }
        if ((s8)tick_actor_animation_tracks_candidate((ActorF2 *)o, 1.0f) > 0) {
            o->act[2]++;
            who->unkB36 = 99;
        }
        break;
    case 3:
        o->act[2]++;
        func_0057A6E0(o, 0x161);
        break;
    case 4:
        if ((s8)tick_actor_animation_tracks_candidate((ActorF2 *)o, 1.0f) > 0) {
            if (o->hp > 0) {
                f2_func_0057A480(o, 1, 0);
            } else {
                f2_func_0057A480(o, 4, 2);
            }
        }
        break;
    }
}

/* Waits out of sight; once its set is let out it comes out four seconds later, at the point nearest to it or at a
   random one.
   Runs as entry 2 of the table that dispatch_step_5D7DE0 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy32_StepWaitHidden(ActorF2 *o) {
    f32 far;
    s32 at;

    o->moveFlags |= 5;
    o->enemyFlags |= 0x301;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->visible = 0;
        o->timer1 = 240 / gFrameStep;
        break;
    case 1:
        if ((gEventFlags[1] & 0x100000) || (gEventFlags[1] & 0x10000000)) {
            o->act[2] = 0xFF;
        } else if (!(gEventFlags[1] & 0x400000) || (gEventFlags[1] & 0x800000)) {
            if (gGamePlayerNo[0] == get_first_room_owner(o->room) && gEnemySetsReleased[o->set].v != 0 &&
                --o->timer1 < 0) {
                if (random_number(1) % 3 == 0) {
                    EnemySet_SetStepAndTell(o, 4);
                    Actor_SetAction(o, 5, 3);
                    o->act[3] = random_number(1) & 3;
                } else if ((at = snap_actor_to_nearest_point(o, &far)) >= 0) {
                    if (far < 500.0f && (random_number(1) & 1)) {
                        EnemySet_SetStepAndTell(o, 5);
                        Actor_SetAction(o, 5, 4);
                        o->act[3] = at;
                    } else {
                        EnemySet_SetStepAndTell(o, 4);
                        Actor_SetAction(o, 5, 3);
                        o->act[3] = at;
                    }
                }
            }
        }
        break;
    }
}

/* Waits until a player or a partner is in view, then goes to action 2; a player with item 13 hears it, more often the
   nearer it is.
   Runs as entries 1 and 3 of the table that run_enemy_action_handler reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy_WaitForCharacterInView(ActorF2 *o) {
    ActorF2 *e;
    DrawObjFull *p;
    f32 d;

    if (Enemy_IsRunByThisMachine(o) != 0) {
        for (gDemoMusicState = 0, p = gPlayers; gDemoMusicState < 4; p++, gDemoMusicState++) {
            if (p->active != 0 &&
                Enemy_CanSeeWithin(o, (ActorF2 *)&gPlayers[gDemoMusicState], 0x3FFC, 0, 200.0f) != 0) {
                o->act[0] = 2;
                o->act[1] = 0;
                o->act[2] = 0xFF;
                o->act[3] = 0;
                o->noHitTimer = 0xFF;
                return;
            }
        }
        for (e = gEnemyList; e != NULL; e = e->next) {
            if ((e->kind == ENEMY_ZOMBIE || e->kind == 0x29) && e->active != 0 && e->hp > 0) {
                if (Enemy_CanSeeWithin(o, (ActorF2 *)e, 0x3FFC, 0, 200.0f) != 0) {
                    o->act[0] = 2;
                    o->act[1] = 0;
                    o->act[2] = 0xFF;
                    o->act[3] = 0;
                    o->noHitTimer = 0xFF;
                    return;
                }
            }
        }
    }
    for (gDemoMusicState = 0, p = gPlayers; gDemoMusicState < 4; p++, gDemoMusicState++) {
        if ((((ActorF2 *)p)->unkCF0 & 0xFF000000) && p->room == gOptionsRoom[0]) {
            d = Thing_MeasurePlayerDistance((Thing *)o, p->kind);
            if (d < 400.0f) {
                if (Char_HoldingItem13(p) != 0) {
                    D_48FE70[4] |= 0x2000;
                    if (--(&o->timer0)[gDemoMusicState] <= 0) {
                        request_actor_sound_or_class1_remap(p, 0);
                        (&o->timer0)[gDemoMusicState] = Distance_ToLevel(d);
                        (&o->timer0)[gDemoMusicState] = (&o->timer0)[gDemoMusicState] / gFrameStep;
                    }
                }
            } else {
                (&o->timer0)[gDemoMusicState] = 1;
            }
        }
    }
}

/* On which side of it a character is, as seen from one of its bones: 0 when that one is out of the game, too far, out
   of the angle or hidden.
   Runs when Caterpillar_ChaseTarget, Caterpillar_ChooseNextF2, Caterpillar_CrawlAfterTarget and 4 more call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Enemy_GetSideInView(ActorF2 *o, ActorF2 *p, s32 angle, s32 bone, f32 range) {
    Mat44 **bones;
    Vec3 eye;
    Mat44 m;
    f32 d;
    s32 which;
    s32 side;

    if (angle == 0) {
        return 0;
    }
    if (p->type == ACTOR_TYPE_PLAYER) {
        if (p->unkBB8 & 0x8DC8) {
            return 0;
        }
        if (Char_IsOutOfGame(p, 0) != 0) {
            return 0;
        }
        if (p->unkBB8 & 8) {
            return 0;
        }
        if (test_actor_category_two_substate_forty_one_candidate(p) != 0) {
            return 0;
        }
        if ((p->unkCF0 & 0xFF000000) == 0) {
            return 0;
        }
    }
    /* match: the place is copied member by member, so that it stays out of a register */
    bones = ((BonesOfModel *)o->model)->bones;
    m = *bones[(u8)bone];
    eye.x = m.m[3][0];
    eye.y = m.m[3][1];
    eye.z = m.m[3][2];
    switch (p->type) {
    case ACTOR_TYPE_PLAYER:
        d = Thing_MeasurePlayerDistance((Thing *)o, p->kind);
        break;
    case ACTOR_TYPE_NPC:
        d = Thing_MeasureNpcDistance((Thing *)o, p->kind);
        break;
    default:
        d = o->targetDist;
        break;
    }
    if (range >= d) {
        side = Enemy_GetViewSide(o, &eye, o->unkC60, angle) & 0xFFFF;
        if (side & 0x8000) {
            if (300.0f >= d && (p->unkBB8 & 0x800)) {
                return side;
            }
            switch (p->type) {
            case ACTOR_TYPE_PLAYER:
                return Enemy_IsHiddenFromPlayer(o, (s8)p->kind) == 0 ? side : 0;
            default:
                if (Coll_IsBlockedOnGrid0(o->pos, p->pos, 0x4FFFF, 0, &which) == 1) {
                    side = 0;
                }
                return side;
            }
        }
    }
    return 0;
}
