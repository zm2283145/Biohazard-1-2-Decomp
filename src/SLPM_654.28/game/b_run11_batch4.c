/* GAME.BIN (File 1 only): script conditions and actor helpers, run 11 */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "enemy.h"

typedef struct {
    u8 kind;
    u8 size;
    u8 unk2;
    u8 unk3;
    u16 id;
    u8 a;
    u8 b;
    u8 pad8[4];
    f32 pos[3];
    u8 tail[0x10];
} AuxMsg;

typedef struct {
    u8 pad0[1];
    u8 unk1;
    u8 pad2[2];
    u16 id;
    u8 pad6[2];
    f32 pos[3];
    u8 pad14[0x21 - 0x14];
    u8 unk21;
} AuxDesc;

typedef struct {
    u8 pad0[4];
    u16 id;
    u8 pad6[0x78 - 6];
} Actor78;

typedef struct {
    u8 pad[0xCA4];
    f32 a[3];
    f32 b[3];
    u8 padCBC[0xCBE - 0xCBC];
    s16 unkCBE;
    s16 unkCC0;
    u8 padCC2[0xCCA - 0xCC2];
    s8 unkCCA;
} ProbeView;

typedef struct {
    s8 v;
    u8 pad[3];
} ByteSlot4;

typedef struct {
    u32 flags;
    u8 pad[0x3C - 4];
} Flags3C;

typedef struct {
    s32 c[2];
} Pair;

typedef struct {
    s8 used;
    u8 pad1;
    u8 id;
    u8 pad3[0x24 - 3];
    s16 count;
} OwnedSlot;

typedef struct {
    u8 pad0[8];
    s16 max;
} InfoView;

extern Thing *D_0023BE04;
extern Thing *D_0023BDF4;
extern u16 D_003065AC[];
extern Actor78 D_003614F0[];
extern s32 D_0048BEE8[];
extern u8 D_0048BF51[];
extern ByteSlot4 D_003967B3[];
extern Flags3C D_00395744[];
extern u8 D_0048BF7D[];
extern Pair D_0048BF00[];
extern DrawObjFull D_00476DD0[];
extern s32 D_0023BE14;
extern u8 D_0048C026[];

void copy_actor_pose_to_snapshot(Thing *a, Thing *b);
s32 func_006511E0(Thing *t);
void Char_SaveStart(Thing *t);
void func_001AF000(s32 kind, u8 *buf, s32 a, s32 size);
void publish_zero_actor_transition_payload_candidate(s32 slot);
s32 func_0065A0C0(void);
void func_00340560(f32 *out, const f32 *a, const f32 *b);
f32 flvecCalcLength(f32 *v);
void Script_SkipFalseIf(void);
s32 is_idle(void);
s32 Char_IsOutOfGame(DrawObjFull *o, s32 a);
OwnedSlot *ItemSlot_FindOwned(s16 id, u16 *who);
InfoView *ItemSlot_GetInfo(u8 item);
s32 ItemSlot_TestFlags(u8 item, s32 flag);
void Item_TakeFromHolder(s16 id);
s32 Char_FindItemSlot(DrawObjFull *obj, u16 a, u8 who);

/* Finds the active entry of the first list (D_0023BE04) whose character byte is who. If its id (0x1E2) is the current
   one in D_003065AC, finds the active entry of the second list with that id, copies the pose across, hides the first
   one and restarts it in action 7. Returns 0 when it did that, 1 otherwise. */
s32 func_00652820(s32 who) {
    Thing *a;
    Thing *b;
    u16 id;

    for (a = D_0023BE04; a != NULL; a = a->next) {
        if ((a->active & a->visible) && FIELD(a, u8, 0xB98) == who) {
            break;
        }
    }
    if (a == NULL) {
        return 1;
    }
    id = FIELD(a, u16, 0x1E2);
    if (id != D_003065AC[0]) {
        return 1;
    }
    for (b = D_0023BDF4; b != NULL; b = b->next) {
        if ((b->active & b->visible) && FIELD(b, u16, 0x1E2) == id) {
            break;
        }
    }
    if (b == NULL) {
        return 1;
    }
    copy_actor_pose_to_snapshot(a, b);
    func_006511E0(a);
    a->visible = 0;
    a->act[0] = 7;
    a->act[1] = 0;
    a->act[2] = 0;
    a->act[3] = 0;
    Char_SaveStart(a);
    return 0;
}

/* Sends the descriptor's position and id with two parameter bytes as message 9 (type 8), then publishes the actor
   transition for the record carrying the same id. */
void route_auxiliary_descriptor_room_and_parameter_type_eight_message(AuxDesc *d, s8 a, s8 b) {
    AuxMsg m;
    s32 i;

    m.unk3 = 0;
    m.unk2 = 0;
    m.kind = 8;
    m.size = 0x1C;
    m.pos[0] = d->pos[0];
    m.pos[1] = d->pos[1];
    m.pos[2] = d->pos[2];
    m.id = d->id;
    d->unk21 = b;
    m.b = b;
    d->unk1 = a;
    m.a = a;
    func_001AF000(9, (u8 *)&m, 0, 4);
    for (i = 0; i < 0x40; i++) {
        if (d->id == D_003614F0[i].id) {
            publish_zero_actor_transition_payload_candidate(i);
            return;
        }
    }
}

