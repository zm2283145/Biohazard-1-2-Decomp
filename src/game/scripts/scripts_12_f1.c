/* FILE 1 ONLY | game > scripts > scripts_12_f1.c */
/* Scripts. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "enemy.h"
#include "zone.h"
#include "gamedecl.h"
#include "options.h"
#include "item.h"
#include "game.h"
#include "script.h"
#include "message.h"
#include "job.h"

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
extern s32 D_0048BEE8[];
extern u8 D_0048BF51[];
extern ByteSlot4 D_003967B3[];
extern Flags3C D_00395744[];
extern Pair D_0048BF00[];
extern u32 D_0048ACD0[];
extern DrawObjFull D_00476DD0[];
extern s32 D_0023BE14;
extern EnemySet D_0071A030[];
extern u8 D_0048C01E[];
extern u8 D_0048C026[];

void reset_collision_proxy_type_five_contact_status_fields_candidate(Zone *z);
s32 Char_IsOutOfGame(DrawObjFull *o, s32 a);
OwnedSlot *ItemSlot_FindOwned(s16 id, u16 *who);
InfoView *ItemSlot_GetInfo(u8 item);
s32 ItemSlot_TestFlags(u8 item, s32 flag);
void Item_TakeFromHolder(s16 id);
s32 Char_FindItemSlot(DrawObjFull *obj, u16 a, u8 who);
extern u8 D_0048BF89[];
extern u8 D_00389696[];
void publish_terminal_state(DrawObjFull *p);
void bind_model_slot_to_external_pose_and_copy_current_pose(s32 slot, void *pose);
void tick_ten_channel_scene_curve_matrix_task_and_release_bound_slot_candidate(void *task);
extern u16 D_00472F90[0x80][0x18];
extern u32 D_0048AD90[];
extern u8 *D_003065F4[];   /* the room data loaded for the current stage */
void Job_Clear(Job *j);
void EvFlag_PutAsOurs(s32 id, u8 arg);
void PlayerFlag_Put(s32 id, s32 on, u8 player);

/* Whether bit n of a flag array is set. */
static inline s32 FlagSet(u32 *a, u32 n) {
    u32 *w = &a[n >> 5];

    return *w & (1 << (n & 0x1F));
}

