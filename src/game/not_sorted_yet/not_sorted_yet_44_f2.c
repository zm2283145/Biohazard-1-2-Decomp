/* FILE 2 ONLY | game > not sorted yet > not_sorted_yet_44_f2.c */
/* File 2 behaviour drafts: readable C that does what the original does but is not byte-identical. Build with
   -DNON_MATCHING to compile them; the matching build ignores them. */
#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "actorm.h"
#include "item.h"
#include "effect.h"
#include "game.h"
#include "sce.h"
#include "itemm.h"
#include "message.h"
#include "thing.h"
#include "motionm.h"
#include "vu0.h"
#ifdef NON_MATCHING

/* The hit packet a swing or shot builds: its attack record (power, kind, flags) and its two ids. */
typedef struct HitRecord {
    u8 pad00[0x4];
    u8 unk4; /* 0x04 */
    u8 pad05;
    u8 power; /* 0x06 */
    u8 unk7; /* 0x07 */
    u8 unk8; /* 0x08 */
    u8 pad09[0xD - 0x9];
    u8 flagsD; /* 0x0D: bit 0 = the attack hits every target it reaches */
    u8 pad0E[0x12 - 0xE];
    u8 unk12; /* 0x12 */
    u8 kind; /* 0x13 */
    u8 pad14[0x16 - 0x14];
    u8 flags16; /* 0x16: bit 0 = no push back, bit 5 = blocked by walls */
    u8 unk17; /* 0x17 */
    u8 pad18[0x1B - 0x18];
    u8 unk1B; /* 0x1B */
} HitRecord;

typedef struct HitPacket {
    u8 pad00[0x8];
    s32 unk8; /* 0x08 */
    u8 pad0C[0x14 - 0xC];
    HitRecord *rec; /* 0x14 */
    u8 pad18[0x2C - 0x18];
    s32 unk2C; /* 0x2C */
} HitPacket;

/* The record a target keeps of the best contact it received this frame, and the shape table the sweep reads. */
typedef struct ContactTarget {
    u8 pad000[0x2];
    u8 type; /* 0x002: 0 a player, 2 an enemy */
    u8 pad003[0x11C - 0x3];
    s32 unk11C; /* 0x11C */
    f32 point[3]; /* 0x120: where it was hit */
    f32 dir[3]; /* 0x12C: direction of the hit */
    u8 pad138[0x13C - 0x138];
    u8 power; /* 0x13C */
    u8 unk13D; /* 0x13D */
    s8 shape; /* 0x13E: index of the shape that was hit */
    u8 hitCount; /* 0x13F */
    u8 unk140; /* 0x140 */
    u8 unk141; /* 0x141 */
    u8 unk142; /* 0x142 */
    u8 unk143; /* 0x143 */
    s32 unk144; /* 0x144 */
    u8 pad148[0x14C - 0x148];
    u8 unk14C; /* 0x14C */
    u8 unk14D; /* 0x14D */
    u8 pad14E[0x151 - 0x14E];
    u8 unk151; /* 0x151 */
    u8 pad152[0x1D8 - 0x152];
    u8 *shapeData; /* 0x1D8: 0x14-byte records, the radius at 0xC */
    f32 (*shapePos)[3]; /* 0x1DC */
    u8 shapeCount; /* 0x1E0 */
    u8 pad1E1[0xBB8 - 0x1E1];
    u32 flagsBB8; /* 0xBB8 */
    u8 padBBC[0xCB0 - 0xBBC];
    u32 flagsCB0; /* 0xCB0 */
} ContactTarget;

extern u8 *D_003937A0[]; /* the targets that can be hit this frame */
extern u8 D_00491366;

