/* FILE 1 ONLY | menus > character select > npc_asset_tables_f1.c */
/* Character_LoadDataBlock in chardata.c selects a shadow data file by table and index. */
#include "common.h"

#define SHADOW(id) "data\\rom\\model\\shadow\\shadow_" id ".sdt"

char *D_003581D0[8] = {
    SHADOW("0000"), SHADOW("0001"), SHADOW("0002"), SHADOW("0003"),
    SHADOW("0004"), SHADOW("0005"), SHADOW("0006"), SHADOW("0007"),
};

char *D_003581F0[8] = {
    SHADOW("0100"), SHADOW("0101"), SHADOW("0102"), SHADOW("0103"),
    SHADOW("0104"), SHADOW("0105"), SHADOW("0106"), SHADOW("0107"),
};

/* The two sets of eight start at 0 and 32. Other indices use shadow_0200. */
char *D_00358210[64] = {
    SHADOW("0200"), SHADOW("0201"), SHADOW("0202"), SHADOW("0203"),
    SHADOW("0204"), SHADOW("0205"), SHADOW("0206"), SHADOW("0207"),
    SHADOW("0200"), SHADOW("0200"), SHADOW("0200"), SHADOW("0200"),
    SHADOW("0200"), SHADOW("0200"), SHADOW("0200"), SHADOW("0200"),
    SHADOW("0200"), SHADOW("0200"), SHADOW("0200"), SHADOW("0200"),
    SHADOW("0200"), SHADOW("0200"), SHADOW("0200"), SHADOW("0200"),
    SHADOW("0200"), SHADOW("0200"), SHADOW("0200"), SHADOW("0200"),
    SHADOW("0200"), SHADOW("0200"), SHADOW("0200"), SHADOW("0200"),
    SHADOW("0200"), SHADOW("0201"), SHADOW("0202"), SHADOW("0203"),
    SHADOW("0204"), SHADOW("0205"), SHADOW("0206"), SHADOW("0207"),
    SHADOW("0200"), SHADOW("0200"), SHADOW("0200"), SHADOW("0200"),
    SHADOW("0200"), SHADOW("0200"), SHADOW("0200"), SHADOW("0200"),
    SHADOW("0200"), SHADOW("0200"), SHADOW("0200"), SHADOW("0200"),
    SHADOW("0200"), SHADOW("0200"), SHADOW("0200"), SHADOW("0200"),
    SHADOW("0200"), SHADOW("0200"), SHADOW("0200"), SHADOW("0200"),
    SHADOW("0200"), SHADOW("0200"), SHADOW("0200"), SHADOW("0200"),
};

char **D_00358310[3] = { D_003581D0, D_003581F0, D_00358210 };
