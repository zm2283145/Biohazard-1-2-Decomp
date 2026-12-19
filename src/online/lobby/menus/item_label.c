/* BOTH GAMES | online > lobby > menus > item_label.c */
/* NETWK.BIN: the text of an item's label. */
#include "common.h"

/* The label table: one range of item numbers per group, the records of each group, then the XOR-0xFF names. */
typedef struct {
    u16 first;
    u16 count;
} LabelGroup;

typedef struct {
    u8 unk0[3];
    u8 item;                        /* 0x3: the item's number within its group */
} LabelRecord;

extern u8 *gLabelFile[];            /* the loaded label file */
extern LabelGroup gLabelGroups[];
extern u8 gLabelGroupFirst[];             /* each group's first record */
extern u8 D_005E6C79[];             /* and its last: the next group's first */
extern char gStrScenarioItem[];
extern char gItemLabel[];

void Text_DecodeInverted(s8 *src, s8 *dst);
char *strcpy(char *, const char *);

#ifdef NON_MATCHING   /* registers: the file pointer, the record number and the last record take each other's */
/* The label of item id: a fixed text from 10000 up, else the name found in the label file; 0 when the file is not
   loaded or has no such item.
   Both games. */
char *lookup_grouped_obfuscated_item_label_or_scenario_item_literal(u16 id) {
    s32 group;
    s32 i;
    s32 last;
    u8 *base;
    s32 n;
    LabelRecord *record;

    if (id >= 10000) {
        strcpy(gItemLabel, gStrScenarioItem);
        return gItemLabel;
    }
    base = gLabelFile[0];
    if (base == NULL) {
        return 0;
    }
    for (group = 0; group < 9; group++) {
        if (id < gLabelGroups[group].first + gLabelGroups[group].count) {
            break;
        }
    }
    if (group >= 9) {
        group = 8;
    }
    n = id - gLabelGroups[group].first;
    i = gLabelGroupFirst[group];
    last = D_005E6C79[group];
    record = (LabelRecord *)(base + 4) + i;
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
#endif
