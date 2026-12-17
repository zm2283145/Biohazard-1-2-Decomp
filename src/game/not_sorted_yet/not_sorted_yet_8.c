// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > not sorted yet > not_sorted_yet_8.c */
/* GAME.BIN: the room's trigger areas (0xC4 bytes, 0x80 of them in pool D_003B2290 with free
   stack D_00386410), set up from the room data; each has a type (0-13) and 0x80 bytes of
   parameters whose layout depends on it. */

#include "common.h"
#include "ver.h"
#include "item.h"
#include "options.h"
#include "object.h"
#include "game.h"
#include "job.h"
#include "gamedecl.h"
#include "vu0.h"
#include "lift_zone.h"

#ifdef VERSION_F2
typedef struct Aot {
    s32 corner[4][2];   /* 0x00: x, z */
    s32 unk20[2];       /* 0x20 */
    struct Aot *prev;   /* 0x28 */
    struct Aot *next;   /* 0x2C */
    u8 type;            /* 0x30 */
    u8 unk31;           /* 0x31 */
    u8 unk32;           /* 0x32: D_006D6D60[type] */
    u8 unk33[0x3C - 0x33];
    u8 on;              /* 0x3C */
    u8 unk3D;           /* 0x3D */
    u8 unk3E;
    u8 num;             /* 0x3F: its number in the room data + 1 */
    union {
        s32 w[0x20];
        u16 h[0x40];
        u8 b[0x80];
    } p;                /* 0x40: parameters (p.w[0]: its index in the scene's tables) */
}
Aot;
#else
typedef struct Aot {
    s32 corner[4][2];   /* 0x00: x, z */
    s32 unk20[2];       /* 0x20 */
    struct Aot *prev;   /* 0x28 */
    struct Aot *next;   /* 0x2C */
    u8 type;            /* 0x30 */
    u8 unk31;           /* 0x31 */
    u8 unk32;           /* 0x32: D_006D6D60[type] */
    u8 unk33[0x3C - 0x33];
    u8 on;              /* 0x3C */
    u8 unk3D;           /* 0x3D */
    u8 unk3E;
    u8 num;             /* 0x3F: its number in the room data + 1 */
    union {
        s32 w[0x20];
        u16 h[0x40];
        u8 b[0x80];
    } p;                /* 0x40: parameters (p.w[0]: its index in the scene's tables) */
    u8 unkC0[4];
} Aot;
#endif                  /* 0xC4 */

typedef struct {
    s32 type;           /* 0x00 */
    s32 unk4;           /* 0x04 */
    u8 unk8[0x20];      /* 0x08 */
    u8 unk28[8];        /* 0x28 */
    u8 params[0x80];    /* 0x30 */
} AotDef;

typedef struct {
    s32 unk0;
    u32 n;              /* 0x4 */
    s32 offs[1];        /* 0x8 */
} AotFile;

/* (part of D_00470090) */
typedef struct {
    u8 unk0[0xB20];
    f32 mats[0x80][16];         /* 0xB20: per model (Aot p.w[3]) its matrix */
    u8 unk2B20[0x2E80 - 0x2B20];
    u8 flags[0x4730 - 0x2E80];  /* 0x2E80 */
    u8 entries[0x10][0x60];     /* 0x4730 */
} AotWork;

/* A kind-5 zone (a message where a player steps in) as collision_proxy_request_conditional sees it. */
typedef struct {
    u8 unk0[0x34];
    DrawObjFull *who;   /* 0x34 */
    u8 unk38[4];
    u8 on;              /* 0x3C */
    u8 unk3D[0x50 - 0x3D];
    u16 msg;            /* 0x50 */
    u16 flag;           /* 0x52: 0xFFFF none; 0x8000 | flag, 0x4000 | item, or an event flag */
    u16 msg2;           /* 0x54: when the flag is set */
    u16 arg;            /* 0x56 */
    u8 snd;             /* 0x58: 0xFF none */
    u8 mask;            /* 0x59: characters with their own message */
    u16 msgBy[8];       /* 0x5A */
    s16 max;            /* 0x6A: messages that follow on each time (0: one) */
    s16 count;          /* 0x6C */
    u8 once;            /* 0x6E */
    u8 unk6F;
    s32 val;            /* 0x70 */
    s32 mode;           /* 0x74: -1 none, 0 EvFlag_PutAsOurs, 1 PlayerFlag_Put */
} ZoneMsg;

/* A kind-3 zone (a sound where a player steps in) as collision_proxy_set_policy_selected_flag sees it. */
typedef struct {
    u8 unk0[0x34];
    DrawObjFull *who;   /* 0x34 */
    u8 unk38[0x40 - 0x38];
    s32 snd;            /* 0x40: (low 9 bits) */
    s32 mode;           /* 0x44: 0 EvFlag_PutAsOurs, 1 PlayerFlag_Put (ours, or for all), 2 and a message, 3 both */
    s32 unk48;
    s32 test;           /* 0x4C: 1 the player number is (or isn't) val, 2 the character, 3 online and not
                           ours, 4 ours */
    s32 val;            /* 0x50 */
    s32 not;            /* 0x54 */
    u16 msg;            /* 0x58: 0xFFFF none */
} ZoneSnd;

/* A door's trigger zone (an Aot of kind 5) as collision_proxy_classify_kind_zero_room_mask_contact_and_publish_target_candidate reads it. */
typedef struct {
    u8 unk0[0x34];
    DrawObjFull *who;   /* 0x34: who stepped in */
    u8 unk38[6];
    u8 kind;            /* 0x3E: the kind of who (5: a player opening it, 2 with a key, 6 ...) */
    u8 unk3F;
    s32 id;             /* 0x40: the door's switch */
    s32 room2;          /* 0x44: the room on the other side */
    s32 id2;            /* 0x48: its switch there */
    s32 model;          /* 0x4C: whose matrix (D_00470090.mats) */
    s32 unk50;
    s32 type;           /* 0x54: the door's type (D_0023A8F0, D_006D7600) */
    s32 dir;            /* 0x58 */
    s32 unk5C;
    s32 state;          /* 0x60: 0-3 */
    s16 lock;           /* 0x64: what's left to open it (kind 6) */
    s16 unk66;
    u16 sound;          /* 0x68 */
    u16 unk6A;
    s32 key;            /* 0x6C: the item that opens it (-2: none) */
    u8 unk70[2];
    u8 linked;          /* 0x72: the other side follows */
    s8 call;            /* 0x73: (1) set_missing_session_flag when gone through */
    u16 callArg;        /* 0x74 */
} DoorZone;

