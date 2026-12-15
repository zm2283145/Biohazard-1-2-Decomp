/* BOTH GAMES | online > lobby > web pages > pictures > asking_for_page_images.c */
/* NETWK.BIN: asking for a page's images.
 *
 * From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/page_frame.c.
 * MH2's names stay in the code; the game's symbol lists give the asm the same names and a #define
 * below maps a name to the one the asm uses. */
#define Browser_SetUrl BsUrlSet
#define gBrowserState D_0023C090

#include "capcom/browser.h"
#include "netwk_browser.h"

/* An object of the page. */
#define PAGE_OBJ(i) ((BrowserObj *)D_0023C08C->unk5FFC0[i])

#pragma optimization_level 4

/* Asks for the page's images, PAGE_IMG_MAX at most; the others fail, and an image without an address counts as loaded.
   The page's state is PAGE_LOAD_IMAGES while some are coming, else PAGE_LOAD_DONE. */
void func_00565630(void) {
    u16 i;
    u8 n = 0;
    char *url;

    for (i = 0; i < PAGE_OBJ_COUNT; i++) {
        BrowserObj *obj = PAGE_OBJ(i);

        if (obj == NULL || !obj->active) {
            break;
        }
        if (obj->kind == PAGE_OBJ_IMAGE) {
            if (gBrowserState->imgCount == PAGE_IMG_MAX) {
                obj->sub = PAGE_IMG_FAILED;
            } else if (*(u8 *)obj->s2 == 0) {
                obj->sub = PAGE_IMG_LOADED;
            } else {
                n++;
                Browser_SetUrl((BrowserWork *)&url, obj->s2);
                BrowserReq_Image(&url);
                PAGE_OBJ(i)->sub = PAGE_IMG_REQUESTED;
                gBrowserState->imgCount++;
            }
        }
    }
    if (n > 0) {
        gBrowserState->page = PAGE_LOAD_IMAGES;
    } else {
        gBrowserState->page = PAGE_LOAD_DONE;
    }
}
