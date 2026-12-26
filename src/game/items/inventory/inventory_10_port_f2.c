/* FILE 2 ONLY | game > items > inventory > inventory_10_port_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's own copies of the item-use functions: using a weapon or a healing item, the healing itself, whether an item
   can be used, the online item operations, and recording a use in the player's file.

   Words used below: an item's row flags are yes/no marks in its kind's row of facts (gItemInfo): 1 a weapon, 4
   healing, 8 used in the room (put down or set off there), 0x40 a kind not named yet, 0x40000 used up when empty.
   Status bits 1 and 2 are two ailments: 1 poison (the antidote and blue herb cure it), 2 bleeding (the hemostat cures
   it), as the scenario item tables show (api-run/rewrite/reports/item-ids.md). An "operation" is one of the online
   item messages Item_RunRemoteOperation lists.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "item.h"
#include "job.h"
#include "actor_step.h"
#include "batch_gameplay_step.h"
#include "game_game_flow_decls.h"
#include "shared_decls.h"
#include "game_setup.h"
#include "game_items_inventory_f2_decls.h"
#include "enums/item_id.h"
#include "enums/actor_type.h"

ItemInfo *ItemSlot_TypeInfo(ItemSlot *e);
s32 ItemSlot_TakeUseCostF2(ItemSlot *it, s32 mode);
s32 Item_ApplyHealing(ItemSlot *it, DrawObjFull *o);
void restore_actor_by_mode(DrawObjFull *o, s32 k);
void func_0068FCB0(Actor *o, s32 k);
void Item_LogUseEventF2(ItemSlot *it, s32 mask, DrawObjFull *o);
s32 func_005870D0(ItemSlot *a);
s32 func_005870E0(ItemSlot *a);
s32 func_005871D0(ItemSlot *a);

DrawObjFull *Npc_FindByModel(s32 i);
void Item_UseOnce(DrawObjFull *o, s32 slot);
void RoomItem_RemoveSingleUse(s32 slot);
void Log_EventRecordWithValues();

/* File 2's copy of apply_owned_resource_quantity_policy: uses one of a carried weapon (an item with flag 1 in its row).

   When the game runs it: each time a character fires or swings a weapon; the player sees the count go down.
   In: slot, the item slot; mode, passed on to the cost check (ItemSlot_TakeUseCostF2). Out: 0 nothing happened (the
   slot is empty or used up: then the slot's "found it empty" flag 0x40 goes on, and on other players' characters
   the game plays a sound in place of the use, player_28_f2.c); 1 one was used; 2 the last one was used and the item
   is gone (only items whose row has flag 0x40000 go); 3 the weapon ran out and became its empty or broken form (the
   cost check answered 3).
   The cost check answers 1 when one should come off the count.
   Name: worked out from what it does (the same name as File 1's copy).

   Games: File 2 only.
   Versions: Japanese. */
#if 0
s8 apply_owned_resource_quantity_policy(s32 slot, s32 mode) {
    s32 tf;
    s16 cnt;
    s32 r = 0;
    s8 res = 0;
    ItemSlot *it = &gRoomItems[(u8)slot];

    it->flags &= ~0x40;
    if (it->active == 0 || it->count <= 0) {
        it->flags |= 0x40;
        return 0;
    }
    if (it->owner != 0) {
        tf = ItemSlot_TypeInfo(it)->flags;
        if (tf & 1) {
            r = (s8)ItemSlot_TakeUseCostF2(it, mode);
        }
        cnt = it->count;
        if (cnt > 0) {
            if (r != 0) {
                if ((s8)r == 1) {
                    it->count = cnt - 1;
                }
                res = 1;
                if (it->count <= 0 && (tf & 0x40000)) {
                    ItemSlot_UseUp(slot);
                    res = 2;
                }
            }
        }
        if ((s8)r == 3) {
            res = 3;
        }
    }
    return res;
}
#endif

