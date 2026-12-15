/* FILE 2 ONLY | menus > inventory map and files > files_and_map_20_f2.c */
/* The file, map, message and inventory screens. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
#include "sce.h"
#include "options.h"
#include "actor_f2.h"

typedef struct {
    u16 base;
    u16 count;
} NameRange;

extern NameRange D_006FE4E0[];
extern u8 D_006FE508[];
extern u8 D_006FE509[];
extern s32 D_00723EC4[];
extern u8 *D_24B230;
extern u8 D_00720890[];
extern u8 D_00720910[];
extern u8 D_00755090[];
extern u8 D_00755098[];
extern u8 D_00755088[];
u8 *find_four_entry_scene_record_by_first_byte_candidate(u8 id);
void decode_ff_xor_message_string(u8 *src, u8 *dst);
s32 func_006BCF00(void);
void func_006BC7B0(u8 *a, u8 *b, u8 *c);
void func_006BC750(DrawObjFull *o);
s32 get_session_mode_byte(void);
void deactivate_queued_messages_by_text(u8 *text);
s32 func_006AAFC0(s32 id);
char *get_inventory_action_help_text_unchecked(s32 n);
char *func_1C17D0(s32 kind);
s32 func_1B6350(u8 *s);
void create_text_message_unless_suppressed(s32 a, s32 x, s32 y, s32 color, s32 size, u8 *text);
char *get_alternate_character_name(s32 a);
extern DrawObjFull D_00476DD0[];

/* The item screen's cell this function fills in. */
typedef struct {
    u8 pad0;
    u8 index;
    u16 itemId;
    s16 count;
    s16 unk6;
    char name[0x44];
    u8 pad4C;
    u8 fromScene;
    u8 pad4E[2];
    s8 unk50;
    u8 inRange;
    u16 rangeBase;
    char text[0x40];
    u8 *entry;
} ItemCellText;
extern char *D_0023B1A8[2];

/* The map screen state. */
typedef struct ScreenState {
    u8 pad0[4];
    u8 open; /* 0x04 */
} ScreenState;
extern ScreenState D_00720BE0[];
extern u8 D_00720BE4[];
extern u8 D_00723F94[];
extern u8 *D_24B22C;
void clear_actor_action_latches_and_send_compact_sequenced_event_candidate(DrawObjFull *o, s32 x, u8 y);
void clear_scene_text_counter_and_first_byte_candidate(void);
void request_bank_zero_sound_event_one(void);
void disable_shared_ui_render_callback_when_registered_flag_one_candidate(void);
void reset_ui_aux_flags_and_callback(void);
s32 func_006B6A80(void);

/* Shows the two item notice lines, one naming the player and one naming the item, both centred by the item line's
   width. isGuest picks the other wording and leaves out func_006BC750. */
