/* BOTH GAMES | game > enemies > crow > actions.c */
/* Perching, landing, recoil, and delayed release actions for the File 1 crow (type 5). */

#include "crow_actions.h"
#include "ver.h"

/* match: testing the event flag through an inline helper keeps the word load and bit mask in the original order.
   File 1 only. */
static inline u32 CrowFlagBit(u32 word, u32 mask) {
    return word & mask;
}

#ifdef NON_MATCHING   /* 128 of 181 words differ: the original sets the two offset pointers in a block after the
                         loop (the compiler's own hoisting), so the blocks are laid out in another order */
/* The members of the feathers' effect that this sets. */
typedef struct {
    u8 pad0[4];
    u8 mode;            /* 0x04 */
    u8 count;           /* 0x05 */
    u8 pad6[0xB - 6];
    u8 unkB;            /* 0x0B */
    u8 padC[0xC0 - 0xC];
    f32 vel[3];         /* 0xC0 */
    f32 acc[3];         /* 0xCC */
} FeatherFx;
extern f32 D_00239E68;
extern f32 D_00239E6C;
void Effect_UpdateFallingSpinner(void *p);
void *Effect_Spawn(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);

/* A random offset from -half to about 102 - half, in tenths. */
static inline void RandomTenths(f32 *p, f32 half) {
    *p = (f32)(random_number(1) & 0xFFFF & 0x3FF) / 10.0f - half;
}

#ifdef VERSION_F1
/* Spawns the crow's feathers (effect 0xC6) at random places around its matrix: 2 to 4 on a hit (mode 0, flying out
   along its glide heading and slowing), 0 or 1 (mode 1) or 1 or 2 (mode 2) that only fall.
   File 1 only. */
void spawn_actor_effect_c6_with_random_mode_count_candidate(Thing *t, s32 mode) {
    Vec3 ofs = {0};
    f32 *py;
    f32 *pz;
    CrowWork *cw = (CrowWork *)t;
    FeatherFx *fx;
    s32 n;
    f32 c;
    f32 s;
    f32 sp;

    c = func_003400C0(cw->glideYaw);
    s = func_00340100(cw->glideYaw);
    switch (mode) {
    case 0:
        n = (random_number(1) & 0xFFFF) % 3 + 2;
        break;
    case 1:
        n = random_number(1) & 0xFFFF & 1;
        break;
    case 2:
        n = (random_number(1) & 0xFFFF & 1) + 1;
        break;
    default:
        return;
    }
    py = &ofs.y;
    pz = &ofs.z;
    while (n != 0) {
        ofs.x = (f32)(random_number(1) & 0xFFFF & 0x3FF) / 10.0f - D_00239E68;
        *py = (f32)(random_number(1) & 0xFFFF & 0x3FF) / 10.0f - D_00239E6C;
        *pz = (f32)(random_number(1) & 0xFFFF & 0x3FF) / 10.0f - D_00239E6C;
        fx = (FeatherFx *)Effect_Spawn((Mat44 *)t->mtx, &ofs.x, 0xFFFF, 0xC6, 0, 0x1A193, Effect_UpdateFallingSpinner);
        if (fx != NULL) {
            fx->mode = mode;
            fx->count = n;
            if (mode == 0) {
                sp = 1.0f + (f32)(random_number(1) & 0xFFFF & 3);
                fx->vel[0] = sp * c;
                fx->vel[1] = sp / 2.0f;
                fx->vel[2] = sp * s;
                fx->acc[0] = -fx->vel[0] / 15.0f;
                fx->acc[1] = -fx->vel[1] / 10.0f;
                fx->acc[2] = -fx->vel[2] / 15.0f;
                fx->unkB = 0xF;
            } else {
                fx->vel[2] = 0.0f;
                fx->vel[1] = 0.0f;
                fx->vel[0] = 0.0f;
                fx->acc[2] = 0.0f;
                fx->acc[1] = 0.0f;
                fx->acc[0] = 0.0f;
                fx->unkB = 1;
            }
        }
        n--;
    }
}
#endif
#endif

#ifdef VERSION_F1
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
#endif

#ifdef VERSION_F2
/* File 2 clears the peck mark (enemyFlags 0x2000) whenever the crow gives up. */
#define CROW_PECK_DONE(t) ((t)->enemyFlags &= ~0x2000)
/* File 2's own names for these. */
#define Crow_StartAction Crow_StartActionF2
#define Char_GetBonePos func_00634EE0
void Crow_StartActionF2(Thing *t, s32 act, s32 step);
void func_00634EE0(DrawObjFull *o, u8 idx, f32 *out);
#else
#define CROW_PECK_DONE(t)
#endif

/* Latches onto a player in motionKind 0xB0 near bone 0x15, pecks up to three cycles with feather effects (motions 14
   and 9), releases with grabAnswer 0x63 in motion 15, and flies back to action 1, step 8.
   File 2 marks the peck in enemyFlags (0x2000) while it runs and clears it when the crow gives up, and has no
   empty-target test.
   Both games. */
void Crow_PeckGrabbedPlayer(Thing *t) {
    Thing *target = t->target;
    f32 bonePos[4];
    f32 ofs[4];

#ifdef VERSION_F2
    t->enemyFlags |= 0x2000; /* File 2 marks the peck while it runs, and has no empty-target test */
#else
    if (target == NULL) {
        return;
    }
#endif
    if (target->motionKind != 0xB0 && t->act[2] > 1 && t->act[2] < 4) {
        Crow_StartAction(t, 1, 8);
        CROW_PECK_DONE(t);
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
            CROW_PECK_DONE(t);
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
            CROW_PECK_DONE(t);
        }
        break;
    }
}

