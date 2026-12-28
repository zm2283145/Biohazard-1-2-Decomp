/* FILE 1 ONLY | menus > inventory map and files > files_and_map_23_f1.c */
/* GAME.BIN (File 1 only): the item notice functions: item name lookup, notice record fill and the on-screen lines. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
#include "options.h"
#include "sce.h"

/* SLES_515.89 measures these texts with the text drawer's own count (measure_text_width in main) where the other
   discs call strlen. */
#ifdef VERSION_F1_PAL
s32 measure_text_width();
#define TEXT_LENGTH(s) measure_text_width(s)
#else
#define TEXT_LENGTH(s) strlen(s)
#endif

/* One row of the table that maps an item number range to its entries in the item text bank. */
typedef struct {
    u16 base;
    u16 count;
} NameRange;

/* An item notice: whose it is, the item, where it goes on the screen and its two texts. */
typedef struct {
    u8 pad0;
    u8 owner;
    u16 itemId;
    s16 posX;
    s16 posY;
    char name[0x44];
    u8 pad4C;
    u8 fromScene;
    u8 pad4E[2];
    s8 extra;
    u8 slot;
    u16 rangeBase;
    char text[0x40 + INVCELL_EXTRA];
    u8 *entry;
} NoticeInfo;

/* The message an item notice is made from. */
typedef struct {
    u8 pad0[2];
    u8 owner;
    u8 pad3[3];
    u16 itemId;
    u8 pad8[0x24 - 8];
    s16 posX;
    s16 posY;
    u8 pad28[0x2C - 0x28];
    s8 extra;
} NoticeMsg;

extern u8 D_006FE508[];
extern u8 D_006FE509[];
extern s32 D_00723EC4[];
extern char D_00723FA2[];         /* the decoded name */
extern char *D_0023B1A8[2];
extern u8 *D_0023BFC0;
extern DrawObjFull gPlayers[];    /* the players */
extern char D_00720890[];           /* the notice's two lines */
extern char D_00720910[];
extern char D_0070DC28[];

u8 *find_room_message_block(u8 id);
void String_CopyInverted();
s32 find_npc_model_name_index(s32 id);
char *get_default_character_name_unchecked(s32 a);
char *get_alternate_character_name(s32 a);
void Char_PlayVoiceStream(void *p);
void create_text_message_unless_suppressed(s32 a, s32 x, s32 y, s32 color, s32 size, char *text);
void deactivate_queued_messages_by_text(char *text);

NameRange D_006FE4E0[16] = {
    {0, 33},          {100, 20}, {150, 10},        {200, 12},        {250, 14},   {300, 19}, {400, 18}, {450, 7},
    {0x2710, 0x1388}, {0, 0},    {0x1800, 0x302C}, {0x4A3C, 0x6F5D}, {0x7F7F, 0}, {0, 0},    {0, 0},    {0, 0},
};

char D_0070DC30[32] = "\201\165\074\143\062\076\045\163\074\143\067\076\045\163\201\166";

char D_0070DC50[48] = "\"%s\" is wanting to take \"<c2>%s\"\0\0\0\0\0\0\0\0"
                      "\n%s%s";

/* Looks up the name of an item number in the scene or default tables and returns it decoded in a shared buffer.
   File 1 only. */
