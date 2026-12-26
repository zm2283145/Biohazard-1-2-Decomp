// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > combat > attacks_in_progress_port_f2.c */
#define UPSTREAM_F2_PORT 1
/* Attacks in progress: each a list node with its attacker, the attack's definition, a delay,
   a count of hits and the interval between them. Damage done by us goes into the room's
   per-target totals (halved, or fifthed for the others' attacks, on the targets the
   scenario marks). */

#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "enemy.h"
#include "gamedecl.h"
#include "vu0.h"
#include "attacks_in_progress_decls.h"

typedef struct {
    s32 kind;           /* 0x00: 1-4 */
} HitDef;

typedef struct {
    u8 unk0[0xA];
    u8 hits;            /* 0x0A: how many */
    u8 interval;        /* 0x0B */
    u8 unkC[0xF - 0xC];
    u8 missSound;       /* 0x0F */
    u8 unk10[4];
    u16 damage;         /* 0x14 */
    u8 unk16[0x19 - 0x16];
    u8 hitSound;        /* 0x19 */
} HitDef2;

typedef struct Hit {
    struct Hit *next;   /* 0x00 */
    u8 unk4[4];
    u8 *owner;          /* 0x08: the attacker */
    u8 active;          /* 0x0C */
    u8 unkD;
    u8 delay;           /* 0x0E */
    u8 count;           /* 0x0F: frames left (0xFF: no limit) */
    HitDef *def;        /* 0x10 */
    HitDef2 *def2;      /* 0x14 */
    u8 unk18[3];
    u8 result;          /* 0x1B: 1 hit */
    u8 unk1C[0x28 - 0x1C];
    u8 hits;            /* 0x28 */
    u8 wait;            /* 0x29 */
    u8 unk2A;
    u8 unk2B;           /* 0x2B */
    u8 *target;         /* 0x2C */
} Hit;

#define TICK(x)                                 \
    if (gOptions.halfRate != 0) {                 \
        (x) -= 2;                               \
        if ((x) == 0xFF) {                      \
            (x) = 0;                            \
        }                                       \
    } else {                                    \
        (x)--;                                  \
    }

/* Adds an attack's damage to target k's total (divided on the targets the scenario marks). */
#define ADD_DAMAGE(h, k, div)                                                              \
    do {                                                                                   \
        if ((k) < 0x10 &&                                                                  \
            (D_0048AC10.rooms[gOptions.room][3] & (1 << (k)))) {          \
            ROOM_HITS.total[k] += (h)->def2->damage / (div);                              \
        } else {                                                                           \
            ROOM_HITS.total[k] += (s16)(h)->def2->damage;                                 \
        }                                                                                  \
    } while (0)

/* Notes that a player of ours damaged door k, unless one we run did (File 2 only). */
#ifdef VERSION_F2
#define NOTE_DOOR_HIT(k)                            \
    if ((k) < 0x10) {                               \
        if (ROOM_HITS.doors[k].send != 0x80) {     \
            ROOM_HITS.doors[k].send = 1;           \
        }                                           \
    }
#else
#define NOTE_DOOR_HIT(k)
#endif

/* A character's hit spheres (0x1D8, ended by radius -1): offset from a bone, radius, bone. */
typedef struct {
    f32 off[3];         /* 0x00 */
    f32 r;              /* 0x0C */
    s32 bone;           /* 0x10 */
} HitSphere;

typedef struct {
    f32 x, y, z;
} Vec3f;

extern Hit *D_0023BDA0;
/* A door of the room, as far as whether its damage has to be sent: 1 a player of ours did it, 0x80 one we run. */
typedef struct {
    u8 unk0[0x55];
    u8 send;            /* 0x55 */
    u8 unk56[0xA];
} RoomHitDoor;
extern struct {
    u8 unk0[VER(0x4700, 0x4F00)];
    union {
        s16 total[0x10];    /* 0x4700 / 0x4F00: each target's damage so far */
        RoomHitDoor doors[0x10];
    };
} D_00470090;
/* The room's doors and other targets, as this file sees them. */
#define ROOM_HITS D_00470090
extern u8 *D_003937A0[0x40];    /* the objects that can be hit this frame */

