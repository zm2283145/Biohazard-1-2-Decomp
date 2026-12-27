// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 1 ONLY | game > combat > hit_sweeps_f1.c */
/* GAME.BIN: what a swing or a shot hits on its way: the room's targets, each made of balls. */

#include "common.h"
#include "vu0.h"
#include "hit_sweeps_f1.h"

/* Keeps a value between two others.
   File 1 only. */
#define CLAMP(v, low, high) ((v) < (low) ? (low) : (v) > (high) ? (high) : (v))

/* Goes on with the next target when this one is the attacker, its holder, or of a type the attack does not hit.
   File 1 only. */
#define SKIP_IF_NOT_HIT_BY(h, t)                                                                          \
    if ((h)->owner == (t) || (h)->owner->holder == (t)) {                                                 \
        continue;                                                                                         \
    }                                                                                                     \
    if ((D_0048C026[0] & 2) && ((h)->targets & 2)) {                                                       \
        if ((t)->type == 0) {                                                                             \
            if ((t)->status & 0x80) {                                                                     \
                if (!(((h)->targets | 5) & 2)) {                                                          \
                    continue;                                                                             \
                }                                                                                         \
            } else if (!(((h)->targets | 5) & 1)) {                                                       \
                continue;                                                                                 \
            }                                                                                             \
        } else if (!(((h)->targets | 1) & D_0023A7CC[(t)->type])) {                                 \
            continue;                                                                                     \
        }                                                                                                 \
    } else {                                                                                              \
        if ((t)->type == 0) {                                                                             \
            if ((t)->status & 0x80) {                                                                     \
                if (!((h)->targets & 2)) {                                                                \
                    continue;                                                                             \
                }                                                                                         \
            } else if (!((h)->targets & 1)) {                                                             \
                continue;                                                                                 \
            }                                                                                             \
        } else if (!((h)->targets & D_0023A7CC[(t)->type])) {                                       \
            continue;                                                                                     \
        }                                                                                                 \
    }

/* Adds the attack's damage to a target, by who attacks whom; `seen` is the target whose damage is then kept in range.
   File 1 only. */
#define ADD_DAMAGE(h, t, seen)                                                                            \
    (t)->hitPending++;                                                                                    \
    attacker = (h)->owner;                                                                                \
    if (attacker->type == 9) {                                                                            \
        attacker = attacker->holder;                                                                      \
    }                                                                                                     \
    switch ((u8)Coll_GetPairKind((HitHead *)attacker, (HitHead *)(t))) {                                  \
    case 0:                                                                                               \
        crit = Char_GetCritFactor((DrawObjFull *)attacker, (u8 *)(h));                                    \
        (t)->damage += (s16)Hit_ComputeDamage((ContactActor *)(t), (ContactActor *)attacker,              \
            (ContactRecord *)(h)->rec, &strength, crit);                                                  \
        break;                                                                                            \
    case 1:                                                                                               \
    case 3:                                                                                               \
        (t)->damage += D_006F7B60[(h)->rec->damage][gGameDifficulty[0] & 3][random_number(1) & 7];      \
        (t)->staggerDamage = (t)->staggerDamage +                                                         \
                      D_006F9120[(h)->rec->damage][gGameDifficulty[0] & 3][random_number(1) & 7];      \
        strength = (h)->rec->strength;                                                                    \
        break;                                                                                            \
    case 2:                                                                                               \
        crit = Char_GetCritFactor((DrawObjFull *)attacker, (u8 *)(h));                                    \
        (t)->damage += (s16)Hit_ComputeDamageFromFlatTable((ContactActor *)(t), (ContactActor *)attacker, \
            (ContactRecord *)(h)->rec, &strength, crit);                                                  \
        break;                                                                                            \
    default:                                                                                              \
        (t)->damage += (h)->rec->damage;                                                                  \
        (t)->staggerDamage += (h)->rec->stagger;                                                          \
        strength = (h)->rec->strength;                                                                    \
        break;                                                                                            \
    }                                                                                                     \
    (seen)->damage = CLAMP((f32)(seen)->damage, -32768.0f, 32767)

/* Writes down in a target what hit it, but for where.
   File 1 only. */
#define NOTE_ATTACK(h, t)                                                                                 \
    (t)->hitPower = (h)->rec->power;                                                                      \
    (t)->hitWeapon = (h)->rec->weapon;                                                                    \
    (t)->hitFlags = (h)->rec->hitFlags;                                                                   \
    Hit_RollReactionFlag((HitHead *)(t), h);                                                              \
    (t)->hitForce = (h)->rec->force;                                                                      \
    (t)->hitStrength = strength;                                                                          \
    (t)->hitKind = (h)->rec->kind