char *get_item_name_text(s32 itemId) {
    s32 itemNo = itemId & 0xFFFF;
    char *name = D_00723FA2;
    char *srcText = NULL;
    u8 *sceneRec;
    u8 *table;
    u8 *entry;
    s32 row;
    s32 itemKey;
    u32 first;
    u32 rangeBase;

    D_00723FA2[0] = 0;
    if (itemNo >= 0x2710) {
        sceneRec = find_room_message_block(*(u8 *)&gOptions.scenario);
        if (sceneRec != NULL) {
            itemKey = (u16)itemId - D_00723EC4[0];
            entry = sceneRec + 4;
            for (row = 0; row < 32; row++, entry += 4) {
                if (itemKey == entry[3]) {
                    break;
                }
            }
            if (row <= (s32)sceneRec[3]) {
                srcText = (char *)sceneRec + (row << 6) + 0x84;
            }
        }
    } else {
        table = D_0023BFC0;
        if (table != NULL) {
            row = 0;
            while (row < 9) {
                if (itemNo < D_006FE4E0[row].base + D_006FE4E0[row].count) {
                    break;
                }
                row++;
            }
            if (!(row < 9)) {
                row = 8;
            }
            rangeBase = D_006FE4E0[row].base;
            first = D_006FE508[row];
            row = D_006FE509[row];
            entry = table + 4;
            itemKey = itemNo - rangeBase;
            entry += first * 4;
            while ((s32)first <= (s32)row) {
                if (itemKey == entry[3]) {
                    break;
                }
                first++;
                entry += 4;
            }
            if ((s32)first <= row) {
                srcText = (char *)table + (first << 6) + 0x204;
            }
        }
    }
    if (srcText == NULL) {
        return name;
    }
    String_CopyInverted(srcText, name);
    return D_00723FA2;
}

/* Fills an item text record from an item entry: its id, its count or position, its name and its description. Items from
   0x2710 on belong to the room and take their text from its scene record; an item without text gets a stand-in name.
   File 1 only. */
