// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > items > item actions > item_actions_3.c */
/* GAME.BIN: the characters' per-frame work: head and eye turning, looking for things in view, movement, pushing and
   floors, the hit shapes, bleeding, poison and breathing, picking up and using items, and their action handlers
   (D_006DEC90). */

#include "common.h"
#include "doormot.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "model.h"
#include "vu0.h"
#include "thing.h"
#include "relation.h"
#include "zone.h"
#include "item.h"
#include "gamedecl.h"
u32 append_eligible_owned_resources_and_regroup_auxiliary_list_candidate(s8 who, u8 *items, s32 n);
void *memset(void *p, s32 c, u32 n);
s32 Player_UpdateVirus(DrawObjFull *o);
void func_006AE930(void);
s32 apply_owned_resource_quantity_pair_operation_candidate(u8 item, u8 other, u8 holder);
s32 remove_actor_inventory_reference_and_detach_selected_instances_candidate(DrawObjFull *o, u8 slot);
void Char_TidyItems(DrawObjFull *p);
void func_005C41A0(DrawObjFull *o);
s32 Char_DropHeldItems(DrawObjFull *o, s32 a);
#ifdef VERSION_F2
void ItemSlot_Release(u8 slot, u8 owner);
#else
void ItemSlot_Release(u8 item, u8 who);
#endif

#ifdef VERSION_F2
void func_00631CE0(void);
typedef struct {
    u8 pad0[0x10AC];
    u8 held[3];         /* 0x10AC */
    u8 pad10AF[0x10B6 - 0x10AF];
    u8 extra;           /* 0x10B6 */
} HeldView;
#endif
/* Drops what character o holds (a: 0 our own player only, 1 the others only, else any): puts
   away the item in hand, then once (0x2000000) drops the extra items (unkC84, and unkC88 for
   character 6). Returns how many dropped, -1 when nothing. */
s32 Char_DropHeldItems(DrawObjFull *o, s32 a) {
#ifdef VERSION_F2
    HeldView *view = (HeldView *)o;
#endif
    s32 n;
    s32 m;

    if (o->type != 0) {
        return -1;
    }
    m = (u8)a;
    switch (m) {
    case 0:
        if (o->kind != D_0048BF60.unk1D) {
            return -1;
        }
#ifdef VERSION_F2
        func_00631CE0();
#endif
        break;
    case 1:
        if (o->kind == D_0048BF60.unk1D) {
            return -1;
        }
        break;
    }
    if (o->unkC7C != 0) {
        ItemSlot_PutAway(o->unkC7C);
        o->unkC7C = 0;
        o->unkCA8 = 0;
    }
    if (o->unkBA4 & 0x2000000) {
        return -1;
    }
    o->unkBA4 |= 0x2000000;
    if (o->unkC84[0] == 0 && o->unkC88[0] == 0) {
        return -1;
    }
    n = (s8)append_eligible_owned_resources_and_regroup_auxiliary_list_candidate(o->kind, o->unkC84, 4);
    if (o->unkB98 == 6) {
        n = (s8)(n + append_eligible_owned_resources_and_regroup_auxiliary_list_candidate(o->kind, o->unkC88, 0x20));
    }
#ifdef VERSION_F2
    if (o->isNpc != 0) {
        ItemSlot_Release(view->held[0], o->kind);
        ItemSlot_Release(view->held[1], o->kind);
        ItemSlot_Release(view->held[2], o->kind);
        ItemSlot_Release(view->extra, o->kind);
        view->held[0] = 0;
        view->held[1] = 0;
        view->held[2] = 0;
        view->extra = 0;
    }
#endif
    memset(o->unkC84, 0, 4);
    memset(o->unkC88, 0, 0x20);
    if (m == 1) {
        return n;
    }
    o->unkD92 |= 0x2000;
    return n;
}

/* Clears D_0048BF60.unk1E[0] and runs func_006AE930. */
void clear_gameplay_ui_owner_gate_and_close_candidate(void) {
    D_0048BF60.unk1E[0] = 0;
    func_006AE930();
}

/* o uses item (with other, from holder): mode 0 only for our own player, mode 1 only for the
   others (an NPC, type 1, always). Returns apply_owned_resource_quantity_pair_operation_candidate's result (0 nothing, 1 done, 2/3 item or
   other used up: removed and the inventory redrawn), or -1 when it isn't o's turn. Outside mode 1
   the use is recorded in unkD92 (0x1000) and unkDA2-4 for the network. */
s8 Char_UseItem(DrawObjFull *o, u8 mode, u8 item, u8 other, u8 holder) {
    s8 r = 0;
    s8 k;

    if (o->type != 1) {
        switch (mode) {
        case 0:
            if (o->kind != D_0048BF7D[0]) {
                return -1;
            }
            break;
        case 1:
            if (o->kind == D_0048BF7D[0]) {
                return -1;
            }
            break;
        }
    }
    k = apply_owned_resource_quantity_pair_operation_candidate(item, other, holder);
    switch (k) {
    case 0:
        return 0;
    case 1:
        r = 1;
        break;
    case 2:
        r = 2;
        remove_actor_inventory_reference_and_detach_selected_instances_candidate(o, item);
        Char_TidyItems(o);
        break;
    case 3:
        r = 3;
        remove_actor_inventory_reference_and_detach_selected_instances_candidate(o, other);
        Char_TidyItems(o);
        break;
    }
    if (mode == 1) {
        return r;
    }
    o->unkD92 |= 0x1000;
    o->unkDA2 = item;
    o->unkDA3 = other;
    o->unkDA4 = holder;
    return r;
}

/* (Ours, when 0x48BF7E holds our player number + 1, 1-4) the map's request: done once
   func_006AC490 says so. */
void func_005C41A0(DrawObjFull *o) {
    s32 w;
    s32 k;

    if (o->type != 0) {
        return;
    }
    w = D_0048BF7E[0];
    k = o->kind + 1;
    if (k != w) {
        return;
    }
    switch (w) {
    case 1:
    case 2:
    case 3:
    case 4:
        switch (D_0023BB98) {
        case 1:
            goto one;
        default:
            if (k == w && !func_006AC490()) {
                D_0048BF7E[0] = 0;
            }
            return;
        }
        break;
    default:
        break;
    }
    return;
one:
    if (w == 0) {
        func_006AE930();
    }
}