s8 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 kind, s32 a, s32 *which);
s32 func_0054B2B0(HitPacket *p, ContactTarget *t);
f32 func_0054C600(ContactTarget *t, HitPacket *p, u8 *kind);
s32 find_segment_contact_point_against_sphere_radius_candidate(f32 r, const f32 *from, const f32 *to, const f32 *center, f32 *out);
s32 find_segment_sphere_boundary_point_with_additional_admission_margin_candidate(f32 r, const f32 *from, const f32 *to, const f32 *center, f32 *out, f32 margin);
s32 get_session_mode_byte();
void func_00340410(f32 *out, const f32 *a, const f32 *b);
void func_00544990(f32 *out, const f32 *dir);
void probabilistically_set_contact_response(ContactTarget *t, HitPacket *p);
void record_contact_actor_identity_pairs_and_increment_related_response_serial_candidate(ContactTarget *t, HitPacket *p);
void convert_response_code_three_to_nine(ContactTarget *t);

/* Writes the contact into the target: the attack's power, kind and ids, the hit point and the direction of the sweep.
   Only the best hit is recorded, so a stronger attack than the one already stored wins. */
static void record_hit_on_target(ContactTarget *t, HitPacket *p, const f32 *hit, const f32 *from, const f32 *to, f32 *outPoint, s32 shape, s32 storePacketIds) {
    HitRecord *rec = p->rec;
    u8 kind;
    f32 score;

    t->hitCount++;
    score = func_0054C600(t, p, &kind);
    if (t->power < rec->power) {
        t->power = rec->power;
        t->unk142 = rec->kind;
        t->unk143 = rec->unk17;
        t->unk151 = rec->unk1B;
        probabilistically_set_contact_response(t, p);
        t->unk13D = rec->unk4;
        t->unk140 = kind;
        t->unk141 = rec->unk12;
        t->unk14C = rec->unk7;
        t->unk14D = rec->unk8;
        if (storePacketIds) {
            t->unk11C = p->unk8;
            t->unk144 = p->unk2C;
        }
        record_contact_actor_identity_pairs_and_increment_related_response_serial_candidate(t, p);
        t->point[0] = hit[0];
        t->point[1] = hit[1];
        t->point[2] = hit[2];
        outPoint[0] = hit[0];
        outPoint[1] = hit[1];
        outPoint[2] = hit[2];
        t->dir[0] = to[0] - from[0];
        t->dir[1] = to[1] - from[1];
        t->dir[2] = to[2] - from[2];
        flvecNormalize(t->dir);
        t->shape = shape;
        if (score > 1.0f) {
            convert_response_code_three_to_nine(t);
        }
    }
}

/* REWRITE | 330 words off (263 vs 449) | confidence high | next: the original writes the best-hit record out four times (two per hit group) and keeps the best point as three separate floats; inline record_hit_on_target and copy the point component by component.
   Sweeps a sphere (a bare segment when the radius is not positive) from one point to another against the hit shapes of every
   target, records the closest hit on its target and returns how many shapes it hit. A sphere sweep that the attack allows to push
   back also hands the sweep direction (+x when it has no length) to func_00544990 together with outPoint. */
