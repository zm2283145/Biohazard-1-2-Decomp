/* BOTH GAMES | game > talk > conditions > conditions_2.c */
/* GAME.BIN: telling the others (online the other players, offline the partners' code) about a
   character's state: one message kind per call, not the same kind twice in a row. */

#include "common.h"
#include "enemy.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "gamedecl.h"
#include "talkcond.h"
extern DrawObjFull gPlayers[];
extern s32 D_00719668[];        /* the timers (frames) */
extern DrawObjFull *gNpcList;     /* the NPCs in use */
extern DrawObjFull *gEnemyList;     /* the things */
DrawObjFull *Npc_FindByModel(s16 id);
s8 test_actor_c94_bit8_clear(DrawObjFull *t);
s16 condition_compare_actor_unsigned_d14(u8 *c, DrawObjFull *p);
s16 condition_compare_actor_unsigned_d16(u8 *c, DrawObjFull *p);
s16 condition_compare_indexed_actor_d18(u8 *c, DrawObjFull *p);
s16 condition_compare_enabled_other_actor_count_in_local_actor_room_candidate(u8 *c, DrawObjFull *p);
s16 condition_compare_active_other_actor(u8 *c, DrawObjFull *p);
s16 condition_match_fixed_actor_excluded_status_to_operation_byte_candidate(u8 *c, DrawObjFull *p);
s16 func_005C7210(u8 *c, DrawObjFull *p);
s16 condition_compare_nonnegative_fixed(u8 *c, DrawObjFull *p);
s16 condition_find_nonnegative_linked_target(u8 *c, DrawObjFull *p);
s16 condition_test_selected_bit_in_scene_bank_four_b_nine_c_zero_zero_candidate(u8 *c, DrawObjFull *p);
s16 condition_compare_actor_motion_action(u8 *c, DrawObjFull *p);
s16 condition_compare_global_byte_four_b_ae(u8 *c, DrawObjFull *p);
s16 condition_compare_actor_d32_to_selector(u8 *c, DrawObjFull *p);
s16 condition_compare_actor_unsigned_d30(u8 *c, DrawObjFull *p);
s16 condition_compare_any_other_enabled_same_room_actor_distance_against_eight_hundred_candidate(u8 *c, DrawObjFull *p);
s16 condition_compare_any_other_enabled_same_room_actor_distance_against_two_hundred_candidate(u8 *c, DrawObjFull *p);
s16 condition_compare_active_enabled_linked(u8 *c, DrawObjFull *p);
s16 condition_compare_indexed_actor_fb0_byte(u8 *c, DrawObjFull *p);
s16 condition_compare_indexed_actor_d34(u8 *c, DrawObjFull *p);
s16 condition_compare_indexed_actor_d54(u8 *c, DrawObjFull *p);
s16 condition_compare_inventory_selector(u8 *c, DrawObjFull *p);
s16 condition_compare_actor_d33_to_word(u8 *c, DrawObjFull *p);
s16 condition_compare_actor_packed_status(u8 *c, DrawObjFull *p);
s16 condition_compare_actor_packed_bit(u8 *c, DrawObjFull *p);
s16 condition_compare_actor_bit(u8 *c, DrawObjFull *p);
s16 condition_compare_actor_packed_status_variant_three_with_inventory_bit_candidate(u8 *c, DrawObjFull *p);
s16 condition_compare_actor_signed_dcc_word(u8 *c, DrawObjFull *p);
s16 condition_compare_unbounded_byte_bank(u8 *c, DrawObjFull *p);

/* Kind 0xE: a random 0-9 against val (op c->not: ==, !=, <, >, <=, >=).
   Both games. */
s32 TalkCond_Random(TalkCond *c, DrawObjFull *p) {
    u8 r = (random_number(1) & 0xFFFF) % 10;

    switch (c->not) {
    case 0:
        return r == c->val;
    case 1:
        return r != c->val;
    case 2:
        return r < c->val;
    case 3:
        return r > c->val;
    case 4:
        return r <= c->val;
    case 5:
        return r >= c->val;
    default:
        return 0;
    }
}

