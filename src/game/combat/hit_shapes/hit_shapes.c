// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > combat > hit shapes > hit_shapes.c */
/* Hit shapes: the sphere or capsule round each character, pushing overlapping characters apart, and the shadow that
   follows the shape. */

#include "common.h"
#include "options.h"
#include "object.h"
#include "model.h"
#include "game.h"
#include "gamedecl.h"
#include "ver.h"
#include "actor_step.h"
#include "vu0.h"

/* Clears n bytes (the game's inline loop). */
#define CLEAR(p, n)                                                                         \
    {                                                                                       \
        u8 *q_ = (u8 *)(p);                                                                 \
        s32 n_ = (n);                                                                       \
        if (q_ != NULL) {                                                                   \
            do {                                                                            \
                *q_++ = 0;                                                                  \
            } while (--n_ != 0);                                                            \
        }                                                                                   \
    }

/* A character's blob shadow, as its shadow def says: kind 0 under one point between two bones,
   kind 1 stretched between two such points. */
typedef struct {
    s16 kind;           /* 0x00 */
    s16 size;           /* 0x02 */
    u8 b0, b1;          /* 0x04: the first point's bones */
    u8 b2, b3;          /* 0x06: the second's */
    f32 v0[3];          /* 0x08 */
    f32 v1[3];          /* 0x14 */
    f32 v2[3];          /* 0x20 */
    f32 v3[3];          /* 0x2C */
} ShadowDef;

/* A character's hit shape for the frame (from its shadow def): a capsule from a to b. */
typedef struct {
    f32 a[3];           /* 0x00 */
    f32 b[3];           /* 0x0C */
    f32 r;              /* 0x18: its radius */
    f32 d[3];           /* 0x1C: b - a */
    f32 c[3];           /* 0x28: its middle */
    f32 bound;          /* 0x34: the radius of a sphere round it all */
} HitShape;

/* How far a held character was pushed this frame. */
typedef struct {
    f32 x, y, z;
} HitPush;

/* The things held to be hit this frame. */
typedef struct {
    u16 mask;           /* 0x0: the kinds it collides with */
    u16 kind;           /* 0x2: 1, 2: pushed away (apply_actor_pair_horizontal_separation) */
    DrawObjFull *obj;   /* 0x4 */
} HitEntry;

/* A wall the players can't pass while it is on: below y -870 they stay at least 200 before its z. */
typedef struct {
    u8 on;              /* 0x0 */
    u8 kind;            /* 0x1: 0 is the only one */
    u8 unk2[2];
    DrawObjFull *obj;   /* 0x4 */
} PushWall;

extern HitPush D_00724230[];    /* per hit entry: a push this frame (x, z) */
extern HitEntry D_00386650[];
extern PushWall D_00386610[];
extern DrawObjFull D_00476DD0[];
extern u32 D_0023BE14;          /* players */

void *memset(void *p, s32 c, u32 n);
void func_00340560(Vec3 *out, Vec3 *to, Vec3 *from);    /* SUBMAIN.BIN */
s32 func_00346C50(const f32 *a, const f32 *b);
void func_003404F0(Vec3 *out, Vec3 *a, Vec3 *b);
u8 resolve_sphere_overlap(f32 ra, f32 rb, f32 *ca, f32 *cb, f32 *push);
u8 resolve_capsule_against_sphere_center_using_segment_projection_candidate(f32 r, HitShape *w, f32 *c, f32 *push);
u8 func_006BD1F0(HitShape *a, HitShape *b, f32 *push);
void apply_actor_pair_horizontal_separation(s8 ki, s8 kj, f32 *push);
u8 select_deepest_admitted_actor_overlap_resolve_shape_pair_and_apply_candidate(DrawObjFull *o, HitShape *w, u16 mask,
    s8 i);
void clamp_admitted_actor_z_behind_registered(PushWall *w);

/* A point of o's: the offset va from bone a, vb from bone b, or halfway between them (moved by
   o's last step); o's position with neither (0xFF). */