s32 func_0054A040(HitPacket *p, const f32 *from, const f32 *to, f32 *outPoint, f32 radius) {
    f32 hit[3];
    f32 best[3];
    s32 which;
    f32 bestGroupDist = 0.0f;
    f32 bestDist;
    s32 bestShape;
    ContactTarget *best_t;
    ContactTarget *t;
    s32 total = 0;
    u32 i;
    u32 j;
    s32 groupCount;
    f32 (*pos)[3];
    u8 *shapeData;
    u8 kind;
    f32 d;

    for (i = 0; i < D_0023BE08; i++) {
        t = (ContactTarget *)D_003937A0[i];
        if (func_0054B2B0(p, t) != 0) {
            bestDist = 0.0f;
            groupCount = 0;
            shapeData = t->shapeData;
            pos = t->shapePos;
            for (j = 0; j < t->shapeCount; j++, pos++, shapeData += 0x14) {
                s32 hitFound;

                if ((p->rec->flags16 & 0x20) && Coll_IsBlockedOnGrid0(from, (f32 *)pos, 0x2FFFF, 0, &which) == 1) {
                    continue;
                }
                if (radius > 0.0f) {
                    hitFound = find_segment_sphere_boundary_point_with_additional_admission_margin_candidate(*(f32 *)(shapeData + 0xC), from, to, (f32 *)pos, hit, radius);
                } else {
                    hitFound = find_segment_contact_point_against_sphere_radius_candidate(*(f32 *)(shapeData + 0xC), from, to, (f32 *)pos, hit);
                }
                if (hitFound == 0) {
                    continue;
                }
                d = flAbs(flvecCalcDistance(from, hit));
                if (p->rec->flagsD & 1) {
                    if (groupCount == 0 || d < bestDist) {
                        bestDist = d;
                        bestShape = j;
                        best_t = t;
                        best[0] = hit[0];
                        best[1] = hit[1];
                        best[2] = hit[2];
                    }
                    groupCount++;
                } else if (total == 0 || d < bestGroupDist) {
                    bestGroupDist = d;
                    bestShape = j;
                    best_t = t;
                    best[0] = hit[0];
                    best[1] = hit[1];
                    best[2] = hit[2];
                }
                total++;
            }
            if (groupCount != 0 && (p->rec->flagsD & 1)) {
                record_hit_on_target(best_t, p, best, from, to, outPoint, bestShape, 0);
            }
        }
    }
    if (total != 0 && !(p->rec->flagsD & 1)) {
        record_hit_on_target(best_t, p, best, from, to, outPoint, bestShape, 1);
    }
    if (total != 0) {
        if (radius > 0.0f && !(p->rec->flags16 & 1) && best_t != NULL) {
            if (best_t->type == 0 && (best_t->flagsBB8 & 8)) {
                return total;
            }
            if (best_t->type == 2 && (best_t->flagsCB0 & 0x1000)) {
                return total;
            }
            if ((D_00491366 & 1) && get_session_mode_byte() == 1) {
                kind = p->rec->kind;
                if (kind == 0xB || kind == 0xF) {
                    return total;
                }
            }
            func_00340410(hit, to, from);
            if (hit[0] == 0.0f && hit[1] == 0.0f && hit[2] == 0.0f) {
                hit[0] = 1.0f;
            } else {
                flvecNormalize(hit);
            }
            func_00544990(outPoint, hit);
        }
    }
    return total;
}

/* Steps of the item screen (the byte at 0x3038 of its work block). */
#define ITEMSTEP_PICK 1
#define ITEMSTEP_PLACE 2
#endif
#ifdef NON_MATCHING
void func_00340310(s16 rx, s16 ry, s16 rz, f32 *m);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
#endif
#ifdef NON_MATCHING
#include "message.h"
s32 resolve_directed_angular_volume_contact_point_candidate(f32 radius, f32 arg2, f32 arg3, const f32 *center, const f32 *from, s32 a2, f32 *out);

/* Writes the contact into the target like record_hit_on_target does, for the sweep of an angular volume: the direction
   is from the hit shape's centre to the start of the sweep. The first group (attacks that hit every target) writes the
   direction before it calls the serial counter, the second group after. */
static void record_volume_hit(ContactTarget *t, HitPacket *p, const f32 *hit, const f32 *from, const f32 *center, s32 shape, s32 immediate) {
    HitRecord *rec = p->rec;
    u8 kind;
    f32 score;

    t->hitCount++;
    score = func_0054C600(t, p, &kind);
    if (t->power < rec->power) {
        t->power = rec->power;
        t->unk142 = rec->kind;
        t->unk143 = rec->unk17;
        t->unk151 = rec->unk1B;
        probabilistically_set_contact_response(t, p);
        t->unk13D = rec->unk4;
        t->unk140 = kind;
        t->unk141 = rec->unk12;
        t->unk14C = rec->unk7;
        t->unk14D = rec->unk8;
        if (immediate) {
            t->dir[0] = from[0] - center[0];
            t->dir[1] = from[1] - center[1];
            t->dir[2] = from[2] - center[2];
            flvecNormalize(t->dir);
        }
        t->unk11C = p->unk8;
        t->unk144 = p->unk2C;
        record_contact_actor_identity_pairs_and_increment_related_response_serial_candidate(t, p);
        t->point[0] = hit[0];
        t->point[1] = hit[1];
        t->point[2] = hit[2];
        if (!immediate) {
            t->dir[0] = from[0] - center[0];
            t->dir[1] = from[1] - center[1];
            t->dir[2] = from[2] - center[2];
            flvecNormalize(t->dir);
        }
        t->shape = shape;
        if (score > 1.0f) {
            convert_response_code_three_to_nine(t);
        }
    }
}