/* Kind 0x16: the state (0xBA0) of the one p talks to (0xDC2: a player, or an NPC by id).
   File 2 keeps its own status bits and has a seventh state (bit 0x20).
   Both games. */
s32 TalkCond_PartnerState(TalkCond *c, DrawObjFull *p) {
    DrawObjFull *q;
    s32 f;

    if (p->listenerPlayer < 0) {
        if (p->listener < 0) {
            return 0;
        }
        q = &gPlayers[p->listener];
    } else {
        q = Npc_FindByModel(p->listener);
        if (q == NULL) {
            return 0;
        }
    }
    f = q->status;
    if (c->not== 0) {
        switch (c->val) {
        case 0:
            return !((f & VER(0x33, 0x6B)) != 0);
        case 1:
            return (f & 1) != 0;
        case 2:
            return (f & 2) != 0;
        case 3:
            return 0;
        case 4:
            return (f & VER(0x10, 0x8)) != 0;
        case 5:
            return (f & VER(0x20, 0x40)) != 0;
#ifdef VERSION_F2
        case 6:
            return (f & 0x20) != 0;
#endif
        default:
            return 0;
        }
    } else if (c->not== 1) {
        switch (c->val) {
        case 0:
            return (f & VER(0x33, 0x6B)) != 0;
        case 1:
            return !((f & 1) != 0);
        case 2:
            return !((f & 2) != 0);
        case 3:
            return 0;
        case 4:
            return !((f & VER(0x10, 0x8)) != 0);
        case 5:
            return !((f & VER(0x20, 0x40)) != 0);
#ifdef VERSION_F2
        case 6:
            return !((f & 0x20) != 0);
#endif
        default:
            return 0;
        }
    }
    return 0;
}

/* Kind 0x13: p's health against val (op c->not: ==, !=, <, >, <=, >=).
   File 1 only. */
s32 TalkCond_Health(TalkCond *c, DrawObjFull *p) {
    switch (c->not) {
    case 0:
        return p->hp == c->val;
    case 1:
        return p->hp != c->val;
    case 2:
        return p->hp < c->val;
    case 3:
        return p->hp > c->val;
    case 4:
        return p->hp <= c->val;
    case 5:
        return p->hp >= c->val;
    default:
        return 0;
    }
}

/* Kind 0: timer arg is running (or not, as val says).
   Both games. */
s32 TalkCond_TimerRunning(TalkCond *c, DrawObjFull *p) {
    s32 t = c->arg;
    s32 on = 0;
    u32 w;

    w = D_00719628[(u32)t >> 5];
    if (w & (1 << (t % 32))) {
        on = 1;
    }
    if (c->not== 0) {
        return on == c->val;
    }
    if (c->not== 1) {
        return on != c->val;
    }
    return 0;
}

/* Kind 1: timer arg (in seconds) against val, while it runs.
   Both games. */
s32 TalkCond_TimerValue(TalkCond *c, DrawObjFull *p) {
    s32 fps = gOptionsHalfRate[0] != 0 ? 0x1E : 0x3C;
    s32 t = c->arg;
    u32 w;

    w = D_00719628[(u32)t >> 5];
    if (w & (1 << (t % 32))) {
        switch (c->not) {
        case 0:
            return c->val == D_00719668[t] / fps;
        case 1:
            return c->val != D_00719668[t] / fps;
        case 2:
            return D_00719668[t] / fps < c->val;
        case 3:
            return D_00719668[t] / fps > c->val;
        case 4:
            return D_00719668[t] / fps <= c->val;
        case 5:
            return D_00719668[t] / fps >= c->val;
        default:
            return 0;
        }
    }
    return 0;
}

/* Kind 0x17: p's 0xD28 in seconds against val (op c->not: ==, !=, <, >, <=, >=).
   File 1 only. */
