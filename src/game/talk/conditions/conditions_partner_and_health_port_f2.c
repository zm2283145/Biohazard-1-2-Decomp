/* FILE 2 ONLY | game > talk > conditions > conditions_partner_and_health_port_f2.c */
#define UPSTREAM_F2_PORT 1
/* GAME.BIN: more talk conditions (timers, items, rooms, health, state, distances, talk commands) and TalkCond_Check,
   File 1's switch that runs the condition a line names. Each condition answers 1 (the line may be said) or 0. A
   condition holds c->not (an operator, or 1 to turn the answer round), c->arg and c->val; conditions.c lists the
   operators.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "enemy.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "gamedecl.h"
#include "talkcond.h"
#include "caterpillar_init_f1.h"
#include "enums/actor_type.h"
#ifdef VERSION_F2
#include "talk_cond_check_f2.h"
#endif
extern s32 D_00719668[];        /* the timers (frames) */
extern DrawObjFull *gNpcList;     /* the NPCs in use */
extern DrawObjFull *gEnemyList;     /* the things */
DrawObjFull *Npc_FindByModel(s16 id);
s8 test_actor_c94_bit8_clear(DrawObjFull *t);
s16 condition_compare_actor_unsigned_d14(u8 *c, DrawObjFull *p);
s16 condition_compare_actor_unsigned_d16(u8 *c, DrawObjFull *p);
s16 condition_compare_indexed_actor_d18(u8 *c, DrawObjFull *p);
s16 condition_count_others_in_room(u8 *c, DrawObjFull *p);
s16 condition_compare_active_other_actor(u8 *c, DrawObjFull *p);
s16 condition_match_fixed_actor_excluded_status_to_operation_byte_candidate(u8 *c, DrawObjFull *p);
s16 func_005C7210(u8 *c, DrawObjFull *p);
s16 condition_compare_nonnegative_fixed(u8 *c, DrawObjFull *p);
s16 condition_find_nonnegative_linked_target(u8 *c, DrawObjFull *p);
s16 condition_test_selected_bit_in_scene_bank_four_b_nine_c_zero_zero_candidate(u8 *c, DrawObjFull *p);
s16 TalkCond_MotionKindIs(u8 *c, DrawObjFull *p);
s16 condition_compare_global_byte_four_b_ae(u8 *c, DrawObjFull *p);
s16 condition_compare_actor_d32_to_selector(u8 *c, DrawObjFull *p);
s16 condition_compare_actor_unsigned_d30(u8 *c, DrawObjFull *p);
s16 condition_other_actor_distance_800(u8 *c, DrawObjFull *p);
s16 condition_other_actor_distance_200(u8 *c, DrawObjFull *p);
s16 condition_compare_active_enabled_linked(u8 *c, DrawObjFull *p);
s16 condition_compare_indexed_actor_fb0_byte(u8 *c, DrawObjFull *p);
s16 condition_compare_indexed_actor_d34(u8 *c, DrawObjFull *p);
s16 condition_compare_indexed_actor_d54(u8 *c, DrawObjFull *p);
s16 condition_compare_inventory_selector(u8 *c, DrawObjFull *p);
s16 condition_compare_actor_d33_to_word(u8 *c, DrawObjFull *p);
s16 condition_compare_actor_packed_status(u8 *c, DrawObjFull *p);
s16 condition_compare_actor_packed_bit(u8 *c, DrawObjFull *p);
s16 condition_compare_actor_bit(u8 *c, DrawObjFull *p);
s16 condition_health_and_held_bit_equals(u8 *c, DrawObjFull *p);
s16 condition_compare_actor_signed_dcc_word(u8 *c, DrawObjFull *p);
s16 condition_compare_unbounded_byte_bank(u8 *c, DrawObjFull *p);

