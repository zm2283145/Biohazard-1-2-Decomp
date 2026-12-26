// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > combat > hit_sweeps_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's sweeps of a swing or a shot through the room's targets: along a line, as a ball, and over an angle. Each
   marks what it hits, and the damage it does. */

#include "vu0.h"
#include "hit_sweep_f2.h"

/* Writes down in a target what hit it, but for where.
   File 2 only. */
#define NOTE_ATTACK(h, t)                                                                                 \
    (t)->hitPower = (h)->rec->power;                                                                      \
    (t)->hitWeapon = (h)->rec->weapon;                                                                    \
    (t)->hitFlags = (h)->rec->hitFlags;                                                                   \
    (t)->healFlags = (h)->rec->healFlags;                                                                        \
    Hit_RollReactionFlag((t), h);                                                              \
    (t)->hitForce = (h)->rec->force;                                                                      \
    (t)->hitStrength = strength;                                                                          \
    (t)->hitKind = (h)->rec->kind

/* Gives a target the way between two points as the direction it is hit from.
   File 2 only. */
#define SET_HIT_DIR(t, from, to)                                                                          \
    (t)->hitDir.x = (from)->x - (to)->x;                                                                  \
    (t)->hitDir.y = (from)->y - (to)->y;                                                                  \
    (t)->hitDir.z = (from)->z - (to)->z;                                                                  \
    flvecNormalize(&(t)->hitDir)

/* Keeps the place hit as the nearest yet.
   File 2 only. */
#define KEEP_NEAREST(best)                                                                                \
    best = distance;                                                                                      \
    bestShape = shape;                                                                                    \
    nearest = t;                                                                                          \
    bestPos.x = pos.x;                                                                                    \
    bestPos.y = pos.y;                                                                                    \
    bestPos.z = pos.z

