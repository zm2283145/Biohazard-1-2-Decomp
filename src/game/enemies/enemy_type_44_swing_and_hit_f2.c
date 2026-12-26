// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_type_44_swing_and_hit_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's enemy type 44: the arms at its sides, and what a hit does to it. */

#include "common.h"
#include "enemy_type_44_swing_and_hit_f2.h"

/* Runs the motions of its two arms, and swings one at the nearest player within 300 units at that side, then not again
   for 240 frames.
   Runs when Enemy44_Update calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy44_SwingSideArms(ActorF2 *o) {
    Enemy44Work *w = (Enemy44Work *)o;
    s32 side;
    s16 turn;
    s32 i;
    s32 best;
    DrawObjFull *p;
    s32 m;
    f32 far;
    f32 d;

    if (o->layerBusy[0] == 0) {
        if ((s8)advance_actor_animation_track_and_extract_motion_candidate((DrawObjFull *)o, 4, 1.0f) > 0) {
            switch (o->unkBC6) {
            case 0x27:
                m = 0x25;
                break;
            case 0x25:
                m = 0x26;
                break;
            case 0x26:
                m = 0x25;
                break;
            case 0x29:
                m = 0x25;
                break;
            default:
                return;
            }
            Enemy44_StartTrackMotion((DrawObjFull *)o, m, 4, 0.0f);
        }
    } else {
        o->layerBusy[0] = 0;
    }
    if (o->layerBusy[1] == 0) {
        if ((s8)advance_actor_animation_track_and_extract_motion_candidate((DrawObjFull *)o, 5, 1.0f) > 0) {
            switch (o->unkBC7) {
            case 0x27:
                m = 0x26;
                break;
            case 0x25:
                m = 0x26;
                break;
            case 0x26:
                m = 0x25;
                break;
            case 0x29:
                m = 0x26;
                break;
            default:
                return;
            }
            Enemy44_StartTrackMotion((DrawObjFull *)o, m, 5, 0.0f);
        }
    } else {
        o->layerBusy[1] = 0;
    }
    if (o->hp <= 0) {
        return;
    }
    if (gGame.playerNo == get_first_room_owner(o->room)) {
        if (w->swingWait >= 0) {
            w->swingWait--;
        }
        if (w->swingWait < 0 && o->act[0] == 1 && o->act[1] <= 3) {
            far = 300.0f;
            best = -1;
            p = gPlayers;
            for (i = 0; i < D_0024AFCC; i++, p++) {
                if (p->active != 0 && p->visible != 0 && !(((ActorF2 *)p)->unkBB8 & 0x8DC8) &&
                    !Char_IsOutOfGame(p, 0)) {
                    turn = Enemy44_GetTurnTo(o, p);
                    if (turn <= -0x4000 || turn >= 0x4000) {
                        d = Thing_GetPlayerDistance(o, (s8)i);
                        if (d < far) {
                            far = d;
                            side = turn < 0;
                            best = i;
                        }
                    }
                }
            }
            if (best >= 0) {
                D_0071A069[o->set].v = side + 1;
                conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x34);
            }
        }
    }
    m = D_0071A069[o->set].v;
    if (m > 0) {
        side = m - 1;
        Enemy44_StartTrackMotion((DrawObjFull *)o, 0x27, side + 4, 0.0f);
        o->contactFlags &= ~1;
        attach_contact_descriptor_from_three_banks_to_owner_packet(o, side + 0xB2, 1);
        D_0071A069[o->set].v = 0;
        w->swingWait = 240 / gFrameStep;
    }
}

/* Takes the hit that waits: one part only makes it glow, another hurts it, and the rest hurts what holds a player.
   Returns 0 when it goes on as it was, 1 for a new action, 2 when it stays in the one it has.
   Runs when Enemy44_Update calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
u8 Enemy44_TakeHit(ActorF2 *o) {
    s8 result = 0;
    ActorF2 *by = Enemy_FindAttacker(o);
    ActorF2 *held;
    f32 n;

    o->unk11C = (s32)by;
    if (o->unkB36 == 1) {
        o->unkB36 = 0;
        by->unkB36 = 6;
    }
    if (o->damage == 0) {
        return 0;
    }
    gHitEffects[o->hitKind](o, 0x2C);
    switch (o->hitMotion) {
    case 3:
        o->unkD30 = Enemy44_HurtFirstPart(o, (s16)o->damage);
        Enemy44_StartGlowChange(o);
        o->timer0 = 120 / gFrameStep;
        Enemy44_StartTrackMotion((DrawObjFull *)o, 0x1F, 2, 0.0f);
        request_spatial_actor_sound_bank12(o, (random_number(1) & 1) + 0x30, 0);
        Knockback_StartRandomPair(&D_24A5F8, &o->unkCF0);
        return 0;
    case 4:
        if (o->hp <= 0) {
            result = 1;
            Enemy44_StartTrackMotion((DrawObjFull *)o, 0x20, 2, 0.0f);
            request_spatial_actor_sound_bank12(o, 0x32, 0);
        } else {
            n = (f32)o->damage * o->unkD30;
            o->damage = n;
            if (n <= 0.0f) {
                return 0;
            }
            if ((s8)Enemy_ApplyHitDamage(o, by, 1000) == 1) {
                result = 1;
            }
            D_00760670[o->set].v = 1;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x39);
            Enemy44_StartTrackMotion((DrawObjFull *)o, 0x20, 2, 0.0f);
            request_spatial_actor_sound_bank12(o, 0x18, 0);
        }
        break;
    default:
        if (Enemy44_HurtSecondPart(o, 0, o->damage) != 0) {
            result = 2;
        }
        request_spatial_actor_sound_bank12(o, (random_number(1) & 1) + 0x30, 0);
        if (result != 2) {
            return 0;
        }
        break;
    }
    if (o->damage > 0) {
        clear_class_zero_actor_d2c_word_candidate(by);
    }
    if (result == 1) {
        gEnemySetsDead[o->set].v = 1;
    } else if (result == 2) {
        gEnemySetsDead[o->set].v = 2;
    }
    o->unkBFC = o->act[0];
    o->unkBFD = o->act[1];
    if (o->act[0] == 2) {
        if (o->act[1] == 2) {
            if (o->act[2] <= 1) {
                held = o->held;
                if (held != NULL) {
                    held->unkB36 = 6;
                }
                Net_ReportHit(o);
                return 0;
            }
            return 2;
        } else if (result == 1) {
            o->act[0] = 4;
            o->act[1] = 2;
        } else if (result == 2) {
            o->act[0] = 4;
            o->act[1] = 0;
        } else {
            return 2;
        }
    } else if (o->act[0] == 4) {
        if (result == 1 && o->act[1] == 0) {
            o->act[0] = 4;
            o->act[1] = 2;
        } else {
            return 2;
        }
    } else {
        if (o->act[1] == 5 || o->motion == 8 || o->motion == 9) {
            return 2;
        }
        if (result == 1) {
            o->act[0] = 4;
            o->act[1] = 2;
        } else if (result == 2) {
            o->act[0] = 4;
            o->act[1] = 0;
        } else {
            return 2;
        }
    }
    o->act[2] = 0;
    o->act[3] = 0;
    return 1;
}