/* Where the drop ends (0xD14). */
typedef struct {
    u8 pad0[VER(0xD14, 0xD14)];
    f32 dropY;
} CrowDropView;

#ifdef VERSION_F1
/* Step 7 of the hurt action: plays motion 0x13, and from its frame 16 falls (speed 8 down, gravity D_00239E48) to the
   floor straight below, or 2000 below its ground when nothing is there (timer1 says which). It lands with motions 0x14
   and 0x17 and goes to action 4.
   File 1 only. */
void Crow_DropToFloorAfterHit(Thing *t) {
    CrowWork *cw = (CrowWork *)t;
    CrowDropView *dv = (CrowDropView *)t;
    f32 to[3];
    f32 y;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Crow_SetMotion(t, 0x13, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        if (!(t->motionTracks[0].frame < 16.0f)) {
            t->act[2]++;
            SetVector((Vec3 *)&cw->speedX, 0.0f, D_00239E48, 0.0f);
            SetVector((Vec3 *)t->accel, 0.0f, -8.0f, 0.0f);
            to[1] = -2000.0f;
            to[0] = 0.0f;
            to[2] = 0.0f;
            func_003404F0(to, to, t->pos);
            if (Coll_IsLineBlocked(t->pos, to, 0xFF, 0x81) == 1) {
                dv->dropY = cw->groundY;
                t->timer1 = 1;
            } else {
                dv->dropY = cw->groundY - 2000.0f;
                t->timer1 = 0;
            }
        }
        break;
    case 2:
        func_003404F0(t->pos, t->pos, t->accel);
        func_003404F0(t->accel, t->accel, &cw->speedX);
        if (!(dv->dropY + 17.0f < t->pos[1])) {
            t->act[2]++;
            Crow_SetMotion(t, 0x14, 0.0f);
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        break;
    case 3:
        func_003404F0(t->pos, t->pos, t->accel);
        func_003404F0(t->accel, t->accel, &cw->speedX);
        y = dv->dropY;
        if (y > t->pos[1]) {
            t->pos[1] = y;
        }
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++;
            t->noFloor = 0;
            t->pos[1] = y;
            Crow_SetMotion(t, 0x17, 0.0f);
        }
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            Crow_StartAction(t, 4, 0);
        }
        break;
    }
}
#endif
