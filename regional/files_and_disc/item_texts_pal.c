/* The PAL games' readers of the texts of the results screens and the network manual, one file for each language. */
#include "common.h"
#include "options.h"

s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 unused);

extern u8 *D_00306650[];            /* (Options) the event list */
extern u8 *D_00306654[];            /* (Options) the special items */

#ifdef VERSION_F1_PAL
char *strchr(const char *s, s32 c);

extern char *gLanguageSuffixes[];   /* what a file name has for each language: "_e", "_f", "_g", "_i", "_s" */

/* Reads the event list of the player's language into buf. */
void load_event_list_text(u8 *buf) {
    char name[0x100];

    sprintf(name, "data\\rom\\scene\\item_msg\\evlist%s.dat", gLanguageSuffixes[gOptions.language]);
    D_00306650[0] = buf;
    gfx_decode_image_dispatch(name, buf, 1, 0);
}

/* Reads the special items' texts in the player's language into buf. */
void load_special_item_text(u8 *buf) {
    char name[0x100];

    sprintf(name, "data\\rom\\scene\\item_msg\\spitem%s.dat", gLanguageSuffixes[gOptions.language]);
    D_00306654[0] = buf;
    gfx_decode_image_dispatch(name, buf, 1, 0);
}

/* Reads the nwfact file of the player's language into buf, in the event list's place. */
void load_nwfact_text(u8 *buf) {
    char name[0x100];

    sprintf(name, "data\\rom\\scene\\item_msg\\nwfact%s.dat", gLanguageSuffixes[gOptions.language]);
    D_00306650[0] = buf;
    gfx_decode_image_dispatch(name, buf, 1, 0);
}

/* Puts the player's language into a file name: "name.bin" becomes "name_e.bin". */
void add_language_to_file_name(char *name) {
    char *dot = strchr(name, '.');

    if (dot != NULL) {
        *dot = 0;
        strcat(name, gLanguageSuffixes[gOptions.language]);
        strcat(name, ".bin");
    }
}
#else
char *localize_file_name(char *name);

/* Reads the event list of the player's language into buf. */
void load_event_list_text(u8 *buf) {
    D_00306650[0] = buf;
    gfx_decode_image_dispatch(localize_file_name("data\\rom\\scene\\item_msg\\evelist.dat"), buf, 1, 0);
}

/* Reads the special items' texts in the player's language into buf. */
void load_special_item_text(u8 *buf) {
    D_00306654[0] = buf;
    gfx_decode_image_dispatch(localize_file_name("data\\rom\\scene\\item_msg\\spitem2.dat"), buf, 1, 0);
}
#endif
