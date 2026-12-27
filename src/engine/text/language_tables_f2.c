/* FILE 2 ONLY | engine > text > language_tables_f2.c */
/* File 2 picks a list with gOptions.unk3D, then indexes that list by message.
   Like D_0021EAE0 in card_message_tables_f2.c, these have eight language slots.
   The Japanese release fills only slot 0. Some getters in stubs_f2.c return
   addresses as s32. Their lists of pointers are stored as words in cri_sdk_tables_f2.c. */
#include "menu_text_data.h"

/* Inventory, character names and scenario text (text.c). */
char **D_0021EB00[8] = { (char **)D_002494B0 };
char **D_0021EB20[8] = { D_0021D150 };
char **D_0021EB40[8] = { D_0021D1C0 };       /* inventory actions */
char **D_0021EB60[8] = { (char **)D_002494B8 };    /* yes and no */
char **D_0021EB80[8] = { (char **)D_002494C0 };
char **D_0021EBA0[8] = { (char **)D_0021D200 };    /* default names */
char **D_0021EBC0[8] = { (char **)D_0021D220 };    /* scenarios */
char **D_0021EBE0[8] = { (char **)D_0021D240 };    /* menu labels */
char **D_0021EC00[8] = { (char **)f2_D_0021D340 };
char **D_0021ECC0[8] = { D_0021DCD0 };       /* extra characters */
char **D_0021ECE0[8] = { (char **)D_0021DE50 };

/* Status messages (tagged_text.c and hdd_install.c). */

/* Results screen heading groups and lines. */
char ***D_0021ED00[8] = { (char ***)D_00249540 };
char **D_0021ED20[8] = { (char **)(D_00249540 + 1) };

/* Options and prompts. */

char **D_0021F020[8] = { (char **)D_0021E450 };
char **D_0021F040[8] = { (char **)D_0021E480 };
char **f2_D_0021F080[8] = { D_0021E6B0 };