void sample_collision_center_from_zero_one(DrawObjFull *o, f32 *out, u8 a, u8 b, f32 *va, f32 *vb) {
    Vec3 pa;
    Vec3 pb;
    Vec3 d;

    CLEAR(&pa, sizeof(Vec3));
    CLEAR(&pb, sizeof(Vec3));
    if (a == 0xFF && b == 0xFF) {
        *(Vec3 *)out = *(Vec3 *)o->unk38;
        return;
    }
    if (a != 0xFF) {
        flvecApplyMat33(&pa, (Vec3 *)va, (Mat44 *)*(FlBone **)((s32)o->model + (a << 2) + 0x820));
        func_003404F0(&pa, &pa, (Vec3 *)(*(FlBone **)((a << 2) + (s32)o->model + 0x820))->world[3]);
        if (b == 0xFF) {
            *(Vec3 *)out = *&pa;
            return;
        }
    }
    if (b != 0xFF) {
        flvecApplyMat33(&pb, (Vec3 *)vb, (Mat44 *)*(FlBone **)((s32)o->model + (b << 2) + 0x820));
        func_003404F0(&pb, &pb, (Vec3 *)(*(FlBone **)((b << 2) + (s32)o->model + 0x820))->world[3]);
        if (a == 0xFF) {
            *(Vec3 *)out = *&pb;
            return;
        }
    }
    out[0] = 0.5f * (pa.x + pb.x);
    out[1] = 0.5f * (pa.y + pb.y);
    out[2] = 0.5f * (pa.z + pb.z);
    func_00340560(&d, (Vec3 *)o->unk38, (Vec3 *)o->unk44);
    func_003404F0((Vec3 *)out, (Vec3 *)out, &d);
}

/* o's hit shape (hit entry i): its shadow def's point(s), moved by the entry's push. */
void build_world_sphere_or_capsule_work_with_accumulated_horizontal_push_candidate(DrawObjFull *o, HitShape *w, s16 i) {
    ShadowDef *d = (ShadowDef *)o->unk1A8;

    if (d == NULL) {
        return;
    }
    if (d->kind == 0) {
        sample_collision_center_from_zero_one(o, w->a, d->b0, d->b1, d->v0, d->v1);
        w->a[0] += D_00724230[i].x;
        w->a[2] += D_00724230[i].z;
        *(Vec3 *)w->b = *(Vec3 *)w->a;
        w->d[2] = 0.0f;
        w->d[1] = 0.0f;
        w->d[0] = 0.0f;
        *(Vec3 *)w->c = *(Vec3 *)w->a;
        w->bound = w->r = d->size;
    } else if (d->kind == 1) {
        sample_collision_center_from_zero_one(o, w->a, d->b0, d->b1, d->v0, d->v1);
        sample_collision_center_from_zero_one(o, w->b, d->b2, d->b3, d->v2, d->v3);
        w->a[0] += D_00724230[i].x;
        w->a[2] += D_00724230[i].z;
        w->b[0] += D_00724230[(s16)i].x;
        w->b[2] += D_00724230[(s16)i].z;
        func_00340560((Vec3 *)w->d, (Vec3 *)w->b, (Vec3 *)w->a);
        w->c[0] = 0.5f * (w->a[0] + w->b[0]);
        w->c[1] = 0.5f * (w->a[1] + w->b[1]);
        w->c[2] = 0.5f * (w->a[2] + w->b[2]);
        w->r = d->size;
        w->bound = w->r + flvecCalcDistance(w->a, w->c);
    }
}

/* push = v scaled to stretch from len out to r (len 0: left alone). */
void scale_contact_delta(f32 r, f32 len, f32 *v, f32 *push) {
    if (len != 0.0f) {
        r -= len;
        if (len < D_00239E88) {
            len = D_00239E88;
        }
        func_003405D0(push, v, r / len);
    }
}

/* The point of segment a..b (direction dir, length len) closest to p. */
void project_point_to_clamped_segment(f32 len, f32 *a, f32 *b, f32 *dir, f32 *p, f32 *out) {
    Vec3 v;
    f32 t;

    func_00340560(&v, (Vec3 *)p, (Vec3 *)a);
    t = flvecInnerProduct(&v.x, dir);
    if (t < 0.0f) {
        flvecCopy(out, a);
        return;
    }
    if (!(t <= len)) {
        flvecCopy(out, b);
        return;
    }
    func_003405D0(&v.x, dir, t);
    func_003404F0((Vec3 *)out, (Vec3 *)a, &v);
}