void func_005A9890(Hit *h);
s32 Contact_SweepSegment(Hit *h, u8 *o,
        HitDef *d, s32 *k, s32 *done);
s32 query_cached_owner_point_sweep_with_radius_against_actors_and_scene_candidate(Hit *h, u8 *o, HitDef *d, s32 *k,
        s32 *done);
s32 Contact_SweepSegmentWithMargin();
s32 Contact_SweepCone(Hit *h, u8 *o, HitDef *d, s32 *k, s32 *done);
void restore_packet_response_serial(Hit *h);
void route_packed_sound_byte(u8 *o, u8 sound);

/* Once a frame: runs each attack's hit test, books its damage and ends the spent ones.
   Runs when Game_UpdateFrame calls it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese.
   File 2 only. */
void Attacks_UpdateInProgress(void) {
    Hit *h = D_0023BDA0;
    Hit *next;
    u8 *o;
    u8 *t;
    s32 r;
    s32 k;
    s32 done;
    u8 fl;
    HitDef *d;

    while (h != NULL) {
        o = h->owner;
        if (o == NULL) {
            next = h->next;
            func_005A9890(h);
            h = next;
            continue;
        }
        if (*(s8 *)o == 0) {
            next = h->next;
            func_005A9890(h);
            h = next;
            continue;
        }
        fl = o[0x115];
        if (fl & 1) {
            next = h->next;
            func_005A9890(h);
            h = next;
            continue;
        }
        if (fl & 2) {
            h->unk2B = 0;
            h = h->next;
            continue;
        }
        if (h->active == 0) {
            h->unk2B = 0;
            h = h->next;
            continue;
        }
        if (h->delay != 0) {
            TICK(h->delay);
            h->unk2B = 0;
            h = h->next;
            continue;
        }
        if (h->count != 0) {
            if ((h->count & 0xFF) != 0xFF) {
                TICK(h->count);
            }
        } else {
            next = h->next;
            func_005A9890(h);
            h = next;
            continue;
        }
        if (h->wait != 0) {
            TICK(h->wait);
            h->unk2B = 0;
            h = h->next;
            continue;
        }
        d = h->def;
        h->result = 0;
        done = 0;
        switch (d->kind) {
        case 1:
            r = Contact_SweepSegment(h, o, d, &k,
                    &done);
            break;
        case 2:
            r = query_cached_owner_point_sweep_with_radius_against_actors_and_scene_candidate(h, o, d, &k, &done);
            break;
        case 3:
            r = Contact_SweepSegmentWithMargin(h, o, d, &k, &done);
            break;
        case 4:
            r = Contact_SweepCone(h, o, d, &k, &done);
            break;
        default:
            next = h->next;
            func_005A9890(h);
            h = next;
            continue;
        }
        if (h->result != 0) {
            restore_packet_response_serial(h);
        }
        if (done != 0) {
            if (h->result == 1) {
                route_packed_sound_byte(o, h->def2->hitSound);
            }
            if (r != 0) {
                if (o != NULL) {
                    switch (o[2]) {
                    case 0:
                        if (o[3] == gGame.playerNo) {
                            ADD_DAMAGE(h, k, 2.0f);
                            NOTE_DOOR_HIT(k);
                        }
                        break;
                    case 9:
                        t = h->target;
                        if (t == NULL) {
                            break;
                        }
                        if (t[2] == 0) {
                            if (t[3] == gGame.playerNo) {
                                ADD_DAMAGE(h, k, 2.0f);
                                NOTE_DOOR_HIT(k);
                            }
                            break;
                        }
                    default:
                        if (test_first_room_owner_by_session_mode(gGame.playerNo) != 0) {
                            ADD_DAMAGE(h, k, 5.0f);
#ifdef VERSION_F2
                            if (k < 0x10) {
                                ROOM_HITS.doors[k].send = 0x80;
                            }
#endif
                        }
                        break;
                    }
                }
            } else if (h->result == 0 && is_owner_active(o) != 0) {
                route_packed_sound_byte(o, h->def2->missSound);
            }
            if (h->def2->hits < h->hits) {
                next = h->next;
                func_005A9890(h);
                h = next;
                continue;
            }
            h->wait = h->def2->interval;
            h = h->next;
            continue;
        }
        h = h->next;
    }
    apply_pending_route_edge_values();
    D_0023BE08 = 0;
}