/* REWRITE | 243 words off (145 vs 301) | confidence high | next: the original writes the best-hit record out twice; the keep-the-best state is three separate floats (best point) and a distance. The direction in the final record uses the shape position pointer left over from the last target tested.
   Sweeps an angular volume (the extra two float arguments describe its opening) against the hit shapes of every target.
   An attack that hits every target records on the first shape that is hit in each; any other attack records on the single
   closest shape of all. Returns how many shapes were hit. */
s32 func_0054ADF0(HitPacket *p, const f32 *from, s32 aim, f32 openA, f32 openB) {
    f32 hit[3];
    f32 best[3];
    s32 which;
    f32 bestDist = 0.0f;
    s32 bestShape;
    ContactTarget *bestTarget = NULL;
    ContactTarget *t;
    s32 total = 0;
    s32 recorded;
    u32 i;
    u32 j;
    f32 (*pos)[3];
    u8 *shapeData;
    f32 d;

    for (i = 0; i < D_0023BE08; i++) {
        t = (ContactTarget *)D_003937A0[i];
        if (func_0054B2B0(p, t) != 0) {
            shapeData = t->shapeData;
            recorded = 0;
            pos = t->shapePos;
            for (j = 0; j < t->shapeCount; j++, pos++, shapeData += 0x14) {
                if (recorded != 0) {
                    continue;
                }
                if ((p->rec->flags16 & 0x20) && Coll_IsBlockedOnGrid0(from, (f32 *)pos, 0x2FFFF, 0, &which) == 1) {
                    continue;
                }
                if (resolve_directed_angular_volume_contact_point_candidate(*(f32 *)(shapeData + 0xC), openB, openA, (f32 *)pos, from, aim, hit) != 1) {
                    continue;
                }
                d = flAbs(flvecCalcDistance(from, hit));
                if (p->rec->flagsD & 1) {
                    recorded = 1;
                    record_volume_hit(t, p, hit, from, (f32 *)pos, j, 1);
                } else if (total == 0 || d < bestDist) {
                    bestDist = d;
                    bestShape = j;
                    bestTarget = t;
                    best[0] = hit[0];
                    best[1] = hit[1];
                    best[2] = hit[2];
                }
                total++;
            }
        }
    }
    if (total != 0 && !(p->rec->flagsD & 1)) {
        record_volume_hit(bestTarget, p, best, from, (f32 *)pos, bestShape, 0);
    }
    return total;
}

extern u8 D_00470090[];
void func_00340310(s16 rx, s16 ry, s16 rz, f32 *m);

/* A collision proxy: what a room object (a door, a ladder, a pushable) tells an actor that touches it. */
typedef struct AnchorProxy {
    u8 pad00[0x20];
    s32 unk20; /* 0x20 */
    u8 pad24[0x34 - 0x24];
    u8 *actor; /* 0x34: the actor that touched it */
    u8 pad38[0x48 - 0x38];
    s32 yaw; /* 0x48 */
    s32 kind; /* 0x4C: 2, 4, 5 and 6 act on the actor; 3 is ignored */
    u8 pad50[0x58 - 0x50];
    s32 unk58; /* 0x58 */
    s32 unk5C; /* 0x5C */
    s32 slot; /* 0x60: model slot of the object */
} AnchorProxy;

/* The members of the touching actor this function sets (File 2 layout). */
typedef struct AnchorActor {
    u8 pad000[2];
    u8 type; /* 0x002: 0 a player, 1 an enemy */
    u8 pad003[0x92 - 0x3];
    s16 angleY; /* 0x092 */
    u8 pad094[0x54B - 0x94];
    u8 unk54B; /* 0x54B */
    u8 pad54C[0xAB8 - 0x54C];
    s8 placed; /* 0xAB8 */
    s8 action; /* 0xAB9 */
    s8 unkABA; /* 0xABA */
    s8 unkABB; /* 0xABB */
    f32 target[3]; /* 0xABC */
    s32 unkAC8; /* 0xAC8 */
} AnchorActor;