s32 condition_compare_actor_unsigned_d28(TalkCond *c, DrawObjFull *p) {
    u32 t = (u32)p->unkD28 / 60;

    switch (c->not) {
    case 0:
        return t == (u32)c->val;
    case 1:
        return t != (u32)c->val;
    case 2:
        return t < (u32)c->val;
    case 3:
        return t > (u32)c->val;
    case 4:
        return t <= (u32)c->val;
    case 5:
        return t >= (u32)c->val;
    default:
        return 0;
    }
}

/* Kind 0x18: p's 0xD2C in seconds against val (op c->not: ==, !=, <, >, <=, >=).
   File 1 only. */
s32 condition_compare_actor_unsigned_d2c(TalkCond *c, DrawObjFull *p) {
    u32 t = (u32)p->unkD2C / 60;

    switch (c->not) {
    case 0:
        return t == (u32)c->val;
    case 1:
        return t != (u32)c->val;
    case 2:
        return t < (u32)c->val;
    case 3:
        return t > (u32)c->val;
    case 4:
        return t <= (u32)c->val;
    case 5:
        return t >= (u32)c->val;
    default:
        return 0;
    }
}

/* Kind 0xB: p talks to an NPC (unkDC2 its model + 1) whose model is val (or not).
   File 1 only. */
s32 TalkCond_TalksToNpc(TalkCond *c, DrawObjFull *p) {
    DrawObjFull *q;
    s16 m;

    if (p->listenerPlayer < 0) {
        return 0;
    }
    m = p->listener;
    if (m < 0) {
        return 0;
    }
    q = gNpcList;
    while (q != NULL) {
        /* (an inactive one in the list keeps it here, as in the original) */
        if (q->active != 0) {
            if (q->npcModel == m) {
                break;
            }
            q = q->next;
        }
    }
    if (q == NULL) {
        return 0;
    }
    if (c->not== 0) {
        return c->val == q->npcModel;
    }
    if (c->not== 1) {
        return c->val != q->npcModel;
    }
    return 0;
}

/* Kind 0xA: p talks to the player numbered val (or not).
   File 1 only. */
s32 TalkCond_TalksToPlayer(TalkCond *c, DrawObjFull *p) {
    if (p->listenerPlayer >= 0) {
        return 0;
    }
    if (p->listener < 0) {
        return 0;
    }
    if (c->not== 0) {
        return c->val == p->listener;
    }
    if (c->not== 1) {
        return c->val != p->listener;
    }
    return 0;
}

/* Kind 0x1A: the one p talks to stands on floor kind val (0x54F).
   File 1 only. */
s32 TalkCond_PartnerFloor(TalkCond *c, DrawObjFull *p) {
    DrawObjFull *q;

    if (p->listenerPlayer < 0) {
        if (p->listener < 0) {
            return 0;
        }
        q = &gPlayers[p->listener];
    } else {
        q = Npc_FindByModel(p->listener);
        if (q == NULL) {
            return 0;
        }
    }
    if (c->val == q->motionKind) {
        return 1;
    }
    return 0;
}

/* Kind 0x14: the health of the one p talks to (read as a player's even for an NPC) against val.
   File 1 only. */
s32 TalkCond_PartnerHealth(TalkCond *c, DrawObjFull *p) {
    s16 *who;
    DrawObjFull *q;

    if (p->listenerPlayer < 0) {
        if (*(who = &p->listener) < 0) {
            return 0;
        }
    } else if (Npc_FindByModel(*(who = &p->listener)) == NULL) {
        return 0;
    }
    q = &gPlayers[*who];
    switch (c->not) {
    case 0:
        return q->hp == c->val;
    case 1:
        return q->hp != c->val;
    case 2:
        return q->hp < c->val;
    case 3:
        return q->hp > c->val;
    case 4:
        return q->hp <= c->val;
    case 5:
        return q->hp >= c->val;
    default:
        return 0;
    }
}
u8 Char_FindItemSlot(DrawObjFull *o, u16 id);

/* Kind 2: p has item arg (or not, val 0).
   Both games. */
s32 TalkCond_HasItem(TalkCond *c, DrawObjFull *p) {
    if (Char_FindItemSlot(p, c->arg)) {
        return c->val != 0;
    }
    return !(c->val != 0);
}

