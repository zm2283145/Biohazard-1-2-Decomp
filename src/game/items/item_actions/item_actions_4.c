/* BOTH GAMES | game > items > item actions > item_actions_4.c */
/* Giving, taking and swapping items between characters and the room. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"
#include "job.h"
#include "options.h"
#include "gamedecl.h"
#include "savedtarget.h"

extern s32 D_0023BE94;
extern s16 D_0023BE90;
extern u8 D_00389748[];
s32 apply_owned_resource_effect_by_exact_template_mask_candidate(s32 slot, DrawObjFull *p);
void Char_TouchZones(DrawObjFull *o, u8 what, s32 kind);
char *copy_default_or_content_3201_item_use_rejection_text_to_shared_buffer_candidate(s32 slot);
#ifdef VERSION_F2
char *func_005C5A20(s32 slot);
extern u16 gRoomItemId[][30];   /* per room item: its item id first */
#endif
char *format_selected_item_text(void);
void set_item_message(void *src, s32 v);
void Char_SaveStart(DrawObjFull *o);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
s32 test_actor_flags_and_mode_specific_resource_action_blocking_candidate(DrawObjFull *o, s32 a);
s32 test_selected_resource_template_flag_one_is_absent_candidate(DrawObjFull *o, s32 a);
void play_bank_sound_default(s32 id, s32 bank);

/* Uses item slot of o on p from the item screen, remembers it, and shows the message that tells whether it worked.
   Returns the effect's result.
   File 2 takes the item event back for items 0x2CF4, 0x2B02 and 0x3201, and builds its rejection text with func_005C5A20.
   Both games. */
s8 func_005C1270(s32 slot, DrawObjFull *o, DrawObjFull *p, s32 unused) {
    s8 r = apply_owned_resource_effect_by_exact_template_mask_candidate(slot, p);

    o->usedSlot = slot;
    o->useItem = slot;
    o->itemEvents |= 0x10;
    o->itemA = p->kind;
    Char_TouchZones(o, 1, 2);
    switch (r) {
    case 0:
#ifdef VERSION_F2
        /* File 2 takes the item event back for items 0x2CF4, 0x2B02 and 0x3201. */
        switch (gRoomItemId[(u8)slot][0]) {
        case 0x3201:
        case 0x2B02:
        case 0x2CF4:
            o->itemEvents &= ~0x10;
            break;
        }
        D_0023BE94 = (s32)func_005C5A20(slot);
#else
        D_0023BE94 = (s32)copy_default_or_content_3201_item_use_rejection_text_to_shared_buffer_candidate(slot);
#endif
        D_0023BE90 = 0x78;
        set_item_message((void *)D_0023BE94, 0x78);
        break;
    case 1:
        if (D_00389748[D_00389740[1]] != 7) {
            D_0023BE94 = (s32)format_selected_item_text();
            D_0023BE90 = 0x78;
            set_item_message((void *)D_0023BE94, 0x78);
        }
        break;
    case 2:
        if (D_00389748[D_00389740[1]] != 7) {
            D_0023BE94 = (s32)format_selected_item_text();
            D_0023BE90 = 0x78;
            set_item_message((void *)D_0023BE94, 0x78);
        }
        break;
    }
    return r;
}

/* Starts action 1 step 0x2F with the chosen item when the item's type and o's state allow it. Always returns 1.
   Both games. */
s32 start_selected_resource_action_two_f_when_template_and_actor_flags_admit_candidate(DrawObjFull *o, u8 *m) {
    if (test_actor_flags_and_mode_specific_resource_action_blocking_candidate(o, 1)) {
        return 1;
    }
    switch ((u8)test_selected_resource_template_flag_one_is_absent_candidate(o, m[0])) {
    case 0:
        if ((o->status & VER(0x1B8, 0x168)) == 0 && o->act[1] != 0x2F) {
            o->useItem = m[0];
            o->itemEvents |= 0x40;
            o->act[0] = 1;
            o->act[1] = 0x2F;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            serialize_actor_state_message_candidate(o, 1);
            if (o->handItem != o->useItem) {
                play_bank_sound_default(6, 0);
            }
        }
        break;
    case 1:
    case 2:
        break;
    }
    return 1;
}