void func_006ACE70(s32 itemId, u8 slot, u8 isGuest) {
    u8 labelBuf[0x80];
    u8 itemName[0x80];
    u8 fitBuf[0x80];
    u8 playerName[0x40];
    u8 *sceneRec;
    s32 row;
    u8 *entry;
    u8 *srcText;
    s32 itemKey;
    u32 first;
    u32 rangeBase;
    s32 screenMode;
    s32 textWidth;
    s32 textX;
    s32 charId;
    u16 itemNo;

    if (get_session_mode_byte() != 1) {
        return;
    }
    if (strlen((char *)D_00720890) != 0) {
        deactivate_queued_messages_by_text(D_00720890);
    }
    if (strlen((char *)D_00720910) != 0) {
        deactivate_queued_messages_by_text(D_00720910);
    }
    D_00720890[0] = 0;
    D_00720910[0] = 0;
    itemNo = itemId;
    if (itemNo >= 0x2710) {
        sceneRec = find_four_entry_scene_record_by_first_byte_candidate((u8)D_00306590.scenario);
        if (sceneRec == NULL) {
            return;
        }
        itemKey = (u16)itemId - D_00723EC4[0];
        entry = sceneRec + 4;
        for (row = 0; row < 32; row++, entry += 4) {
            if (itemKey == entry[3]) {
                break;
            }
        }
        if (row > (s32)sceneRec[3]) {
            return;
        }
        srcText = sceneRec + (row << 6) + 0x84;
    } else {
        if (D_24B230 == NULL) {
            return;
        }
        for (row = 0; row < 9; row++) {
            if (itemNo < D_006FE4E0[row].base + D_006FE4E0[row].count) {
                break;
            }
        }
        if (row >= 9) {
            row = 8;
        }
        rangeBase = D_006FE4E0[row].base;
        first = D_006FE508[row];
        entry = D_24B230 + 4;
        row = D_006FE509[row];
        itemKey = itemNo - rangeBase;
        entry += first * 4;
        while ((s32)first <= (s32)row) {
            if (itemKey == entry[3]) {
                break;
            }
            first++;
            entry += 4;
        }
        if ((s32)first > row) {
            return;
        }
        srcText = D_24B230 + (first << 6) + 0x204;
    }
    decode_ff_xor_message_string(srcText, itemName);
    if (D_00476DD0[slot].unkBB4 == 0) {
        strcpy((char *)playerName, func_1C17D0(D_00476DD0[slot].unkB98));
    } else {
        charId = func_006AAFC0(D_00476DD0[slot].unkBB4 - 1);
        if (charId >= 0) {
            strcpy((char *)playerName, get_alternate_character_name(charId));
        } else {
            playerName[0] = 0;
        }
    }
    if (isGuest == 0) {
        screenMode = func_006BCF00();
        if ((u32)(screenMode - 5) > 1) {
            strcpy((char *)labelBuf, get_inventory_action_help_text_unchecked(0x19));
            func_006BC7B0(labelBuf, fitBuf, D_00755098);
            sprintf((char *)D_00720890, (char *)D_00755090, labelBuf, playerName, fitBuf);
            strcpy((char *)labelBuf, get_inventory_action_help_text_unchecked(0x17));
            func_006BC7B0(labelBuf, fitBuf, D_00755088);
            sprintf((char *)D_00720910, (char *)D_00755090, labelBuf, itemName, fitBuf);
            textWidth = func_1B6350(D_00720910) - 8;
            textX = (0x280 - textWidth * 10) / 2;
            create_text_message_unless_suppressed(6, textX, 0x17C, 0x5A, 0x14, D_00720890);
            create_text_message_unless_suppressed(6, textX, 0x192, 0x5A, 0x14, D_00720910);
        }
        func_006BC750(&D_00476DD0[slot]);
    } else {
        screenMode = func_006BCF00();
        if (screenMode == 5 || screenMode == 6) {
            return;
        }
        strcpy((char *)labelBuf, get_inventory_action_help_text_unchecked(0x1A));
        func_006BC7B0(labelBuf, fitBuf, D_00755098);
        sprintf((char *)D_00720890, (char *)D_00755090, labelBuf, playerName, fitBuf);
        strcpy((char *)labelBuf, get_inventory_action_help_text_unchecked(0x18));
        func_006BC7B0(labelBuf, fitBuf, D_00755088);
        sprintf((char *)D_00720910, (char *)D_00755090, labelBuf, itemName, fitBuf);
        textWidth = func_1B6350(D_00720910) - 8;
        textX = (0x280 - textWidth * 10) / 2;
        create_text_message_unless_suppressed(6, textX, 0x17C, 0x5A, 0x14, D_00720890);
        create_text_message_unless_suppressed(6, textX, 0x192, 0x5A, 0x14, D_00720910);
    }
}

/* Fills an item screen cell from an item slot: its id, count, name and description. Items from 0x2710 on belong to the
   room and take their text from its scene record; an item without text gets a stand-in name. */