/* Talk condition 0x0E: rolls a random number from 0 to 9 and compares it with c->val, by operator c->not (0 equal, 1
   different, 2 less, 3 more, 4 at most, 5 at least); lets a line be said only some of the time.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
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
#endif

/* Talk condition 0x16: tests the state of the one character p talks to (a player, or a non-player character found by
   Npc_FindByModel) by its status (person_fields.h: the value 1 bleeding, 2 poisoned, 0x10 dying, 0x20 dead): c->val
   0 asks for none of 1, 2, 0x10 and 0x20 (0x33: well), 1 bleeding, 2 poisoned, 4 dying, 5 dead (3 never passes).
   c->not 1 turns the answer round. 0 when p talks to no one.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
s32 TalkCond_PartnerAction(TalkCond *c, DrawObjFull *p) {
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
            return !((f & 0x33) != 0);
        case 1:
            return (f & 1) != 0;
        case 2:
            return (f & 2) != 0;
        case 3:
            return 0;
        case 4:
            return (f & 0x10) != 0;
        case 5:
            return (f & 0x20) != 0;
        default:
            return 0;
        }
    } else if (c->not== 1) {
        switch (c->val) {
        case 0:
            return (f & 0x33) != 0;
        case 1:
            return !((f & 1) != 0);
        case 2:
            return !((f & 2) != 0);
        case 3:
            return 0;
        case 4:
            return !((f & 0x10) != 0);
        case 5:
            return !((f & 0x20) != 0);
        default:
            return 0;
        }
    }
    return 0;
}
#endif

/* Talk condition 0x13: compares character p's health points (hp) with c->val, by operator c->not (0 equal, 1
   different, 2 less, 3 more, 4 at most, 5 at least).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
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
#endif

/* Talk condition 0x00: answers whether game timer c->arg is running (1) or not (0) is c->val (c->not 0) or is not
   (c->not 1).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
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
#endif

/* Talk condition 0x01: while game timer c->arg runs, compares its time in whole seconds (its frames divided by 30 at
   30 a second, or by 60 in the 60-a-second branch) with c->val, by operator c->not (0 equal, 1 different, 2 less, 3
   more, 4 at most, 5 at least); 0 when the timer is stopped.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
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
#endif

/* Talk condition 0x17: compares how long ago the character was last hit with c->val, by operator c->not (0 equal, 1
   different, 2 less, 3 more, 4 at most, 5 at least). The time is a count of frames since a hit last landed on the
   character (kept at 0xD28: Char_TakePendingHit sets it to 0, func_0063AB00 adds 1 each frame, 30 a second),
   divided by 60, so each 1 of c->val is 2 seconds.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
#if 0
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
#endif

/* Talk condition 0x18: compares how long ago the character last hit an enemy with c->val, by operator c->not (0
   equal, 1 different, 2 less, 3 more, 4 at most, 5 at least). The time is a count of frames since an enemy last took
   a hit from the character (kept at 0xD2C: clear_class_zero_actor_d2c_word_candidate sets it to 0, increment_actor_counter_d2c_unless_disabled adds 1
   each frame, 30 a second), divided by 60, so each 1 of c->val is 2 seconds.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
#if 0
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
#endif

/* Talk condition 0x0C: answers 1 when the non-player character p talks to has model c->val (c->not 0) or not (c->not
   1); 0 while p talks to a player or no one. condition_find_nonnegative_linked_target (0x0D) is the same code. @bug:
   an inactive character in the list is never stepped over, so the search never ends if it meets one.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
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
#endif

/* Talk condition 0x0A: answers 1 when the player character p talks to is c->val (c->not 0) or is not (c->not 1); 0
   while p talks to a non-player character or no one. condition_compare_nonnegative_fixed (0x0B) is the same code.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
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
#endif

/* Talk condition 0x1A: answers 1 when the motion kind of the one p talks to (a player, or a non-player character
   found by Npc_FindByModel) is c->val; 0 when p talks to no one. The motion kind (motionKind) is a number for what
   that one is doing, kept so others can see it (such as standing, running or aiming; the full list is not worked
   out yet).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
s32 TalkCond_ListenerMotionKind(TalkCond *c, DrawObjFull *p) {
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
#endif

/* Talk condition 0x14: compares the health points of the one p talks to with c->val, by operator c->not (0 equal, 1
   different, 2 less, 3 more, 4 at most, 5 at least). It reads the player in that number's place even when the
   listener is a non-player character (only checking that the character exists).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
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
#endif
u8 Char_FindItemSlot(DrawObjFull *o, u16 id);

/* Talk condition 0x02: answers 1 when character p carries item c->arg (Char_FindItemSlot) and c->val is not 0, or
   carries none and c->val is 0.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
s32 TalkCond_HasItem(TalkCond *c, DrawObjFull *p) {
    if (Char_FindItemSlot(p, c->arg)) {
        return c->val != 0;
    }
    return !(c->val != 0);
}
#endif

/* Talk condition 0x10: answers 1 when character p's room number is c->val (c->not 0) or is not (c->not 1).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
s32 TalkCond_InRoom(TalkCond *c, DrawObjFull *p) {
    if (c->not== 0) {
        return c->val == p->room;
    }
    if (c->not== 1) {
        return c->val != p->room;
    }
    return 0;
}
#endif

/* Talk condition 0x15: tests character p's own state by its status (person_fields.h lists the values: 1 bleeding, 2
   poisoned, 8 and 0x10 dying, 0x20 dead): c->val 0 asks for none of the listed states (well), 1 bleeding, 2
   poisoned, and 4, 5 and 6 one more status value each (3 never passes). c->not 1 turns the answer round.
   Name: worked out from what it does.
   How the games differ: for 0, 4, 5 and 6, File 1 tests the values 0xB3 (none of 1, 2, 0x10, 0x20, 0x80), 0x10
   (dying), 0x20 (dead) and 0x80 (in no state to act); File 2 tests 0x6B (none of 1, 2, 8, 0x20, 0x40), 8 (dying),
   0x40 and 0x20 (dead). What 0x40 is in File 2 has not been checked.
   Games: Both games.
   Versions: Japanese. */
