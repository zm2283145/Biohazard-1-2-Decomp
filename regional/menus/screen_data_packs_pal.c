/* PAL FILE 1 ONLY | regional > menus > screen_data_packs_pal.c */
/* The loader of SLES_515.89's screen data. See screen_data_pal.c for what it is and for the functions it calls.
   It is in a file of its own because it takes start_files_background's result (where the free memory starts), which
   that function, as written, leaves in the result register without returning it; File 2's source has the same split
   (src/menus/inventory_map_and_files/map_screen_loading_f2.c and files_and_map_f2.c). */

#include "common.h"
#include "options.h"
#include "gamedecl.h"
#include "game.h"

/* What the loader read: 10 entries, the common pack's first, and the size of each. */
extern u8 *gScreenDataEntries[];
extern s32 gScreenDataSizes[];
extern s32 gFilesBackgroundMemory[];    /* where the file screen's background goes */
extern s32 gItemPictureMemory[];        /* where the item and file pictures go */
extern u8 *gMapDefinition;
void *memset(void *dst, s32 c, u32 n);
s32 Item_ReservePictureBuffers(void);
s32 open_map_view(u8 *map);
extern s32 gScreenDataEnd[];         /* where what the loader read ends */
extern s32 gScreenDataFree[];        /* the next free place after that */
extern s32 gMapPictureMemory[];      /* where the map's palettes and lists go */
extern char *gLanguageFolders[];     /* by language: the folder of its files */
extern char gCommonPackName[];       /* the common pack's name, with a %s for the folder */
extern char gScenarioPackName[];     /* the scenario pack's, with a %03d for the scenario and a %s for the folder */
extern u8 *D_0023BFB4;               /* the file texts (entry 6) */
extern u8 *D_0023BFC0;               /* entry 4 */
extern u8 *D_0023BFC4;               /* entry 5 */
extern u8 *D_0023BFD0;               /* the item messages (entry 0) */
s32 sprintf(char *dst, const char *fmt, ...);
s32 start_files_background();

/* Reads the common pack and the scenario's pack (the item messages, files, doors, map and load messages, in the
   language's folder) into one buffer, indexes their entries (the scenario's follow the common ones) in
   gScreenDataEntries and gScreenDataSizes, gives the file screen's background, the item pictures and the map their
   memory after the packs, and points the readers at their entries.
   PAL File 1 only (File 2 has the same function, without the language folders). */
void load_screen_data_packs(void) {
    char name[0x100];
    u8 **ptr;
    s32 *e;
    s32 *size;
    char *file;         /* match: the name through a pointer, for the two reads */
    u8 *buf;
    s32 count;
    s32 n;
    u8 *scene;
    s32 i;

    gGame.itemMessagesLoaded = 2;
    gGame.mapLoaded = 1;
    gGame.filesScreenLoaded = 1;
    memset(gScreenDataEntries, 0, 0x3C);
    buf = (u8 *)(gOptions.workMemory + 0xA0000);
    sprintf(name, gCommonPackName, gLanguageFolders[gOptions.language]);
    file = name;
    n = gfx_decode_image_dispatch(file, buf, 1, 0);
    if (n != 0) {
        ptr = gScreenDataEntries;
        size = gScreenDataSizes;
        e = (s32 *)(buf + 8);
        count = ((s32 *)buf)[1];
        for (i = 0; i < count; i++) {
            *ptr++ = buf + e[0];
            *size++ = e[1];
            e += 2;
        }
    }
    scene = (u8 *)(((s32)buf + n + 0x3F) & ~0x3F);
    sprintf(name, gScenarioPackName, gOptions.scenario, gLanguageFolders[gOptions.language]);
    n = gfx_decode_image_dispatch(file, scene, 0x10001, 0);
    if (n != 0) {
        e = (s32 *)(scene + 8);
        count = ((s32 *)scene)[1];
        for (i = 0; i < count; i++) {
            *ptr++ = scene + e[0];
            *size++ = e[1];
            e += 2;
        }
    }
    n = ((s32)scene + n + 0x3F) & ~0x3F;
    gScreenDataEnd[0] = n;
    gScreenDataFree[0] = n;
    gFilesBackgroundMemory[0] = gScreenDataFree[0];
    gScreenDataFree[0] = start_files_background();
    gItemPictureMemory[0] = gScreenDataFree[0];
    gScreenDataFree[0] = Item_ReservePictureBuffers();
    gMapPictureMemory[0] = gScreenDataFree[0];
    gScreenDataFree[0] = open_map_view(gMapDefinition);
    gGame.itemMessagesLoaded = 0;
    gGame.mapLoaded = 0;
    D_0023BFC0 = gScreenDataEntries[4];
    D_0023BFC4 = gScreenDataEntries[5];
    D_0023BFD0 = gScreenDataEntries[0];
    D_0023BFB4 = gScreenDataEntries[6];
}