/* Capsule a against capsule b (radii summed): 1 when they overlap, with how to push a off (out of
   b) in push. The axes' closest points: parallel axes by their distance and ends, else clamped to
   each segment. */
#ifdef NON_MATCHING   /* 272 of the 692 instructions differ */
u8 func_006BD1F0(HitShape *a, HitShape *b, f32 *push) {
    Vec3 da;
    Vec3 db;
    Vec3 d;
    Vec3 c;
    Vec3 p;
    Vec3 q;
    Vec3 n;
    f32 la;
    f32 lb;
    f32 rs;
    f32 cs;
    f32 t;
    f32 u;
    f32 dist;
    f32 sa;
    f32 sb;
    f32 l;
    f32 m;
    u8 ka;
    u8 kb;

    rs = a->r + b->r;
    la = 2.0f * (a->bound - a->r);
    if (la < D_00239E88) {
        la = D_00239E88;
    }
    lb = 2.0f * (b->bound - b->r);
    if (lb < D_00239E88) {
        lb = D_00239E88;
    }
    da.x = a->d[0] / la;
    da.y = a->d[1] / la;
    da.z = a->d[2] / la;
    db.x = b->d[0] / lb;
    db.y = b->d[1] / lb;
    db.z = b->d[2] / lb;
    cs = flvecInnerProduct(&da.x, &db.x);
    if (1.0f - flAbs(cs) < D_00239E88) {
        /* parallel */
        func_00340560(&d, (Vec3 *)b->a, (Vec3 *)a->a);
        t = flvecInnerProduct(&d.x, &da.x);
        la = t * t;
        l = flvecInnerProduct(&d.x, &d.x) - la;
        if (l < 0.0f) {
            return 0;
        }
        dist = func_00341860(l);
        if (!(dist <= rs)) {
            return 0;
        }
        if (dist < D_00239E88) {
            c.x = 5.0f + da.x;
            c.y = da.y;
            c.z = da.z;
            flvecOuterProduct(&n.x, &da.x, &c.x);
            if (flAbs(n.x) < D_00239E88 && flAbs(n.y) < D_00239E88 && flAbs(n.z) < D_00239E88) {
                c.y += 5.0f;
                flvecOuterProduct(&n.x, &da.x, &c.x);
            }
            flvecNormalize(&n);
            func_003405D0(&n.x, &n.x, rs);
        } else {
            func_003405D0(&n.x, &da.x, t);
            func_003404F0(&p, (Vec3 *)a->a, &n);
            func_00340560(&n, (Vec3 *)b->a, &p);
            func_003405D0(&n.x, &n.x, (rs - dist) / dist);
        }
        if (t < 0.0f) {
            func_00340560(&c, (Vec3 *)b->b, (Vec3 *)a->a);
            u = flvecInnerProduct(&c.x, &da.x);
            if (!(u < 0.0f)) {
                flvecCopy(push, &n.x);
                return 1;
            }
            if (t < u) {
                l = flvecCalcLength(&c.x);
                if (l <= rs) {
                    func_003405D0(push, &c.x, (rs - l) / l);
                    return 1;
                }
                return 0;
            }
            l = flvecCalcLength(&d.x);
            if (l <= rs) {
                func_003405D0(push, &d.x, (rs - l) / l);
                return 1;
            }
            return 0;
        }
        if (t <= lb) {
            flvecCopy(push, &n.x);
            return 1;
        }
        func_00340560(&c, (Vec3 *)a->b, (Vec3 *)b->a);
        u = flvecInnerProduct(&c.x, &db.x);
        if (u <= lb) {
            flvecCopy(push, &n.x);
            return 1;
        }
        if (t < u) {
            l = func_00341860(dist * dist + la);
            if (l <= rs) {
                func_003405D0(push, &d.x, (rs - l) / l);
                return 1;
            }
            return 0;
        }
        l = func_00341860(dist * dist + u * u);
        if (l <= rs) {
            func_003405D0(push, &c.x, (rs - l) / l);
            return 1;
        }
        return 0;
    }
    func_00340560(&d, (Vec3 *)b->a, (Vec3 *)a->a);
    t = flvecInnerProduct(&d.x, &da.x);
    u = flvecInnerProduct(&d.x, &db.x);
    l = 1.0f - cs * cs;
    sb = (t * cs - u) / l;
    sa = (t - u * cs) / l;
    if (sa < 0.0f) {
        ka = 0;
    } else if (sa <= la) {
        ka = 1;
    } else {
        ka = 2;
    }
    if (sb < 0.0f) {
        kb = 0;
    } else if (sb <= lb) {
        kb = 1;
    } else {
        kb = 2;
    }
    switch (ka) {
    case 0:
        project_point_to_clamped_segment(lb, b->a, b->b, &db.x, a->a, &p.x);
        func_00340560(&d, &p, (Vec3 *)a->a);
        l = flvecCalcLength(&d.x);
        switch (kb) {
        case 0:
            project_point_to_clamped_segment(la, a->a, a->b, &da.x, b->a, &q.x);
            func_00340560(&c, (Vec3 *)b->a, &q);
            break;
        case 1:
            if (l <= rs) {
                scale_contact_delta(rs, l, &d.x, push);
                return 1;
            }
            break;
        case 2:
            project_point_to_clamped_segment(la, a->a, a->b, &da.x, b->b, &q.x);
            func_00340560(&c, (Vec3 *)b->b, &q);
            break;
        default:
            return 0;
        }
        m = flvecCalcLength(&c.x);
        if (l < m) {
            if (l <= rs) {
                scale_contact_delta(rs, l, &d.x, push);
                return 1;
            }
            return 0;
        }
        if (m <= rs) {
            scale_contact_delta(rs, m, &c.x, push);
            return 1;
        }
        return 0;
    case 1:
        switch (kb) {
        case 0:
            project_point_to_clamped_segment(la, a->a, a->b, &da.x, b->a, &p.x);
            func_00340560(&d, (Vec3 *)b->a, &p);
            l = flvecCalcLength(&d.x);
            if (l <= rs) {
                scale_contact_delta(rs, l, &d.x, push);
                return 1;
            }
            return 0;
        case 1:
            func_003405D0(&d.x, &da.x, sa);
            func_003404F0(&p, (Vec3 *)a->a, &d);
            func_003405D0(&d.x, &db.x, sb);
            func_003404F0(&q, (Vec3 *)b->a, &d);
            func_00340560(&d, &q, &p);
            l = flvecCalcLength(&d.x);
            if (l <= rs) {
                if (l < D_00239E88) {
                    flvecOuterProduct(&d.x, &da.x, &db.x);
                    func_003405D0(push, &d.x, rs);
                } else {
                    scale_contact_delta(rs, l, &d.x, push);
                }
                return 1;
            }
            return 0;
        case 2:
            project_point_to_clamped_segment(la, a->a, a->b, &da.x, b->b, &p.x);
            func_00340560(&d, (Vec3 *)b->b, &p);
            l = flvecCalcLength(&d.x);
            if (l <= rs) {
                scale_contact_delta(rs, l, &d.x, push);
                return 1;
            }
            return 0;
        }
    case 2:
        project_point_to_clamped_segment(lb, b->a, b->b, &db.x, a->b, &p.x);
        func_00340560(&d, &p, (Vec3 *)a->b);
        l = flvecCalcLength(&d.x);
        switch (kb) {
        case 0:
            project_point_to_clamped_segment(la, a->a, a->b, &da.x, b->a, &q.x);
            func_00340560(&c, (Vec3 *)b->a, &q);
            break;
        case 1:
            if (l <= rs) {
                scale_contact_delta(rs, l, &d.x, push);
                return 1;
            }
            break;
        case 2:
            project_point_to_clamped_segment(la, a->a, a->b, &da.x, b->b, &q.x);
            func_00340560(&c, (Vec3 *)b->b, &q);
            break;
        default:
            return 0;
        }
        m = flvecCalcLength(&c.x);
        if (l < m) {
            if (l <= rs) {
                scale_contact_delta(rs, l, &d.x, push);
                return 1;
            }
            return 0;
        }
        if (m <= rs) {
            scale_contact_delta(rs, m, &c.x, push);
            return 1;
        }
        return 0;
    }
    return 0;
}
#endif

