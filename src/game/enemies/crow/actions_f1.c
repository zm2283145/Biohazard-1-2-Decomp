/* FILE 1 ONLY | game > enemies > crow > actions_f1.c */
/* Perching, landing, recoil, and delayed release actions for the File 1 crow (type 5). */

#include "crow_actions.h"

/* match: testing the event flag through an inline helper keeps the word load and bit mask in the original order.
   File 1 only. */
static inline u32 CrowFlagBit(u32 word, u32 mask) {
    return word & mask;
}

/* Keeps the crow hidden until its enemy set is released and its start delay runs out, then sets its event flag, starts
   motion 7 from frame 20, picks a route node, and enters action 1, step 8.
   File 1 only. */
void Crow_WaitReleaseTakeOff(Thing *t) {
    u8 flag;

    t->moveFlags = 5;
    t->noFloor = 1;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        Crow_SetMotion(t, 0, 0.0f);
        break;
    case 1:
        t->unkC82 = 1;
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++;
            t->timer1 = (s16)gEnemySets[t->set].startDelay * 60 / gFrameStep;
            t->visible = 1;
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 0.0f);
        break;
    case 2:
        t->unkC82 = 1;
        if (--t->timer1 <= 0) {
            t->act[2]++;
            t->visible = 1;
            t->timer1 = 10;
            flag = t->params[5];
            if (!CrowFlagBit(gEventFlags[flag >> 5], 1 << (flag & 0x1F))) {
                EvFlag_PutAsOurs(flag, 1);
            }
            Crow_SetMotion(t, 7, 20.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
            t->unkC2B = 0;
            Nav_GetNodePos(t->goalPos, (u8)flGetHierarchySI(t->pos, -1));
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x1E);
        }
        break;
    case 3:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        if (--t->timer1 <= 0) {
            Crow_StartAction(t, 1, 8);
        }
        break;
    }
}

/* Applies incoming hit damage, spawns feathers, and routes the crow to hurt, knockdown, or death.
   File 1 only. */
// src: BEHAVIOUR (damage intake and reaction routing)
s32 Crow_TakeHit(Thing *t) {
    CrowWork *cw = (CrowWork *)t;
    Thing *src;
    s32 resp;
    u8 killed;

    src = Enemy_FindAttacker(t);
    t->partner = src;
    if (t->grabAnswer == 1) {
        t->grabAnswer = 0;
        if (src != NULL && (src->type == 0 || src->type == 1)) {
            src->grabAnswer = 6;
        }
    }
    *(s32 *)&cw->glideYaw = flip_cached_target_bearing_half_turn_and_return_signed16_candidate(t, src);
    gHitEffects[t->hitKind](t, 5);
    if (t->damage > 0) {
        clear_class_zero_actor_d2c_word_candidate((DrawObjFull *)src);
    }
    resp = (u8)Enemy_ApplyHitDamage(t, src, 100);
    if (resp == 2) {
        resp = 0;
    }
    killed = resp;
    if (killed == 1) {
        request_spatial_actor_sound_bank12((DrawObjFull *)t, 7, 0);
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->shadowDef = D_0023AC68[0];
    t->rot[2] = 0;
    t->rot[0] = 0;
    spawn_actor_effect_c6_with_random_mode_count_candidate(t, 0);
    if (t->act[0] == 2) {
        if (t->found != NULL) {
            ((Thing *)t->found)->grabAnswer = 6;
        }
        Net_ReportHit((DrawObjFull *)t);
        t->contactFlags |= 1;
        if (resp != 0) {
            func_005B45C0(t);
        } else {
            Crow_StartHurt(t, t->hitStrength);
        }
    } else if (t->act[0] == 3) {
        if (resp != 0) {
            if (t->act[1] == 6 || t->act[1] == 7) {
                Knockback_StartRandomPair(D_0023A928, (Knock *)t->unkCD8);
            } else {
                func_005B45C0(t);
            }
        } else {
            Knockback_StartRandomPair(D_0023A928, (Knock *)t->unkCD8);
        }
    } else if (t->act[0] == 4) {
        Knockback_StartRandomPair(D_0023A928, (Knock *)t->unkCD8);
    } else if (resp != 0) {
        func_005B45C0(t);
    } else {
        Crow_StartHurt(t, t->hitStrength);
    }
    if (killed == 1) {
        refresh_actor_control_and_store_explicit_substate_candidate(t, gEnemySets[t->set].staysDead == 1);
        gEnemySets[t->set].dead = 1;
    }
    return 1;
}

/* Latches onto a player in motionKind 0xB0 near bone 0x15, pecks up to three cycles with feather effects (motions 14
   and 9), releases with grabAnswer 0x63 in motion 15, and flies back to action 1, step 8.
   File 1 only. */
void Crow_PeckGrabbedPlayer(Thing *t) {
    Thing *target = t->target;
    f32 bonePos[4];
    f32 ofs[4];

    if (target == NULL) {
        return;
    }
    if (target->motionKind != 0xB0 && t->act[2] > 1 && t->act[2] < 4) {
        Crow_StartAction(t, 1, 8);
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->timer2 = 60 / gFrameStep;
        break;
    case 1:
        if (target->motionKind == 0xB0) {
            t->act[2]++;
            t->timer0 = 3;
            Char_GetBonePos((DrawObjFull *)target, 0x15, bonePos);
            ofs[0] = 32.0f * func_003400C0(t->rot[1]);
            ofs[2] = 32.0f * func_00340100(t->rot[1]);
            ofs[1] = -12.0f;
            Vec3_Sub(t->pos, bonePos, ofs);
            t->rot[0] = 0;
            t->timer1 = 2;
            Crow_SetMotion(t, 14, 0.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
            spawn_actor_effect_c6_with_random_mode_count_candidate(t, 1);
        } else if (--t->timer2 <= 0) {
            Crow_StartAction(t, 1, 8);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) == 1 && --t->timer1 <= 0) {
            t->timer0--;
            if (t->timer0 <= 0 || (t->timer0 < 2 && t->grabAnswer == 4)) {
                t->act[2] += 2;
                target->grabAnswer = 0x63;
                Crow_SetMotion(t, 15, 0.0f);
                activate_actor_animation_track_banks((DrawObjFull *)t);
            } else {
                t->act[2]++;
                Crow_SetMotion(t, 9, 0.0f);
                activate_actor_animation_track_banks((DrawObjFull *)t);
                spawn_actor_effect_c6_with_random_mode_count_candidate(t, 1);
            }
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) == 1) {
            t->act[2] = 2;
            t->timer1 = 2;
            Crow_SetMotion(t, 14, 0.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) == 1) {
            Crow_SetMotion(t, 7, 20.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
            Crow_StartAction(t, 1, 8);
        }
        break;
    }
}