#define DOOR_SEEN(z) \
    if (is_locally_controlled_actor(o) != 0) { \
        func_00590B40(1); \
        D_0048AFB0[D_00306590.unk1C][1] |= (u16)(1 << (z)->id); \
    }

extern Aot *D_00386410[0x80];   /* the free ones */
extern Aot *D_0023BD8C;         /* the list's first */
extern Aot *D_0023BD90;         /* its last */
extern u8 D_006D6D60[];         /* per type */
extern AotWork D_00470090;
extern f32 D_0047092C[];
extern s8 D_0048BF88[];
extern f32 D_006D6CF0[];        /* draw distances */
extern void (*D_006D6D00[])(Aot *a);   /* per type */
extern void (*D_006D6D40[])(Aot *a);   /* per type & 0x7F, for types with 0x80 */
extern DrawObjFull D_00476DD0[];
extern void (*D_006D67BC[])(Job *j);
extern void (*D_006D67C0[])(Job *j);
extern f32 D_006D7600[][3];     /* per door type: where to stand (this side) */
extern f32 D_006D7630[][3];     /* the same, for 0x1A / 0x29 */
extern f32 D_006D7660[][3];     /* the other side's */
extern f32 D_006D7690[][3];
extern u32 D_0048AD90[];
extern u32 D_0048AC10[][0x10];

void *memset(void *p, s32 c, u32 n);
void *memcpy(void *d, const void *s, u32 n);
Aot *create_type84_proxy(Aot *a);
Aot *create_inactive_type85_proxy(Aot *a);
void reset_collision_proxy_type_five_contact_status_fields_candidate(Aot *a);
void reproject_only_proxy_corners_one(Aot *a);
void func_00590D90(AotFile *f);
void func_00340560(f32 *out, const f32 *a, const f32 *b);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
s32 is_locally_controlled_actor(DrawObjFull *o);
void Map_ShowLevel(s32 n);
s32 test_byte_bank_flag_unbounded(u16 id);
void set_bounded_byte_bank_flag(u16 id);
void install_callback_record_in_mode_selected_bank_without_clearing_payload_candidate(u8 slot, u8 kind, void (*fn)(Job *j), u8 player);
void EvFlag_PutAsOurs(s32 id, s32 arg);
void PlayerFlag_Put(s32 id, s32 arg, s32 arg2);
void request_mode0_spk_text_with_explicit_lifetime_priority_and_zero_delay(u16 msg, s32 a, s32 b);
void publish_selected_notification_ID_duration_and_active_record_candidate(u8 a, u16 b);
void collision_proxy_set_policy_selected_flag(ZoneSnd *z);
void collision_proxy_request_conditional(ZoneMsg *z);
void set_room_flag_channel_two(u8 room, u8 id, s32 v);
void route_eight_byte_type_seven_three(u8 room, u8 id, s32 v);
s32 select_object_scene_program_code(u8 model, s32 a);
s16 random_content_value_by_difficulty(s16 a, u8 item);
void request_mode2_spk_text(s32 a, s32 b, s32 c);
void request_mode0_spk_text_with_explicit_delay_lifetime_and_priority(s32 id, s32 a, s32 b, s32 c);
void func_00590B40(s32 a);
void consume_matching_primary_inventory(DrawObjFull *o, u16 item);
void set_missing_session_flag(s32 a, s32 b);
void request_bank1_sound_no_owner(void *p, s32 a);
Aot *func_00590BF0(s32 a);

/* Takes zone a out of the list (prev at 0x28 towards D_0023BD90's end) into the free ones;
   0 if those are full. */
s32 func_00590CC0(Aot *a) {
    if (D_0023BD88 == 0x80) {
        return 0;
    }
    D_00386410[D_0023BD88] = a;
    D_0023BD88++;
    if (D_0023BD90 == a) {
        if (a->prev == NULL) {
            D_0023BD8C = NULL;
            D_0023BD90 = NULL;
        } else {
            a->prev->next = NULL;
            D_0023BD90 = a->prev;
        }
        return 1;
    }
    if (D_0023BD8C == a) {
        if (a->next == NULL) {
            D_0023BD8C = NULL;
            D_0023BD90 = NULL;
        } else {
            a->next->prev = NULL;
            D_0023BD8C = a->next;
        }
        return 1;
    }
    a->next->prev = a->prev;
    a->prev->next = a->next;
    return 1;
}

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_f2.c. */
/* Whether pos (100 up) is within draw distance range of the camera; never while D_0048BF88. */
s8 func_005902F0(f32 *pos, s8 range) {
    Vec3 p;

    if (D_0048BF88[0] != 0) {
        return 0;
    }
    p = *(Vec3 *)pos;
    p.y += 100.0f;
    return flvecCalcDistance(&p.x, D_00306338) < D_006D6CF0[range];
}

/* A new (cleared) area, put first in the list (last when at is 0); NULL when none is free. */
Aot *func_00590BF0(s32 at) {
    Aot *a;

    if (D_0023BD88 == 0) {
        return NULL;
    }
    D_0023BD88--;
    a = D_00386410[D_0023BD88];
    memset(a, 0, sizeof(Aot));
    if (D_0023BD90 == NULL) {
        D_0023BD8C = a;
        D_0023BD90 = a;
        a->next = NULL;
        a->prev = NULL;
    } else if (at == 0) {
        a->prev = D_0023BD90;
        a->next = NULL;
        D_0023BD90->next = a;
        D_0023BD90 = a;
    } else {
        a->prev = NULL;
        a->next = D_0023BD8C;
        D_0023BD8C->prev = a;
        D_0023BD8C = a;
    }
    return a;
}