/* NOT USED BY FILE 2: its own is not finished yet. */
/* Pushes hit entries ki and kj apart by push: the lighter one (0x199) all the way, else the one
   that moved, else both half; online, each pair only so often (0x1E1). The pushes are kept in
   D_00724230. */
void apply_actor_pair_horizontal_separation(s8 ki, s8 kj, f32 *push) {
    DrawObjFull *a;
    DrawObjFull *b;
    s32 i = ki;
    s32 j = kj;
    f32 da;
    f32 db;
    f32 h[3];

    a = D_00386650[i].obj;
    b = D_00386650[j].obj;

    if (is_session_submode_1_or_2() == 1) {
        if (!(a->unk1E0[1] < (s16)(D_30659C[0] != 0 ? 0x3C : 0x78))) {
            return;
        }
        a->unk1E0[1]++;
        b->unk1E0[1]++;
    }
    if ((u8)a->unk199 < (u8)b->unk199) {
        a->unk38[0] += push[0];
        a->unk38[2] += push[2];
        D_00724230[i].x += push[0];
        D_00724230[i].z += push[2];
        return;
    }
    if ((u8)b->unk199 < (u8)a->unk199) {
        b->unk38[0] -= push[0];
        b->unk38[2] -= push[2];
        D_00724230[j].x -= push[0];
        D_00724230[j].z -= push[2];
        return;
    }
    da = flvecCalcDistance(a->unk38, a->unk44);
    db = flvecCalcDistance(b->unk38, b->unk44);
    if ((da == 0.0f && db == 0.0f) || (da != 0.0f && db != 0.0f)) {
        func_003405D0(h, push, 0.5f);
        a->unk38[0] += h[0];
        a->unk38[2] += h[2];
        D_00724230[i].x += h[0];
        D_00724230[i].z += h[2];
        b->unk38[0] -= h[0];
        b->unk38[2] -= h[2];
        D_00724230[j].x -= h[0];
        D_00724230[j].z -= h[2];
        return;
    }
    if (da == 0.0f) {
        b->unk38[0] -= push[0];
        b->unk38[2] -= push[2];
        D_00724230[j].x -= push[0];
        D_00724230[j].z -= push[2];
        return;
    }
    if (db == 0.0f) {
        a->unk38[0] += push[0];
        a->unk38[2] += push[2];
        D_00724230[i].x += push[0];
        D_00724230[i].z += push[2];
        return;
    }
}

