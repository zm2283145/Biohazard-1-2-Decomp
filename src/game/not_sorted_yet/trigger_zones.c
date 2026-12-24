// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > not sorted yet > trigger_zones.c */
/* The room's trigger zones: areas that something happens in when a character steps into them (doors, items, messages,
 * flags).
 *
 * A zone has a kind (0 to 13, and 0x80 to 0x86 for the ones the game makes itself) and 128 bytes of parameters whose
 * layout depends on it. At most 128 zones exist (the pool). Zone_LoadRoomZones makes the room's zones from its data,
 * Zone_Alloc and Zone_Free take them from the pool and give them back.
 *
 * Creating zones the game makes itself: create_active_type80_proxy (item slot), create_active_type81_proxy,
 * create_active_type82_proxy, create_active_type83_proxy (a room object's area, its sides and its top),
 * create_type84_proxy (beside a door), create_inactive_type85_proxy, Zone_CreateKind86.
 * dispatch_linked_collision_proxy_callback_from_type_high_bit_candidate runs the function of a zone's kind.
 *
 * Handlers here: collision_proxy_classify_kind_zero_room_mask_contact_and_publish_target_candidate (kind 0, doors),
 * Zone_SetFlagOnEntry (kind 3) and Zone_ShowMessageOnEntry (kind 5). */

#include "common.h"
#include "ver.h"
#include "item.h"
#include "options.h"
#include "object.h"
#include "game.h"
#include "job.h"
#include "gamedecl.h"
#include "vu0.h"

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
    u8 unk0[VER(0xB20, 0xB20)];
    f32 mats[0x80][16];         /* 0xB20: per model (Aot p.w[3]) its matrix */
    u8 unk2B20[0x2E80 - 0x2B20];
    u8 flags[0x4730 - 0x2E80];  /* 0x2E80 */
    u8 entries[0x10][0x60];     /* 0x4730 */
} AotWork;

/* A kind-5 zone (a message where a player steps in) as Zone_ShowMessageOnEntry sees it. */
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

/* A kind-3 zone (a sound where a player steps in) as Zone_SetFlagOnEntry sees it. */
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
        RoomCamera_SetOverride(1); \
        gRoomState[gOptions.room][1] |= (u16)(1 << (z)->id); \
    }

extern Aot *D_00386410[0x80];   /* the free ones */
extern Aot *D_0023BD8C;         /* the list's first */
extern Aot *gZoneList;         /* its last */
extern u8 D_006D6D60[];         /* per type */
extern AotWork D_00470090;
extern f32 D_0047092C[];
extern s8 D_0048BF88[];
extern f32 D_006D6CF0[];        /* draw distances */
extern void (*D_006D6D00[])(Aot *a);   /* per type */
extern void (*D_006D6D40[])(Aot *a);   /* per type & 0x7F, for types with 0x80 */
extern DrawObjFull gPlayers[];
extern void (*D_006D67BC[])(Job *j);
extern void (*D_006D67C0[])(Job *j);
extern f32 D_006D7600[][3];     /* per door type: where to stand (this side) */
extern f32 D_006D7630[][3];     /* the same, for 0x1A / 0x29 */
extern f32 D_006D7660[][3];     /* the other side's */
extern f32 D_006D7690[][3];
extern u32 gEventFlags[];
extern u32 D_0048AC10[][0x10];