void func_006ADE30(ItemSlot *slot, ItemCellText *out) {
    u8 *scene;
    u8 *entry;
    u8 *row;
    s32 i;
    s32 key;
    u32 first;
    u32 last;
    u8 nameSrc[0x40];
    u8 textSrc[0x40];

    out->index = slot->index;
    out->itemId = slot->unk6;
    out->count = slot->unk24;
    out->unk6 = *(s16 *)slot->unk26;
    out->unk50 = *(s8 *)&slot->unk2C;
    if (out->itemId >= 0x2710) {
        out->fromScene = 1;
    } else {
        out->fromScene = 0;
    }
    if (out->fromScene != 0) {
        scene = find_four_entry_scene_record_by_first_byte_candidate((u8)D_00306590.scenario);
        if (scene == NULL) {
            strcpy(out->name, D_0023B1A8[out->fromScene]);
            out->text[0] = 0;
            out->entry = NULL;
            return;
        }
        key = out->itemId - D_00723EC4[0];
        entry = scene + 4;
        for (i = 0; i < 32; i++, entry += 4) {
            if (key == entry[3]) {
                break;
            }
        }
        if (scene[3] < i) {
            strcpy(out->name, D_0023B1A8[out->fromScene]);
            out->text[0] = 0;
            out->entry = NULL;
            return;
        }
        row = scene + (i << 6);
        strcpy((char *)nameSrc, (char *)row + 0x84);
        strcpy((char *)textSrc, (char *)row + 0x884);
        out->entry = entry;
    } else {
        if (D_24B230 == NULL) {
            strcpy(out->name, D_0023B1A8[out->fromScene & 0xFF]);
            out->text[0] = 0;
            out->entry = NULL;
            return;
        }
        for (i = 0; i < 9; i++) {
            if (out->itemId < D_006FE4E0[i].base + D_006FE4E0[i].count) {
                break;
            }
        }
        if (i >= 9) {
            i = 8;
        }
        out->rangeBase = D_006FE4E0[i].base;
        out->inRange = (u16)(out->itemId - out->rangeBase);
        entry = D_24B230 + 4;
        first = D_006FE508[i];
        last = D_006FE509[i];
        entry += first * 4;
        while ((s32)first <= (s32)last) {
            if (out->inRange == entry[3]) {
                break;
            }
            first++;
            entry += 4;
        }
        if ((s32)last < (s32)first) {
            strcpy(out->name, D_0023B1A8[out->fromScene]);
            out->text[0] = 0;
            out->entry = NULL;
            return;
        }
        strcpy((char *)nameSrc, (char *)D_24B230 + (first << 6) + 0x204);
        strcpy((char *)textSrc, (char *)D_24B230 + (first << 6) + 0x2204);
        out->entry = entry;
    }
    decode_ff_xor_message_string(nameSrc, (u8 *)out->name);
    decode_ff_xor_message_string(textSrc, (u8 *)out->text);
}

/* Closes the map screen. */
void func_006AE930(void) {
    ScreenState *m = D_00720BE0;
    s32 k = D_0048BF7D[0];

    D_00476DD0[k].unkBA4 &= 0xBFFFFFFF;
    switch (D_00720BE4[0]) {
    case 0:
        return;
    case 1:
        if (D_24B22C[0x310D] != 0) {
            clear_actor_action_latches_and_send_compact_sequenced_event_candidate(&D_00476DD0[k], 2,
                                                                                  D_00476DD0[k].unkC7A);
        }
        D_00723F94[0] = 0;
        clear_scene_text_counter_and_first_byte_candidate();
        request_bank_zero_sound_event_one();
        D_0048BF60.unkB0 = 0;
        break;
    case 2:
        if (func_006B6A80() == 0) {
            request_bank_zero_sound_event_one();
        }
        break;
    }
    m->open = 0;
    disable_shared_ui_render_callback_when_registered_flag_one_candidate();
    D_0048BF7E[0] = 0;
    set_item_message_cache_control_word_when_allocated_candidate(0);
    reset_ui_aux_flags_and_callback();
}
