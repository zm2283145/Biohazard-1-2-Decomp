/* BOTH GAMES | online > lobby > web pages > pictures > asking_for_page_images.c */
/* NETWK.BIN: taking a page's answer, then asking for its images and taking them as they come.
 *
 * From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/page_frame.c.
 * MH2's names stay in the code; the game's symbol lists give the asm the same names and a #define
 * below maps a name to the one the asm uses. */
#define Browser_SetUrl BsUrlSet
#define BrowserReq_Poll BsRequestCheck

#include "capcom/browser.h"
#include "netwk_browser.h"
#include "capcom/html.h"
#include "capcom/libc.h"
#include "web_pages_loading_and_cache_decls.h"
#include "asking_for_a_page_decls.h"
#include "lobby_web_pages_browser_steps_decls.h"
#include "dialog_steps_decls.h"
#include "waiting_for_requests_to_end_decls.h"

/* The tries value that stops the page's reloads (return_to_start_address) */
#ifdef VERSION_F2
#define LAST_TRY 2
#else
#define LAST_TRY 3
#endif

/* An object of the page. */
#define PAGE_OBJ(i) ((BrowserObj *)gBrowserWork->pageObj[i])


/* Takes the page's answer once it came. Returns 0 while none came, 1 for the page (its HTML kept at pageData), 2 when
   the browser went elsewhere (the start address again, or a redirect's address), -1 for an error, -2 for an error that
   ends the browser (an empty page, too many session posts, or the session address failing). Callers see an s8.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 Page_Load (mh2-decomp, CC0): src/lobby/page_frame.c
s32 CheckHTMLSource(void) {
    BrowserResult *answer = BrowserReq_Poll((char **)gBrowserWork->urlWork);

    if (answer == NULL) {
        return 0;
    }
#ifdef VERSION_F2
    gBrowserAwaitingAnswer = 0;
#endif
    gBrowserState->forceStyle8 = 0;
    /* Outbreak's result codes: 8 and 9 are MH2's BRES_NOT_CACHED and BRES_REDIRECTED */
    switch (answer->result) {
    case 0:
        gBrowserWork->pageData = answer->data;
        if (answer->errStep == 9) {
            gBrowserState->forceStyle8 = 1;
        }
        memset(gBrowserState->msg, 0, sizeof(gBrowserState->msg));
        if (strlen(gBrowserWork->pageData) == 0) {
            gBrowserWork->tries = LAST_TRY;
            gBrowserState->pageMode = CSV_KIND_NONE;
            return -2;
        }
        if (gBrowserWork->atMmbbUrl != 0) {
            switch ((u8)gBrowserKeepAccount) {
            case 1:
            case 2:
                gBrowserState->bgColor = 0xFF000000; /* black as 0: File 1's page draws treat 0 as no colour */
                gBrowserState->plain = 1;
                break;
            }
        }
        if (gBrowserWork->startPosts > 1) {
            gBrowserWork->tries = LAST_TRY;
            gBrowserState->pageMode = CSV_KIND_NONE;
            return -2;
        }
        return 1;
    case 1:
#ifdef VERSION_F2
        if (gBrowserWork->firstPage != 0) {
            gBrowserWork->tries = LAST_TRY;
            return -2;
        }
#endif
        return -1;
    case 2:
        gBrowserWork->pageData = answer->data;
        if (return_to_start_address() != 0) {
            return 2;
        }
        if (strcmp(BsRouteCurrent(), ((MmbbData *)gBrowserAccount)->sessionUrl) == 0 &&
            strcmp(gBrowserWork->startUrl, ((MmbbData *)gBrowserAccount)->sessionUrl) != 0) {
            gBrowserWork->tries = LAST_TRY;
            gBrowserState->pageMode = CSV_KIND_NONE;
            return -2;
        }
        gBrowserState->plain = 0;
        gBrowserState->forceStyle8 = 1;
        return -1;
    case 3:
        return -1;
    case 5:
        return -1;
    case 6:
        return -1;
    case 7:
        return -1;
    case 4:
        gBrowserWork->pageData = answer->data;
#ifdef VERSION_F2
        return return_to_start_address() ? 2 : -2;
#else
        if (return_to_start_address() != 0) {
            return 2;
        }
        if (gBrowserWork->firstPage != 0) {
            return -2;
        }
        if (strcmp(BsRouteCurrent(), ((MmbbData *)gBrowserAccount)->sessionUrl) == 0 &&
            strcmp(gBrowserWork->startUrl, ((MmbbData *)gBrowserAccount)->sessionUrl) != 0) {
            gBrowserWork->tries = LAST_TRY;
            gBrowserState->pageMode = CSV_KIND_NONE;
            return -2;
        }
        gBrowserState->plain = 0;
        gBrowserState->forceStyle8 = 1;
        return 1; /* unlike case 2's -1: the caller goes on to parse what came */
#endif
    case 8:
        gBrowserWork->pageData = answer->data;
        return 1;
    case 9:
        gBrowserWork->tries = 0;
        SetNextURL(answer->data);
        Browser_ResetToModeOne();
        return 2;
    case 10:
        return -1;
    case 11:
        return -1;
    default:
        return 0;
    }
}