/* Kind 0x10: p's room is val (or not).
   Both games. */
s32 TalkCond_InRoom(TalkCond *c, DrawObjFull *p) {
    if (c->not== 0) {
        return c->val == p->room;
    }
    if (c->not== 1) {
        return c->val != p->room;
    }
    return 0;
}

/* Kind 0x15: p's state (0xBA0): 0 fine (none of 0xB3), 1, 2, 4 0x10, 5 0x20, 6 0x80 (or not).
   Both games. */
s32 TalkCond_State(TalkCond *c, DrawObjFull *p) {
    if (c->not== 0) {
        switch (c->val) {
        case 0:
            return !((p->status & VER(0xB3, 0x6B)) != 0);
        case 1:
            return (p->status & 1) != 0;
        case 2:
            return (p->status & 2) != 0;
        case 3:
            return 0;
        case 4:
            return (p->status & VER(0x10, 8)) != 0;
        case 5:
            return (p->status & VER(0x20, 0x40)) != 0;
        case 6:
            return (p->status & VER(0x80, 0x20)) != 0;
        default:
            return 0;
        }
    } else if (c->not== 1) {
        switch (c->val) {
        case 0:
            return (p->status & VER(0xB3, 0x6B)) != 0;
        case 1:
            return !((p->status & 1) != 0);
        case 2:
            return !((p->status & 2) != 0);
        case 3:
            return 0;
        case 4:
            return !((p->status & VER(0x10, 8)) != 0);
        case 5:
            return !((p->status & VER(0x20, 0x40)) != 0);
        case 6:
            return !((p->status & VER(0x80, 0x20)) != 0);
        default:
            return 0;
        }
    }
    return 0;
}

/* Kind 0x30: the character of the other player p's 0x80 talk command names is val (or not).
   File 1 only. */
s16 TalkCond_CommandTarget(TalkCond *c, DrawObjFull *p) {
    s32 k = p->talkCmd;

    if (k == 0) {
        return 0;
    }
    if (!((s8)k & 0x80)) {
        return 0;
    }
    if (c->not== 0) {
        return p->others[(s8)k & 0x7F] == c->val;
    }
    return p->others[(s8)k & 0x7F] != c->val;
}

/* Kind 0x2C: whether another character in p's room is within (op c->not) arg across the floor;
   val 0 asks for none.
   Both games. */
s32 TalkCond_CharacterNear(TalkCond *c, DrawObjFull *p) {
    f32 r = c->arg;
    DrawObjFull *q;
    s32 i;
    s32 f;
    f32 d;
    f32 dx;
    f32 dz;

    f = 0;
    q = gPlayers;
    for (i = 0; i < 8; i++, q++) {
        if ((q->active & q->visible) && (p->type != 0 || q != p) && p->room == q->room) {
            dx = q->pos[0] - p->pos[0];
            dz = q->pos[2] - p->pos[2];
            d = Math_SafeSqrt(dx * dx + dz * dz);
            switch (c->not) {
            case 0:
                if (d <= r) {
                    f = 1;
                }
                break;
            case 1:
                if (!(d <= r)) {
                    f = 1;
                }
                break;
            case 2:
                if (d < r) {
                    f = 1;
                }
                break;
            case 3:
                if (!(d <= r)) {
                    f = 1;
                }
                break;
            case 4:
                if (d <= r) {
                    f = 1;
                }
                break;
            case 5:
                if (!(d < r)) {
                    f = 1;
                }
                break;
            }
        }
    }
    if (c->val == 0) {
        return !(f != 0);
    }
    return f != 0;
}

#ifdef VERSION_F2
/* File 2 tests bit 0 of the thing's enemy flags (0xCB0) where File 1 tests bit 0 of unk548. */
#define THING_SKIPPED(q) (((Enemy *)(q))->enemyFlags & 1)
#else
#define THING_SKIPPED(q) ((q)->unk548 & 1)
#endif

/* Kind 0x11: whether a (shown, test_actor_c94_bit8_clear) thing is within (op c->not) 800 of p across the
   floor, as val says.
   Both games. */