/* Sets up the room's areas from f; their states come from the room script's first table. */
#ifdef NON_MATCHING /* first draft; 123 instructions differ (original: 216) */
void func_00590D90(AotFile *f) {
    u32 i = 0;
    u32 n = f->n;
    u8 *st = *(u8 **)(D_00306590.script + 0x8000);
    s32 *off = f->offs;
    AotDef *d;
    Aot *a;

    for (; i < n; i++, off++) {
        d = (AotDef *)((u8 *)f + *off);
        a = func_00590BF0(0);
        a->type = d->type;
        a->unk31 = d->unk4;
        a->unk3D = 0;
        a->num = i + 1;
        a->unk32 = D_006D6D60[d->type];
        memcpy(a->corner, d->unk8, 0x20);
        memcpy(a->unk20, d->unk28, 8);
        memcpy(&a->p, d->params, 0x80);
        switch (d->type) {
        case 0:
            a->p.w[3] = st[a->p.w[0]];                  /* 0x4C */
            D_00470090.flags[a->p.w[3]] = a->p.w[7];    /* 0x5C */
            a->p.h[0x14] = 0xFFFF;                      /* 0x68 */
            a->on = 1;
            a->p.w[0xB] = -1;                           /* 0x6C */
            D_00470090.entries[a->p.w[0]][0x14] = d->type;
            create_type84_proxy(a);
            break;
        case 1:
            a->on = 1;
            a->p.h[0x23] = 0xFFFF;                      /* 0x86 */
            if (a->p.w[0xB] == 8 || a->p.w[0xB] == 7 || a->p.w[0xB] == 0) {
                a->p.w[0xA] = (u16)(a->p.w[6] - 0x8000);  /* 0x68 from 0x58 */
            }
            break;
        case 2:
            a->p.w[1] = st[a->p.w[0]];                  /* 0x44 */
            a->p.h[0x14] = 0xFFFF;
            D_00470090.flags[a->p.w[1]] = a->p.w[5];    /* 0x54 */
            a->p.w[0xB] = -1;
            D_00470090.entries[a->p.w[0]][0x14] = d->type;
            create_inactive_type85_proxy(a);
            a->on = 1;
            break;
        case 3:
            a->on = 0;
            a->p.h[0xC] = 0xFFFF;                       /* 0x58 */
            break;
        case 4:
            a->on = 0;
            a->p.w[0xA] = -1;                           /* 0x68 */
            break;
        case 5:
            reset_collision_proxy_type_five_contact_status_fields_candidate(a);
            break;
        case 6:
            a->on = 1;
            a->p.w[8] = st[a->p.w[0] + 0x20];           /* 0x60 */
            reproject_only_proxy_corners_one(a);
            break;
        case 7:
            a->on = 1;
            if (a->p.w[3] == 0x21) {
                a->p.w[0xE] = st[a->p.w[0]];            /* 0x78 */
            } else {
                a->p.w[0xE] = st[a->p.w[0] + 0x20];
            }
            switch (a->p.w[3]) {
            case 2:
            case 3:
            case 4:
            case 0xD:
            case 0xE:
                D_00470090.flags[a->p.w[0xE]] = a->p.w[0xD];  /* 0x74 */
                break;
            }
            break;
        case 8:
            a->on = 0;
            break;
        case 10:
            D_0047092C[0] = a->unk20[1];
            a->on = 0;
            break;
        case 11:
        case 12:
        case 13:
            a->on = 0;
            break;
        }
    }
}
#endif

/* For a door-like area a (type 0, on model p.w[3]): a new type 0x84 area, the same box in the
   model's frame with its two corners nearest the model's plane pushed half its depth out and
   the other two four depths in. */
#ifdef NON_MATCHING   /* first draft: same length, registers and stack differ */
Aot *create_type84_proxy(Aot *a) {
    f32 r[16];
    f32 loc[4][3];
    f32 p[4];
    f32 v[4];
    f32 t[4];
    Aot *c;
    u32 i;
    u8 i0;
    u8 i1;
    f32 best;
    f32 depth;
    f32 far;
    f32 near;

    c = func_00590BF0(0);
    if (c == NULL) {
        return c;
    }
    c->type = 0x84;
    c->unk31 = 1;
    c->unk3D = 0;
    c->unk32 = a->unk32;
    flmatGetTrans(t, D_00470090.mats[a->p.w[3]]);
    flmatInvert(r, D_00470090.mats[a->p.w[3]]);
    for (i = 0; i < 4; i++) {
        v[0] = a->corner[i][0];
        v[1] = 0.0f;
        v[2] = a->corner[i][1];
        func_00340560(v, v, t);
        flvecApplyMat33(p, v, r);
        loc[i][0] = p[0];
        loc[i][1] = p[1];
        loc[i][2] = p[2];
    }
    i1 = 0xFF;
    i0 = i1;
    best = 10000;
    for (i = 0; i < 4; i++) {
        if (i0 != i) {
            f32 d = flAbs(loc[i][2]);

            if (!(best <= d)) {
                best = d;
                i0 = i;
            }
        }
    }
    best = 10000;
    for (i = 0; i < 4; i++) {
        if (i0 != i && i1 != i) {
            f32 d = flAbs(loc[i][2]);

            if (!(best <= d)) {
                best = d;
                i1 = i;
            }
        }
    }
    depth = 40.0f;
    for (i = 0; i < 4; i++) {
        p[0] = loc[i][0];
        p[1] = loc[i][1];
        p[2] = loc[i][2];
        if (i0 != i && i1 != i) {
            depth = p[2] - loc[i0][2];
            break;
        }
    }
    far = -4.0f * depth;
    near = 0.5f * depth;
    for (i = 0; i < 4; i++) {
        p[0] = loc[i][0];
        p[1] = loc[i][1];
        p[2] = loc[i][2];
        if (i0 != i && i1 != i) {
            p[2] = far + loc[i0][2];
        } else {
            p[2] = near + loc[i0][2];
        }
        flvecApplyMat33(v, p, D_00470090.mats[a->p.w[3]]);
        func_003404F0(p, t, v);
        c->corner[i][0] = p[0];
        c->corner[i][1] = p[2];
    }
    c->unk20[0] = a->unk20[0];
    c->unk20[1] = a->unk20[1];
    memset(&c->p, 0, sizeof(c->p));
    c->p.w[0] = (s32)a;
    c->on = 1;
    return c;
}
#endif

