// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > items > inventory > item_pair_action_port_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 1's check for loading a weapon: when the player combines two items on the item screen, this answers whether
   the character must play a loading action (putting rounds in a gun, or filling a loader) and which one.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "item.h"
#include "item_pair_action.h"
#include "enums/item_id.h"

/* What each of the two items is, for loading. */
enum {
    PAIR_NEITHER,           /* 0: none of these: nothing to load */
    PAIR_WEAPON,            /* 1: a weapon that takes rounds (its row's loadKind is 2 or 6) */
    PAIR_LOADER_A = 3,      /* 3: an item with flag 0x400: a loader for weapons with weapon flag 0x20 */
    PAIR_LOADER_B,          /* 4: an item with flag 0x800: a loader for weapons with weapon flag 0x40 */
    PAIR_FILLER             /* 5: an item with flag 2, or the Daylight: what fills a weapon or a loader */
};

/* Sets kind to what the item in slot item is (a PAIR_ value). k is a spare variable it works in; a later test wins
   over an earlier one. */
#define FIND_KIND(kind, item, k)                                                              \
    k = ItemSlot_GetInfo(item)->loadKind == 2 || ItemSlot_GetInfo(item)->loadKind == 6;           \
    k = ItemSlot_TestFlags(item, 2) ? PAIR_FILLER : k;                                        \
    k = ItemSlot_TestFlags(item, 0x400) ? PAIR_LOADER_A : k;                                  \
    k = ItemSlot_TestFlags(item, 0x800) ? PAIR_LOADER_B : k;                                  \
    kind = gRoomItems[item].itemId == ITEM_DAYLIGHT ? PAIR_FILLER : k

/* The answer for filling item `to` (holding `has`) from an item holding `more`: action, or 0xFF when `to` is already
   full or the other is empty. */
#define FILL(to, has, more, action) \
    (((has) < ItemSlot_GetInfo(to)->max) ? ((more) ? (action) : 0xFF) : 0xFF)

/* Swaps the two slot numbers, so the item that gets filled comes first. */
#define SWAP_ITEMS()     \
    t = *first;          \
    *first = *second;    \
    *second = t

/* Works out which loading action two combined items need.

   What the player sees: on the item screen the player combines, say, a handgun with its rounds; the character then
   plays a short loading animation. This function picks that animation, or says no loading applies.
   When the game runs it: from combine_items (player_f1.c), after the plain combinations (kinds 7, 8, 22 and 23) have
   been ruled out.
   In: o, the character; first and second, the two item slot numbers (0xFF: an empty slot). Out: the loading action,
   and the two slot numbers put in order so that the item being filled comes first:
   - 0: no loading applies (combine_items then does nothing);
   - 0xFF: not now: the character is busy, the item to fill is already full, or the other item is empty;
   - 1 and 3: a weapon takes a loader's rounds (1 for weapons whose row in the weapon table gWeapons has flag 0x20,
     "loads from loader A"; 3 for flag 0x40, "loads from loader B");
   - 5 to 9: a weapon is filled from loose rounds; the number is the weapon's loading style, from its weapon-table
     flags 0x20, 0x40, 0x80, 0x100 and 0x200 (five loading styles; the last flag set wins);
   - 10 and 11: a loader (A or B) is filled from loose rounds.

   Pieces: sort each item into one of the kinds listed in the list above this function (nothing, weapon, loader A,
   loader B, filler); check the character is free; pick the answer from the two kinds; check the weapon really takes
   that loader, or pick its loading style.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese.
   File 2 only. */