/* Clears o's hits for the frame and, unless it is still in its hit wait (0x32; 0xFF: never),
   lists it among the targets (when it has a hit shape, 0x1D8).
   File 1 only. */
#if 0
void reset_actor_contact_result_and_enqueue_collision_shape_with_cooldown_candidate(u8 *o) {
    u8 w;

    *(s32 *)(o + 0x138) = 0;
    *(s16 *)(o + 0x14E) = 0;
    o[0x13C] = 0;
    o[0x13F] = 0;
    o[0x116] = 0;
    w = o[0x32];
    if (w != 0) {
        if ((w & 0xFF) != 0xFF) {
            o[0x32] = w - 1;
        }
        return;
    }
    if ((u16)D_0023BE08 < 0x40 && *(s32 *)(o + 0x1D8) != 0) {
        D_003937A0[(u16)D_0023BE08] = o;
        (*(u16 *)&D_0023BE08)++;
        return;
    }
}
#endif

/* Where o's hit spheres are this frame (into 0x1DC, their number into 0x1E0), by its bones.
   Both games. */
#if 0
void transform_terminated_model_joint_collision_points_into_world_xyz_candidate(u8 *o) {
    HitSphere *h = *(HitSphere **)(o + 0x1D8);
    f32 *out;
    s32 n;
    f32 *m;
    Vec3f p;

    if (h == NULL) {
        return;
    }
    out = *(f32 **)(o + 0x1DC);
#ifdef VERSION_F2
    n = 0;
    while (h->r != -1.0f) {
        if (n >= 6) {
            h++;
        } else {
            m = *(f32 **)(*(u8 **)(o + 0x34) + 0x820 + h->bone * 4);
            flvecApplyMat33(&p.x, h->off, m);
            n++;
            h++;
            out[0] = p.x + m[12];
            out[1] = p.y + m[13];
            out[2] = p.z + m[14];
            out += 3;
        }
    }
#else
    for (n = 0; h->r != -1.0f; h++, out += 3) {
        m = *(f32 **)(*(u8 **)(o + 0x34) + 0x820 + h->bone * 4);
        flvecApplyMat33(&p.x, h->off, m);
        n++;
        out[0] = p.x + m[12];
        out[1] = p.y + m[13];
        out[2] = p.z + m[14];
    }
#endif
    o[0x1E0] = n;
}
#endif

/* The same for a thing, by its own matrix (0x50).
   Both games. */
#if 0
void transform_terminated_collision_points_by_actor_matrix50_candidate(u8 *o) {
    HitSphere *h = *(HitSphere **)(o + 0x1D8);
    f32 *out;
    f32 *m;
    s32 n;
    Vec3f p;

    if (h == NULL) {
        return;
    }
    out = *(f32 **)(o + 0x1DC);
#ifdef VERSION_F2
    n = 0;
    while (h->r != -1.0f) {
        if (n >= 6) {
            h++;
        } else {
            m = (f32 *)(o + 0x50);
            flvecApplyMat33(&p.x, h->off, m);
            n++;
            h++;
            out[0] = p.x + m[12];
            out[1] = p.y + m[13];
            out[2] = p.z + m[14];
            out += 3;
        }
    }
#else
    for (n = 0; h->r != -1.0f; h++, out += 3) {
        m = (f32 *)(o + 0x50);
        flvecApplyMat33(&p.x, h->off, m);
        n++;
        out[0] = p.x + m[12];
        out[1] = p.y + m[13];
        out[2] = p.z + m[14];
    }
#endif
    o[0x1E0] = n;
}
#endif