void publish_actor_pending_interaction_code_candidate(DrawObjFull *o, s32 code);
extern void (*D_006D67AC[])(Job *j);
void create_actor_bound_callback_task(DrawObjFull *o, u8 a, u8 b);
void claim_timed_slot(s32 a, s32 b, s32 c, u8 player);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
extern s16 D_0070951C[];
extern Thing *D_0023C028;
s32 Thing_IsInView(Thing *t, f32 *to, u32 range);
void func_006D36F0(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void func_006D3980(Thing *t);

/* Script op: restarts every type 5 zone with the given id and sets its on flag and three parameters. */
s32 script_op_restart_type_five_byte_parameter_candidate(u32 *args) {
    Zone *z;
    s32 id;
    u8 b;
    u16 w;
    u16 v;

    id = args[0];
    v = args[1];
    b = args[2];
    w = args[3];
    if (D_0023BD88 == 0x80) {
        return 0;
    }
    z = D_0023BD90;
    while (z != NULL) {
        if (z->kind == 5) {
            if (z->u.id == id) {
                reset_collision_proxy_type_five_contact_status_fields_candidate(z);
                z->on = 1;
                z->unk50 = v;
                FIELD(z, u8, 0x58) = b;
                FIELD(z, u16, 0x56) = w;
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return 0;
}

/* Script command: unless the selected player is out of the game, sets two flags and publishes its terminal state. */
s32 script_op_selected_actor_transition_candidate(u32 *args) {
    if (Char_IsOutOfGame(&D_00476DD0[D_0048BF7D[0]], 0) != 0) {
        return 0;
    }
    D_0048BF89[0] = 1;
    D_00389696[0] = 1;
    publish_terminal_state(&D_00476DD0[D_0048BF7D[0]]);
    return 0;
}

/* Script command: stores a byte in every player actor's field at 0x54D. */
s32 script_op_set_all_actor_byte54d(u32 *args) {
    s32 i;
    u8 v = args[0];

    for (i = 0; i < D_0023BE14; i++) {
        D_00476DD0[i].unk54D = v;
    }
    return 0;
}

/* Creates a callback task bound to the room script model named by args[0] (through the script's byte table at
   0x8004), with the task's fields filled from the other script arguments. */
s32 script_op_create_resource_callback_task_6b7000(u8 *args) {
    u8 *e;
    u8 *w;

    if ((e = create_callback_task(0, tick_ten_channel_scene_curve_matrix_task_and_release_bound_slot_candidate)) != NULL) {
        w = D_00306590.script + 0x8000;
        e[6] = (*(u8 **)(w + 4))[args[0]];
        bind_model_slot_to_external_pose_and_copy_current_pose(e[6], e + 0x30);
        e[4] = *(s32 *)(args + 4);
        *(u8 **)(e + 0x24) = w + (*(s32 **)(w + 0x10))[args[8]];
        *(s16 *)(e + 0x10) = *(s32 *)(args + 0xC);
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
        (*c)--;
    } else {
        c = &D_0048BF00[p].c[idx];
        if (*c != 0) {
            (*c)--;
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Script condition on a pair of flag banks (D_0048AC10 and D_0048ACD0): with the second word set both bits must be
   set and clear respectively to continue, otherwise the first bit decides; skips the false branch otherwise. */
s32 script_op_condition_alternate_flag_transition_pair(u32 *args) {
    u32 n;
    s32 v;
    u32 w;

    n = args[0];
    v = args[1];
    D_0048BEE8[D_0048BF51[0]]++;
    if (v != 0) {
        if ((1 << (n & 0x1F)) & ((u32 *)&D_0048AC10)[n >> 5]) {
            w = D_0048ACD0[n >> 5];
            if (w & (1 << (n & 0x1F))) {
                Script_SkipFalseIf();
                return 2;
            }
        } else {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if ((1 << (n & 0x1F)) & ((u32 *)&D_0048AC10)[n >> 5]) {
            w = D_0048ACD0[n >> 5];
            if ((w & (1 << (n & 0x1F))) == 0) {
                Script_SkipFalseIf();
                return 2;
            }
        }
    }
    return 0;
}

/* Script op: like script_op_restart_type_five_byte_parameter_candidate with the full parameter set. */
s32 func_00660F70(u32 *args) {
    Zone *z;
    s32 id;
    s32 x;
    u16 w;
    s16 h;
    s32 c;
    u16 t;

    id = args[0];
    x = args[1];
    t = args[2];
    w = args[3];
    h = args[4];
    if (D_0023BD88 == 0x80) {
        return 0;
    }
    z = D_0023BD90;
    c = t;
    while (z != NULL) {
        if (z->kind == 5) {
            if (z->u.id == id) {
                reset_collision_proxy_type_five_contact_status_fields_candidate(z);
                z->on = 1;
                z->unk50 = w;
                z->unk6A = h;
                FIELD(z, s16, 0x6C) = 0;
                z->unk74 = x;
                FIELD(z, s32, 0x70) = c;
            }
            z = z->next;
        } else {
            z = z->next;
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

/* Op 0x153 checks the number of characters in room args[0]. For args[1] above 6, subtract
   6 and count those out of the game. 5 means any, 6 means everyone. Room -1 tests the
   total number of characters directly. */
s32 Scr_IfPlayerCountInRoom(u32 *args) {
    u32 room;
    s32 condition;
    u32 expected;
    u32 count;
    u32 i;
    s32 inGame;
    s32 outOfGame;
    DrawObjFull *p;
    s32 result;

    room = args[0];
    expected = args[1];
    condition = args[2];
    count = 0;
    inGame = 1;
    outOfGame = 0;
    D_0048BEE8[D_0048BF51[0]]++;
    if (room == -1) {
        if (expected == D_0023BE14) {
            count = 1;
        }
    } else {
        if (expected > 6) {
            expected -= 6;
            inGame = 0;
            outOfGame = 1;
        }
        if (expected == 6) {
            expected = D_0023BE14;
        }
        for (i = 0; i < D_0023BE14; i++) {
            p = &D_00476DD0[i];
            if (room == p->room) {
                if ((u8)Char_IsOutOfGame(p, 0) == 0) {
                    count += inGame;
                } else {
                    count += outOfGame;
                }
            }
        }
        if (expected != 5) {
            if (expected != count) {
                count = 0;
            } else {
                count = 1;
            }
        }
    }
    result = 0;
    if ((condition == 1 && count == 0) || (condition == 0 && count != 0)) {
        Script_SkipFalseIf();
        result = 2;
    }
    return result;
}

/* Script op: rewrites the position and one word of the first scene record that matches the given two bytes. */
s32 script_op_update_matching_scene_record_transform(u32 *args) {
    u16 w;
    s16 i;
    EnemySet *r;
    s32 x;
    u8 m;
    s32 y;
    u8 k;
    s32 z;

    x = args[2];
    y = args[3];
    z = args[4];
    w = args[5];
    k = args[0];
    m = args[1];
    r = D_0071A030;
    for (i = 0; i < D_0048C01E[0]; i++, r++) {
        if (r->flag == k) {
            if (r->unk2D == m) {
                r->pos[0] = x;
                r->pos[1] = y;
                r->pos[2] = z;
                r->rot[1] = w;
                break;
            }
        }
    }
    return 0;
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
    if (o == NULL || o->active == 0 || o->isNpc != 0) {
        return 0;
    }
    if (Char_FindItemSlot(o, id, p) & 0xFF) {
        ((u32 *)&D_0048AC10)[n >> 5] |= 1 << (n & 0x1F);
    } else {
        ((u32 *)&D_0048AC10)[n >> 5] &= ~(1 << (n & 0x1F));
    }
    return 0;
}

/* Op 0x95: once room counter args[2] is used up and flag args[4] is not set, ends the player's job in slot args[3]
   (when it is the mode 6 callback), starts the actor bound callback task args[0] (mode 6 when args[1] is set) and
   sets the flag. */
s32 script_op_start_actor_callback(u32 *args) {
    s32 table = args[0];
    s32 sel = args[1];
    s32 col = args[2];
    s32 slot = args[3];
    u32 flag = args[4];
    s32 free = 0;
    Job *j;
    u8 *rec;
    s32 id;

    if ((s16)D_00472F90[*(u16 *)0x3065AC][col] <= 0) {
        free = 1;
    }
    if (free != 0 && !FlagSet(D_0048AD90, flag)) {
        j = &D_00387670[D_0048BF60.unk1D][slot];
        if (j->active != 0 && j->fn == D_006D67AC[0] && j->step == 6) {
            clear_gameplay_ui_owner_gate_and_close_candidate();
            publish_actor_pending_interaction_code_candidate(&D_00476DD0[D_0048BF60.unk1D], 0x1C);
            rec = (u8 *)j->args[1];
            if (*(s32 *)(rec + 0x58) == 2) {
                PlayerFlag_Put(*(s32 *)(rec + 0x5C), 0, D_0048BF60.unk1D);
            }
            if ((s8)j->unk7[1] != 0) {
                claim_timed_slot(j->args[0], 0, 0, D_0048BF60.unk1D);
            }
            Job_Clear(j);
        }
        id = (*(u8 **)(D_003065F4[0] + 0x8004))[table];
        if (sel != 0) {
            sel = 6;
        }
        create_actor_bound_callback_task(&D_00476DD0[D_0048BF60.unk1D], id, sel);
        EvFlag_PutAsOurs(flag, 1);
    }
    return 0;
}

/* Motion step (act[2] 0xFF, 0 to 3): starts motion 5 or 0x19/0x1A by the current frame and act[1], waits for the
   animation and the view check, then hands over to func_006D3980. */
void func_006D1360(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 2;
        if (D_0070951C[0] != (u16)t->layers[0].frame) {
            func_006D36F0(t, t->act[1] == 0 ? 0x19 : 0x1A, 0, 0.0f, 10.0f);
        } else {
            t->act[2] = 1;
            func_006D36F0(t, 5, 0, 0.0f, 5.0f);
            t->parts[33] |= 1;
        }
        t->unkC36 = 0x3C;
        break;
    case 0:
        t->act[2] = 2;
        if (D_0070951C[0] != (u16)t->layers[0].frame) {
            func_006D36F0(t, t->act[1] == 0 ? 0x19 : 0x1A, 0, 0.0f, 10.0f);
            break;
        }
        t->act[2] = 1;
        func_006D36F0(t, 5, 0, 0.0f, 5.0f);
        t->parts[33] |= 1;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f)) {
            t->act[2]++;
            func_006D36F0(t, t->act[1] == 0 ? 0x19 : 0x1A, 0, 0.0f, 10.0f);
        }
        break;
    case 2:
        if (Thing_IsInView(t, D_0023C028->pos, 0x1554)) {
            t->act[2] = 2;
            FIELD(t, s16, 0xC) = -1;
        }
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f)) {
            func_006D3980(t);
        }
        break;
    }
}