/* For a type 2 area a (on model p.w[1], unless p.w[4] is set): a new type 0x85 area (off), the
   box made 120 deep across the model's plane. */
#pragma push

#pragma optimization_level 4

Aot *create_inactive_type85_proxy(Aot *a) {
    f32 t[4];
    f32 v[4];
    f32 p[4];
    f32 r[16];
    Aot *c;
    u32 i;

    if (a->p.w[4] != 0) {
        return NULL;
    }
    c = func_00590BF0(0);
    if (c == NULL) {
        return c;
    }
    c->type = 0x85;
    c->unk31 = 1;
    c->unk3D = 0;
    c->unk32 = a->unk32;
    flmatGetTrans(t, D_00470090.mats[a->p.w[1]]);
    flmatInvert(r, D_00470090.mats[a->p.w[1]]);
    for (i = 0; i < 4; i++) {
        v[0] = a->corner[i][0];
        v[1] = 0.0f;
        v[2] = a->corner[i][1];
        func_00340560(v, v, t);
        flvecApplyMat33(p, v, r);
        if (i == 1 || i == 2) {
            p[2] = 60.0f;
        } else {
            p[2] = -60.0f;
        }
        flvecApplyMat33(v, p, D_00470090.mats[a->p.w[1]]);
        func_003404F0(p, t, v);
        c->corner[i][0] = p[0];
        c->corner[i][1] = p[2];
    }
    c->unk20[0] = a->unk20[0];
    c->unk20[1] = a->unk20[1];
    memset(&c->p, 0, sizeof(c->p));
    c->p.w[0] = (s32)a;
    c->on = 0;
    return c;
}

#pragma pop

/* Type 5: starts off. */
void reset_collision_proxy_type_five_contact_status_fields_candidate(Aot *a) {
    a->on = 0;
    a->p.b[0x2E] = 0;           /* 0x6E */
    a->p.h[8] = 0;              /* 0x50 */
    a->p.h[9] = 0xFFFF;         /* 0x52 */
    a->p.b[VER(0x19, 0x2D)] = 0;           /* 0x59 */
    a->p.h[VER(0x15, 0x14)] = 0;           /* 0x6A */
    a->p.h[VER(0x16, 0x15)] = 0;           /* 0x6C */
    a->p.w[0xD] = -1;           /* 0x74 */
    a->p.b[VER(0x18, 0x2C)] = 0xFF;        /* 0x58 */
    a->p.h[0xB] = 0;            /* 0x56 */
}

/* Type 6: corners 1 and 2 taken through model p.w[8]'s matrix (from its frame). */
void reproject_only_proxy_corners_one(Aot *a) {
    f32 t[4];
    f32 v[4];
    f32 p[4];
    f32 r[16];
    u32 i;

    flmatGetTrans(t, D_00470090.mats[a->p.w[8]]);
    flmatInvert(r, D_00470090.mats[a->p.w[8]]);
    for (i = 1; i <= 2; i++) {
        v[0] = a->corner[i][0];
        v[1] = 0.0f;
        v[2] = a->corner[i][1];
        func_00340560(v, v, t);
        flvecApplyMat33(p, v, r);
        flvecApplyMat33(v, p, D_00470090.mats[a->p.w[8]]);
        func_003404F0(p, t, v);
        a->corner[i][0] = p[0];
        a->corner[i][1] = p[2];
    }
}

/* A new item area (type 0x80): footprint c, heights top/bottom, for item slot index. */
Aot *create_active_type80_proxy(s32 index, s32 (*c)[2], s32 top, s32 bottom) {
    Aot *a = func_00590BF0(0);

    if (a == NULL) {
        return a;
    }
    a->type = 0x80;
    a->unk31 = 0;
    a->unk3D = 0;
    a->unk32 = 3;
    memcpy(a->corner, c, 0x20);
    a->unk20[0] = top;
    a->unk20[1] = bottom;
    memset(&a->p, 0, sizeof(a->p));
    a->p.w[0] = index;
    a->on = 1;
    a->p.h[5] = 0xFFFF;
    return a;
}

/* A room object's own area (type 0x81). */
Aot *create_active_type81_proxy(ItemObj *o, s32 (*c)[2], s32 bottom, s32 top) {
    Aot *a = func_00590BF0(0);

    if (a == NULL) {
        return a;
    }
    a->type = 0x81;
    a->unk31 = 7;
    a->unk3D = 0;
    a->unk32 = 1;
    memcpy(a->corner, c, 0x20);
    a->unk20[0] = bottom;
    a->unk20[1] = top;
    memset(&a->p, 0, sizeof(a->p));
    a->p.b[4] = o->index;
    a->p.w[0] = (s32)o;
    a->on = 1;
    return a;
}

/* A room object's side area (type 0x82; side 0 or 1). */
Aot *create_active_type82_proxy(ItemObj *o, s32 (*c)[2], s32 bottom, s32 top, s32 side) {
    Aot *a = func_00590BF0(0);

    if (a == NULL) {
        return a;
    }
    a->type = 0x82;
    a->unk31 = 0;
    a->unk3D = 0;
    a->unk32 = 1;
    memcpy(a->corner, c, 0x20);
    a->unk20[0] = bottom;
    a->unk20[1] = top;
    memset(&a->p, 0, sizeof(a->p));
    a->p.b[4] = o->index;
    a->p.b[5] = side;
    a->p.w[0] = (s32)o;
    a->on = 1;
    return a;
}

/* The area on top of a room object (type 0x83). */
Aot *create_active_type83_proxy(ItemObj *o, s32 (*c)[2], s32 bottom, s32 top) {
    Aot *a = func_00590BF0(0);

    if (a == NULL) {
        return a;
    }
    a->type = 0x83;
    a->unk31 = 0;
    a->unk3D = 1;
    a->unk32 = 1;
    memcpy(a->corner, c, 0x20);
    a->unk20[0] = bottom;
    a->unk20[1] = top;
    memset(&a->p, 0, sizeof(a->p));
    a->p.b[4] = o->index;
    a->p.w[0] = (s32)o;
    a->on = 1;
    return a;
}