/* Gives a target the way between two points as the direction it is hit from.
   File 1 only. */
#define SET_HIT_DIR(t, from, to)                                                                          \
    (t)->hitDir.x = (from)->x - (to)->x;                                                                  \
    (t)->hitDir.y = (from)->y - (to)->y;                                                                  \
    (t)->hitDir.z = (from)->z - (to)->z;                                                                  \
    flvecNormalize(&(t)->hitDir)

/* Keeps the place hit as the nearest yet.
   File 1 only. */
#define KEEP_NEAREST(best)                                                                                \
    best = distance;                                                                                      \
    bestShape = shape;                                                                                    \
    nearest = t;                                                                                          \
    bestPos.x = pos.x;                                                                                    \
    bestPos.y = pos.y;                                                                                    \
    bestPos.z = pos.z

/* Moves a ball from one point to another past the targets, and hits those it touches: each once when the attack hits
   all, else only the nearest. Returns how many balls of targets it touched.
   @bug: the damage of the nearest target is added, but the last target's is the one kept in range.
   File 1 only. */
s32 Hit_SweepBall(f32 radius, HitSweep *h, Vec3 *from, Vec3 *to) {
#if defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
    /* match: the disc's code needs this order of the locals */
    Vec3 *center;
    HitTarget *t;
    HitTarget *nearest;
    TargetBall *ball;
    HitTarget *attacker;
    Vec3 pos;
    u32 i;
    u8 strength;
    f32 distance;
    f32 best;
    s32 bestShape;
    s32 hits;
    Vec3 bestPos;
    s32 done;
    s32 found;
    s32 still;
    u32 shape;
    f32 crit;
#else
    Vec3 *center;
    HitTarget *t;
    HitTarget *attacker;
    TargetBall *ball;
    HitTarget *nearest;
    Vec3 pos;
    u32 i;
    u8 strength;
    f32 distance;
    f32 best;
    s32 bestShape;
    s32 hits;
    Vec3 bestPos;
    s32 done;
    s32 found;
    s32 still;
    u32 shape;
    f32 crit;
#endif

    hits = 0;
    crit = 1.0f;
    best = 0.0f;
    for (i = 0; i < D_0023BE08; i++) {
        t = D_003937A0[i];
        SKIP_IF_NOT_HIT_BY(h, t);
        ball = t->shapes;
        center = t->shapePos;
        if (from->x == to->x && from->y == to->y && from->z == to->z) {
            still = 1;
        } else {
            still = 0;
        }
        done = 0;
        for (shape = 0; shape < t->shapeCount; shape++, center++, ball++) {
            if (done == 0) {
                if (still != 0) {
                    found = step_toward_point((f32 *)center, (f32 *)to, (f32 *)&pos, ball->radius, radius);
                } else {
                    found = find_segment_sphere_boundary_point_with_additional_admission_margin_candidate(
                        ball->radius, (f32 *)from, (f32 *)to, (f32 *)center, (f32 *)&pos, radius);
                }
                if (found != 0) {
                    distance = flAbs(flvecCalcDistance(from, &pos));
                    if (h->rec->hitsAll & 1) {
                        done = 1;
                        ADD_DAMAGE(h, t, t);
                        if (t->hitPower < h->rec->power) {
                            NOTE_ATTACK(h, t);
                            t->pushYaw = h->rec->pushYaw;
                            t->unk14D = h->rec->unk8;
                            SET_HIT_DIR(t, from, center);
                            t->hitBy = h->owner;
                            t->unk144 = h->unk2C;
                            Hit_RecordActorPair(t, h);
                            t->hitPos = pos;
                            t->hitShape = shape;
                            if (crit > 1.0f) {
                                Hit_ChangeReaction3To9((HitHead *)t);
                            }
                        }
                    } else {
                        if (hits == 0) {
                            KEEP_NEAREST(best);
                        } else if (distance < best) {
                            KEEP_NEAREST(best);
                        }
                    }
                    hits++;
                }
            }
        }
    }
    if (hits != 0) {
        if (!(h->rec->hitsAll & 1)) {
            ADD_DAMAGE(h, nearest, t);
            if (nearest->hitPower < h->rec->power) {
                NOTE_ATTACK(h, nearest);
                nearest->pushYaw = h->rec->pushYaw;
                nearest->unk14D = h->rec->unk8;
                nearest->hitBy = h->owner;
                nearest->unk144 = h->unk2C;
                Hit_RecordActorPair(nearest, h);
                nearest->hitPos = bestPos;
                SET_HIT_DIR(nearest, from, center);
                nearest->hitShape = bestShape;
                if (crit > 1.0f) {
                    Hit_ChangeReaction3To9((HitHead *)nearest);
                }
            }
        }
    }
    return hits;
}