void fill_item_cell_text(NoticeMsg *msg, NoticeInfo *out) {
#if INVCELL_EXTRA
    /* match: the US and PAL discs need this order of the locals */
    s32 i;
    u8 *scene;
    u8 *entry;
#else
    u8 *scene;
    u8 *entry;
    u8 *row;
    s32 i;
#endif
    s32 key;
    u32 first;
    u32 last;
    char descBuf[0x40];
    char nameBuf[0x40 + INVCELL_EXTRA];

    out->owner = msg->owner;
    out->itemId = msg->itemId;
    out->posX = msg->posX;
    out->posY = msg->posY;
    out->extra = msg->extra;
    if (out->itemId >= 0x2710) {
        out->fromScene = 1;
    } else {
        out->fromScene = 0;
    }
    if (out->fromScene != 0) {
        scene = find_room_message_block(*(u8 *)&gOptions.scenario);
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
#if INVCELL_EXTRA
        /* The US and PAL discs keep 0x60 bytes for each of the second texts. */
        strcpy(descBuf, (char *)scene + (i << 6) + 0x84);
        strcpy(nameBuf, (char *)scene + i * (0x40 + INVCELL_EXTRA) + 0x884);
#else
        row = scene + (i << 6);
        strcpy(descBuf, (char *)row + 0x84);
        strcpy(nameBuf, (char *)row + 0x884);
#endif
        out->entry = entry;
    } else {
        if (D_0023BFC0 == NULL) {
            strcpy(out->name, D_0023B1A8[out->fromScene & 0xFF]);
            out->text[0] = 0;
            out->entry = NULL;
            return;
        }
        i = 0;
        while (i < 9) {
            if (out->itemId < D_006FE4E0[i].base + D_006FE4E0[i].count) {
                break;
            }
            i++;
        }
        if (!(i < 9)) {
            i = 8;
        }
        out->rangeBase = D_006FE4E0[i].base;
        out->slot = (u16)(out->itemId - out->rangeBase);
        entry = D_0023BFC0 + 4;
        first = D_006FE508[i];
        last = D_006FE509[i];
        entry += first * 4;
        while ((s32)first <= (s32)last) {
            if (out->slot == entry[3]) {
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
        strcpy(descBuf, (char *)D_0023BFC0 + (first << 6) + 0x204);
#if INVCELL_EXTRA
        strcpy(nameBuf, (char *)D_0023BFC0 + first * (0x40 + INVCELL_EXTRA) + 0x2204);
#else
        strcpy(nameBuf, (char *)D_0023BFC0 + (first << 6) + 0x2204);
#endif
        out->entry = entry;
    }
    String_CopyInverted(descBuf, out->name);
    String_CopyInverted(nameBuf, out->text);
}

#ifdef VERSION_F1_US
extern char gItemNoticeNameFormat[]; /* the player line's format in the other languages */
extern char gItemNoticeItemFormat[]; /* the item line's format in the other languages */
#endif
#ifdef VERSION_F1_PAL
extern char gItemNoticeTag[]; /* 0x6F8768: the tag that stands for the player's name */
extern char gItemNoticeItemTag[]; /* 0x6F8738: the tag that stands for the item's name */
extern char gItemNoticeLineFormat[]; /* 0x6F8740: "%s%s%s" */
void split_text_at_tag();
s32 count_text_cells_by_encoding();
#endif

/* Builds the notice lines for an item picked up by a player (the player's name and the item's name) and queues them
   as on-screen messages.
   File 1 only. */
void show_item_notice_lines(s32 itemId, u8 slot, u8 isGuest) {
#ifdef VERSION_F1_PAL
    char labelBuf[0x80];
    char itemName[0x80];
    char fitBuf[0x80];
    char playerName[0x40];
#else
    char itemName[0x100];
    char playerName[0x40];
#endif
    u8 *sceneRec;
    s32 row;
    u8 *entry;
    char *srcText;
    s32 itemKey;
    u32 first;
    u32 rangeBase;
    s32 charId;
    s32 textX;
    s32 len;
    u16 itemNo;

    if (get_session_mode_byte() != 1) {
        return;
    }
    if (func_006AC490() != 0) {
        return;
    }
    if (TEXT_LENGTH(D_00720890) != 0) {
        deactivate_queued_messages_by_text(D_00720890);
    }
    if (TEXT_LENGTH(D_00720910) != 0) {
        deactivate_queued_messages_by_text(D_00720910);
    }
    D_00720890[0] = 0;
    D_00720910[0] = 0;
    itemNo = itemId;
    if (itemNo >= 0x2710) {
        sceneRec = find_room_message_block(*(u8 *)&gOptions.scenario);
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
        srcText = (char *)sceneRec + (row << 6) + 0x84;
    } else {
        if (D_0023BFC0 == NULL) {
            return;
        }
        row = 0;
        while (row < 9) {
            if (itemNo < D_006FE4E0[row].base + D_006FE4E0[row].count) {
                break;
            }
            row++;
        }
        if (!(row < 9)) {
            row = 8;
        }
        rangeBase = D_006FE4E0[row].base;
        first = D_006FE508[row];
        entry = D_0023BFC0 + 4;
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
        srcText = (char *)D_0023BFC0 + (first << 6) + 0x204;
    }
    String_CopyInverted(srcText, itemName);
    if (gPlayers[slot].npcModel == 0) {
        strcpy(playerName, get_default_character_name_unchecked(gPlayers[slot].character));
    } else {
        charId = find_npc_model_name_index(gPlayers[slot].npcModel - 1);
        if (charId >= 0) {
            strcpy(playerName, get_alternate_character_name(charId));
        } else {
            playerName[0] = 0;
        }
    }
    if (isGuest == 0) {
        if (gOptions.unk3D == 0) {
            sprintf(D_00720890, D_0070DC28, playerName, get_inventory_action_help_text_unchecked(0x19));
            sprintf(D_00720910, D_0070DC30, itemName, get_inventory_action_help_text_unchecked(0x17));
            len = TEXT_LENGTH(D_00720910) - 8;
            textX = (0x280 - len * 10) / 2;
            create_text_message_unless_suppressed(6, textX, 0x17C, 0x5A, 0x14, D_00720890);
            create_text_message_unless_suppressed(6, textX, 0x192, 0x5A, 0x14, D_00720910);
        } else {
#ifdef VERSION_F1_PAL
            /* SLES_515.89 shows two lines in the other languages too, with the name put where the text's tag is,
               as File 2 does. */
            strcpy(labelBuf, (char *)get_inventory_action_help_text_unchecked(0x19));
            split_text_at_tag(labelBuf, fitBuf, gItemNoticeTag);
            sprintf(D_00720890, gItemNoticeLineFormat, labelBuf, playerName, fitBuf);
            strcpy(labelBuf, (char *)get_inventory_action_help_text_unchecked(0x17));
            split_text_at_tag(labelBuf, fitBuf, gItemNoticeItemTag);
            sprintf(D_00720910, gItemNoticeLineFormat, labelBuf, itemName, fitBuf);
            len = count_text_cells_by_encoding(D_00720910) - 8;
            textX = (0x280 - len * 10) / 2;
            create_text_message_unless_suppressed(6, textX, 0x17C, 0x5A, 0x14, D_00720890);
            create_text_message_unless_suppressed(6, textX, 0x192, 0x5A, 0x14, D_00720910);
#elif defined(VERSION_F1_US)
            /* The US discs show the same two lines as for language 0, from other formats. */
            sprintf(D_00720890, gItemNoticeNameFormat, playerName, get_inventory_action_help_text_unchecked(0x19));
            sprintf(D_00720910, gItemNoticeItemFormat, itemName, get_inventory_action_help_text_unchecked(0x17));
            len = TEXT_LENGTH(D_00720910) - 8;
            textX = (0x280 - len * 10) / 2;
            create_text_message_unless_suppressed(6, textX, 0x17C, 0x5A, 0x14, D_00720890);
            create_text_message_unless_suppressed(6, textX, 0x192, 0x5A, 0x14, D_00720910);
#else
            sprintf(D_00720890, D_0070DC50, get_default_character_name_unchecked(gPlayers[slot].character), itemName);
            len = TEXT_LENGTH(D_00720890);
            textX = (0x280 - len * 10) / 2;
            create_text_message_unless_suppressed(6, textX, 0x17C, 0x5A, 0x14, D_00720890);
#endif
        }
        Char_PlayVoiceStream(&gPlayers[slot]);
    } else {
        if (gOptions.unk3D == 0) {
            sprintf(D_00720890, D_0070DC28, playerName, get_inventory_action_help_text_unchecked(0x1A));
            sprintf(D_00720910, D_0070DC30, itemName, get_inventory_action_help_text_unchecked(0x18));
            len = TEXT_LENGTH(D_00720910) - 8;
            textX = (0x280 - len * 10) / 2;
            create_text_message_unless_suppressed(6, textX, 0x17C, 0x5A, 0x14, D_00720890);
            create_text_message_unless_suppressed(6, textX, 0x192, 0x5A, 0x14, D_00720910);
        } else {
#ifdef VERSION_F1_PAL
            /* SLES_515.89 shows two lines in the other languages too, with the name put where the text's tag is,
               as File 2 does. */
            strcpy(labelBuf, (char *)get_inventory_action_help_text_unchecked(0x1A));
            split_text_at_tag(labelBuf, fitBuf, gItemNoticeTag);
            sprintf(D_00720890, gItemNoticeLineFormat, labelBuf, playerName, fitBuf);
            strcpy(labelBuf, (char *)get_inventory_action_help_text_unchecked(0x18));
            split_text_at_tag(labelBuf, fitBuf, gItemNoticeItemTag);
            sprintf(D_00720910, gItemNoticeLineFormat, labelBuf, itemName, fitBuf);
            len = count_text_cells_by_encoding(D_00720910) - 8;
            textX = (0x280 - len * 10) / 2;
            create_text_message_unless_suppressed(6, textX, 0x17C, 0x5A, 0x14, D_00720890);
            create_text_message_unless_suppressed(6, textX, 0x192, 0x5A, 0x14, D_00720910);
#elif defined(VERSION_F1_US)
            /* The US discs show the same two lines as for language 0, from other formats. */
            sprintf(D_00720890, D_0070DC28, playerName, get_inventory_action_help_text_unchecked(0x1A));
            sprintf(D_00720910, gItemNoticeItemFormat, itemName, get_inventory_action_help_text_unchecked(0x18));
            len = TEXT_LENGTH(D_00720910) - 8;
            textX = (0x280 - len * 10) / 2;
            create_text_message_unless_suppressed(6, textX, 0x17C, 0x5A, 0x14, D_00720890);
            create_text_message_unless_suppressed(6, textX, 0x192, 0x5A, 0x14, D_00720910);
#else
            sprintf(D_00720890, D_0070DC50, get_default_character_name_unchecked(gPlayers[slot].character), itemName);
            len = TEXT_LENGTH(D_00720890);
            textX = (0x280 - len * 10) / 2;
            create_text_message_unless_suppressed(6, textX, 0x17C, 0x5A, 0x14, D_00720890);
#endif
        }
    }
}
