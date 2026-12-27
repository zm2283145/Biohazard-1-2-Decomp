// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* PAL FILE 1 ONLY | regional > menus > item_notices_pal.c */
/* The line SLES_515.89 shows when a character asks for an item or offers one.

   The PAL disc of File 1 was built from later code than the Japanese one. Its text puts the character's name
   inside the sentence (at a <xy> tag), as File 2's does, so the function below is File 2's
   (src/menus/inventory_map_and_files/item_asking_notices_f2.c); the Japanese File 1 has show_item_use_message
   (src/menus/inventory_map_and_files/files_and_map_10_f1.c) in its place. */

#include "common.h"
#include "game.h"
#include "object.h"

extern u8 gItemNoticeText[];        /* the line, put together */
extern u8 gItemNoticeTag[];         /* the tag that stands for the name */
extern u8 gItemNoticeFormat[];      /* "%s%s%s" */

char *get_default_character_name_unchecked(s32 n);
char *get_alternate_character_name(s32 n);
char *get_inventory_action_help_text_unchecked(s32 n);
s32 find_npc_model_name_index(s32 id);
char *strcpy();
s32 sprintf();
void split_text_at_tag();
s32 measure_text_width();
void create_text_message_unless_suppressed();

/* Shows, centred near the foot of the screen, that the character o asks for an item (mode 0) or offers one (any
   other mode): help text 0x13 or 0x16 with the character's name where its tag is.
   PAL File 1 only (File 2 has the same function). */
void ItemNotice_ShowCharacterLine(DrawObjFull *o, u8 mode) {
    char name[32];
    char text[128];
    char tail[32];
    s32 n;

    if (o->npcModel == 0) {
        strcpy(name, get_default_character_name_unchecked(o->character));
    } else {
        n = find_npc_model_name_index(o->npcModel - 1);
        if (n >= 0) {
            strcpy(name, get_alternate_character_name(n));
        } else {
            name[0] = 0;
        }
    }
    if (mode == 0) {
        strcpy(text, get_inventory_action_help_text_unchecked(0x13));
    } else {
        strcpy(text, get_inventory_action_help_text_unchecked(0x16));
    }
    split_text_at_tag(text, tail, gItemNoticeTag);
    sprintf(gItemNoticeText, gItemNoticeFormat, text, name, tail);
    n = measure_text_width(gItemNoticeText);
    create_text_message_unless_suppressed(7, (640 - n * 10) / 2, 0x17C, 0x5A, 0x14, gItemNoticeText);
}