/* Hit entry i (o, shape w) against the others of the kinds in mask: the one overlapping most
   (ahead of o, for kind 1) is pushed off; 1 when there was one. */
#ifdef NON_MATCHING   /* registers and the stack: the original keeps &w->c[1], &w->c[2] on the stack */
u8 select_deepest_admitted_actor_overlap_resolve_shape_pair_and_apply_candidate(DrawObjFull *o, HitShape *w, u16 mask,
    s8 i) {
    f32 c[3];
    f32 b[3];
    f32 a[3];
    f32 push[3];
    f32 v[3];
    HitShape w2;
    ShadowDef *d;
    DrawObjFull *p;
    s32 k;
    s32 best;
    s32 how;
    s32 bestHow;
    u8 r = 0;
    f32 most;
    f32 gap;
    f32 reach;
    f32 dist;

    best = -1;
    bestHow = best;
    most = D_00239E88;
    for (k = 0; k < D_0023BD94; k++) {
        if (!(mask & D_00386650[k].kind)) {
            continue;
        }
        p = D_00386650[k].obj;
        if (p == o) {
            continue;
        }
        d = (ShadowDef *)p->unk1A8;
        if (d == NULL || d->size <= 0) {
            continue;
        }
        how = 1;
        if (((ShadowDef *)o->unk1A8)->kind == 0) {
            how = 0;
        }
        if (d->kind == 0) {
            sample_collision_center_from_zero_one(p, c, d->b0, d->b1, d->v0, d->v1);
            reach = w->bound + d->size;
            dist = flvecCalcDistance(c, w->c);
        } else if (d->kind == 1) {
            sample_collision_center_from_zero_one(p, a, d->b0, d->b1, d->v0, d->v1);
            sample_collision_center_from_zero_one(p, b, d->b2, d->b3, d->v2, d->v3);
            c[0] = 0.5f * (a[0] + b[0]);
            c[1] = 0.5f * (a[1] + b[1]);
            c[2] = 0.5f * (a[2] + b[2]);
            reach = w->bound + (d->size + flvecCalcDistance(a, c));
            dist = flvecCalcDistance(c, w->c);
            how |= 2;
        }
        gap = reach - dist;
        if (gap <= most) {
            continue;
        }
        if (D_00386650[i].kind == 1) {
            v[0] = c[0] - w->c[0];
            v[1] = c[1] - w->c[1];
            v[2] = c[2] - w->c[2];
            if (flvecInnerProduct((f32 *)&o->unkA8, v) < 0.0f) {
                continue;
            }
        }
        most = gap;
        bestHow = how;
        best = k;
    }
    if (best < 0) {
        return 0;
    }
    p = D_00386650[best].obj;
    build_world_sphere_or_capsule_work_with_accumulated_horizontal_push_candidate(p, &w2, best);
    memset(push, 0, sizeof(push));
    switch (bestHow) {
    case 0:
        r = resolve_sphere_overlap(w->r, w2.r, w->c, w2.c, push);
        break;
    case 1:
        r = resolve_capsule_against_sphere_center_using_segment_projection_candidate(w2.r, w, w2.c, push);
        break;
    case 2:
        r = resolve_capsule_against_sphere_center_using_segment_projection_candidate(w->r, &w2, w->c, push);
        func_003405D0(push, push, -1.0f);
        break;
    case 3:
        r = func_006BD1F0(&w2, w, push);
        break;
    }
    if (r) {
        if (o->type == 0) {
            FIELD(o, s8, 0xC53) = 1;
            FIELD(o, DrawObjFull *, 0xC54) = p;
        }
        if (p->type == 0) {
            FIELD(p, s8, 0xC53) = 1;
            FIELD(p, DrawObjFull *, 0xC54) = o;
        }
    }
    if (D_00386650[i].kind == 1 || D_00386650[i].kind == 2) {
        if (r) {
            apply_actor_pair_horizontal_separation(i, best, push);
            return r;
        }
        o->unk1E0[1] = 0;
    } else if (r) {
        o->unk38[0] = o->unk44[0];
        o->unk38[2] = o->unk44[2];
    }
    return r;
}
#endif