/* File 2's copy of apply_owned_resource_effect_by_exact_template_mask_candidate: uses an item on a character (a herb or medicine heals; an item whose row has
   flag 8 is put down or set off in the room, Item_PutDownWithinLimit).

   What the player sees: the character uses the item, and its count goes down; the last one used is gone.
   When the game runs it: when a player or partner uses an item on itself or another character (the item screen, the
   partners' healing code, and another player's update message).
   In: slot, the item slot; o, the character it is used on (it remembers the item's number). Out: 0 nothing happened;
   1 one was used; 2 the item is gone; 3 the effect answered 3 (passed on as it is).
   When anything happened and the character it was used on is run by this machine, the scenario's event for the item
   starts.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 2 only.
   Versions: Japanese. */
#if 0
s8 apply_owned_resource_effect_by_exact_template_mask_candidate(s32 slot, DrawObjFull *o) {
    s32 tf;
    s16 cnt;
    s32 r = 0;
    s8 res = 0;
    ItemSlot *it = &gRoomItems[(u8)slot];

    if (it->active == 0 || it->count <= 0) {
        return 0;
    }
    if (o != NULL) {
        FIELD(o, u16, 0xCBE) = it->itemId;
    }
    if (it->owner != 0) {
        tf = ItemSlot_TypeInfo(it)->flags;
        switch (tf & 0xC) {
        case 4:
            r = (s8)Item_ApplyHealing(it, o);
            break;
        case 8:
            r = (s8)Item_PutDownWithinLimit(it, o);
            break;
        }
        cnt = it->count;
        if (cnt > 0) {
            if (r != 0) {
                if ((s8)r == 1) {
                    it->count = cnt - 1;
                }
                res = 1;
                if (is_locally_controlled_actor(o) == 1) {
                    trigger_scenario_event(it->itemId);
                }
                if (it->count <= 0 && (tf & 0x40000)) {
                    ItemSlot_UseUp(slot);
                    res = 2;
                }
            }
        }
        if ((s8)r == 3) {
            res = 3;
        }
        if ((s8)r == 4) {
            res = 2;
        }
    }
    return res;
}
#endif

