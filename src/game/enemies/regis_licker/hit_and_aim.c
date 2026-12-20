/* BOTH GAMES | game > enemies > regis licker > hit_and_aim.c */
/* Regis Licker (type 20): taking hits and aiming its tongue slash by pitch. */

#include "regis_licker.h"

/* Base axis for pulling a victim and offset for aiming the tongue. */
RegisVec3 D_006D64F0 = { { 0.0f, -1.0f, 0.0f } };
RegisVec3 D_006D6500 = { { 0.0f, -50.0f, 50.0f } };

/* match: passes a zero third argument in $a2 to request_spatial_actor_sound_bank12 */
void request_spatial_actor_sound_bank12(Thing *t, s32 se, s32 unused);

/* Applies hit damage to the Regis Licker, frees any grabbed victim, triggers knockback or flinch and marks 500-HP
   thresholds in timer0.
   Both games. */
u8 RegisLicker_TakeHit(Thing *t) {
    Thing *attacker;
    s16 oldHp;
    s8 res;

    attacker = Enemy_FindAttacker(t);
    t->attacker = attacker;
    if (t->grabAnswer == 1) {
        t->grabAnswer = 0;
        attacker->grabAnswer = 6;
    }
    gHitEffects[t->parts2[1]](t, 0x14);
    request_spatial_actor_sound_bank12(t, 6, 0);
    if (t->damage > 0) {
        clear_class_zero_actor_d2c_word_candidate((DrawObjFull *)attacker);
    }
    oldHp = t->hp;
    res = (s8)Enemy_ApplyHitDamage(t, attacker, 1000);
    if (t->hp > 0 && (oldHp / 500) != (t->hp / 500)) {
        t->timer0 = 1;
    }
    if (res == 1) {
        gEnemySets[t->set].dead = 1;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    if (t->act[0] == 2) {
        t->contactFlags |= 1;
        if (t->act[1] == 2) {
            if (t->act[2] < 2) {
                if (t->found != NULL) {
                    ((Thing *)t->found)->grabAnswer = 6;
                }
                Net_ReportHit((DrawObjFull *)t);
                return 0;
            }
            Knockback_StartRandomPair(D_0023A858, (Knock *)t->unkCD8);
            return 2;
        }
        if (t->hp <= 0) {
            t->act[0] = 4;
            t->act[1] = 0;
        } else {
            t->act[0] = 3;
            t->act[1] = t->parts2[0];
        }
    } else if (t->act[0] == 3) {
        if (t->hp <= 0) {
            t->act[0] = 4;
            t->act[1] = 0;
        } else {
            Knockback_StartRandomPair(D_0023A858, (Knock *)t->unkCD8);
            return 2;
        }
    } else if (t->act[0] == 4) {
        return 0;
    } else if (t->hp <= 0) {
        t->act[0] = 4;
        t->act[1] = 0;
    } else {
        t->act[0] = 3;
        t->act[1] = t->parts2[0];
    }
    t->act[2] = 0;
    t->act[3] = 0;
    return 1;
}

/* Aims the Regis Licker's tongue slash by pitch toward the target's bone, blending motions 4 and 250 for mid-angles
   and setting its reach scale at 0xC40.
   Both games. */
void RegisLicker_AimTongueSlash(Thing *t) {
    s16 ang[4];
    RegisVec3 from;
    RegisVec3 to;
    RegisVec3 dir;
    RegisVec3 off = D_006D6500;
    Thing *target = t->target;
    f32 dist;
    s16 i;

    flvecRotY(off.v, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
    func_003404F0(from.v, t->pos, off.v);
    to = *(RegisVec3 *)((RegisBones *)target->model)->aimBone->world[3];
    Geom_PitchAndHeadingTo(ang, to.v, from.v);
    dist = flvecCalcDistance(to.v, from.v);
    PointToPoint(dir.v, to.v, from.v);
    dist += 100.0f;
    if (!(dist <= 400.0f)) {
        t->unkC40 = D_00239E44;
    } else {
        t->unkC40 = dist / 450.0f;
    }
    if (ang[0] < 0x4000 && ang[0] > 0x2000) {
        f32 w = 1.0f - (f32)(0x4000 - ang[0]) / 8192.0f;

#ifdef VERSION_F2
        func_0057CC60(t, 4, 0.0f, 0.0f);
#else
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, 4, 0.0f, 0.0f);
#endif
        for (i = 0; i < (u8)t->unk524; i++) {
            RegisTrack *tr = (RegisTrack *)&t->motionTracks[i];

            ((RegisView *)t)->prevRootMove = *(RegisVec3 *)t->unk4E4;
            tr->flags |= 8;
            tr->blendFrames = 2;
            tr->blendStep = 0.0f;
            tr->blendPos = w;
        }
        initialize_animation_channel(0.0f, (DrawObjFull *)t, 250, 0, 1);
        blend_actor_primary_and_secondary_channel_nodes_candidate((DrawObjFull *)t, 0, t->motionTracks[0].weight,
                                                                  1.0f - t->motionTracks[0].weight);
        t->act[2] = 2;
    } else {
        if (ang[0] <= 0x2000) {
#ifdef VERSION_F2
            func_0057CC60(t, 3, 0.0f, 0.0f);
#else
            configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, 3, 0.0f, 0.0f);
#endif
        } else {
#ifdef VERSION_F2
            func_0057CC60(t, 4, 0.0f, 0.0f);
#else
            configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, 4, 0.0f, 0.0f);
#endif
        }
        t->unkC40 = 1.0f;
    }
}