/* Measures the vector from the stored point to the actor and the heading difference; records the near (up to 200)
   or far band when the distance is under 500 and returns 1. */
s32 probe_disabled_target_pose_correction_admission(Thing *t) {
    f32 len;

    if (func_0065A0C0() != 0) {
        func_00340560((f32 *)((u8 *)t + 0xCB0), ((ProbeView *)t)->a, t->pos);
        len = flvecCalcLength(((ProbeView *)t)->b);
        ((ProbeView *)t)->unkCC0 = ((ProbeView *)t)->unkCBE - t->rot[1];
        if (!(len < 500.0f)) {
            return 0;
        }
        if (len <= 200.0f) {
            ((ProbeView *)t)->unkCCA = 0;
        } else {
            ((ProbeView *)t)->unkCCA = 1;
        }
        return 1;
    }
    return 0;
}

/* Script condition: tests whether the resource mapped to the given slot exists (second byte set) or is absent, and
   skips the false branch otherwise. */
s32 script_op_condition_mapped_resource_presence(u8 *args) {
    s8 k;
    s8 idx;
    u8 flag;

    idx = args[0];
    flag = args[4];
    D_0048BEE8[D_0048BF51[0]]++;
    k = D_003967B3[idx].v;
    if (flag != 0) {
        if (k < 0) {
            Script_SkipFalseIf();
            return 2;
        }
    } else if (k >= 0) {
        if (!(D_00395744[k].flags & 2)) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Script condition: takes one from the per-player counter (the local player's while idle, else player 0) and
   skips the false branch when the test on it fails. */
s32 script_op_condition_consume_session_counter(u32 *args) {
    s32 idx;
    s32 flag;
    s32 p;
    s32 *c;

    idx = args[0];
    flag = args[1];
    D_0048BEE8[D_0048BF51[0]]++;
    if (is_idle() == 1) {
        p = D_0048BF7D[0];
    } else {
        p = 0;
    }
    if (flag != 0) {
        c = &D_0048BF00[p].c[idx];
        if (*c == 0) {
            Script_SkipFalseIf();
            return 2;
        }
        *c = *c - 1;
    } else {
        c = &D_0048BF00[p].c[idx];
        if (*c != 0) {
            *c = *c - 1;
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Script condition over the actors (D_00476DD0, D_0023BE14 of them): with the flag set it skips the false branch as
   soon as one is out of the game; with the flag clear it skips unless one is. */
s32 script_op_condition_any_actor_excluded_predicate(s32 *args) {
    s32 i;
    s32 f;

    f = *args;
    D_0048BEE8[D_0048BF51[0]]++;
    if (f != 0) {
        for (i = 0; i < D_0023BE14; i++) {
            if (Char_IsOutOfGame(&D_00476DD0[i], 0) != 0) {
                Script_SkipFalseIf();
                return 2;
            }
        }
        return 0;
    }
    for (i = 0; i < D_0023BE14; i++) {
        if (Char_IsOutOfGame(&D_00476DD0[i], 0) != 0) {
            return 0;
        }
    }
    Script_SkipFalseIf();
    return 2;
}

/* Script op: sets the owned item's count, capped at its maximum; an item that cannot be kept at zero is taken from
   its holder instead. Does nothing for item 0x1F while idle with bit 0 of D_0048C026 set. */
s32 script_op_set_resource_quantity_with_cap_candidate(u16 *args) {
    OwnedSlot *slot;
    u16 who;
    u16 id;
    s16 n;

    id = args[0];
    n = args[2];
    if (is_idle() == 1 && (D_0048C026[0] & 1) && id == 0x1F) {
        return 0;
    }
    slot = ItemSlot_FindOwned((s16)id, &who);
    if (slot != NULL) {
        if (slot->used != 0) {
            if (ItemSlot_GetInfo(slot->id)->max < n) {
                n = ItemSlot_GetInfo(slot->id)->max;
            }
            if (ItemSlot_TestFlags(slot->id, 0x40000) != 0 && n == 0) {
                Item_TakeFromHolder((s16)id);
            } else {
                slot->count = n;
            }
        }
    }
    return 0;
}

/* Script op: sets or clears a bit of the session flag words according to Char_FindItemSlot on the local player. */
s32 script_op_set_session_flag_from_actor_resource_test(u32 *args) {
    DrawObjFull *o;
    u32 n;
    u8 p;
    u16 id;

    p = D_0048BF7D[0];
    id = args[0];
    n = args[1];
    o = &D_00476DD0[p];
    if (o == NULL || FIELD(o, s8, 0) == 0 || FIELD(o, u8, 0xFF0) != 0) {
        return 0;
    }
    if (Char_FindItemSlot(o, id, p) & 0xFF) {
        ((u32 *)&D_0048AC10)[n >> 5] |= 1 << (n & 0x1F);
    } else {
        ((u32 *)&D_0048AC10)[n >> 5] &= ~(1 << (n & 0x1F));
    }
    return 0;
}
