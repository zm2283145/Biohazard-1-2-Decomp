// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > not sorted yet > trigger_zone_item_checks.c */
/* Trigger zones: actor class/controller admission and inventory item check/consume handlers. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "object.h"
#include "game.h"
#include "gamedecl.h"

typedef struct {
    s32 corner[4][2];
    s32 unk20[2];
    void *prev;
    void *next;
    u8 type;
    u8 unk31[3];
    DrawObjFull *who;
    u8 unk38[8];
    s32 flag;
    s32 unk44;
    u16 item1;
    u16 unk4A;
    s32 action;
    s32 unk50;
    u16 item2;
    u16 unk56;
    s32 filter;
    s32 filterArg;
    s32 filterNot;
    s32 flagMode;
    s32 msg;
} ZoneItemCheck;

void EvFlag_PutAsOurs(s32 id, s32 val);
void PlayerFlag_Put(s32 id, s32 val, u8 player);
void consume_or_transform_matching_primary_inventory_content_candidate(DrawObjFull *o, u16 item);
void clear_gameplay_ui_owner_gate_and_close_candidate(void);
void TimedText_ShowMode0Delayed(u16 msg, s32 a, s32 b, s32 c);
s32 Char_FindItemSlot(DrawObjFull *o, u16 item);
void destroy_first_matching_inventory_content(DrawObjFull *o, u16 item);

void collision_proxy_consume_query_or_destroy_inventory_content_and_publish_flag_candidate(void *arg) {
    DrawObjFull *o = ((ZoneItemCheck *)arg)->who;
    ZoneItemCheck *z = arg;
    s32 mismatch;
    s32 id;

    if (o->type != 0) {
        return;
    }
    switch (z->filter) {
    case 0:
        break;
    case 1:
        mismatch = (o->kind != z->filterArg);
        if (mismatch != z->filterNot) {
            return;
        }
        break;
    case 2:
        mismatch = (o->character != z->filterArg);
        if (mismatch != z->filterNot) {
            return;
        }
        break;
    case 3:
        if (is_session_offline() == 0) {
            return;
        }
        if (is_locally_controlled_actor(o) != 0) {
            return;
        }
        break;
    case 4:
        if (is_locally_controlled_actor(o) == 0) {
            return;
        }
        break;
    }
    switch (z->action) {
    case 0:
        id = z->flag & 0x1FF;
        if (z->flagMode == 0) {
            EvFlag_PutAsOurs(id, 1);
        } else if (z->flagMode == 1) {
            if (is_session_offline() == 1) {
                PlayerFlag_Put(id, 1, o->kind);
            } else {
                PlayerFlag_Put(id, 1, 0);
            }
        }
        if (is_locally_controlled_actor(o) != 0) {
            consume_or_transform_matching_primary_inventory_content_candidate(o, z->item1);
            clear_gameplay_ui_owner_gate_and_close_candidate();
            if (z->msg != -1) {
                TimedText_ShowMode0Delayed(z->msg, 0x14, 0x28, 3);
            }
        }
        break;
    case 1:
        if (Char_FindItemSlot(o, z->item1) != 0) {
            id = z->flag & 0x1FF;
            if (z->flagMode == 0) {
                EvFlag_PutAsOurs(id, 1);
            } else if (z->flagMode == 1) {
                if (is_session_offline() == 1) {
                    PlayerFlag_Put(id, 1, o->kind);
                } else {
                    PlayerFlag_Put(id, 1, 0);
                }
            }
        }
        break;
    case 2:
        if (Char_FindItemSlot(o, z->item1) != 0 && Char_FindItemSlot(o, z->item2) != 0) {
            id = z->flag & 0x1FF;
            if (z->flagMode == 0) {
                EvFlag_PutAsOurs(id, 1);
            } else if (z->flagMode == 1) {
                if (is_session_offline() == 1) {
                    PlayerFlag_Put(id, 1, o->kind);
                } else {
                    PlayerFlag_Put(id, 1, 0);
                }
            }
        }
        break;
    case 3:
        id = z->flag & 0x1FF;
        if (z->flagMode == 0) {
            EvFlag_PutAsOurs(id, 1);
        } else if (z->flagMode == 1) {
            if (is_session_offline() == 1) {
                PlayerFlag_Put(id, 1, o->kind);
            } else {
                PlayerFlag_Put(id, 1, 0);
            }
        }
        destroy_first_matching_inventory_content(o, z->item1);
        if (is_locally_controlled_actor(o) != 0) {
            clear_gameplay_ui_owner_gate_and_close_candidate();
            if (z->msg != -1) {
                TimedText_ShowMode0Delayed(z->msg, 0x14, 0x28, 3);
            }
        }
        break;
    }
}

#ifdef VERSION_F1
typedef struct {
    s32 corner[4][2];
    s32 unk20[2];
    void *prev;
    void *next;
    u8 type;
    u8 unk31;
    u8 unk32[0x40 - 0x32];
    s32 w[0x20];
} AotAdmit;

s32 is_secondary_actor_in_mode_zero(DrawObjFull *o);

s32 admit_collision_proxy_by_actor_class_policy_and_local_identity_candidate(AotAdmit *z, void *actor) {
    if (z->unk31 == 2) {
        return 0;
    }
    if (z->w[11] == 6) {
        return 0;
    }
    switch (((DrawObjFull *)actor)->type) {
    case 0: {
        DrawObjFull *p = (DrawObjFull *)actor;
        switch (z->w[15]) {
        case 0:
            break;
        case 1:
            if (is_locally_controlled_actor(p) != 1) {
                return 0;
            }
            break;
        case 2:
            if (is_locally_controlled_actor(p) != 1) {
                return 0;
            }
            if (p->character != z->w[16]) {
                return 0;
            }
            break;
        case 3:
            if (is_locally_controlled_actor(p) != 1) {
                return 0;
            }
            if (p->kind != z->w[16]) {
                return 0;
            }
            break;
        case 4:
            if (is_secondary_actor_in_mode_zero(p) != 1) {
                return 0;
            }
            break;
        case 5:
            if (is_secondary_actor_in_mode_zero(p) != 1) {
                return 0;
            }
            if (p->character != z->w[16]) {
                return 0;
            }
            break;
        case 6:
            if (is_secondary_actor_in_mode_zero(p) != 1) {
                return 0;
            }
            if (p->kind != z->w[16]) {
                return 0;
            }
            break;
        default:
            return 0;
        }
        if (p->kind != gGame.playerNo) {
            return 0;
        }
        break;
    }
    case 1:
        if (z->w[15] != 0) {
            return 0;
        }
        break;
    case 2:
        switch (z->w[15]) {
        case 0:
        case 7:
            break;
        case 8:
            if (z->w[16] != ((DrawObjFull *)actor)->kind) {
                return 0;
            }
            break;
        default:
            return 0;
        }
        break;
    }
    return 1;
}
#endif