/* Sends an attack along the line from `from` to `to`, `radius` thick. Marks the nearest target it reaches, or all of
   them for one that goes through, with where and how it was hit and the damage. Returns whether it hit one; outPos is
   where the attack ends then.
   Runs when Contact_SweepSegment and Contact_SweepSegmentWithMargin call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Hit_SweepLine(f32 radius, HitSweep *h, Vec3 *from, Vec3 *to, Vec3 *outPos) {
    Vec3 *center;
    HitTarget *t;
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
    best = 0.0f;
    for (i = 0; i < D_0023BE08; i++) {
        t = D_003937A0[i];
        if (Shot_MayHit(h, t) == 0) {
            continue;
        }
        ball = t->shapes;
        center = t->shapePos;
        bestHere = 0.0f;
        hitsHere = 0;
        for (shape = 0; shape < t->shapeCount; shape++, center++, ball++) {
            if ((h->rec->flags & 0x20) && Coll_IsBlockedOnGrid0((f32 *)from, (f32 *)center, 0x2FFFF, 0, &wall) == 1) {
                continue;
            }
            if (radius > 0.0f) {
                found = find_segment_sphere_boundary_point_with_additional_admission_margin_candidate(ball->radius, (f32 *)from, (f32 *)to, (f32 *)center, (f32 *)&pos, radius);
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
            nearest->hitPending++;
            crit = Hit_AddDamage(nearest, h, &strength);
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
                    Hit_ChangeReaction3To9(nearest);
                }
            }
        }
    }
    if (hits != 0 && !(h->rec->hitsAll & 1)) {
        nearest->hitPending++;
        crit = Hit_AddDamage(nearest, h, &strength);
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
                Hit_ChangeReaction3To9(nearest);
            }
        }
    }
    if (hits != 0) {
        if (radius > 0.0f && !(h->rec->flags & 1) && nearest != NULL) {
            if ((nearest->type == 0 && (nearest->status & 8)) ||
                (nearest->type == 2 && (nearest->enemyFlags & 0x1000))) {
                return hits;
            }
            if ((D_0048C026[0] & 1) && get_session_mode_byte() == 1) {
                if (h->rec->weapon == 0xB || h->rec->weapon == 0xF) {
                    return hits;
                }
            }
            PointToPoint((f32 *)&pos, (f32 *)to, (f32 *)from);
            if (pos.x == 0.0f && pos.y == 0.0f && pos.z == 0.0f) {
                pos.x = 1.0f;
            } else {
                flvecNormalize(&pos);
            }
            func_00544990((f32 *)outPos, (f32 *)&pos);
        }
    }
    return hits;
}

/* Hits the targets within `radius` of the line from `from` to `to`: the nearest, or all of them for an attack that
   goes through. Returns whether it hit one.
   Runs when query_cached_owner_point_sweep_with_radius_against_actors_and_scene_candidate calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Hit_SweepBall(f32 radius, HitSweep *h, Vec3 *from, Vec3 *to) {
    Vec3 *center;
    HitTarget *t;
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

    hits = 0;
    best = 0.0f;
    for (i = 0; i < D_0023BE08; i++) {
        t = D_003937A0[i];
        if (Shot_MayHit(h, t) == 0) {
            continue;
        }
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
                    found = Math_PointTowardIfInReach((f32 *)center, (f32 *)to, (f32 *)&pos, ball->radius, radius);
                } else {
                    found =
                        find_segment_sphere_boundary_point_with_additional_admission_margin_candidate(ball->radius, (f32 *)from, (f32 *)to, (f32 *)center, (f32 *)&pos, radius);
                }
                if (found != 0) {
                    distance = flAbs(flvecCalcDistance(from, &pos));
                    if (h->rec->hitsAll & 1) {
                        done = 1;
                        t->hitPending++;
                        crit = Hit_AddDamage(t, h, &strength);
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
                                Hit_ChangeReaction3To9(t);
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
            nearest->hitPending++;
            crit = Hit_AddDamage(nearest, h, &strength);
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
                    Hit_ChangeReaction3To9(nearest);
                }
            }
        }
    }
    return hits;
}

/* Hits the targets inside an angle that opens from `from` along `aim`: the nearest, or all of them for an attack
   that goes through. Returns whether it hit one.
   Runs when Contact_SweepCone calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Hit_SweepAngle(f32 openA, f32 openB, HitSweep *h, Vec3 *from, s32 aim) {
    Vec3 *center;
    HitTarget *t;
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

    hits = 0;
    nearest = NULL;
    best = 0.0f;
    for (i = 0; i < D_0023BE08; i++) {
        t = D_003937A0[i];
        if (Shot_MayHit(h, t) == 0) {
            continue;
        }
        ball = t->shapes;
        done = 0;
        center = t->shapePos;
        for (shape = 0; shape < t->shapeCount; shape++, center++, ball++) {
            if (done == 0) {
                if ((h->rec->flags & 0x20) &&
                    Coll_IsBlockedOnGrid0((f32 *)from, (f32 *)center, 0x2FFFF, 0, &wall) == 1) {
                    continue;
                }
                if (resolve_directed_angular_volume_contact_point_candidate(ball->radius, (f32 *)center, (f32 *)from,
                                                                            aim, openB, openA, (f32 *)&pos) == 1) {
                    distance = flAbs(flvecCalcDistance(from, &pos));
                    if (h->rec->hitsAll & 1) {
                        done = 1;
                        t->hitPending++;
                        crit = Hit_AddDamage(t, h, &strength);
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
                                Hit_ChangeReaction3To9(t);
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
            nearest->hitPending++;
            crit = Hit_AddDamage(nearest, h, &strength);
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
                    Hit_ChangeReaction3To9(nearest);
                }
            }
        }
    }
    return hits;
}

/* Adds an attack's damage to what target t takes this frame, by what the two are to each other, and puts how strong the
   hit is in strength. The sum stays within what an s16 holds. Returns the bonus rolled for the weapon.
   Runs when Hit_SweepAngle, Hit_SweepBall and Hit_SweepLine call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
f32 Hit_AddDamage(HitTarget *t, HitSweep *h, u8 *strength) {
    f32 bonus = 1.0f;
    HitTarget *attacker = h->owner;

    if (attacker->type == 9) {
        attacker = attacker->holder;
    }
    switch ((u8)Coll_GetPairKind(attacker, t)) {
    case 0:
        bonus = Weapon_RollBonus(attacker, h);
        t->damage += Attack_CalcEnemyDamage((Thing *)t, (DrawObjFull *)attacker, (u8 *)h->rec, strength,
                                              bonus);
        break;
    case 1:
    case 3:
        t->damage += (s16)Hit_RollDamage(t, attacker, h->rec, strength);
        break;
    case 2:
        bonus = Weapon_RollBonus(attacker, h);
        t->damage += Attack_CalcPlainDamage((Thing *)t, (DrawObjFull *)attacker, (u8 *)h->rec, strength,
                                              bonus);
        break;
    default:
        t->damage += h->rec->damage;
        t->staggerDamage += h->rec->stagger;
        *strength = h->rec->strength;
        break;
    }
    t->damage = (f32)t->damage < -32767.0f ? -32767.0f : (f32)t->damage > 32767.0f ? 32767.0f : (f32)t->damage;
    return bonus;
}
