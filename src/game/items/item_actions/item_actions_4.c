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
s8 func_005C1270(s32 slot, DrawObjFull *o, DrawObjFull *p) {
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