#if 0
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
#endif

#ifdef VERSION_F2
/* File 2's talk condition 0x16: TalkCond_PartnerAction (the state of the one p talks to) with File 2's status
   values: 0x6B for none (well), 8 (dying) for 4, 0x40 for 5, and a seventh state, 6 (0x20, dead). This copy was
   made from code shared by both games, so it still picks the numbers by game; in File 2 it always picks File 2's.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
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
#endif
#endif

/* Talk condition 0x30: the talk commands are the short calls the player makes to the others with the ad-lib buttons
   (Talk_CheckInput reads them). For a command aimed at another player (the value 0x80 in the
   command), answers 1 when that player's character is c->val (c->not 0) or is not (any other c->not); 0 for no
   command or one not aimed at a player.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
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
#endif

/* Talk condition 0x2C: answers 1 when another shown player in p's room is within c->arg game units across the floor
   (operators 0, 2 and 4) or farther (1, 3 and 5); c->val 0 turns the answer round.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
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
        if ((q->active & q->visible) && (p->type != ACTOR_TYPE_PLAYER || q != p) && p->room == q->room) {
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
#endif

#ifdef VERSION_F2
/* Which enemies do not count: File 2 skips those whose enemy flags hold the value 1 (the players' aim skips them);
   File 1 those whose action flags hold the value 1 (tilting to the ground). */
#define ACTOR_SKIPPED(q) (((Enemy *)(q))->enemyFlags & 1)
#else
#define ACTOR_SKIPPED(q) ((q)->actionFlags & 1)
#endif

/* Talk condition 0x11: answers 1 when whether a shown enemy (gEnemyList) is within 800 game units of p across the
   floor (operators 0, 2 and 4) or farther (1, 3 and 5) equals c->val (1 yes, 0 no). Two sorts of enemy do not
   count: those marked skipped (see below), and those whose enemy flags hold the value 8 (test_actor_c94_bit8_clear;
   what that value marks is not known yet; the typewriter has it).
   Name: worked out from what it does.
   How the games differ: skipped is the value 1 of the action flags in File 1 (tilting to the ground) and the value
   1 of the enemy flags in File 2 (the players' aim skips it).
   Games: Both games.
   Versions: Japanese. */