/* File 2's copy of Item_ApplyHealthEffects: heals and cures a player's character with a herb or medicine.

   What the player sees: health goes up and ailments go away. When the item was used on someone else, that character
   gets a short reaction (the owner-timer task func_0068FCB0 starts, with 2 after a poison cure, else 3; what it shows
   is not known yet).
   When the game runs it: from apply_owned_resource_effect_by_exact_template_mask_candidate, for items whose row has flag 4 (healing).
   In: it, the item slot; o, the character. Out: 1 when anything happened, 0 when not (no character, not a player's
   character, or one with any of four status marks, 0x20, 0x40, 0x80 and 0x100 together 0x1E0: states in which it
   cannot take items now).

   Pieces: as in File 1's Item_ApplyHealthEffects (item_swap_and_health_effects.c): heal (300 health points under
   status bit 8, else the item's amount from File 2's healing table D_007183E8; three quarters of that while game rule
   bit 8, D_0048C026[0] & 8, is on: a harder setting not named yet), set one of three marks, cure poison (status bit 1)
   or stop bleeding (status bit 2), then restore_actor_by_mode for the mix cured and record the use.

   Name: worked out from what it does.
   How the games differ: File 2 has no Daylight case, heals players' characters only, can heal less under a rule, and
   shows the reaction.

   Code note: match: (kept this way to rebuild the original exactly) D_0048C026 is reached by its name, not a bare
   address; with a bare address the compiler moves one step of the read to an earlier place than the original has.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 Item_ApplyHealing(ItemSlot *it, DrawObjFull *o) {
    s32 changed = 0;
    s32 bits = 0;
    s32 res = 0;
    u16 f;
    s16 amount;

    if (o == NULL) {
        return 0;
    }
    if (o->type != ACTOR_TYPE_PLAYER) {
        return 0;
    }
    if (o->status & 0x1E0) {
        return 0;
    }
    f = ItemSlot_TypeInfo(it)->unkA[0];
    if (o->maxHp > o->hp) {
        if (f & 1) {
            if (o->status & 8) {
                amount = 300;
            } else {
                amount = D_007183E8[it->itemId];
            }
            if (D_0048C026[0] & 8) {
                amount = 0.75f * amount;
            }
            o->hp += amount;
            changed = 1;
            if (o->maxHp < o->hp) {
                o->hp = o->maxHp;
            }
            res |= 1;
        }
    }
    if (f & 0xE) {
        if (f & 2) {
            o->flags |= 0x20;
        } else if (f & 4) {
            o->flags |= 8;
        } else if (f & 8) {
            o->flags |= 0x10;
        }
        changed = 1;
        res |= 2;
    }
    if (f & 0x10) {
        if (o->status & 1) {
            bits |= 2;
            changed = 1;
            res |= 4;
        }
    }
    if (f & 0x20) {
        if (o->status & 2) {
            bits |= 4;
            changed = 1;
            res |= 8;
        }
    }
    if (changed != 0) {
        switch (bits) {
        case 1:
            restore_actor_by_mode(o, 1);
            break;
        case 2:
            restore_actor_by_mode(o, 2);
            break;
        case 4:
            restore_actor_by_mode(o, 3);
            break;
        case 7:
            restore_actor_by_mode(o, 4);
            break;
        case 6:
            restore_actor_by_mode(o, 5);
            break;
        case 3:
            restore_actor_by_mode(o, 6);
            break;
        case 5:
            restore_actor_by_mode(o, 7);
            break;
        case 8:
            restore_actor_by_mode(o, 8);
            break;
        case 15:
            restore_actor_by_mode(o, 9);
            break;
        }
        if (is_locally_controlled_actor(o) == 1 || is_session_offline() == 1) {
            if (it->owner - 1 != o->kind) {
                if (bits == 2) {
                    func_0068FCB0(&o->actor, 2);
                } else {
                    func_0068FCB0(&o->actor, 3);
                }
            }
        }
        Item_LogUseEventF2(it, res, o);
    }
    return changed;
}
#endif

/* File 2's copy of ItemSlot_CanUseByTypeFlag: says whether a character can use a carried item now, by the test for the
   first of these flags in its kind's row of facts: 4 (healing), 1 (weapon), 8 (used in the room:
   Item_CanUseInRoom), 0x40 (a kind not named yet). Every test but flag 8's always says yes.

   When it runs: every frame a computer-run character holds an item ready to use (update_held_item); a "no" stops the
   use.
   In: slot, the item slot; who, the character. Out: nonzero when it can be used; 0 when not, or when the slot is empty,
   used up or not carried.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 Item_CanUse(u8 slot, DrawObjFull *who) {
    s32 r;
    ItemSlot *a;
    u32 flags;

    a = &gRoomItems[slot];
    r = 0;

    if (a->active == 0 || a->count <= 0) {
        return 0;
    }
    if (a->owner != 0) {
        flags = ItemSlot_TypeInfo(a)->flags;
        if (flags & 4) {
            r = (s8)func_005870D0(a);
        } else if (flags & 1) {
            r = (s8)func_005870E0(a);
        } else if (flags & 8) {
            r = (s8)Item_CanUseInRoom(a, who);
        } else if (flags & 0x40) {
            r = (s8)func_005871D0(a);
        }
    }
    return r;
}
#endif

/* Online: does on this machine an item operation another player's machine reported (File 2's own copy of
   File 1's Item_RunRemoteOperation in inventory.c, with two more operations).

   When it runs: online, when an item message from another player's machine arrives; this machine then shows the same
   change, for example the time bomb going off.
   In: slot, the item slot; who, the character (0-3 a player, from 4 a computer-run one); op, the operation; pos, the
   place (for operation 3). Out: nothing.
   The operations: 0 use one, 1 use it once (Item_UseOnce), 2 take it out and close the gap, 3 put a placed item down, 4
   remove a single-use item (RoomItem_RemoveSingleUse), 5 turn it into its next item, 6 the placed time bomb goes off
   (f2_func_0058A9A0), 7 a placed item's time ends and it goes (TimeBomb_End).
   Name: worked out from what it does; File 1's copy in inventory.c has the same name.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void Item_RunRemoteOperation(s32 slot, u8 who, u8 op, f32 *pos) {
    DrawObjFull *o;

    if (is_session_submode_1_or_2()) {
        if (who < 4) {
            o = &gPlayers[who];
        } else {
            o = Npc_FindByModel(who - 4);
        }
        switch (op) {
        case 0:
            ItemSlot_UseOne(o, slot);
            break;
        case 1:
            Item_UseOnce(o, slot);
            break;
        case 2:
            ItemSlot_UseUpAndCloseGapF2(o, slot);
            break;
        case 3:
            Item_PutDownPlaced(o, slot, pos);
            break;
        case 4:
            RoomItem_RemoveSingleUse(slot);
            break;
        case 5:
            transform_resource_to_template_half(o, slot);
            break;
        case 6:
            f2_func_0058A9A0(slot);
            break;
        case 7:
            TimeBomb_End(o, slot);
            break;
        }
    }
}
#endif

/* Records an item use in the player's file (File 2's copy of File 1's Item_LogUseEvent).

   When the game runs it: after a healing item worked.
   In: it, the item slot; mode, what happened (Item_ApplyHealing's bits: 1 healed, 2 a mark set, 4 poison cured, 8
   bleeding stopped); p, the character it was used on. Out: nothing.
   Only the holder's own machine records. Used on someone else: file event 31 (0x1F, "used an item on another
   character") with one number naming who: the character in the top 4 bits and its person number (npcModel, which of
   the game's people it is) in the low 12. Otherwise event 4 (bleeding stopped), 3 (poison cured), 2 (an anti-virus
   taken), or 1 (healed).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void Item_LogUseEventF2(ItemSlot *it, s32 mode, DrawObjFull *p) {
    s32 id;

    if (is_locally_controlled_actor(&gPlayers[it->owner - 1])) {
        if (it->owner - 1 != p->kind) {
            Log_EventRecordWithValues(0x1F, (u16)((p->character & 0xF) << 12 | (p->npcModel & 0xFFF)), 0);
            return;
        }
        if (mode & 8) {
            Log_EventRecordWithValues(4, it->itemId, 0);
        } else if (mode & 4) {
            Log_EventRecordWithValues(3, it->itemId, 0);
        } else {
            if (mode & 2) {
                id = it->itemId;
                if (id == ITEM_ANTIVIRUS || id == ITEM_ANTIVIRUS_LARGE) {
                    Log_EventRecordWithValues(2, id, 0);
                    return;
                }
            }
            if (mode & 3) {
                Log_EventRecordWithValues(1, it->itemId, 0);
            }
        }
    }
}
#endif

/* Uses up `shots` of what is left in a weapon that keeps count; empty, it is marked so. Returns 1 when some were used.
   Runs when Char_ReceiveUpdate calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s8 ItemSlot_UseUpShots(s32 slot, DrawObjFull *o, s16 shots) {
    s8 weapon;
    s32 spent = 0;
    s16 left;
    s8 done = 0;
    ItemSlot *it = &gRoomItems[(u8)slot];

    it->flags &= ~0x40;
    if (it->active == 0 || it->count <= 0) {
        it->flags |= 0x40;
        return 0;
    }
    if (shots <= 0) {
        return 0;
    }
    if (it->owner != 0) {
        weapon = func_00584800(slot);
        if (weapon <= 0 || !(gWeapons[weapon].flags & 8)) {
            return 0;
        }
        if (ItemSlot_TypeInfo(it)->flags & 1) {
            spent = (s8)ItemSlot_SpendCount(it, shots);
        }
        left = it->count;
        if (left > 0 && spent != 0) {
            if ((s8)spent == 1) {
                it->count = left - 1;
            }
            done = 1;
        }
    }
    return done;
}