/* Hits the targets in a part of a ball: within a distance and two opening angles of a direction. As Hit_SweepBall else.
   @bug: as in Hit_SweepBall, the last target's damage is kept in range instead of the nearest's.
   File 1 only. */
s32 Hit_SweepAngle(f32 openA, f32 openB, HitSweep *h, Vec3 *from, s32 aim) {
#if defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
    /* match: the disc's code needs this order of the locals */
    Vec3 *center;
    HitTarget *t;
    HitTarget *nearest;
    TargetBall *ball;
    HitTarget *attacker;
    s32 wall;
    Vec3 pos;
    u32 i;
    u8 strength;
    f32 distance;
    f32 best;
    s32 bestShape;
    s32 hits;
    Vec3 bestPos;
    s32 done;
    u32 shape;
    f32 crit;
#else
    Vec3 *center;
    HitTarget *t;
    HitTarget *attacker;
    TargetBall *ball;
    HitTarget *nearest;
    s32 wall;
    Vec3 pos;
    u32 i;
    u8 strength;
    f32 distance;
    f32 best;
    s32 bestShape;
    s32 hits;
    Vec3 bestPos;
    s32 done;
    u32 shape;
    f32 crit;
#endif

    hits = 0;
    nearest = NULL;
    crit = 1.0f;
    best = 0.0f;
    for (i = 0; i < D_0023BE08; i++) {
        t = D_003937A0[i];
        SKIP_IF_NOT_HIT_BY(h, t);
        ball = t->shapes;
        done = 0;
        center = t->shapePos;
        for (shape = 0; shape < t->shapeCount; shape++, center++, ball++) {
            if (done == 0) {
                if ((h->rec->flags & 0x20) && Coll_IsBlockedOnGrid0((f32 *)from, (f32 *)center, 0x2FFFF, 0,
                                                                      &wall) == 1) {
                    continue;
                }
                if (resolve_directed_angular_volume_contact_point_candidate(ball->radius, (f32 *)center,
                        (f32 *)from, aim, openB, openA, (f32 *)&pos) == 1) {
                    distance = flAbs(flvecCalcDistance(from, &pos));
                    if (h->rec->hitsAll & 1) {
                        done = 1;
                        ADD_DAMAGE(h, t, t);
                        if (t->hitPower < h->rec->power) {
                            NOTE_ATTACK(h, t);
                            t->pushYaw = h->rec->pushYaw;
                            t->unk14D = h->rec->unk8;
                            SET_HIT_DIR(t, from, center);
                            t->hitBy = h->owner;
                            t->unk144 = h->unk2C;
                            Hit_RecordActorPair(t, h);
                            t->hitPos = pos;
                            t->hitShape = shape;
                            if (crit > 1.0f) {
                                Hit_ChangeReaction3To9((HitHead *)t);
                            }
                        }
                    } else {
                        if (hits == 0) {
                            KEEP_NEAREST(best);
                        } else if (distance < best) {
                            KEEP_NEAREST(best);
                        }
                    }
                    hits++;
                }
            }
        }
    }
    if (hits != 0) {
        if (!(h->rec->hitsAll & 1)) {
            ADD_DAMAGE(h, nearest, t);
            if (nearest->hitPower < h->rec->power) {
                NOTE_ATTACK(h, nearest);
                nearest->pushYaw = h->rec->pushYaw;
                nearest->unk14D = h->rec->unk8;
                nearest->hitBy = h->owner;
                nearest->unk144 = h->unk2C;
                Hit_RecordActorPair(nearest, h);
                nearest->hitPos = bestPos;
                SET_HIT_DIR(nearest, from, center);
                nearest->hitShape = bestShape;
                if (crit > 1.0f) {
                    Hit_ChangeReaction3To9((HitHead *)nearest);
                }
            }
        }
    }
    return hits;
}

/* Follows a line, or a ball along it when the radius is above 0, and hits what it meets first: in each target when the
   attack hits all, else in the nearest. Gives the place hit in outPos, and a ball leaves a mark behind the target
   there, but not when the target is let off by its status. Returns how many balls of targets it met.
   @bug: as in Hit_SweepBall, the last target's damage is kept in range instead of the nearest's; and `nearest` is not
   set before the first hit.
   File 1 only. */
