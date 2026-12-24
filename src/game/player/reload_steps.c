// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > player > reload_steps.c */
/* The steps in which a character loads its weapon, or loads one item with another from the item screen. */

#include "grabbed.h"
#include "reload_steps.h"
#include "ctrl_bits.h"
#include "enums/actor_type.h"
#include "enums/condition.h"

/* Goes on to the next part with a motion for the hands, over the plain standing one (as with good health).
   Both games. */
#define PLAY_WITH_HANDS(motion, blend)                                              \
    o->act[2]++;                                                                    \
    o->condition = CONDITION_FINE;                                                  \
    Char_StartMotion(o, 0x200D, 0.0f, 10.0f);                                       \
    o->condition = condition;                                                       \
    Char_StartMotion(o, motion, 0.0f, blend)

/* Goes on to a part when the motion's end is reached.
   Both games. */
#define WAIT_THEN(part)                                                             \
    tick_actor_animation_tracks_candidate(o, o->motionSpeed);                                   \
    if (o->motionTracks[1].event & 0x40) {                                          \
        o->act[2] = part;                                                           \
    }

/* Uses the item once each time the motion comes round, until it is full, there is nothing left or the player stops.
   Both games. */
#define USE_ONE_AFTER_ANOTHER(part, stop)                                           \
    if (o->kind == gGamePlayerNo[0]) {                                              \
        if (o->ctrl.pressed & CTRL_RUN) {                                           \
            o->act[3] = 0xFF;                                                       \
        }                                                                           \
        if (stop == 1) {                                                            \
            o->act[3] = 0xFF;                                                       \
        }                                                                           \
    }                                                                               \
    tick_actor_animation_tracks_candidate(o, o->motionSpeed);                                   \
    if (o->motionTracks[1].event & 0x40) {                                          \
        switch (Char_UseItem(o, 0, o->loadItem, o->loadWith, 1)) {                  \
        case 3:                                                                     \
            o->act[2] = part;                                                       \
            break;                                                                  \
        }                                                                           \
        if (o->act[3] == 0xFF) {                                                    \
            o->act[2] = part;                                                       \
        }                                                                           \
        if (slot->count == ItemSlot_GetInfo(slot->index)->max) {                    \
            o->act[2] = part;                                                       \
        }                                                                           \
    }

/* Loads the item in hand from the one found, once each time the motion comes round, until it is full, there is nothing
   left or the player stops.
   Both games. */
#define LOAD_ONE_AFTER_ANOTHER(part)                                                \
    if (o->kind == gGamePlayerNo[0] && (o->ctrl.pressed & CTRL_RUN)) {              \
        o->act[3] = 0xFF;                                                           \
    }                                                                               \
    tick_actor_animation_tracks_candidate(o, o->motionSpeed);                                   \
    if (o->motionTracks[1].event & 0x40) {                                          \
        switch (Char_UseItem(o, 0, slot->index, o->items[o->loadPlace], 1)) {       \
        case 3:                                                                     \
            o->act[2] = part;                                                       \
            break;                                                                  \
        }                                                                           \
        if (o->act[3] == 0xFF) {                                                    \
            o->act[2] = part;                                                       \
        }                                                                           \
        if (slot->count == ItemSlot_GetInfo(slot->index)->max) {                    \
            o->act[2] = part;                                                       \
        }                                                                           \
    }

/* Loads one item with another, both picked on the item screen (loadItem, loadWith; action 1, step 0x40). An item that
   is not in hand is taken in hand first (step 0x2F). Each way of loading has its own parts, from ten times its number
   on: magazines at once, shells one after another until it is full, there is nothing left or the player stops.
   Both games. */