/* Runs the zone's per-type function. */
void dispatch_linked_collision_proxy_callback_from_type_high_bit_candidate(Aot *a) {
    if (a->type & 0x80) {
        D_006D6D40[a->type & 0x7F](a);
        return;
    }
    D_006D6D00[a->type](a);
}

/* A kind-3 zone stepped in: its sound (and message), for whom it's meant. */
#ifdef NON_MATCHING   /* registers: z and o swapped (s1/s2) */
void collision_proxy_set_policy_selected_flag(ZoneSnd *z) {
    DrawObjFull *o = z->who;
    s32 id;

    if (o->type != 0) {
        return;
    }
    id = z->snd & 0x1FF;
    switch (z->test) {
    case 0:
        break;
    case 1:
        if ((o->kind != z->val) != z->not) {
            return;
        }
        break;
    case 2:
        if ((o->unkB98 != z->val) != z->not) {
            return;
        }
        break;
    case 3:
        if (!is_idle()) {
            return;
        }
        if (is_locally_controlled_actor(o)) {
            return;
        }
        break;
    case 4:
        if (!is_locally_controlled_actor(o)) {
            return;
        }
        break;
    }
    switch (z->mode) {
    case 0:
        EvFlag_PutAsOurs(id, 1);
        break;
    case 1:
        if (is_idle() == 1) {
            PlayerFlag_Put(id, 1, o->kind);
        } else if (is_locally_controlled_actor(o)) {
            PlayerFlag_Put(id, 1, 0);
        }
        break;
    case 2:
        EvFlag_PutAsOurs(id, 1);
        if (z->msg != 0xFFFF && is_locally_controlled_actor(o)) {
            request_mode0_spk_text_with_explicit_lifetime_priority_and_zero_delay(z->msg, 0x3C, 4);
        }
        break;
    case 3:
        if (is_idle() == 1) {
            PlayerFlag_Put(id, 1, o->kind);
        } else if (is_locally_controlled_actor(o)) {
            PlayerFlag_Put(id, 1, 0);
        }
        if (z->msg != 0xFFFF && is_locally_controlled_actor(o)) {
            request_mode0_spk_text_with_explicit_lifetime_priority_and_zero_delay(z->msg, 0x3C, 4);
        }
        break;
    }
}
#endif

/* A kind-5 zone stepped in: its message (by flag, item or event; per character; following
   ones), a sound, and its value. */
#ifdef NON_MATCHING   /* first draft: the player index's dead else, the count's sign extension, branch layout */
void collision_proxy_request_conditional(ZoneMsg *z) {
    DrawObjFull *o = z->who;
    u16 msg;
    u8 kind;
    s32 p;

    if (o->type != 0) {
        return;
    }
    if (is_locally_controlled_actor(o) == 0) {
        return;
    }
    kind = D_00476DD0[D_0048BF60.unk1D].unkB98;
    msg = z->msg;
    p = 0;
    if (is_idle() == 1) {
        p = o->kind;
    }
    if (z->flag != 0xFFFF) {
        if (z->flag & 0x8000) {
            if (Map_IsLevelShown(z->flag & 0x3FFF) != 0) {
                msg = z->msg2;
            } else {
                Map_ShowLevel(z->flag & 0x3FFF);
            }
        } else if (z->flag & 0x4000) {
            if (D_0048AEA9[0] >= 8) {
                return;
            }
            install_callback_record_in_mode_selected_bank_without_clearing_payload_candidate(8, 8, D_006D67C0[0], o->kind);
            D_00387670[p][8].args[0] = z->flag & 0x3FFF;
            D_00387670[p][8].args[1] = (s32)z;
            return;
        } else if (test_byte_bank_flag_unbounded(z->flag) != 0) {
            msg = z->msg2;
        } else {
            install_callback_record_in_mode_selected_bank_without_clearing_payload_candidate(8, 7, D_006D67BC[0], o->kind);
            D_00387670[p][8].args[0] = z->flag;
            D_00387670[p][8].args[1] = msg;
            set_bounded_byte_bank_flag(z->flag);
            return;
        }
    }
    if (z->mask != 0) {
        if (!(z->mask & (1 << kind))) {
            return;
        }
        msg = z->msgBy[kind];
    }
    if (z->mode != -1 && z->count >= z->max) {
        if (z->mode == 0) {
            EvFlag_PutAsOurs(z->val, 1);
        } else if (z->mode == 1) {
            if (is_idle() == 1) {
                PlayerFlag_Put(z->val, 1, o->kind);
            } else {
                PlayerFlag_Put(z->val, 1, 0);
            }
        }
    }
    if (z->max != 0) {
        msg += z->count;
        if (z->count < z->max) {
            z->count++;
        } else {
            z->count = z->max;
        }
    }
    if (z->flag != 0xFFFF) {
        request_mode0_spk_text_with_explicit_lifetime_priority_and_zero_delay(msg, 0x3C, 2);
    } else {
        request_mode0_spk_text_with_explicit_lifetime_priority_and_zero_delay(msg, 0x3C, 4);
    }
    if (z->snd != 0xFF) {
        publish_selected_notification_ID_duration_and_active_record_candidate(z->snd, z->arg);
    }
    if (z->once != 0) {
        z->on = 0;
    }
}
#endif

#ifdef NON_MATCHING   /* first draft (1044 instructions) */

/* Someone at a door (zone z): what it says (o->unkAB9, the message), whether it opens
   (o->unkAB8), where to stand to go through (o->unkABC, heading unkAC8), and the room flags. */