s32 Hit_SweepLine(f32 radius, HitSweep *h, Vec3 *from, Vec3 *to, Vec3 *outPos) {
    Vec3 *center;
    HitTarget *t;
    HitTarget *attacker;
    TargetBall *ball;
    HitTarget *nearest;
    s32 wall;
    Vec3 pos;
    s32 hitsHere;
    u8 strength;
    f32 distance;
    f32 best;
    f32 bestHere;
    s32 bestShape;
    s32 hits;
    u32 i;
    Vec3 bestPos;
    s32 found;
    u32 shape;
    f32 crit;

    hits = 0;
    crit = 1.0f;
    best = 0.0f;
    for (i = 0; i < D_0023BE08; i++) {
        t = D_003937A0[i];
        SKIP_IF_NOT_HIT_BY(h, t);
        ball = t->shapes;
        center = t->shapePos;
        bestHere = 0.0f;
        hitsHere = 0;
        for (shape = 0; shape < t->shapeCount; shape++, center++, ball++) {
            if ((h->rec->flags & 0x20) && Coll_IsBlockedOnGrid0((f32 *)from, (f32 *)center, 0x2FFFF, 0,
                                                                      &wall) == 1) {
                continue;
            }
            if (radius > 0.0f) {
                found = find_segment_sphere_boundary_point_with_additional_admission_margin_candidate(
                    ball->radius, (f32 *)from, (f32 *)to, (f32 *)center, (f32 *)&pos, radius);
            } else {
                found = Hit_TestSegmentSphere(ball->radius, (f32 *)from, (f32 *)to, (f32 *)center, (f32 *)&pos);
            }
            if (found != 0) {
                distance = flAbs(flvecCalcDistance(from, &pos));
                if (h->rec->hitsAll & 1) {
                    if (hitsHere == 0) {
                        KEEP_NEAREST(bestHere);
                    } else if (distance < bestHere) {
                        KEEP_NEAREST(bestHere);
                    }
                    hitsHere++;
                } else {
                    if (hits == 0) {
                        KEEP_NEAREST(best);
                    } else if (distance < best) {
                        KEEP_NEAREST(best);
                    }
                }
                hits++;
            }
        }
        if (hitsHere != 0 && (h->rec->hitsAll & 1)) {
            ADD_DAMAGE(h, nearest, nearest);
            if (nearest->hitPower < h->rec->power) {
                NOTE_ATTACK(h, nearest);
                nearest->pushYaw = h->rec->pushYaw;
                nearest->unk14D = h->rec->unk8;
                Hit_RecordActorPair(nearest, h);
                nearest->hitPos = bestPos;
                *outPos = bestPos;
                SET_HIT_DIR(nearest, to, from);
                nearest->hitShape = bestShape;
                if (crit > 1.0f) {
                    Hit_ChangeReaction3To9((HitHead *)nearest);
                }
            }
        }
    }
    if (hits != 0 && !(h->rec->hitsAll & 1)) {
        ADD_DAMAGE(h, nearest, t);
        if (nearest->hitPower < h->rec->power) {
            NOTE_ATTACK(h, nearest);
            nearest->pushYaw = h->rec->pushYaw;
            nearest->unk14D = h->rec->unk8;
            nearest->hitBy = h->owner;
            nearest->unk144 = h->unk2C;
            Hit_RecordActorPair(nearest, h);
            nearest->hitPos = bestPos;
            *outPos = bestPos;
            SET_HIT_DIR(nearest, to, from);
            nearest->hitShape = bestShape;
            if (crit > 1.0f) {
                Hit_ChangeReaction3To9((HitHead *)nearest);
            }
        }
    }
    if (hits != 0) {
        if (radius > 0.0f && !(h->rec->flags & 1) && nearest != NULL) {
            if ((nearest->type == 0 && (nearest->status & 8)) ||
                (nearest->type == 2 && (nearest->enemyFlags & 0x1000))) {
                return hits;
            }
            PointToPoint((f32 *)&pos, (f32 *)to, (f32 *)from);
            if (pos.x == 0.0f && pos.y == 0.0f && pos.z == 0.0f) {
                pos.x = 1.0f;
            } else {
                flvecNormalize(&pos);
            }
            create_traced_surface_mark_with_forward_and_downward_fallback_candidate((f32 *)outPos, (f32 *)&pos);
        }
    }
    return hits;
}