s32 TalkCond_ThingWithin800(TalkCond *c, DrawObjFull *p) {
    DrawObjFull *q = gEnemyList;
    s32 f;
    f32 d;
    f32 dx;
    f32 dz;

    for (f = 0; q != NULL; q = q->next) {
        if (q->active && q->visible && !THING_SKIPPED(q) && test_actor_c94_bit8_clear(q)) {
            dx = q->pos[0] - p->pos[0];
            dz = q->pos[2] - p->pos[2];
            d = Math_SafeSqrt(dx * dx + dz * dz);
            switch (c->not) {
            case 0:
                if (d <= 800.0f) {
                    f = 1;
                }
                break;
            case 1:
                if (!(d <= 800.0f)) {
                    f = 1;
                }
                break;
            case 2:
                if (d < 800.0f) {
                    f = 1;
                }
                break;
            case 3:
                if (!(d <= 800.0f)) {
                    f = 1;
                }
                break;
            case 4:
                if (d <= 800.0f) {
                    f = 1;
                }
                break;
            case 5:
                if (!(d < 800.0f)) {
                    f = 1;
                }
                break;
            }
        }
    }
    return c->val == f;
}

/* Kind 0x12: whether a (shown, test_actor_c94_bit8_clear) thing is within (op c->not) arg of p across the
   floor, as val says.
   Both games. */
s32 TalkCond_ThingWithin(TalkCond *c, DrawObjFull *p) {
    DrawObjFull *q = gEnemyList;
    f32 r = c->arg;
    s32 f;
    f32 d;
    f32 dx;
    f32 dz;

    for (f = 0; q != NULL; q = q->next) {
        if (q->active && q->visible && !THING_SKIPPED(q) && test_actor_c94_bit8_clear(q)) {
            dx = q->pos[0] - p->pos[0];
            dz = q->pos[2] - p->pos[2];
            d = Math_SafeSqrt(dx * dx + dz * dz);
            switch (c->not) {
            case 0:
                if (d <= r) {
                    f = 1;
                }
                break;
            case 1:
                if (!(d <= r)) {
                    f = 1;
                }
                break;
            case 2:
                if (d < r) {
                    f = 1;
                }
                break;
            case 3:
                if (!(d <= r)) {
                    f = 1;
                }
                break;
            case 4:
                if (d <= r) {
                    f = 1;
                }
                break;
            case 5:
                if (!(d < r)) {
                    f = 1;
                }
                break;
            }
        }
    }
    return c->val == f;
}

/* Kind 0x2E: p's talk command (0xDA9) is val (or not); none, or 0x80 ones, never.
   Both games. */
s16 TalkCond_TalkCommand(TalkCond *c, DrawObjFull *p) {
    s32 k = p->talkCmd;

    if (k == 0) {
        return 0;
    }
    if ((s8)k & 0x80) {
        return 0;
    }
    if (c->not== 0) {
        return (s8)k == c->val;
    }
    return (s8)k != c->val;
}

/* A talk (or event) condition (8 bytes: its kind first) for p: each kind's check; 0xFF is
   always true.
   File 1 only. */