extern u8 D_00389745[];
extern u16 D_00389688[];
s32 ItemSlot_TestFlags(u8 slot, s32 mask);
DrawObjFull *VER_LABEL(pick_related_actor_in_slots, func_0063A6B0)(DrawObjFull *o, s32 mode, f32 bound);
#ifdef VERSION_F2
DrawObjFull *Char_GetLinked(DrawObjFull *o);
#endif
void func_00346DE0(DrawObjFull *o, DrawObjFull *p, void *ang);
s32 is_locally_controlled_actor(DrawObjFull *o);
void Char_TidyItems(DrawObjFull *o);
s32 VER_LABEL(test_owned_resource_use_by_template_flag_priority_candidate, func_00586FD0)(u8 slot, DrawObjFull *o);
s32 test_actor_substate_blocks_resource_action_with_auxiliary_mode_exception_candidate(DrawObjFull *o);
s32 VER_LABEL(route_two_item_record_types_to_b6_or_b8_actor_command_candidate, func_0061FFC0)(DrawObjFull *o, u8 slot);
void clear_gameplay_ui_owner_gate_and_close_candidate(void);

s32 VER_LABEL(handle_selected_resource_self_or_near_actor_use_with_slot_cleanup_candidate, func_005C6DD0)(DrawObjFull *o, u8 *m) {
    u16 ang[4];
    DrawObjFull *target = o;

    if (ItemSlot_TestFlags(m[0], 4) == 0) {
        D_00389740[5] = 1;
    }
    if (o->status & VER(0x18, 0x8)) {
        if (D_00389740[5] != 0 || D_00389740[2] != 0) {
            return 1;
        }
    }
    switch (D_00389740[5]) {
    case 0:
        switch (D_00389740[2]) {
        case 1:
            if (test_actor_flags_and_mode_specific_resource_action_blocking_candidate(o, 9) != 0) {
                return 1;
            }
            o->useItem = m[0];
#ifdef VERSION_F2
            if (o->act[0] == 1 && o->act[1] == 0x98) {
                target = Char_GetLinked(o);
                if (target == NULL) {
                    return 1;
                }
                goto run_use;
            }
#endif
            o->act[0] = 1;
            o->act[1] = 0x21;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            serialize_actor_state_message_candidate(o, 1);
            target = VER_LABEL(pick_related_actor_in_slots, func_0063A6B0)(o, 2, 100.0f);
            if (target != NULL) {
                func_00346DE0(o, target, ang);
                o->timer0 = (gOptions.halfRate != 0) ? 5 : 10;
                o->unk_C4E = (s16)(ang[1] - (u16)o->rot[1]) / o->timer0;
            } else {
                o->unk_C4E = 0;
                o->timer0 = 0;
                return 1;
            }
            /* fallthrough */
        case 0:
#ifdef VERSION_F2
        run_use:
#endif
            switch (func_005C1270(m[0], o, target, 1)) {
            case 0:
                goto done_near;
            case 1:
                if (is_locally_controlled_actor(o) == 1) {
                    D_00389688[0]++;
                }
                break;
            case 2:
                m[0] = 0;
                Char_TidyItems(o);
                if (is_locally_controlled_actor(o) == 1) {
                    D_00389688[0]++;
                }
                break;
            }
        done_near:
            return 1;
        }
        break;
    case 1:
        o->usedSlot = m[0];
        o->useItem = m[0];
        if (VER_LABEL(test_owned_resource_use_by_template_flag_priority_candidate, func_00586FD0)(o->useItem, o) != 0) {
            if (test_actor_substate_blocks_resource_action_with_auxiliary_mode_exception_candidate(o) != 0) {
                return 1;
            }
            if (VER_LABEL(route_two_item_record_types_to_b6_or_b8_actor_command_candidate, func_0061FFC0)(o, o->useItem) != 0) {
                if (is_locally_controlled_actor(o) == 1) {
                    clear_gameplay_ui_owner_gate_and_close_candidate();
                }
            }
        }
        switch (func_005C1270(m[0], o, o, 1)) {
        case 0:
            break;
        case 1:
            goto done_self;
        case 2:
            m[0] = 0;
            Char_TidyItems(o);
            break;
        }
    done_self:
        return 1;
    }
    return 0;
}
