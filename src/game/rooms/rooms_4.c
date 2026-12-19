/* BOTH GAMES | game > rooms > rooms_4.c */
/* GAME.BIN: setting up a game from what the select screens chose (gBootInfo). */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "gamedecl.h"

typedef struct {
    u8 unk0[2];
    u8 type;            /* 0x02: 0xFF ends the file */
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6[2];
    s32 unk8;
    s32 unkC;
    s32 pos[3];         /* 0x10 */
    u8 room;            /* 0x1C */
    u8 unk1D;
    u8 variant;         /* 0x1E */
    u8 unk1F;
    u8 unk20;
    s8 unk21;
    u8 unk22;
    u8 unk23;
    u8 unk24;
    u8 unk25;
    u8 unk26;
    u8 unk27[10];       /* 0x27 */
    u8 unk31;
    u8 unk32;
    u8 hpIndex;         /* 0x33 */
    u8 unk34[6];        /* 0x34 */
    u8 unk3A;
    u8 unk3B[6];        /* 0x3B */
    u8 unk41;
    u8 unk42;
    u8 unk43;
    u8 unk44;
    u8 unk45[3];        /* 0x45 */
    u8 unk48;
    u8 difficulties;    /* 0x49: a bit per difficulty */
    u8 unk4A;
    u8 unk4B;
    u8 unk4C[0x60 - 0x4C];
} EnemyRec;

typedef struct {
    s8 index;           /* 0x00 */
    u8 unk1;
    u8 type;            /* 0x02 */
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6[2];
    s32 unk8;
    s32 unkC;
    f32 pos[3];         /* 0x10 */
    s16 hp;             /* 0x1C */
    s16 hpMax;          /* 0x1E */
    u8 unk20;
    u8 unk21;
    u8 room;            /* 0x22 */
    u8 unk23[3];
    u8 unk26;           /* 0x26 */
    s8 unk27;
    u8 unk28;
    u8 unk29;
    u8 unk2A;
    u8 unk2B;
    u8 unk2C;
    u8 unk2D;
    u8 unk2E;
    u8 unk2F[10];       /* 0x2F */
    s8 unk39;
    s8 unk3A;
    u8 unk3B;
    s16 unk3C;          /* 0x3C */
    u8 unk3E[2];
    s8 unk40;           /* 0x40 */
    u8 unk41;
    s8 unk42;           /* 0x42 */
    u8 unk43;
    u8 unk44;
    s8 unk45;
    u8 unk46;
    u8 unk47;
    u8 unk48[6];        /* 0x48 */
    u8 unk4E[6];        /* 0x4E */
    u8 unk54;
    u8 unk55;
    u8 unk56;
    u8 unk57[3];        /* 0x57 */
    u8 unk5A;
    u8 unk5B;
    u8 unk5C;
    u8 unk5D;
    u8 unk5E[2];
} EnemySlot;            /* 0x60 */

/* What initialize_record_route_work fills in. */
typedef struct {
    u8 unk0[0x10];
    s16 unk10;          /* 0x10 */
    s16 unk12;          /* 0x12: a countdown */
    u8 unk14[2];
    s16 unk16;          /* 0x16 */
    u8 unk18;           /* 0x18 */
} EnemyPlace;
extern u8 gEnemySetTimer[0x100];
extern s8 **D_006FD570[];           /* by scenario: by model index: by unk5D: rooms (-1 ends) */
extern s16 D_006FD620[];        /* per enemy type */
extern s8 D_0048BF88[];
s8 find_nearest_route_point_index_for_neighbor_filters_candidate(f32 *pos, s8 a, s8 b, s8 c);
s8 sample_route_point_with_random_xz_jitter_and_endpoint_result_candidate(f32 *pos, s8 a, s8 b, s8 c, s8 d);
void write_record_pose(EnemyRec *e, f32 *pos, s32 a, s32 b, s8 c);
void initialize_record_route_from_integer_xyz(void);
u16 lookup_halfword_from_one_two_matching(s8 type, s16 room);

/* Returns the route list of an enemy slot's type and room for the current scenario, or NULL when there is none.
   Both games. */
s8 *lookup_record_route_sequence_for_type_bank_and_selector_candidate(EnemySlot *s) {
    u16 m = lookup_halfword_from_one_two_matching((s8)s->type, s->room);
    s8 **t;
    s8 *list;

    if (m == 0xFFFF) {
        return NULL;
    }
    t = (s8 **)D_006FD570[gOptions.scenario][m];
    if (t == NULL) {
        return NULL;
    }
    list = t[s->unk5D];
    if (list == NULL) {
        return NULL;
    }
    if (list[0] < 0) {
        return NULL;
    }
    return list;
}