/* o's shadow from its hit shape: under the middle, as long and turned as the shape. */
void cache_actor_horizontal_collision_midpoint_half_length_and_heading_candidate(DrawObjFull *o, HitShape *w) {
    f32 dx;
    f32 dz;

    o->unk19C = w->c[0];
    o->unk1A0 = w->c[2];
    dx = w->a[0] - w->c[0];
    dz = w->a[2] - w->c[2];
    o->unk1A4 = func_00341860(dx * dx + dz * dz);
    o->unk1A6 = func_00346C50(w->a, w->b);
}

/* Keeps players behind wall w: offline every player in the current room, online only ours. */
#ifdef NON_MATCHING   /* registers; the original keeps &p->unk38[2] for the store */
void clamp_admitted_actor_z_behind_registered(PushWall *w) {
    DrawObjFull *o = w->obj;
    DrawObjFull *p;
    u32 i;
    f32 z;
    u16 id;
    u32 n;

    if (is_idle() == 1) {
        id = D_00306590.unk1C;
        n = D_0023BE14;
        for (i = 0; i < n; i++) {
            p = &D_00476DD0[i];
            z = o->unk38[2] - 200.0f;
            if (z < p->unk38[2] && p->unk38[1] < -870.0f && id == p->unk1E2) {
                p->unk38[2] = z;
                p->unk10A9 = 1;
            }
        }
    } else {
        z = o->unk38[2] - 200.0f;
        if (z < D_00476DD0[D_0048BF60.unk1D].unk38[2] && D_00476DD0[D_0048BF60.unk1D].unk38[1] < -870.0f) {
            D_00476DD0[D_0048BF60.unk1D].unk38[2] = z;
            D_00476DD0[D_0048BF60.unk1D].unk10A9 = 1;
        }
    }
}
#endif

