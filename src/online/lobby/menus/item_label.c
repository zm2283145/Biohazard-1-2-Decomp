// cc: mwcps2-3.0.3-020716 -O3 -str readonly
/* BOTH GAMES | online > lobby > menus > item_label.c */
/* NETWK.BIN: the text of an item's label. */
#include "common.h"
#include "netwk_lobby_screens.h"
#include "online_lobby_chat_decls.h"
#include "item_label_decls.h"

/* The label table: one range of item numbers per group, the records of each group, then the XOR-0xFF names. */

typedef struct {
    u8 unk0[3];
    u8 item;                        /* 0x3: the item's number within its group */
} LabelRecord;


/* The label of item id: a fixed text from 10000 up, else the name found in the label file; 0 when the file is not
   loaded or has no such item.
   File 1 JP/US + File 2 only.
   Both games. */
char *lookup_item_label(u16 id) {
    s32 last;
    s32 item; /* match: the item number as an int of its own (a u16 local would take the lowest register) */
    s32 i;
    s32 group;
    u8 *base;
    s32 n;
    LabelRecord *record;

    item = id;
    if (item >= 10000) {
        strcpy(gItemLabel, gStrScenarioItem);
        return gItemLabel;
    }
    base = gLabelFile[0];
    if (base == NULL) {
        return 0;
    }
    for (group = 0; group < 9; group++) {
        if (item < gLabelGroups[group].first + gLabelGroups[group].count) {
            break;
        }
    }
    if (group >= 9) {
        group = 8;
    }
    n = item - gLabelGroups[group].first;
    i = gLabelGroupFirst[group];
    last = D_005E6C79[group];
    record = (LabelRecord *)(base + 4);
    record += i;
    for (; i <= last; i++, record++) {
        if (n == record->item) {
            break;
        }
    }
    if (i > last) {
        return 0;
    }
    Text_DecodeInverted((s8 *)(base + i * 0x40 + 0x204), (s8 *)gItemLabel);
    return gItemLabel;
}