void *memset(void *p, s32 c, u32 n);
void *memcpy(void *d, const void *s, u32 n);
Aot *create_type84_proxy(Aot *a);
Aot *create_inactive_type85_proxy(Aot *a);
void reset_collision_proxy_type_five_contact_status_fields_candidate(Aot *a);
void reproject_only_proxy_corners_one(Aot *a);
void Zone_LoadRoomZones(AotFile *f);
void Vec3_Sub(f32 *out, const f32 *a, const f32 *b);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
s32 is_locally_controlled_actor(DrawObjFull *o);
void Map_ShowLevel(s32 n);
s32 FlagBank_Test(u16 id);
void FlagBank_Set(u16 id);
void install_callback_record_in_mode_selected_bank_without_clearing_payload_candidate(u8 slot, u8 kind, void (*fn)(Job *j), u8 player);
void EvFlag_PutAsOurs(s32 id, s32 arg);
void PlayerFlag_Put(s32 id, s32 arg, s32 arg2);
void TimedText_ShowMode0WithPriority(u16 msg, s32 a, s32 b);
void publish_selected_notification_ID_duration_and_active_record_candidate(u8 a, u16 b);
void Zone_SetFlagOnEntry(ZoneSnd *z);
void Zone_ShowMessageOnEntry(ZoneMsg *z);
void Door_SetLockedTold(u8 room, u8 id, s32 v);
void route_eight_byte_type_seven_three(u8 room, u8 id, s32 v);
s32 Door_ChooseSoundCode(u8 model, s32 a);
s16 Lockpick_RollProgress(s16 a, u8 item);
void TimedText_ShowMode2Delayed(s32 a, s32 b, s32 c);
void TimedText_ShowMode0Delayed(s32 id, s32 a, s32 b, s32 c);
void RoomCamera_SetOverride(s32 a);
void consume_matching_primary_inventory(DrawObjFull *o, u16 item);
void set_missing_session_flag(s32 a, s32 b);
void request_bank1_sound_no_owner(void *p, s32 a);
Aot *Zone_Alloc(s32 a);

/* Takes a zone out of the active list and puts it back among the free ones; returns 0 if those are full.
   Both games. */