/* Asks for the page's images, PAGE_IMG_MAX at most; the others fail, and an image without an address counts as loaded.
   The page's state is PAGE_LOAD_IMAGES while some are coming, else PAGE_LOAD_DONE.
   File 1 JP/US + File 2 only.
   Both games. */
void request_page_images(void) {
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

/* match: optimization level 4 from here, as MH2's page_frame.c */
#pragma optimization_level 4

/* Polls the page's image requests: each image answered gets its texture slot (PAGE_IMG_LOADED) or fails
   (PAGE_IMG_FAILED). A size-16 image as tall as its texture gets one row more. Once all are in, PAGE_LOAD_DONE and 1,
   or -1 once (texFailOnce) when one failed in Browser_Init's other mode (initMode); until then PAGE_LOAD_IMAGES and 0.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 Page_CheckImages (mh2-decomp, CC0): src/lobby/page_frame.c
s32 CheckAllImages(void) {
    u16 i;
    u8 n;
    u8 failed;
    BrowserResult *img; /* an image: data is its texture handle */
    char *url;

    n = 0;
    for (i = 0; i < PAGE_OBJ_COUNT; i++) {
        BrowserObj *obj = PAGE_OBJ(i);

        if (obj == NULL || !obj->active) {
            break;
        }
        if (obj->kind == PAGE_OBJ_IMAGE) {
            n++;
            if (obj->sub == PAGE_IMG_REQUESTED) {
                Browser_SetUrl((BrowserWork *)&url, obj->s2);
                img = BrowserReq_Poll(&url);
                if (img != NULL) {
                    if (img->data == NULL) {
                        PAGE_OBJ(i)->sub = PAGE_IMG_FAILED;
                    } else {
                        PAGE_OBJ(i)->sub = PAGE_IMG_LOADED;
                        PAGE_OBJ(i)->tex = gBrowserWork->texCount;
                        gBrowserWork->texHandle[gBrowserWork->texCount] = *(u32 *)img->data;
                        gBrowserWork->texWidth[gBrowserWork->texCount] = img->w;
                        gBrowserWork->texHeight[gBrowserWork->texCount] = img->h;
                        if (PAGE_OBJ(i)->size == 0x10 &&
                            PAGE_OBJ(i)->h == (f32)gBrowserWork->texHeight[gBrowserWork->texCount]) {
                            gBrowserWork->texHeight[gBrowserWork->texCount]++;
                        }
                        gBrowserWork->texCount++;
                    }
                }
            }
        }
    }
    if (n == 0) {
        gBrowserState->page = PAGE_LOAD_DONE;
        return 1;
    }
    failed = 0;
    for (i = 0; i < PAGE_OBJ_COUNT; i++) {
        if (PAGE_OBJ(i) == NULL || !PAGE_OBJ(i)->active) {
            break;
        }
        if (PAGE_OBJ(i)->kind == PAGE_OBJ_IMAGE) {
            switch (PAGE_OBJ(i)->sub) {
            case PAGE_IMG_FAILED:
                failed++;
            case PAGE_IMG_LOADED:
                if (--n == 0) {
                    if (gBrowserState->initMode != 0 && failed > 0 && gBrowserWork->texFailOnce != 0) {
                        gBrowserWork->texFailOnce = 0;
                        return -1;
                    }
                    gBrowserState->page = PAGE_LOAD_DONE;
                    return 1;
                }
                break;
            }
        }
    }
    gBrowserState->page = PAGE_LOAD_IMAGES;
    return 0;
}