extern u8 D_00470090[];
extern f32 D_006D6D80[3];
extern f32 D_006D77A0[3];
extern f32 D_006D77B8[3];
extern f32 D_006D77D0[3];
s32 is_locally_controlled_actor(void *actor);

/* REWRITE | 206 words off (210 vs 294) | confidence medium | next: the original keeps the offset vector choice and the final kind choice as separate branches for each actor type and writes the vectors with a copy of eight plus four bytes; the player and enemy paths share the tail in the draft.
   Decides how a touching actor reacts to a room object (kinds 2, 4, 5 and 6 of the proxy): a player on an object of kind 4 or 5 takes a ladder or door route with
   its action; any actor in front of the object (not walking away from it) is given the object's position and facing as its
   target and an action chosen by the kind. Kind 3 does nothing. */
void collision_proxy_classify_scene_anchor_actor_phase_with_facing_gate_candidate(AnchorProxy *p) {
    f32 view[3];
    f32 rot[16];
    f32 where[3];
    f32 away[3];
    f32 front[3];
    f32 faceDir[3];
    AnchorActor *a;
    s32 kind;

    view[0] = D_006D6D80[0];
    view[1] = D_006D6D80[1];
    view[2] = D_006D6D80[2];
    a = (AnchorActor *)p->actor;
    if (!((a->type == 0 || a->type == 1) && p->kind != 3)) {
        return;
    }
    func_00340310(0, p->yaw, 0, rot);
    flmatGetTrans(where, (f32 *)(D_00470090 + (p->slot << 6) + 0xB20));
    kind = p->kind;
    if (a->unk54B == 0x1A) {
        if (kind == 2 || (a->type == 0 && kind == 6)) {
            return;
        }
        if (kind == 5) {
            if (a->type == 0) {
                if (is_locally_controlled_actor(a) != 0) {
                    *(u8 *)0x4912D5 = p->unk5C;
                    *(u8 *)0x4912D7 = 4;
                    *(u16 *)0x3137C0 = *(u16 *)0x3137BA;
                    *(s16 *)0x3137C2 = p->unk58;
                }
                a->unkABA = 1;
            }
            a->action = 0x10;
            a->placed = 1;
            return;
        }
        if (kind == 4) {
            if (a->type == 0) {
                if (is_locally_controlled_actor(a) != 0) {
                    *(u8 *)0x4912D7 = 4;
                    *(u8 *)0x4912D5 = p->unk5C | 0x80;
                    *(u16 *)0x3137C0 = *(u16 *)0x3137BA;
                    *(s16 *)0x3137C2 = p->unk58;
                }
                a->unkABA = 1;
            }
            a->action = 0xF;
            a->placed = 1;
            return;
        }
        a->action = 0xE;
        flvecCopy(a->target, where);
        a->target[1] = p->unk20;
    } else {
        if (kind == 4) {
            return;
        }
        if (a->type == 0 && kind == 6) {
            flvecApplyMat33(away, D_006D77D0, rot);
        } else if (kind == 2) {
            flvecApplyMat33(away, D_006D77B8, rot);
        } else {
            flvecApplyMat33(away, D_006D77A0, rot);
        }
        func_003404F0(front, where, away);
        flvecNormalize(away);
        func_00340310(0, a->angleY, 0, rot);
        flvecApplyMat33(faceDir, view, rot);
        if (flvecInnerProduct(away, faceDir) > 0.0f) {
            return;
        }
        flvecCopy(a->target, front);
        if (a->type == 0 && p->kind == 6) {
            a->action = 0x16;
        } else if (p->kind == 2) {
            a->action = 0xD;
        } else {
            a->action = 0xB;
        }
    }
    a->placed = 1;
    a->unkAC8 = p->yaw;
    a->unkABB = p->slot;
}
#endif