s16 TalkCond_Check(u8 *c, DrawObjFull *p) {
    s16 r;

    switch (c[0]) {
    case 0x0:
        r = TalkCond_TimerRunning((TalkCond *)c, p);
        break;
    case 0x1:
        r = TalkCond_TimerValue((TalkCond *)c, p);
        break;
    case 0x2:
        r = TalkCond_HasItem((TalkCond *)c, p);
        break;
    case 0x3:
        r = condition_compare_actor_unsigned_d14(c, p);
        break;
    case 0x4:
        r = condition_compare_actor_unsigned_d16(c, p);
        break;
    case 0x5:
        r = condition_compare_indexed_actor_d18(c, p);
        break;
    case 0x6:
        r = condition_compare_enabled_other_actor_count_in_local_actor_room_candidate(c, p);
        break;
    case 0x7:
        r = condition_compare_active_other_actor(c, p);
        break;
    case 0x8:
        r = condition_match_fixed_actor_excluded_status_to_operation_byte_candidate(c, p);
        break;
    case 0x9:
        r = func_005C7210(c, p);
        break;
    case 0xA:
        r = TalkCond_TalksToPlayer((TalkCond *)c, p);
        break;
    case 0xB:
        r = condition_compare_nonnegative_fixed(c, p);
        break;
    case 0xC:
        r = TalkCond_TalksToNpc((TalkCond *)c, p);
        break;
    case 0xD:
        r = condition_find_nonnegative_linked_target(c, p);
        break;
    case 0xE:
        r = TalkCond_Random((TalkCond *)c, p);
        break;
    case 0xF:
        r = condition_test_selected_bit_in_scene_bank_four_b_nine_c_zero_zero_candidate(c, p);
        break;
    case 0x10:
        r = TalkCond_InRoom((TalkCond *)c, p);
        break;
    case 0x11:
        r = TalkCond_ThingWithin800((TalkCond *)c, p);
        break;
    case 0x12:
        r = TalkCond_ThingWithin((TalkCond *)c, p);
        break;
    case 0x13:
        r = TalkCond_Health((TalkCond *)c, p);
        break;
    case 0x14:
        r = TalkCond_PartnerHealth((TalkCond *)c, p);
        break;
    case 0x15:
        r = TalkCond_State((TalkCond *)c, p);
        break;
    case 0x16:
        r = TalkCond_PartnerState((TalkCond *)c, p);
        break;
    case 0x17:
        r = condition_compare_actor_unsigned_d28((TalkCond *)c, p);
        break;
    case 0x18:
        r = condition_compare_actor_unsigned_d2c((TalkCond *)c, p);
        break;
    case 0x19:
        r = condition_compare_actor_motion_action(c, p);
        break;
    case 0x1A:
        r = TalkCond_PartnerFloor((TalkCond *)c, p);
        break;
    case 0x1B:
        r = condition_compare_global_byte_four_b_ae(c, p);
        break;
    case 0x1D:
        r = condition_compare_actor_d32_to_selector(c, p);
        break;
    case 0x1E:
        r = condition_compare_actor_unsigned_d30(c, p);
        break;
    case 0x1F:
        r = condition_compare_any_other_enabled_same_room_actor_distance_against_eight_hundred_candidate(c, p);
        break;
    case 0x20:
        r = condition_compare_any_other_enabled_same_room_actor_distance_against_two_hundred_candidate(c, p);
        break;
    case 0x21:
        r = condition_compare_active_enabled_linked(c, p);
        break;
    case 0x22:
        r = condition_compare_indexed_actor_fb0_byte(c, p);
        break;
    case 0x23:
        r = condition_compare_inventory_selector(c, p);
        break;
    case 0x24:
        r = condition_compare_indexed_actor_d34(c, p);
        break;
    case 0x25:
        r = condition_compare_actor_d33_to_word(c, p);
        break;
    case 0x26:
        r = condition_compare_indexed_actor_d54(c, p);
        break;
    case 0x27:
        r = condition_compare_actor_packed_status(c, p);
        break;
    case 0x28:
        r = condition_compare_actor_packed_bit(c, p);
        break;
    case 0x29:
        r = condition_compare_actor_bit(c, p);
        break;
    case 0x2A:
        r = condition_compare_actor_packed_status_variant_three_with_inventory_bit_candidate(c, p);
        break;
    case 0x2B:
        r = condition_compare_actor_signed_dcc_word(c, p);
        break;
    case 0x2C:
        r = TalkCond_CharacterNear((TalkCond *)c, p);
        break;
    case 0x2E:
        r = TalkCond_TalkCommand((TalkCond *)c, p);
        break;
    case 0x2F:
        r = condition_compare_unbounded_byte_bank(c, p);
        break;
    case 0x30:
        r = TalkCond_CommandTarget((TalkCond *)c, p);
        break;
    case 0xFF:
        r = 1;
        break;
    default:
        r = 0;
        break;
    }
    return (s16)(s32)r;
}