void collision_proxy_classify_kind_zero_room_mask_contact_and_publish_target_candidate(DoorZone *z) {
    DrawObjFull *o = z->who;
    f32 v[4];
    f32 m[4];
    u16 room;
    s32 bit;

    switch (o->type) {
    case 0:
        if (z->state == 2) {
            if (D_00470090.entries[z->id][1] == 1) {
                return;
            }
        } else {
            if (D_00470090.entries[z->id][1] != 0) {
                return;
            }
            if (D_0048AFB0[D_00306590.unk1C][2] & (1 << z->id)) {
                return;
            }
        }
        o->unkAD0 = z->id;
        if (z->kind == 5) {
            if (o->kind != D_0048BF60.unk1D || z->state != 0) {
                return;
            }
            if (D_00470090.entries[z->id][1] != 0) {
                return;
            }
            if (D_0048AFB0[D_00306590.unk1C][3] & (1 << z->id)) {
                return;
            }
            o->unkAB8 = 1;
            o->unkAD1 = 0xFF;
            o->unkAB9 = D_0023A8F0[z->type] + 0x18;
            if (!(D_0048AFB0[D_00306590.unk1C][5] & (1 << z->id))) {
                FlagWord_SetTold(D_00306590.unk1C, z->id, 3);
                FlagWord_SetTold(z->room2, z->id2, 3);
            }
            D_00476DC5[D_0048BF60.unk1D] = 1;
            if (is_locally_controlled_actor(o) != 0) {
                D_0048AFB0[D_00306590.unk1C][1] |= (u16)(1 << z->id);
            }
            goto stand;
        }
        room = D_00306590.unk1C;
        bit = 1 << z->id;
        if (D_0048AFB0[room][0] & bit) {
            /* open */
            if (z->state != 0) {
                o->unkAB9 = 0;
            } else {
                switch (z->kind) {
                case 2: {
                    u16 it = D_003967D0[o->unkC82].unk6;
                    if (it >= 0x19E && it < 0x1A2) {
                        o->unkAB9 = D_0023A8F0[z->type] + 0x21;
                        o->unkAB8 = 1;
                        z->lock = 200;
                        if (is_locally_controlled_actor(o) != 0) {
                            D_0048AFB0[D_00306590.unk1C][1] |= (u16)(1 << z->id);
                        }
                        clear_gameplay_ui_owner_gate_and_close_candidate();
                        o->unkABA = 0;
                        goto msg;
                    }
                    if (z->key == it) {
                        if (is_locally_controlled_actor(o) != 0) {
                            func_00590B40(1);
                            request_mode2_spk_text(2, 0x28, 0x3C);
                            D_0048AFB0[D_00306590.unk1C][1] |= (u16)(1 << z->id);
                        }
                        o->unkAB9 = D_0023A8F0[z->type] + 3;
                        o->unkAB8 = 1;
                        FlagWord_ClearTold(D_00306590.unk1C, z->id, 0);
                        if (z->linked != 0) {
                            FlagWord_ClearTold(z->room2, z->id2, 0);
                        }
                        consume_matching_primary_inventory(o, z->key);
                        clear_gameplay_ui_owner_gate_and_close_candidate();
                    } else {
                        o->unkAB9 = 0;
                    }
                    break;
                }
                case 6:
                    if (z->lock == 0) {
                        break;
                    }
                    if (!(D_0048AFB0[room][5] & bit)) {
                        z->lock -= random_content_value_by_difficulty(z->unk66, o->unkC82);
                    }
                    if (z->lock <= 0) {
                        o->unkAB9 = D_0023A8F0[z->type] + 0x25;
                        FlagWord_ClearTold(D_00306590.unk1C, z->id, 0);
                        if (is_locally_controlled_actor(o) != 0) {
                            request_mode2_spk_text(2, 0x28, 0x3C);
                        }
                        if (z->linked != 0) {
                            FlagWord_ClearTold(z->room2, z->id2, 0);
                        }
                        o->unkAB8 = 1;
                    } else {
                        o->unkAB9 = D_0023A8F0[z->type] + 0x23;
                        o->unkAB8 = 0;
                        request_bank1_sound_no_owner((u8 *)*(void **)((u8 *)o->model + 0x85C) + 0x30, select_object_scene_program_code((u8)z->model, 1));
                    }
                    break;
                default:
                    DOOR_SEEN(z);
                    if (z->key == -2) {
                        o->unkAB9 = D_0023A8F0[z->type] + 9;
                        if (is_locally_controlled_actor(o) != 0) {
                            request_mode2_spk_text(2, 0x28, 0x3C);
                        }
                        FlagWord_ClearTold(D_00306590.unk1C, z->id, 0);
                        if (z->linked != 0) {
                            FlagWord_ClearTold(z->room2, z->id2, 0);
                        }
                    } else {
                        o->unkAB9 = D_0023A8F0[z->type] + 5;
                        if (is_locally_controlled_actor(o) != 0) {
                            if (z->sound != 0xFFFF) {
                                request_mode0_spk_text_with_explicit_delay_lifetime_and_priority(z->sound, 0x14, 0x28, 3);
                            }
                            func_00590B40(1);
                            D_0048AFB0[D_00306590.unk1C][1] |= (u16)(1 << z->id);
                        }
                    }
                    o->unkAB8 = 1;
                    break;
                }
            }
            o->unkABA = 0;
            goto msg;
        }
        /* closed */
        if (z->kind == 2 || z->kind == 6) {
            return;
        }
        switch (z->state) {
        case 0:
            DOOR_SEEN(z);
            if (D_0048AFB0[D_00306590.unk1C][3] & (1 << z->id)) {
                o->unkAB9 = D_0023A8F0[z->type] + 0x27;
                if (is_locally_controlled_actor(o) != 0) {
                    request_mode2_spk_text(1, 0x28, 0x3C);
                }
            } else {
                o->unkAB9 = D_0023A8F0[z->type] + 1;
                FlagWord_ClearTold(D_00306590.unk1C, z->id, 3);
                FlagWord_ClearTold(z->room2, z->id2, 3);
                if (o->kind == D_0048BF60.unk1D) {
                    o->unkABA = 1;
                }
            }
            break;
        case 1:
            DOOR_SEEN(z);
            o->unkACC = 168.0f;
            o->unkAB9 = 0x1A;
            o->unkABA = 1;
            break;
        case 2:
            if (D_00470090.entries[z->id][1] == 0) {
                route_eight_byte_type_seven_three(room, z->id, 1);
                set_room_flag_channel_two(D_00306590.unk1C, z->id, 1);
                route_eight_byte_type_seven_three(z->room2, z->id2, 1);
                o->unkAB9 = 0x1D;
            } else {
                route_eight_byte_type_seven_three(room, z->id, 0);
                set_room_flag_channel_two(D_00306590.unk1C, z->id, 0);
                route_eight_byte_type_seven_three(z->room2, z->id2, 0);
                o->unkAB9 = 0x1E;
            }
            break;
        case 3:
            DOOR_SEEN(z);
            o->unkACC = 168.0f;
            o->unkAB9 = 0x29;
            o->unkABA = 1;
            break;
        default:
            return;
        }
        o->unkAB8 = 1;
        o->unkAD1 = 0xFF;
        if (o->unkABA != 0 && is_locally_controlled_actor(o) != 0) {
            D_0048BF60.unk35 = z->id2;
            D_0048BF60.unk37 = 1;
            D_00306590.unk20 = D_00306590.scenario;
            D_00306590.unk22 = z->room2;
        }
    stand:
    msg:
        flmatGetTrans(v, D_00470090.mats[z->model]);
        if (o->unkAB9 == 0x1A || o->unkAB9 == 0x29) {
            flvecApplyMat33(m, D_006D7630[z->type], D_00470090.mats[z->model]);
        } else {
            flvecApplyMat33(m, D_006D7600[z->type], D_00470090.mats[z->model]);
        }
        if (z->call == 1 && o->unkABA == 1) {
            z->call = -1;
            set_missing_session_flag((z->callArg & 0xF000) >> 12, z->callArg & 0x1FF);
        }
        break;
    case 1:
        if (D_00470090.entries[z->id][1] != 0) {
            return;
        }
        o->unkAD0 = z->id;
        o->unkAD1 = 0xFF;
        if (D_0048AFB0[D_00306590.unk1C][0] & (1 << z->id)) {
            o->unkAB9 = D_0023A8F0[z->type] + 5;
            o->unkABA = 0;
        } else {
            o->unkAB9 = D_0023A8F0[z->type] + 1;
            ((u8 *)o)[0x102D] = z->id2;
            ((u8 *)o)[0x115C] = z->room2;
            o->unkABA = 1;
        }
        flmatGetTrans(v, D_00470090.mats[z->model]);
        if (o->unkAB9 == 0x1A || o->unkAB9 == 0x29) {
            flvecApplyMat33(m, D_006D7630[z->type], D_00470090.mats[z->model]);
        } else {
            flvecApplyMat33(m, D_006D7600[z->type], D_00470090.mats[z->model]);
        }
        o->unkAB8 = 1;
        break;
    case 2: {
        u8 e = D_00470090.entries[z->id][1];

        if (e == 2) {
            o->unkAB9 = 7;
            o->unkAB8 = 1;
            flmatGetTrans(v, D_00470090.mats[z->model]);
            if (o->kind == 0x29 || o->kind == 0x16 || o->kind == 1) {
                flvecApplyMat33(m, D_006D7660[z->type], D_00470090.mats[z->model]);
            }
            break;
        }
        if (e == 1) {
            return;
        }
        if (e != 0) {
            break;
        }
        bit = 1 << z->id;
        room = D_00306590.unk1C;
        if (D_0048AFB0[room][0] & bit) {
            o->unkAB9 = D_0023A8F0[z->type] + 0x27;
        } else {
            switch (z->state) {
            default:
                return;
            case 0:
                if (D_0048AFB0[room][2] & bit) {
                    o->unkAB9 = 7;
                } else if (D_0048AFB0[room][3] & bit) {
                    o->unkAB9 = D_0023A8F0[z->type] + 0x27;
                } else {
                    o->unkAB9 = D_0023A8F0[z->type] + 1;
                }
                break;
            case 1:
                o->unkACC = 168.0f;
                o->unkAB9 = 0x1A;
                break;
            case 2:
                break;
            case 3:
                o->unkACC = 168.0f;
                o->unkAB9 = 0x29;
                break;
            }
        }
        flmatGetTrans(v, D_00470090.mats[z->model]);
        if (o->kind == 0x29 || o->kind == 0x16 || o->kind == 1) {
            if (o->unkAB9 == 0x27 || o->unkAB9 == 0x28) {
                flvecApplyMat33(m, D_006D7690[z->id2], D_00470090.mats[z->room2]);
            } else {
                flvecApplyMat33(m, D_006D7660[z->id2], D_00470090.mats[z->room2]);
            }
        }
        o->unkAB8 = 1;
        break;
    }
    }
    func_003404F0(o->unkABC, v, m);
    o->unkAC8 = (u16)(z->dir - 0x8000);
    o->unkABB = z->model;
}
#endif