u8 Item_FindPairAction(DrawObjFull *o, u8 *first, u8 *second) {
    u8 r;
    u8 kindFirst;
    /* Set to 0 here though FIND_KIND always sets it first: written this way so it rebuilds the original exactly; the
       game plays the same. */
    u8 kindSecond = 0;
    u8 countFirst;
    u8 countSecond;
    u8 weaponFirst;
    u8 weaponSecond;
    u8 t;

    r = 0;
    /* An empty slot: nothing to load. */
    if (*first == 0xFF || *second == 0xFF) {
        return 0;
    }
    /* Sort both items, and note how many rounds each holds. */
    FIND_KIND(kindFirst, *first, kindSecond);
    FIND_KIND(kindSecond, *second, kindSecond);
    countFirst = gRoomItems[*first].count;
    countSecond = gRoomItems[*second].count;
    if (kindFirst == PAIR_NEITHER) {
        return 0;
    }
    /* The character is busy with something that rules out a loading action. */
    if (test_actor_flags_and_mode_specific_resource_action_blocking_candidate(o, 3)) {
        return 0xFF;
    }
    /* The answer by the two kinds. A loader passes its rounds on only when it holds more than the weapon. */
    switch (kindFirst) {
    case PAIR_WEAPON:
        switch (kindSecond) {
        case PAIR_WEAPON:
            return 0;
        case PAIR_LOADER_A:
            r = VER_LABEL(countFirst < countSecond ? 1 : 0xFF, 1);
            break;
        case PAIR_LOADER_B:
            r = VER_LABEL(countFirst < countSecond ? 3 : 0xFF, 3);
            break;
        case PAIR_FILLER:
            r = FILL(*first, countFirst, countSecond, 5);
            break;
        }
        break;
    case PAIR_LOADER_A:
        /* The loader came first: the same answers as above, then swap so the weapon comes first. */
        switch (kindSecond) {
        case PAIR_WEAPON:
            r = VER_LABEL(countSecond < countFirst ? 1 : 0xFF, 1);
            break;
        case PAIR_LOADER_A:
            return 0;
        case PAIR_LOADER_B:
            return 0;
        case PAIR_FILLER:
#ifdef VERSION_F2
            return 0;
#else
            r = FILL(*first, countFirst, countSecond, 10);
            break;
#endif
        }
        switch (r) {
        case 1:
            SWAP_ITEMS();
            break;
        }
        break;
    case PAIR_LOADER_B:
        switch (kindSecond) {
        case PAIR_WEAPON:
            r = VER_LABEL(countSecond < countFirst ? 3 : 0xFF, 3);
            break;
        case PAIR_LOADER_A:
            return 0;
        case PAIR_LOADER_B:
            return 0;
        case PAIR_FILLER:
#ifdef VERSION_F2
            return 0;
#else
            r = FILL(*first, countFirst, countSecond, 11);
            break;
#endif
        }
        switch (r) {
        case 3:
            SWAP_ITEMS();
            break;
        }
        break;
    case PAIR_FILLER:
        /* The loose rounds came first: fill the other item, then swap so it comes first. */
        switch (kindSecond) {
        case PAIR_WEAPON:
            r = FILL(*second, countSecond, countFirst, 5);
            break;
        case PAIR_LOADER_A:
#ifdef VERSION_F2
            return 0;
#else
            r = FILL(*second, countSecond, countFirst, 10);
            break;
#endif
        case PAIR_LOADER_B:
#ifdef VERSION_F2
            return 0;
#else
            r = FILL(*second, countSecond, countFirst, 11);
            break;
#endif
        case PAIR_FILLER:
            return 0;
        }
        switch (r) {
        case 5:
        case 10:
        case 11:
            SWAP_ITEMS();
            break;
        }
        break;
    }
    /* Each item's weapon row (gWeapons), for its loading flags. */
    weaponFirst = func_00584800(gRoomItems[*first].index);
    weaponSecond = func_00584800(gRoomItems[*second].index);
    /* A loader fits only weapons with the matching flag (0x20 for loader A, 0x40 for loader B); loose rounds pick the
       weapon's loading style. Answers 2 and 4 never come from the steps above. */
    switch (r) {
    case 1:
        if (!(gWeapons[weaponFirst].flags & 0x20)) {
            return 0;
        }
        break;
    case 2:
        if (!(gWeapons[weaponSecond].flags & 0x20)) {
            return 0;
        }
        break;
    case 3:
        if (!(gWeapons[weaponFirst].flags & 0x40)) {
            return 0;
        }
        break;
    case 4:
        if (!(gWeapons[weaponSecond].flags & 0x40)) {
            return 0;
        }
        break;
    case 5:
        r = gWeapons[weaponFirst].flags & 0x20 ? 5 : 0;
        r = gWeapons[weaponFirst].flags & 0x40 ? 6 : r;
        r = gWeapons[weaponFirst].flags & 0x80 ? 7 : r;
        r = gWeapons[weaponFirst].flags & 0x100 ? 8 : r;
        r = gWeapons[weaponFirst].flags & 0x200 ? 9 : r;
        break;
    case 10:
        break;
    case 11:
        break;
    }
    return r;
}