#if 0
s32 TalkCond_ThingWithin800(TalkCond *c, DrawObjFull *p) {
    DrawObjFull *q = gEnemyList;
    s32 f;
    f32 d;
    f32 dx;
    f32 dz;

    for (f = 0; q != NULL; q = q->next) {
        if (q->active && q->visible && !ACTOR_SKIPPED(q) && test_actor_c94_bit8_clear(q)) {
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
#endif

/* Talk condition 0x12: TalkCond_ThingWithin800 with the distance c->arg (game units) in place of 800; the same
   enemies do not count (skipped ones, and those with the value 8 in their enemy flags).
   Name: worked out from what it does.
   How the games differ: skipped is the value 1 of the action flags in File 1 and the value 1 of the enemy flags in
   File 2, as above.
   Games: Both games.
   Versions: Japanese. */
#if 0
s32 TalkCond_ThingWithin(TalkCond *c, DrawObjFull *p) {
    DrawObjFull *q = gEnemyList;
    f32 r = c->arg;
    s32 f;
    f32 d;
    f32 dx;
    f32 dz;

    for (f = 0; q != NULL; q = q->next) {
        if (q->active && q->visible && !ACTOR_SKIPPED(q) && test_actor_c94_bit8_clear(q)) {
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
#endif

/* Talk condition 0x2E: answers 1 when the talk command the player gave (talkCmd: the ad-lib call picked with the
   buttons, see condition 0x30) is c->val (c->not 0) or is not (any other c->not); 0 for no command or one aimed at
   another player (the value 0x80 in the command).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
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
#endif

/* Checks one talk condition (8 bytes, its number first) for character p and answers 1 (allowed) or 0: runs the
   function for its number (0x00 to 0x30, listed in the switch; 0xFF is always allowed, unknown numbers never).
   Talk_CheckEntry calls it for each of a line's four conditions whenever a character asks to talk. File 2's copy is
   still in assembly (at 0x005CAB40).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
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
        r = condition_count_others_in_room(c, p);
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
        r = TalkCond_PartnerAction((TalkCond *)c, p);
        break;
    case 0x17:
        r = condition_compare_actor_unsigned_d28((TalkCond *)c, p);
        break;
    case 0x18:
        r = condition_compare_actor_unsigned_d2c((TalkCond *)c, p);
        break;
    case 0x19:
        r = TalkCond_MotionKindIs(c, p);
        break;
    case 0x1A:
        r = TalkCond_ListenerMotionKind((TalkCond *)c, p);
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
        r = condition_other_actor_distance_800(c, p);
        break;
    case 0x20:
        r = condition_other_actor_distance_200(c, p);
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
        r = condition_health_and_held_bit_equals(c, p);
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
#endif

#ifdef VERSION_F2
/* Whether condition c of a line of talk holds for p: by its kind (c[0]), with five kinds File 1 does not have (0x31 to
   0x35: an enemy kind in the room, the open file's group and page, a global value).
   Runs when Talk_CheckEntryConditions calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s16 TalkCond_CheckF2(u8 *c, DrawObjFull *p) {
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
        r = func_005CB440(c, p);
        break;
    case 0x4:
        r = func_005CB4F0(c, p);
        break;
    case 0x5:
        r = condition_compare_indexed_actor_d18(c, p);
        break;
    case 0x6:
        r = TalkCond_CountOthersInRoom(c, p);
        break;
    case 0x7:
        r = TalkCond_CountOthers(c, p);
        break;
    case 0x8:
        r = condition_match_fixed_actor_excluded_status_to_operation_byte_candidate(c, p);
        break;
    case 0x9:
        r = func_005C7210(c, p);
        break;
    case 0xA:
        r = TalkCond_ListenerCharacter((TalkCond *)c, p);
        break;
    case 0xB:
        r = func_005CBA60(c, p);
        break;
    case 0xC:
        r = TalkCond_TalksToNpcF2((TalkCond *)c, p);
        break;
    case 0xD:
        r = TalkCond_ListenerIsNpc(c, p);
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
        r = check_health_percent_condition((TalkCond *)c, p);
        break;
    case 0x14:
        r = check_target_health_condition((TalkCond *)c, p);
        break;
    case 0x15:
        r = TalkCond_State((TalkCond *)c, p);
        break;
    case 0x16:
        r = TalkCond_PartnerState((TalkCond *)c, p);
        break;
    case 0x17:
        r = func_005CC6C0((TalkCond *)c, p);
        break;
    case 0x18:
        r = func_005CC760((TalkCond *)c, p);
        break;
    case 0x19:
        r = func_005CC800(c, p);
        break;
    case 0x1A:
        r = TalkCond_ListenerMotionKindIs((TalkCond *)c, p);
        break;
    case 0x1B:
        r = condition_compare_global_byte_four_b_ae(c, p);
        break;
    case 0x1D:
        r = condition_compare_actor_d32_to_selector(c, p);
        break;
    case 0x1E:
        r = func_005CC9D0(c, p);
        break;
    case 0x1F:
        r = TalkCond_OtherWithin800(c, p);
        break;
    case 0x20:
        r = TalkCond_OtherWithin200(c, p);
        break;
    case 0x21:
        r = check_visible_actor_count_condition(c, p);
        break;
    case 0x22:
        r = condition_compare_indexed_actor_fb0_byte(c, p);
        break;
    case 0x23:
        r = condition_compare_inventory_selector(c, p);
        break;
    case 0x24:
        r = func_005CCFD0(c, p);
        break;
    case 0x25:
        r = condition_compare_actor_d33_to_word(c, p);
        break;
    case 0x26:
        r = func_005CD0C0(c, p);
        break;
    case 0x27:
        r = func_005CD590(c, p);
        break;
    case 0x28:
        r = func_005CD640(c, p);
        break;
    case 0x29:
        r = func_005CD6F0(c, p);
        break;
    case 0x2A:
        r = func_005CD7A0(c, p);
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
        r = func_005CDB80((TalkCond *)c, p);
        break;
#ifdef VERSION_F2
    case 0x31:
        r = f2_func_005CDB90(c, p);
        break;
    case 0x32:
        r = TalkCond_OpenFileGroupIs(c, p);
        break;
    case 0x33:
        r = func_005CDC80(c, p);
        break;
    case 0x34:
        r = TalkCond_GlobalValueIs(c, p);
        break;
    case 0x35:
        r = TalkCond_OpenFilePage(c, p);
        break;
#endif
    case 0xFF:
        r = 1;
        break;
    default:
        r = 0;
        break;
    }
    return (s16)(s32)r;
}
#endif