/* Sets flag n when it is not set yet: an event flag (which 0, told to the others) or one of
   D_0048AC10's first row. */
#pragma push
#pragma optimization_level 4 /* match: -O4 for this function (the flag number and word index take the original's registers) */
void set_missing_session_flag(s32 which, s32 n) {
    u32 w;
    s32 k;
    s32 i;

    if (which == 0) {
        w = D_0048AD90[(u32)(u16)n >> 5];
        if (!(w & (1 << ((u16)n & 0x1F)))) {
            EvFlag_PutAsOurs((u16)n, 1);
        }
    } else {
        k = (u16)n;
        i = k >> 5;
        k &= 0x1F;
        if (!(D_0048AC10[0][i] & (1 << k))) {
            D_0048AC10[0][i] |= 1 << k;
        }
    }
}
#pragma pop

/* The state (2 or 6) of the first type-6 area whose unk54 is id that is in one of those states;
   -1 when there is none (or all 0x80 areas are in use). */
s32 func_00550E90(u8 id) {
    Aot *a;
    s32 state;

    if (D_0023BD88 == 0x80) {
        return -1;
    }
    a = D_0023BD90;
    while (a != NULL) {
        if (a->type != 6) {
            a = a->prev;
        } else if (FIELD(a, s32, 0x54) != id) {
            a = a->prev;
        } else {
            switch (state = FIELD(a, s32, 0x4C)) {
            case 6:
            case 2:
                return state;
            }
            a = a->prev;
        }
    }
    return -1;
}