void Char_StepCombineItems(DrawObjFull *o) {
    u8 condition = o->condition;
    ItemSlot *slot = &gRoomItems[o->loadItem];

    o->flags |= 0x100;
    if (Char_TakeMotionChange(o)) {
        stand_again(o, 10.0f);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x1C;
        o->unk_D10 = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        o->act[2]++;
        o->loadWay = o->act[3];
        switch (o->loadWay) {
        case 0:
        case 2:
        case 4:
            break;
        case 1:
        case 3:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            if (o->handItem != o->loadItem) {
                o->itemEvents |= 0x40;
                o->useItem = o->loadItem;
                start_step(o, 1, 0x2F);
                o->act[3] = 0x40;
            }
            break;
        }
        break;
    case 1:
        o->act[2] = o->loadWay * 10;
        if (gRoomItemCount[o->handItem][0] == 0) {
            o->flags |= 0x100000;
        }
        switch (o->act[2]) {
        case 20:
            o->act[2] = 0x64;
            break;
        case 40:
            o->act[2] = 0x6E;
            break;
        case 90:
            o->act[2] = 0x32;
            break;
        }
        break;
    case 0xFF:
        Char_StartMotion(o, 0x2051, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    case 0xA:
        PLAY_WITH_HANDS(0x2064, 6.0f);
        o->motionTracks[0].restart = 1;
        Char_UseItem(o, 0, o->loadItem, o->loadWith, 1);
        break;
    case 0xB:
        WAIT_THEN(0xC);
        break;
    case 0xC:
        PLAY_WITH_HANDS(0x2066, 10.0f);
        o->motionTracks[0].restart = 1;
        break;
    case 0xD:
        WAIT_THEN(0xE);
        break;
    case 0xE:
        if (gWeapons[(u16)o->weaponKind][0] & 0x200) {
            stand_again(o, 10.0f);
            break;
        }
        PLAY_WITH_HANDS(0x2067, 10.0f);
        o->motionTracks[0].restart = 1;
        break;
    case 0xF:
        WAIT_THEN(0xFF);
        break;
    case 0x1E:
        PLAY_WITH_HANDS(0x2064, 10.0f);
        o->motionTracks[0].restart = 1;
        Char_UseItem(o, 0, o->loadItem, o->loadWith, 1);
        break;
    case 0x1F:
        WAIT_THEN(0x20);
        break;
    case 0x20:
        PLAY_WITH_HANDS(0x2062, 10.0f);
        o->motionTracks[0].restart = 1;
        break;
    case 0x21:
        WAIT_THEN(0x22);
        break;
    case 0x22:
        PLAY_WITH_HANDS(0x2066, 10.0f);
        o->motionTracks[0].restart = 1;
        break;
    case 0x23:
        WAIT_THEN(0x24);
        break;
    case 0x24:
        PLAY_WITH_HANDS(0x2063, 10.0f);
        o->motionTracks[0].restart = 1;
        break;
    case 0x25:
        WAIT_THEN(0xFF);
        break;
    case 0x32:
        PLAY_WITH_HANDS(0x2064, 10.0f);
        o->motionTracks[0].restart = 1;
        break;
    case 0x33:
        WAIT_THEN(0x34);
        break;
    case 0x34:
        PLAY_WITH_HANDS(0x2065, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 0x35:
        USE_ONE_AFTER_ANOTHER(0x36, D_00389744[0]);
        break;
    case 0x36:
        if (o->loadWay == 9) {
            stand_again(o, 10.0f);
            break;
        }
        PLAY_WITH_HANDS(0x2067, 10.0f);
        o->motionTracks[0].restart = 1;
        break;
    case 0x37:
        WAIT_THEN(0xFF);
        break;
    case 0x3C:
        PLAY_WITH_HANDS(0x2064, 10.0f);
        o->motionTracks[0].restart = 1;
        break;
    case 0x3D:
        WAIT_THEN(VER(0x34, 0x3E));
        break;
    case 0x3E:
        PLAY_WITH_HANDS(0x2062, 10.0f);
        o->motionTracks[0].restart = 1;
        break;
    case 0x3F:
        WAIT_THEN(VER(0x36, 0x40));
        break;
    case 0x40:
        PLAY_WITH_HANDS(0x2065, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 0x41:
        USE_ONE_AFTER_ANOTHER(0x42, D_00389744[0]);
        break;
    case 0x42:
        PLAY_WITH_HANDS(0x2063, 10.0f);
        o->motionTracks[0].restart = 1;
        break;
    case 0x43:
        WAIT_THEN(0xFF);
        break;
    case 0x46:
        PLAY_WITH_HANDS(0x206C, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 0x47:
        USE_ONE_AFTER_ANOTHER(0xFF, D_00389744[0]);
        break;
    case 0x50:
#ifdef VERSION_F2
        switch (gRoomItemId[o->handItem][0]) {
        case 12:
            PLAY_WITH_HANDS(0x2071, 10.0f);
            activate_actor_animation_track_banks(o);
            break;
        case 13:
            PLAY_WITH_HANDS(0x206F, 10.0f);
            activate_actor_animation_track_banks(o);
            break;
        default:
            PLAY_WITH_HANDS(0x206D, 10.0f);
            activate_actor_animation_track_banks(o);
            break;
        }
        break;
#else
        PLAY_WITH_HANDS(0x206D, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
#endif
    case 0x51:
        USE_ONE_AFTER_ANOTHER(0x52, D_00389744[0]);
        break;
    case 0x52:
#ifdef VERSION_F2
        switch (gRoomItemId[o->handItem][0]) {
        case 12:
            PLAY_WITH_HANDS(0x2072, 10.0f);
            o->motionTracks[0].restart = 1;
            o->loadShown = 2;
            break;
        case 13:
            PLAY_WITH_HANDS(0x2070, 10.0f);
            o->motionTracks[0].restart = 1;
            o->loadShown = 1;
            break;
        default:
            PLAY_WITH_HANDS(0x206E, 10.0f);
            o->motionTracks[0].restart = 1;
            break;
        }
        break;
#else
        PLAY_WITH_HANDS(0x206E, 10.0f);
        o->motionTracks[0].restart = 1;
        break;
#endif
    case 0x53:
        WAIT_THEN(0xFF);
        break;
    case 0x64:
        Char_UseItem(o, 0, o->loadItem, o->loadWith, 0xFF);
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        serialize_actor_state_message_candidate(o, 1);
        break;
    case 0x6E:
        Char_UseItem(o, 0, o->loadItem, o->loadWith, 0xFF);
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        serialize_actor_state_message_candidate(o, 1);
        break;
    }
}

/* Loads the weapon in hand (action 1, steps 0x38, 0x3E and 0x3F) from what the character carries: a whole magazine
   if it has one, else round by round, with the motions for its kind of weapon. Step 0x3F lowers the weapon first, and
   part 7 takes another one in hand before that. In step 0x38 the loading goes on while the button is held.
   @bug: with nothing to load, the parts from 0x32 on mean to end the step (0xFF) but go on into the next part, whose
   count turns 0xFF into 0, so the step starts again.
   Both games. */
void Char_StepReload(DrawObjFull *o) {
    u8 condition = o->condition;
    ItemSlot *slot = &gRoomItems[o->handItem];

    o->flags |= 0x100;
    if (Char_TakeMotionChange(o)) {
        stand_again(o, 10.0f);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x1C;
        o->unk_D10 = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        o->act[2]++;
        if (gRoomItemCount[o->handItem][0] == 0) {
            o->flags |= 0x100000;
        }
        if (o->act[1] == 0x3F) {
            o->act[2] = 5;
            Char_StartMotion(o, D_006F17B8[D_006E5945[(u16)o->weaponKind * 0x44]][0], 0.0f, 10.0f);
            break;
        }
    case 1:
        switch (gWeapons[(u16)o->weaponKind][0] & 0x1E0) {
        case 0x20:
            o->act[2] = 0xA;
            break;
        case 0x40:
            o->act[2] = 0x32;
            break;
        case 0x80:
            o->act[2] = 0x5A;
            break;
        case 0x100:
            o->act[2] = 0x78;
            break;
        case 0x200:
            o->act[2] = 0xA;
            break;
        }
        break;
    case 0xA:
        o->loadPlace = select_actor_inventory_slot_compatible_with_resource_candidate(o, o->handItem, 0xC);
        if (slot->count == ItemSlot_GetInfo(slot->index)->max) {
            o->act[2] = 0xFF;
            break;
        }
        if (o->loadPlace != 0xFF) {
            o->act[2] = 0x14;
            break;
        }
        o->act[2] = 0xC;
    case 0xC:
        o->loadPlace = select_actor_inventory_slot_compatible_with_resource_candidate(o, o->handItem, 1);
        if (slot->count == ItemSlot_GetInfo(slot->index)->max) {
            o->act[2] = 0xFF;
            break;
        }
        if (o->loadPlace != 0xFF) {
            o->act[2] = 0x28;
            break;
        }
        o->act[2] = 0xFF;
    case 0xFF:
        Char_StartMotion(o, 0x2051, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    case 0x14:
        PLAY_WITH_HANDS(0x2064, 10.0f);
        o->motionTracks[0].restart = 1;
        Char_UseItem(o, 0, slot->index, o->items[o->loadPlace], 1);
        break;
    case 0x15:
        WAIT_THEN(0x16);
        break;
    case 0x16:
        PLAY_WITH_HANDS(0x2066, 10.0f);
        o->motionTracks[0].restart = 1;
        break;
    case 0x17:
        if (gWeapons[(u16)o->weaponKind][0] & 0x200) {
            WAIT_THEN(0xFF);
        } else {
            WAIT_THEN(0x18);
        }
        break;
    case 0x18:
        PLAY_WITH_HANDS(0x2067, 10.0f);
        o->motionTracks[0].restart = 1;
        break;
    case 0x19:
        WAIT_THEN(0xFF);
        break;
    case 0x28:
        PLAY_WITH_HANDS(0x2064, 10.0f);
        o->motionTracks[0].restart = 1;
        break;
    case 0x29:
        WAIT_THEN(0x2A);
        break;
    case 0x2A:
        PLAY_WITH_HANDS(0x2065, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 0x2B:
        switch (o->act[1]) {
        case 0x3E:
        case 0x3F:
            if (gWeapons[(u16)o->weaponKind][0] & 0x200) {
                LOAD_ONE_AFTER_ANOTHER(0xFF);
            } else {
                LOAD_ONE_AFTER_ANOTHER(0x2C);
            }
            break;
        case 0x38:
            if (gWeapons[(u16)o->weaponKind][0] & 0x200) {
                advance_item_use_phase_a(o, slot, 0xFF);
            } else {
                advance_item_use_phase_a(o, slot, 0x2C);
            }
            break;
        }
        break;
    case 0x2C:
        PLAY_WITH_HANDS(0x2067, 10.0f);
        o->motionTracks[0].restart = 1;
        break;
    case 0x2D:
        WAIT_THEN(0xFF);
        break;
    case 0x32:
        o->loadPlace = select_actor_inventory_slot_compatible_with_resource_candidate(o, o->handItem, 0xC);
        if (slot->count == ItemSlot_GetInfo(slot->index)->max) {
            o->act[2] = 0xFF;
            break;
        }
        if (o->loadPlace != 0xFF) {
            o->act[2] = 0x3C;
            break;
        }
        o->act[2] = 0x34;
    case 0x34:
        o->loadPlace = select_actor_inventory_slot_compatible_with_resource_candidate(o, o->handItem, 1);
        if (slot->count == ItemSlot_GetInfo(slot->index)->max) {
            o->act[2] = 0xFF;
            break;
        }
        if (o->loadPlace != 0xFF) {
            o->act[2] = 0x50;
            break;
        }
        o->act[2] = 0xFF;
    case 0x3C:
        PLAY_WITH_HANDS(0x2064, 10.0f);
        o->motionTracks[0].restart = 1;
        Char_UseItem(o, 0, slot->index, o->items[o->loadPlace], 1);
        break;
    case 0x3D:
        WAIT_THEN(0x3E);
        break;
    case 0x3E:
        PLAY_WITH_HANDS(0x2062, 10.0f);
        o->motionTracks[0].restart = 1;
        break;
    case 0x3F:
        WAIT_THEN(0x40);
        break;
    case 0x40:
        PLAY_WITH_HANDS(0x2066, 10.0f);
        o->motionTracks[0].restart = 1;
        break;
    case 0x41:
        WAIT_THEN(0x42);
        break;
    case 0x42:
        PLAY_WITH_HANDS(0x2063, 10.0f);
        o->motionTracks[0].restart = 1;
        break;
    case 0x43:
        WAIT_THEN(0xFF);
        break;
    case 0x50:
        PLAY_WITH_HANDS(0x2064, 10.0f);
        o->motionTracks[0].restart = 1;
        break;
    case 0x51:
        WAIT_THEN(0x52);
        break;
    case 0x52:
        PLAY_WITH_HANDS(0x2062, 10.0f);
        o->motionTracks[0].restart = 1;
        break;
    case 0x53:
        WAIT_THEN(0x54);
        break;
    case 0x54:
        PLAY_WITH_HANDS(0x2065, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 0x55:
        switch (o->act[1]) {
        case 0x3E:
        case 0x3F:
            LOAD_ONE_AFTER_ANOTHER(0x56);
            break;
        case 0x38:
            advance_actor_frame_request_and_select_completion_phase_b_candidate(o, slot, 0x56);
            break;
        }
        break;
    case 0x56:
        PLAY_WITH_HANDS(0x2063, 10.0f);
        o->motionTracks[0].restart = 1;
        break;
    case 0x57:
        WAIT_THEN(0xFF);
        break;
    case 0x5A:
        o->loadPlace = select_actor_inventory_slot_compatible_with_resource_candidate(o, o->handItem, 1);
        if (slot->count == ItemSlot_GetInfo(slot->index)->max) {
            o->act[2] = 0xFF;
            break;
        }
        if (o->loadPlace != 0xFF) {
            o->act[2] = 0x6E;
            break;
        }
        o->act[2] = 0xFF;
    case 0x6E:
        PLAY_WITH_HANDS(0x206C, 10.0f);
        o->motionTracks[0].restart = 1;
        break;
    case 0x6F:
        LOAD_ONE_AFTER_ANOTHER(0xFF);
        break;
    case 0x78:
        o->loadPlace = select_actor_inventory_slot_compatible_with_resource_candidate(o, o->handItem, 1);
        if (slot->count == ItemSlot_GetInfo(slot->index)->max) {
            o->act[2] = 0xFF;
            break;
        }
        if (o->loadPlace != 0xFF) {
            o->act[2] = 0x8C;
            break;
        }
        o->act[2] = 0xFF;
    case 0x8C:
#ifdef VERSION_F2
        switch (gRoomItemId[o->handItem][0]) {
        case 12:
            PLAY_WITH_HANDS(0x2071, 10.0f);
            activate_actor_animation_track_banks(o);
            break;
        case 13:
            PLAY_WITH_HANDS(0x206F, 10.0f);
            activate_actor_animation_track_banks(o);
            break;
        default:
            PLAY_WITH_HANDS(0x206D, 10.0f);
            activate_actor_animation_track_banks(o);
            break;
        }
        break;
#else
        PLAY_WITH_HANDS(0x206D, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
#endif
    case 0x8D:
        switch (o->act[1]) {
        case 0x3E:
        case 0x3F:
            LOAD_ONE_AFTER_ANOTHER(0x8E);
            break;
        case 0x38:
            advance_actor_frame_request_and_select_completion_phase_c_candidate(o, slot, 0x8E);
            break;
        }
        break;
    case 0x8E:
#ifdef VERSION_F2
        switch (gRoomItemId[o->handItem][0]) {
        case 12:
            PLAY_WITH_HANDS(0x2072, 10.0f);
            o->motionTracks[0].restart = 1;
            o->loadShown = 2;
            break;
        case 13:
            PLAY_WITH_HANDS(0x2070, 10.0f);
            o->motionTracks[0].restart = 1;
            o->loadShown = 1;
            break;
        default:
            PLAY_WITH_HANDS(0x206E, 10.0f);
            o->motionTracks[0].restart = 1;
            break;
        }
        break;
#else
        PLAY_WITH_HANDS(0x206E, 10.0f);
        o->motionTracks[0].restart = 1;
        break;
#endif
    case 0x8F:
        WAIT_THEN(0xFF);
        break;
    case 5:
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) > 0) {
            if (D_006E5945[(u16)o->weaponKind * 0x44] == 2 || D_006E5945[(u16)o->weaponKind * 0x44] == 7) {
                o->act[2] = 6;
                Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            } else {
                o->act[2] = 1;
            }
        }
        break;
    case 6:
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) > 0) {
            o->act[2] = 1;
        }
        break;
    case 7:
        if (animation_event_crosses_frame_candidate_00543460(o, 1, o->condition == CONDITION_DANGER ? 34.0f : 26.0f, 1.0f)) {
            o->handItem = o->useItem;
            gRoomItems[o->handItem].owner = o->type == ACTOR_TYPE_PLAYER ? o->kind + 1 : o->npcModel + 5;
            ItemSlot_ShowInHand(o->handItem);
            o->weaponKind = Char_GetHeldWeaponKind(o);
        }
        tick_actor_animation_tracks_candidate(o, o->motionSpeed);
        if (!(o->motionTracks[1].frame < o->motionTracks[1].endFrame)) {
            o->act[2] = 1;
        }
        break;
    }
}