/* Keeps the players behind the registered wall while it is on. */
void tick_active_numeric_kind_zero_auxiliary_collision_boundary_candidate(void) {
    PushWall *w;

    if ((w = D_00386610)->on != 0) {
        switch (w->kind) {
        case 0:
            clamp_admitted_actor_z_behind_registered(w);
            break;
        }
    }
}

/* Moves o's shadow under it straight from its shadow def, without building its hit shape. */
void rebuild_actor_horizontal_collision(DrawObjFull *o) {
    f32 p[4];
    f32 a[4];
    f32 b[4];
    ShadowDef *d;
    f32 dx;
    f32 dz;

    if (o != NULL) {
        d = (ShadowDef *)o->unk1A8;
        if (d == NULL) {
            return;
        }
    } else {
        return;
    }
    if (d->kind == 0) {
        sample_collision_center_from_zero_one(o, p, d->b0, d->b1, d->v0, d->v1);
        o->unk19C = p[0];
        o->unk1A0 = p[2];
        o->unk1A4 = 0;
        o->unk1A6 = 0;
    } else if (d->kind == 1) {
        sample_collision_center_from_zero_one(o, a, d->b0, d->b1, d->v0, d->v1);
        sample_collision_center_from_zero_one(o, b, d->b2, d->b3, d->v2, d->v3);
        o->unk19C = 0.5f * (a[0] + b[0]);
        o->unk1A0 = 0.5f * (a[2] + b[2]);
        dx = a[0] - o->unk19C;
        dz = a[2] - o->unk1A0;
        o->unk1A4 = func_00341860(dx * dx + dz * dz);
        o->unk1A6 = func_00346C50(a, b);
    }
}

/* Turns the registered wall off when it is of the given kind. */
void unregister_matching_auxiliary_collision(s8 kind) {
    PushWall *w;

    if ((w = D_00386610)->on == 1 && w->kind == kind) {
        w->on = 0;
    }
}

/* Records the attacker and target actor identities on a hit, increments the attacker's hit serial, and mirrors the
   log to a projectile's owner when present. */
void Hit_RecordActorPair(void *target, void *packet) {
    HitPairActor *t = (HitPairActor *)target;
    HitPairPacket *p = (HitPairPacket *)packet;
    HitRecvLog *recv = &t->recv;
    HitPairActor *atk = p->owner->parent;
    HitPairActor *sub = NULL;
    HitSendLog *send;
    HitPairActor *tp;

    t->recv.hitGroup = p->group;
    switch (p->owner->kind) {
    case 2:
        recv->atkId = p->owner->set;
        recv->atkKind = p->owner->kind;
        break;
    default:
        recv->atkId = p->owner->id;
        recv->atkKind = p->owner->kind;
        break;
    }
    if (atk == NULL) {
        recv->atkParentId = 0xFF;
        recv->atkParentKind = 0xFF;
        atk = p->owner;
    } else {
        switch (atk->kind) {
        case 2:
            recv->atkParentId = atk->set;
            recv->atkParentKind = atk->kind;
            break;
        default:
            recv->atkParentId = atk->id;
            recv->atkParentKind = atk->kind;
            break;
        }
        sub = p->owner;
    }
    atk->send.serial++;
    send = &atk->send;
    switch (t->kind) {
    case 2:
        send->tgtId = t->set;
        send->tgtKind = t->kind;
        break;
    default:
        send->tgtId = t->id;
        send->tgtKind = t->kind;
        break;
    }
    tp = t->parent;
    if (tp == NULL) {
        send->tgtParentId = 0xFF;
        send->tgtParentKind = 0xFF;
    } else {
        /* @bug: checks tp->kind == 2, then records atk's set/id and kind instead of tp's. */
        switch (tp->kind) {
        case 2:
            send->tgtParentId = atk->set;
            send->tgtParentKind = atk->kind;
            break;
        default:
            send->tgtParentId = atk->id;
            send->tgtParentKind = atk->kind;
            break;
        }
    }
    if (sub != NULL) {
        sub->send.serial = send->serial;
        sub->send.tgtParentId = send->tgtParentId;
        sub->send.tgtParentKind = send->tgtParentKind;
        sub->send.tgtId = send->tgtId;
        sub->send.tgtKind = send->tgtKind;
    }
}