/* A new area of type 0x86 from func_00590BF0: src's 0x20 bytes at its start, b and c at 0x20
   and 0x24, 0x80 bytes cleared from 0x40, unk3C set. NULL when there is no room. */
Aot *allocate_type86_quad_record(void *src, s32 b, s32 c) {
    Aot *a = func_00590BF0(0);

    if (a == NULL) {
        return a;
    }
    a->type = 0x86;
    FIELD(a, u8, 0x31) = 0;
    FIELD(a, u8, 0x3D) = 0;
    FIELD(a, u8, 0x32) = 0;
    memcpy(a, src, 0x20);
    FIELD(a, s32, 0x20) = b;
    FIELD(a, s32, 0x24) = c;
    memset((u8 *)a + 0x40, 0, 0x80);
    FIELD(a, u8, 0x3C) = 1;
    return a;
}

/* Places character actor on the room's matching type-6 lift zone (sub-kind 4 for low bit, 5 for high bit of arg). */
/* @bug: called in not_sorted_yet_6.c with an unmasked s32 while taking u8 arg here (K&R promotion). */
void Zone_PlaceActorAtLift(arg, actor)
    u8 arg;
    void *actor;
{
    LiftActor *o = (LiftActor *)actor;
    f32 trans[3];
    f32 off[3];
    Mat44 rot;
    Aot *z;
    Aot *found;
    s32 id;
    s32 hi;
    s32 kind;

    if (D_0023BD88 == 0x80) {
        return;
    }
    z = D_0023BD90;
    id = arg & 0x7F;
    hi = arg & 0x80;
    found = NULL;
    while (z != NULL) {
        if (z->type != 6) {
            z = z->prev;
        } else {
            kind = z->p.w[3];
            if (!(kind == 4 || kind == 5)) {
                z = z->prev;
            } else if (z->p.w[5] != id) {
                z = z->prev;
            } else if (kind == 4 && hi != 0) {
                z = z->prev;
            } else if (kind == 5 && hi == 0) {
                z = z->prev;
            } else {
                found = z;
                z = z->prev;
            }
        }
    }
    if (found != NULL) {
        func_00340310(0, found->p.w[2], 0, (f32 *)&rot);
        flvecApplyMat33(off, &D_006D77F0[(u8)o->motionGroup].x, &rot);
        flmatGetTrans(trans, D_00470090.mats[found->p.w[8]]);
        func_003404F0(o->pos, off, trans);
        o->pos[1] = (f32)found->unk20[0];
        *(LiftStandVec *)o->standPos = *(LiftStandVec *)o->pos;
        o->rot[1] = o->standHeading = found->p.w[2];
        o->unkACC = 200.0f;
        o->unkABB = found->p.w[8];
        o->doorPending = 1;
    }
}

/* Places actor on the matching type-6 zone (sub-kind 4 or 5 by side's high bit) and sets door action 0x10 or 0x0F. */
/* @bug: called in not_sorted_yet_3.c with a pointer argument while taking u8 side here. */
void Zone_PlaceActorAtSide(void *actor, u8 side) {
    Character *o = (Character *)actor;
    f32 trans[3];
    f32 off[3];
    Mat44 rot;
    Aot *z;
    Aot *found;
    s32 id;
    s32 hi;
    s32 kind;

    if (D_0023BD88 == 0x80) {
        return;
    }
    z = D_0023BD90;
    id = side & 0x7F;
    hi = side & 0x80;
    found = NULL;
    while (z != NULL) {
        if (z->type != 6) {
            z = z->prev;
        } else {
            kind = z->p.w[3];
            if (!(kind == 4 || kind == 5)) {
                z = z->prev;
            } else if (z->p.w[5] != id) {
                z = z->prev;
            } else if (kind == 4 && hi != 0) {
                z = z->prev;
            } else if (kind == 5 && hi == 0) {
                z = z->prev;
            } else {
                found = z;
                z = z->prev;
            }
        }
    }
    if (found != NULL) {
        func_00340310(0, found->p.w[2], 0, (f32 *)&rot);
        flvecApplyMat33(off, &D_006D77F0[(u8)o->motionGroup].x, &rot);
        flmatGetTrans(trans, D_00470090.mats[found->p.w[8]]);
        func_003404F0(o->pos, off, trans);
        o->pos[1] = (f32)found->unk20[0];
        *(LiftStandVec *)o->standPos = *(LiftStandVec *)o->pos;
        o->rot[1] = o->standHeading = found->p.w[2];
        o->walkOn = 200.0f;
        o->doorModel = found->p.w[8];
        o->doorPending = 1;
        if (found->p.w[3] == 4) {
            o->doorAction = 0x10;
        } else {
            o->doorAction = 0x0F;
        }
    }
}

/* Checks whether actor has reached the matching type-6 lift floor zone (upper 0 or 1) and returns 0..3. */
s32 Zone_CheckLiftFloor(s32 upper, DrawObjFull *actor) {
    f32 trans[3];
    Aot *z;
    Aot *found;

    if (D_0023BD88 == 0x80) {
        return 0;
    }
    z = D_0023BD90;
    found = NULL;
    while (z != NULL) {
        if (z->type != 6) {
            z = z->prev;
        } else if (z->p.w[3] != 3) {
            z = z->prev;
        } else if (z->p.w[8] != (u8)actor->unkABB) {
            z = z->prev;
        } else {
            found = z;
            z = z->prev;
        }
    }
    if (found == NULL) {
        return 0;
    }
    flmatGetTrans(trans, D_00470090.mats[found->p.w[8]]);
    if ((u8)upper == 0) {
        if ((f32)found->unk20[1] - actor->unk38[1] < 25.0f) {
            if (found->p.w[4] & 1) {
                return 0;
            }
            if (6.0f == (f32)func_00550E90(found->p.b[20])) {
                return 3;
            }
            return 2;
        }
    } else {
        if (actor->unk38[1] - trans[1] < 75.0f) {
            return (found->p.w[4] & 2) ? 0 : 2;
        }
    }
    return 1;
}