/* Returns the position of a room in a list that ends at a negative value, or -1 when it is not in it.
   Both games. */
s8 find_signed_byte(s8 room, s8 *list) {
    s8 i;
    s8 r;

    i = 0;
    r = -1;
    for (; list[i] >= 0; i++) {
        if (room == list[i]) {
            r = i;
            break;
        }
    }
    return r;
}

/* The rooms either side of `at` in ring (out[0] before, out[2] after, out[1] o's own 0x22), with
   wrap-around and 0 meaning o's own.
   Both games. */
void build_previous_current_next_route_node(u8 *o, s8 *ring, s8 at, s8 *out) {
    s8 i;

    out[1] = o[0x22];
    i = at - 1;
    if (i < 0) {
        for (i = 0; ring[(s8)(s32)i] > 0; i++) {
        }
    }
    if ((out[0] = ring[(s8)(s32)i]) <= 0) {
        if (out[0] == 0) {
            out[0] = out[1];
        } else {
            out[0] = ring[(s8)(s32)i - 1];
        }
    }
    if ((out[2] = ring[at + 1]) <= 0) {
        if (out[2] == 0) {
            out[2] = out[1];
        } else {
            out[2] = ring[0];
        }
    }
}

/* Sets t's countdown (unk12) to ten times the slot's unk3C, or 150 when that is not positive.
   Both games. */
void seed_record_route_work_timer(EnemySlot *e, EnemyPlace *t) {
    s16 n = e->unk3C * 10;

    t->unk12 = n;
    if (n <= 0) {
        t->unk12 = 150;
    }
}

/* The slot's type's entry in D_006FD620.
   Both games. */
s16 read_record_type_route_wait_parameter_candidate(EnemySlot *e) {
    return D_006FD620[e->type];
}

/* Whether the slot's unk44 is 1.
   Both games. */
s8 test_record_byte44_equals_one(EnemySlot *e) {
    s8 r = 0;

    if (e->unk44 == 1) {
        r = 1;
    }
    return r;
}

/* Places t from record e: its unk10 and unk16 from the record's position and v (find_nearest_route_point_index_for_neighbor_filters_candidate,
   sample_route_point_with_random_xz_jitter_and_endpoint_result_candidate), its countdown, then write_record_pose.
   Both games. */
void initialize_record_route_work(EnemyRec *e, EnemyPlace *t, s32 a, s32 b, s8 *v, s32 c) {
    f32 pos[3];

    pos[0] = e->pos[0];
    pos[1] = e->pos[1];
    pos[2] = e->pos[2];
    t->unk10 = find_nearest_route_point_index_for_neighbor_filters_candidate(pos, v[1], v[2], v[0]);
    t->unk16 = sample_route_point_with_random_xz_jitter_and_endpoint_result_candidate(pos, v[1], v[2], v[0], (s8)t->unk10);
    seed_record_route_work_timer((EnemySlot *)e, t);
    write_record_pose(e, pos, a, b, (s8)c);
    t->unk18 = 0;
}

/* Sets t's unk18 from record e: 8 when its unk2E is 0; 0x14 or 0x15 (by test_record_byte44_equals_one) with bit
   0 of unk45, 0x16 with bit 1; otherwise 10 when D_0048BF88 is set, after initialize_record_route_from_integer_xyz.
   Both games. */
s32 initialize_record_route_work_phase_from_flags_candidate(EnemyRec *e, EnemyPlace *t) {
    if (e->unk27[7] == 0) {
        t->unk18 = 8;
    } else if (e->unk45[0] & 1) {
        if (test_record_byte44_equals_one((EnemySlot *)e)) {
            t->unk18 = 0x14;
        } else {
            t->unk18 = 0x15;
        }
    } else if (e->unk45[0] & 2) {
        t->unk18 = 0x16;
    } else {
        initialize_record_route_from_integer_xyz();
        if (D_0048BF88[0] != 0) {
            t->unk18 = 10;
        }
    }
    return 0;
}

/* Steps e's unk40 through list; back to 0 at a negative entry.
   Both games. */
void advance_record_route_cursor_and_wrap_at_negative_sentinel_candidate(EnemyRec *e, s8 *list) {
    e->unk3B[5]++;
    if (list[e->unk3B[5]] < 0) {
        e->unk3B[5] = 0;
    }
}

/* Whether record e has bit 0 of unk45, unk44 at 1 and its set's timer off (0xFF).
   Both games. */
s8 test_record_route_flag(EnemyRec *e) {
    s8 r = 0;

    if ((e->unk45[0] & 1) && e->unk44 == 1 && gEnemySetTimer[e->unk0[0]] == 0xFF) {
        r = 1;
    }
    return r;
}