s32 Zone_Free(Aot *a) {
    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    D_00386410[gFreeZoneCount] = a;
    gFreeZoneCount++;
    if (gZoneList == a) {
        if (a->prev == NULL) {
            D_0023BD8C = NULL;
            gZoneList = NULL;
        } else {
            a->prev->next = NULL;
            gZoneList = a->prev;
        }
        return 1;
    }
    if (D_0023BD8C == a) {
        if (a->next == NULL) {
            D_0023BD8C = NULL;
            gZoneList = NULL;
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
/* Tells whether a point (100 units up) is within a distance of the camera taken from a table by range; never while
   the hold byte is set.
   File 1 only. */
s8 func_005902F0(f32 *pos, s8 range) {
    Vec3 p;

    if (D_0048BF88[0] != 0) {
        return 0;
    }
    p = *(Vec3 *)pos;
    p.y += 100.0f;
    return flvecCalcDistance(&p.x, gCameraPos) < D_006D6CF0[range];
}

/* Takes a cleared zone from the free ones and links it in (as the newest when `at` is 0, else as the oldest); NULL
   when none is free.
   Both games. */
Aot *Zone_Alloc(s32 at) {
    Aot *a;

    if (gFreeZoneCount == 0) {
        return NULL;
    }
    gFreeZoneCount--;
    a = D_00386410[gFreeZoneCount];
    memset(a, 0, sizeof(Aot));
    if (gZoneList == NULL) {
        D_0023BD8C = a;
        gZoneList = a;
        a->next = NULL;
        a->prev = NULL;
    } else if (at == 0) {
        a->prev = gZoneList;
        a->next = NULL;
        gZoneList->next = a;
        gZoneList = a;
    } else {
        a->prev = NULL;
        a->next = D_0023BD8C;
        D_0023BD8C->prev = a;
        D_0023BD8C = a;
    }
    return a;
}

#define SCRIPT_FIRST_TABLE 0x8000 /* where the room script keeps the pointer to its first table */
/* Sets up the room's zones from the room data; their starting values come from the room script's first table. A
   draft: 123 of the original's 216 instructions differ.
   Both games. */
#ifdef NON_MATCHING /* first draft; 123 instructions differ (original: 216) */
void Zone_LoadRoomZones(AotFile *f) {
    u32 i = 0;
    u32 n = f->n;
    u8 *st = *(u8 **)(gOptions.script + SCRIPT_FIRST_TABLE);
    s32 *off = f->offs;
    AotDef *d;
    Aot *a;

    for (; i < n; i++, off++) {
        d = (AotDef *)((u8 *)f + *off);
        a = Zone_Alloc(0);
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

/* For a door zone (kind 0), makes a zone of kind 0x84: the same box in the door model's frame, with its two corners
   nearest the model's plane pushed half its depth out and the other two four depths in. A draft.
   Both games. */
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

    c = Zone_Alloc(0);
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
        Vec3_Sub(v, v, t);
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

/* Makes a zone of kind 0x85 (starting off) for a kind-2 zone: the same box with its corners 60 units either side of
   the model's plane. Returns NULL when the kind-2 zone is marked as having none.
   Both games. */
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
    c = Zone_Alloc(0);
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
        Vec3_Sub(v, v, t);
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

/* Resets the parameters of a zone of kind 5 and turns it off.
   Both games. */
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

/* Moves corners 1 and 2 of a kind-6 zone with the matrix of its room model (taken from the model's frame).
   Both games. */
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
        Vec3_Sub(v, v, t);
        flvecApplyMat33(p, v, r);
        flvecApplyMat33(v, p, D_00470090.mats[a->p.w[8]]);
        func_003404F0(p, t, v);
        a->corner[i][0] = p[0];
        a->corner[i][1] = p[2];
    }
}

/* Makes a zone of kind 0x80 for an item slot: footprint c with the heights top and bottom, on from the start.
   Both games. */
Aot *create_active_type80_proxy(s32 index, s32 (*c)[2], s32 top, s32 bottom) {
    Aot *a = Zone_Alloc(0);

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

/* Makes a zone of kind 0x81 for a room object (its own area).
   Both games. */
Aot *create_active_type81_proxy(ItemObj *o, s32 (*c)[2], s32 bottom, s32 top) {
    Aot *a = Zone_Alloc(0);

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

/* Makes a zone of kind 0x82 for one side (0 or 1) of a room object.
   Both games. */
Aot *create_active_type82_proxy(ItemObj *o, s32 (*c)[2], s32 bottom, s32 top, s32 side) {
    Aot *a = Zone_Alloc(0);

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

/* Makes a zone of kind 0x83 for the top of a room object.
   Both games. */
Aot *create_active_type83_proxy(ItemObj *o, s32 (*c)[2], s32 bottom, s32 top) {
    Aot *a = Zone_Alloc(0);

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

/* Runs the function for a zone's kind (kinds from 0x80 up use a second table).
   Both games. */
void dispatch_linked_collision_proxy_callback_from_type_high_bit_candidate(Aot *a) {
    if (a->type & 0x80) {
        D_006D6D40[a->type & 0x7F](a);
        return;
    }
    D_006D6D00[a->type](a);
}

/* A zone of kind 3 that a character steps into: sets an event flag or a player flag that the zone names, and
   optionally shows a message, for the characters it is meant for.
   Both games. */
#ifdef NON_MATCHING   /* registers: z and o swapped (s1/s2) */
void Zone_SetFlagOnEntry(ZoneSnd *z) {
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
        if ((o->character != z->val) != z->not) {
            return;
        }
        break;
    case 3:
        if (!is_session_offline()) {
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
        if (is_session_offline() == 1) {
            PlayerFlag_Put(id, 1, o->kind);
        } else if (is_locally_controlled_actor(o)) {
            PlayerFlag_Put(id, 1, 0);
        }
        break;
    case 2:
        EvFlag_PutAsOurs(id, 1);
        if (z->msg != 0xFFFF && is_locally_controlled_actor(o)) {
            TimedText_ShowMode0WithPriority(z->msg, 0x3C, 4);
        }
        break;
    case 3:
        if (is_session_offline() == 1) {
            PlayerFlag_Put(id, 1, o->kind);
        } else if (is_locally_controlled_actor(o)) {
            PlayerFlag_Put(id, 1, 0);
        }
        if (z->msg != 0xFFFF && is_locally_controlled_actor(o)) {
            TimedText_ShowMode0WithPriority(z->msg, 0x3C, 4);
        }
        break;
    }
}
#endif

/* A zone of kind 5 that a character steps into: shows its message (picked by a flag, an item or an event, per
   character, or one of a run counted by visits), forces a room camera when the zone names one, and records its
   value. A draft.
   File 1 only. */
#ifdef NON_MATCHING   /* first draft: the player index's dead else, the count's sign extension, branch layout */
void Zone_ShowMessageOnEntry(ZoneMsg *z) {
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
    kind = gPlayers[gGame.playerNo].character;
    msg = z->msg;
    p = 0;
    if (is_session_offline() == 1) {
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
            gJobs[p][8].args[0] = z->flag & 0x3FFF;
            gJobs[p][8].args[1] = (s32)z;
            return;
        } else if (FlagBank_Test(z->flag) != 0) {
            msg = z->msg2;
        } else {
            install_callback_record_in_mode_selected_bank_without_clearing_payload_candidate(8, 7, D_006D67BC[0], o->kind);
            gJobs[p][8].args[0] = z->flag;
            gJobs[p][8].args[1] = msg;
            FlagBank_Set(z->flag);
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
            if (is_session_offline() == 1) {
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
        TimedText_ShowMode0WithPriority(msg, 0x3C, 2);
    } else {
        TimedText_ShowMode0WithPriority(msg, 0x3C, 4);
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

/* A door zone that someone steps into: works out the character's door action (open, locked, needs a key, lock-
   picking and so on), whether it is waiting at the door, where to stand to go through, and updates the room's door
   flags.
   File 1 only. */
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
            if (gRoomState[gOptions.room][2] & (1 << z->id)) {
                return;
            }
        }
        o->doorId = z->id;
        if (z->kind == 5) {
            if (o->kind != gGame.playerNo || z->state != 0) {
                return;
            }
            if (D_00470090.entries[z->id][1] != 0) {
                return;
            }
            if (gRoomState[gOptions.room][3] & (1 << z->id)) {
                return;
            }
            o->doorPending = 1;
            o->unkAD1 = 0xFF;
            o->doorAction = D_0023A8F0[z->type] + 0x18;
            if (!(gRoomState[gOptions.room][5] & (1 << z->id))) {
                FlagWord_SetTold(gOptions.room, z->id, 3);
                FlagWord_SetTold(z->room2, z->id2, 3);
            }
            D_00476DC5[gGame.playerNo] = 1;
            if (is_locally_controlled_actor(o) != 0) {
                gRoomState[gOptions.room][1] |= (u16)(1 << z->id);
            }
            goto stand;
        }
        room = gOptions.room;
        bit = 1 << z->id;
        if (gRoomState[room][0] & bit) {
            /* open */
            if (z->state != 0) {
                o->doorAction = 0;
            } else {
                switch (z->kind) {
                case 2: {
                    u16 it = gRoomItems[o->usedSlot].itemId;
                    if (it >= 0x19E && it < 0x1A2) {
                        o->doorAction = D_0023A8F0[z->type] + 0x21;
                        o->doorPending = 1;
                        z->lock = 200;
                        if (is_locally_controlled_actor(o) != 0) {
                            gRoomState[gOptions.room][1] |= (u16)(1 << z->id);
                        }
                        clear_gameplay_ui_owner_gate_and_close_candidate();
                        o->atDoor = 0;
                        goto msg;
                    }
                    if (z->key == it) {
                        if (is_locally_controlled_actor(o) != 0) {
                            RoomCamera_SetOverride(1);
                            TimedText_ShowMode2Delayed(2, 0x28, 0x3C);
                            gRoomState[gOptions.room][1] |= (u16)(1 << z->id);
                        }
                        o->doorAction = D_0023A8F0[z->type] + 3;
                        o->doorPending = 1;
                        FlagWord_ClearTold(gOptions.room, z->id, 0);
                        if (z->linked != 0) {
                            FlagWord_ClearTold(z->room2, z->id2, 0);
                        }
                        consume_matching_primary_inventory(o, z->key);
                        clear_gameplay_ui_owner_gate_and_close_candidate();
                    } else {
                        o->doorAction = 0;
                    }
                    break;
                }
                case 6:
                    if (z->lock == 0) {
                        break;
                    }
                    if (!(gRoomState[room][5] & bit)) {
                        z->lock -= Lockpick_RollProgress(z->unk66, o->usedSlot);
                    }
                    if (z->lock <= 0) {
                        o->doorAction = D_0023A8F0[z->type] + 0x25;
                        FlagWord_ClearTold(gOptions.room, z->id, 0);
                        if (is_locally_controlled_actor(o) != 0) {
                            TimedText_ShowMode2Delayed(2, 0x28, 0x3C);
                        }
                        if (z->linked != 0) {
                            FlagWord_ClearTold(z->room2, z->id2, 0);
                        }
                        o->doorPending = 1;
                    } else {
                        o->doorAction = D_0023A8F0[z->type] + 0x23;
                        o->doorPending = 0;
                        request_bank1_sound_no_owner((u8 *)*(void **)((u8 *)o->model + 0x85C) + 0x30,
                                Door_ChooseSoundCode((u8)z->model, 1));
                    }
                    break;
                default:
                    DOOR_SEEN(z);
                    if (z->key == -2) {
                        o->doorAction = D_0023A8F0[z->type] + 9;
                        if (is_locally_controlled_actor(o) != 0) {
                            TimedText_ShowMode2Delayed(2, 0x28, 0x3C);
                        }
                        FlagWord_ClearTold(gOptions.room, z->id, 0);
                        if (z->linked != 0) {
                            FlagWord_ClearTold(z->room2, z->id2, 0);
                        }
                    } else {
                        o->doorAction = D_0023A8F0[z->type] + 5;
                        if (is_locally_controlled_actor(o) != 0) {
                            if (z->sound != 0xFFFF) {
                                TimedText_ShowMode0Delayed(z->sound, 0x14, 0x28, 3);
                            }
                            RoomCamera_SetOverride(1);
                            gRoomState[gOptions.room][1] |= (u16)(1 << z->id);
                        }
                    }
                    o->doorPending = 1;
                    break;
                }
            }
            o->atDoor = 0;
            goto msg;
        }
        /* closed */
        if (z->kind == 2 || z->kind == 6) {
            return;
        }
        switch (z->state) {
        case 0:
            DOOR_SEEN(z);
            if (gRoomState[gOptions.room][3] & (1 << z->id)) {
                o->doorAction = D_0023A8F0[z->type] + 0x27;
                if (is_locally_controlled_actor(o) != 0) {
                    TimedText_ShowMode2Delayed(1, 0x28, 0x3C);
                }
            } else {
                o->doorAction = D_0023A8F0[z->type] + 1;
                FlagWord_ClearTold(gOptions.room, z->id, 3);
                FlagWord_ClearTold(z->room2, z->id2, 3);
                if (o->kind == gGame.playerNo) {
                    o->atDoor = 1;
                }
            }
            break;
        case 1:
            DOOR_SEEN(z);
            o->walkOn = 168.0f;
            o->doorAction = 0x1A;
            o->atDoor = 1;
            break;
        case 2:
            if (D_00470090.entries[z->id][1] == 0) {
                route_eight_byte_type_seven_three(room, z->id, 1);
                Door_SetLockedTold(gOptions.room, z->id, 1);
                route_eight_byte_type_seven_three(z->room2, z->id2, 1);
                o->doorAction = 0x1D;
            } else {
                route_eight_byte_type_seven_three(room, z->id, 0);
                Door_SetLockedTold(gOptions.room, z->id, 0);
                route_eight_byte_type_seven_three(z->room2, z->id2, 0);
                o->doorAction = 0x1E;
            }
            break;
        case 3:
            DOOR_SEEN(z);
            o->walkOn = 168.0f;
            o->doorAction = 0x29;
            o->atDoor = 1;
            break;
        default:
            return;
        }
        o->doorPending = 1;
        o->unkAD1 = 0xFF;
        if (o->atDoor != 0 && is_locally_controlled_actor(o) != 0) {
            gGame.unk35 = z->id2;
            gGame.unk37 = 1;
            gOptions.unk20 = gOptions.scenario;
            gOptions.nextRoom = z->room2;
        }
    stand:
    msg:
        flmatGetTrans(v, D_00470090.mats[z->model]);
        if (o->doorAction == 0x1A || o->doorAction == 0x29) {
            flvecApplyMat33(m, D_006D7630[z->type], D_00470090.mats[z->model]);
        } else {
            flvecApplyMat33(m, D_006D7600[z->type], D_00470090.mats[z->model]);
        }
        if (z->call == 1 && o->atDoor == 1) {
            z->call = -1;
            set_missing_session_flag((z->callArg & 0xF000) >> 12, z->callArg & 0x1FF);
        }
        break;
    case 1:
        if (D_00470090.entries[z->id][1] != 0) {
            return;
        }
        o->doorId = z->id;
        o->unkAD1 = 0xFF;
        if (gRoomState[gOptions.room][0] & (1 << z->id)) {
            o->doorAction = D_0023A8F0[z->type] + 5;
            o->atDoor = 0;
        } else {
            o->doorAction = D_0023A8F0[z->type] + 1;
            ((u8 *)o)[0x102D] = z->id2;
            ((u8 *)o)[0x115C] = z->room2;
            o->atDoor = 1;
        }
        flmatGetTrans(v, D_00470090.mats[z->model]);
        if (o->doorAction == 0x1A || o->doorAction == 0x29) {
            flvecApplyMat33(m, D_006D7630[z->type], D_00470090.mats[z->model]);
        } else {
            flvecApplyMat33(m, D_006D7600[z->type], D_00470090.mats[z->model]);
        }
        o->doorPending = 1;
        break;
    case 2: {
        u8 e = D_00470090.entries[z->id][1];

        if (e == 2) {
            o->doorAction = 7;
            o->doorPending = 1;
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
        room = gOptions.room;
        if (gRoomState[room][0] & bit) {
            o->doorAction = D_0023A8F0[z->type] + 0x27;
        } else {
            switch (z->state) {
            default:
                return;
            case 0:
                if (gRoomState[room][2] & bit) {
                    o->doorAction = 7;
                } else if (gRoomState[room][3] & bit) {
                    o->doorAction = D_0023A8F0[z->type] + 0x27;
                } else {
                    o->doorAction = D_0023A8F0[z->type] + 1;
                }
                break;
            case 1:
                o->walkOn = 168.0f;
                o->doorAction = 0x1A;
                break;
            case 2:
                break;
            case 3:
                o->walkOn = 168.0f;
                o->doorAction = 0x29;
                break;
            }
        }
        flmatGetTrans(v, D_00470090.mats[z->model]);
        if (o->kind == 0x29 || o->kind == 0x16 || o->kind == 1) {
            if (o->doorAction == 0x27 || o->doorAction == 0x28) {
                flvecApplyMat33(m, D_006D7690[z->id2], D_00470090.mats[z->room2]);
            } else {
                flvecApplyMat33(m, D_006D7660[z->id2], D_00470090.mats[z->room2]);
            }
        }
        o->doorPending = 1;
        break;
    }
    }
    func_003404F0(o->standPos, v, m);
    o->standHeading = (u16)(z->dir - 0x8000);
    o->doorModel = z->model;
}
#endif

#pragma push
#pragma optimization_level 4 /* match: -O4 for this function (the flag number and word index take the original's registers) */
/* Sets flag n when it is not set yet: an event flag (which 0, told to the other players) or a bit of the first row
   of the player flags.
   Both games. */
void set_missing_session_flag(s32 which, s32 n) {
    u32 w;
    s32 k;
    s32 i;

    if (which == 0) {
        w = gEventFlags[(u32)(u16)n >> 5];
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

/* Gives the value (2 or 6) of the first kind-6 zone with this id that has one of those values; -1 when there is
   none.
   Both games. */
s32 Zone_GetKind6Value(u8 id) {
    Aot *a;
    s32 state;

    if (gFreeZoneCount == 0x80) {
        return -1;
    }
    a = gZoneList;
    while (a != NULL) {
        if (a->type != 6) {
            a = a->prev;
        } else if (a->p.w[5] != id) {
            a = a->prev;
        } else {
            switch (state = a->p.w[3]) {
            case 6:
            case 2:
                return state;
            }
            a = a->prev;
        }
    }
    return -1;
}

/* Makes a zone of kind 0x86 from a copy of a footprint and two heights; NULL when no zone is free.
   Both games. */
Aot *Zone_CreateKind86(void *src, s32 b, s32 c) {
    Aot *a = Zone_Alloc(0);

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
    a->on = 1;
    return a;
}

typedef struct {
    s32 corner[4][2];
    s32 unk20[2];       /* 0x20 */
    void *prev;
    void *next;
    u8 type;
    u8 unk31[3];
    DrawObjFull *who;   /* 0x34 */
    u8 unk38[0x48 - 0x38];
    s32 dir;            /* 0x48 */
    s32 state;          /* 0x4C */
    u8 unk50[8];
    s32 room2;          /* 0x58 */
    s32 id2;            /* 0x5C */
    s32 model;          /* 0x60 */
} ZoneReact;

extern Vec3 D_006D6D80;
extern f32 D_006D77A0[3];
extern f32 D_006D77B8[3];
extern f32 D_006D77D0[3];
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);

/* Decides how a player or enemy that touches a room object's zone (kinds 2, 4, 5 and 6; kind 3 does nothing) reacts:
   ladder or door route when motionKind is 0x1A, otherwise a stand position and facing when not walking away.
   Both games. */
void Zone_StartReactionOnTouch(ZoneReact *z) {
    f32 ofs[3];
    f32 dir[3];
    f32 pos[3];
    f32 stand[3];
    Vec3 fwd = D_006D6D80;
    Mat44 m;
    DrawObjFull *o = z->who;

    if (o->type != 0 && o->type != 1) {
        return;
    }
    if (z->state == 3) {
        return;
    }
    func_00340310(0, z->dir, 0, m.m[0]);
    flmatGetTrans(pos, D_00470090.mats[z->model]);
    switch (o->type) {
    case 0:
        if (o->motionKind == 0x1A) {
            switch (z->state) {
            case 2:
            case 6:
                return;
            case 4:
                if (is_locally_controlled_actor(o) != 0) {
                    gGame.unk35 = z->id2 | 0x80;
                    gGame.unk37 = 4;
                    gOptions.unk20 = gOptions.scenario;
                    gOptions.nextRoom = z->room2;
                }
                o->doorAction = 0xF;
                o->atDoor = 1;
                o->doorPending = 1;
                return;
            case 5:
                if (is_locally_controlled_actor(o) != 0) {
                    gGame.unk35 = z->id2;
                    gGame.unk37 = 4;
                    gOptions.unk20 = gOptions.scenario;
                    gOptions.nextRoom = z->room2;
                }
                o->doorAction = 0x10;
                o->atDoor = 1;
                o->doorPending = 1;
                return;
            default:
                o->doorAction = 0xE;
                flvecCopy((Vec3 *)o->standPos, (Vec3 *)pos);
                o->standPos[1] = z->unk20[0];
                break;
            }
        } else {
            switch (z->state) {
            case 2:
                flvecApplyMat33(ofs, D_006D77B8, m.m[0]);
                break;
            case 6:
                flvecApplyMat33(ofs, D_006D77D0, m.m[0]);
                break;
            case 4:
                return;
            default:
                flvecApplyMat33(ofs, D_006D77A0, m.m[0]);
                break;
            }
            func_003404F0(stand, pos, ofs);
            flvecNormalize((Vec3 *)ofs);
            func_00340310(0, o->unk92, 0, m.m[0]);
            flvecApplyMat33(dir, &fwd.x, m.m[0]);
            if (flvecInnerProduct((Vec3 *)ofs, (Vec3 *)dir) > 0.0f) {
                return;
            }
            flvecCopy((Vec3 *)o->standPos, (Vec3 *)stand);
            switch (z->state) {
            case 2:
                o->doorAction = 0xD;
                break;
            case 6:
                o->doorAction = 0x16;
                break;
            default:
                o->doorAction = 0xB;
                break;
            }
        }
        break;
    case 1:
        if (o->motionKind == 0x1A) {
            if (z->state == 2) {
                return;
            }
            switch (z->state) {
            case 2:
                return;
            case 4:
                o->doorAction = 0xF;
                o->doorPending = 1;
                return;
            case 5:
                o->doorAction = 0x10;
                o->doorPending = 1;
                return;
            default:
                o->doorAction = 0xE;
                flvecCopy((Vec3 *)o->standPos, (Vec3 *)pos);
                o->standPos[1] = z->unk20[0];
                break;
            }
        } else {
            switch (z->state) {
            default:
                flvecApplyMat33(ofs, D_006D77A0, m.m[0]);
                break;
            case 2:
                flvecApplyMat33(ofs, D_006D77B8, m.m[0]);
                break;
            case 4:
                return;
            }
            func_003404F0(stand, pos, ofs);
            flvecNormalize((Vec3 *)ofs);
            func_00340310(0, o->unk92, 0, m.m[0]);
            flvecApplyMat33(dir, &fwd.x, m.m[0]);
            if (flvecInnerProduct((Vec3 *)ofs, (Vec3 *)dir) > 0.0f) {
                return;
            }
            flvecCopy((Vec3 *)o->standPos, (Vec3 *)stand);
            switch (z->state) {
            default:
                o->doorAction = 0xB;
                break;
            case 2:
                o->doorAction = 0xD;
                break;
            }
        }
        break;
    }
    o->doorPending = 1;
    o->standHeading = z->dir;
    o->doorModel = z->model;
}

