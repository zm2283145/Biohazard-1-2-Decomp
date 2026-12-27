/* FILE 1 ONLY | engine > text > menu_labels_f1.c */
/* The inventory, character and menu labels returned by text.c. Some strings
   share a block of words in engine_table_data_f1.c. Offsets below are bytes. */
#include "menu_text_data.h"

/* Inventory actions, from Equip through Give Order. */
char *D_002177F0[14] = {
    (char *)D_00232A60, (char *)D_00232A60 + 8, D_00232A70, D_00232A80,
    D_00232A90, D_00232AA0, (char *)D_00232AB0, (char *)D_00232AB0 + 8,
    (char *)D_00232AB0 + 24, (char *)D_00232AB0 + 40, (char *)D_00232AB0 + 56,
    (char *)D_00232AF0, (char *)D_00232AF0 + 8, D_00232B00,
};

/* Playable characters, in Japanese and in capitals, in the same order. */
char *D_00217830[8] = {
    (char *)D_00232B20, (char *)D_00232B20 + 8, (char *)D_00232B30, (char *)D_00232B30 + 8,
    (char *)D_00232B30 + 24, (char *)D_00232B30 + 40, (char *)D_00232B30 + 56, D_00232B70,
};

char *D_00217850[8] = {
    (char *)D_00232B80, (char *)D_00232B80 + 8, (char *)D_00232B90, (char *)D_00232B90 + 8,
    (char *)D_00232BA0, (char *)D_00232BA0 + 8, (char *)D_00232BB0, (char *)D_00232BB0 + 8,
};

/* Title choices and difficulty levels. */
char *D_00217870[14] = {
    (char *)D_00232BC0 + 8, (char *)D_00232BC0 + 24, (char *)D_00232BC0 + 40,
    (char *)D_00232BC0 + 56, (char *)D_00232BC0, (char *)D_00232BC0 + 72,
    (char *)D_00232BC0 + 88, D_00232630, D_00232630, (char *)D_00232BC0 + 104,
    (char *)D_00232C30, (char *)D_00232C30 + 8, (char *)D_00232C40, (char *)D_00232C40 + 8,
};

/* One list of description lines per scenario file. */
char **D_00217900[5] = {
    (char **)D_002178B0, (char **)D_002178C0, (char **)D_002178D0,
    (char **)D_002178E0, (char **)D_002178F0,
};

extern char D_00232C60[];
extern char D_00232CA0[];
extern char D_00232CC0[];

/* The first of the menu label lists. */
char *D_002178B0[4] = {
    D_00232C60, D_00232CA0, D_00232CC0,
};
