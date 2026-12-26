/* BOTH GAMES | online > lobby > web pages > loading and cache > request_queue.c */
/* NETWK.BIN: the queue of requests for pages and pictures.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_tu_browser.c, src/lobby/f/lb_am.c.

   The names are those projects'; a #define gives the one the game's symbol lists use. */
#define BsProxyUseFlag D_0023C0B8

#include "capcom/nethttp.h"
#include "capcom/common_9.h"
#include "capcom/browser.h"
#include "netwk_browser.h"
#include "capcom/lobby_f.h"
#include "web_pages_loading_and_cache_decls.h"
#include "online_secure_web_decls.h"
#include "request_queue_decls.h"


extern s8 BsProxyUseFlag;
extern u8 *BcImageBuf[1];           /* the buffer of each HTTP request, by its number (0x46 in it) */

/* The running request of a queue entry: BrowserReqNode.req with Outbreak's layout. */
#define RUNNING(r) ((NetBsReqHandler *)(r)->req)

/* Clears a node of the queue that starts at head and moves it to the queue's end, where it is free again.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x005E5FF0
void bs_request_queue_free_node(BSNODE *head, BSNODE *node) {
    BSNODE *before;
    BSNODE *p;
    BSNODE *n;

    p = head;
    before = 0;
    for (;;) {
        n = p->next;
        if (n == 0) {
            break;
        }
        if (n == node) {
            before = p;
        }
        p = n;
    }
    if (before != 0) {
        n = node->next;
        if (n != 0) {
            before->next = n;
            p->next = node;
            node->next = 0;
        }
        memset(node->url, 0, 0x100);
        node->used = 0;
        memset(&node->x108, 0, 2);
    }
}

/* BsRouteCurrent: lobby web browser, route current.
   The address of the page shown.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x005E6D60
char *BsRouteCurrent(void) {
    return BcRoute_cur->name;
}

/* BrowserReq_Page: browser request, page.
   Queues the load of the page at *url.
   File 1 JP/US + File 2 only.
   Both games. */
void BrowserReq_Page(char **url) {
    BrowserReqNode *r = (BrowserReqNode *)bs_request_queue_add((BrowserNode *)gBrowserWork->reqList, *url);

    r->node.status = BNODE_QUEUED;
    r->loadKind = BLOAD_PAGE;
    r->type = BREQ_PAGE;
    r->referer = BsRouteCurrent();
    r->node.tag.serial = ++gPageLoadSerial[0];
    r->node.tag.flags = 0;
    BcCurrentPage[0] = BNAV_PAGE;
}

/* Starts a queued page request: resolves its URL against the current page, takes the page cache node and, unless it is
   cached already, an HTTP request to fill it. Results: 2 for a bad URL, 8 when there is no cache node.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 BrowserReq_StartPage
void start_page_request(BrowserReqNode *r) {
    char url[256];
    BrowserPageNode *page;
    HttpReq *req;

    BsUrlCopy_SS(url, r->node.name);
    if (BsUrlParse(BsRouteCurrent(), url) == NULL) {
        r->node.status = BNODE_FAILED;
        r->result = 2;
        r->errStep = 0;
        r->cacheNode = 0;
        return;
    }
    page = PageCache_Get(url, r->loadKind, &r->node.tag);
    if (page == NULL) {
        r->node.status = BNODE_FAILED;
        r->result = 8;
        r->errStep = 0;
        return;
    }
    r->cacheNode = (s32)page;
    switch (page->node.status) {
    case BNODE_CACHED:
        r->node.status = BNODE_DONE;
        r->req = NULL;
        break;
    case BNODE_LOADING:
        r->node.status = BNODE_LOADING;
        req = HttpTaskPull();
        r->req = req;
        bs_request_set_task_core(req, page->node.name, BsProxyUseFlag, BsProxyUrlstr, BsProxyUrlstr_S,
                                 r->loadKind == BLOAD_RELOAD || r->loadKind == BLOAD_REFETCH, page->buf, PAGE_BUF_SIZE,
                                 r->referer, 0, 0, 0, 0, r->loadKind == BLOAD_POST, (s32)gBrowserWork->formData, 1);
        break;
    case BNODE_FAILED:
        break;
    }
}

/* Starts a queued image request, as start_page_request does a page's; without a cache node it stays queued.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x005E7940
void bs_request_set_task_image(BrowserReqNode *r) {
    char url[256];
    BrowserImgNode *img;
    HttpReq *req;

    BsUrlCopy_SS(url, r->node.name);
    if (BsUrlParse(BsRouteCurrent(), url) == NULL) {
        r->node.status = BNODE_FAILED;
        r->result = 2;
        r->errStep = 0;
        r->cacheNode = 0;
        return;
    }
    img = (BrowserImgNode *)ImgCache_Get(url, r->loadKind, &r->node.tag);
    if (img == NULL) {
        return;
    }
    r->cacheNode = (s32)img;
    switch (img->node.status) {
    case BNODE_CACHED:
        r->node.status = BNODE_DONE;
        r->req = NULL;
        break;
    case BNODE_LOADING:
        r->node.status = BNODE_LOADING;
        req = HttpTaskPull();
        r->req = req;
        bs_request_set_task_core(req, img->node.name, BsProxyUseFlag, BsProxyUrlstr, BsProxyUrlstr_S,
                                 BcCurrentPage[0] == BNAV_RELOAD, BcImageBuf[((s8 *)req)[0x46]], CONN_BUF_SIZE,
                                 r->referer, 0, 0, 0, 0, 0, 0, 0);
        break;
    case BNODE_FAILED:
        break;
    }
}

/* BrowserReq_UpdateAll: browser request, update all.
   Runs the request queue for a frame: steps each running request and takes what came of it, and starts the queued ones
   while an HTTP request is free. Once a running one has ended, the rest wait for the next frame.
   File 1 JP/US + File 2 only.
   Both games. */
void BrowserReq_UpdateAll(void) {
    BrowserReqNode *r = (BrowserReqNode *)gBrowserWork->reqList;

    for (;;) {
        r = (BrowserReqNode *)r->node.next;
        if (r == NULL || r->node.status == BNODE_FREE) {
            break;
        }
        switch (r->node.status) {
        case BNODE_LOADING:
            RUNNING(r)->run(RUNNING(r));
            BrowserReq_TakeHttpResult(r);
            if (r->node.status != BNODE_LOADING) {
                return;
            }
            break;
        case BNODE_QUEUED:
            if (HttpTaskPullCheck() != 0) {
                switch (r->type) {
                case BREQ_PAGE:
                    start_page_request(r);
                    break;
                case BREQ_IMAGE:
                    bs_request_set_task_image(r);
                    break;
                }
            }
            break;
        }
    }
}

/* BsRequestCheck: lobby web browser, request check.
   Takes the result of the request for *url once it has ended: a finished page goes into the history and its text is
   the result; a finished picture gets its texture (when that fails the request fails and nothing is returned yet); a
   failed page gets the error message for the step that failed, or the address it was sent on to. The request is then
   freed. NULL while the request is still running.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 BsRequestCheck (mh1-xbox lb_tu_browser.c)
BrowserResult *BsRequestCheck(char **url) {
    BrowserReqNode *r;
    BrowserPageNode *page;
    BrowserImgNode *img;

    r = (BrowserReqNode *)gBrowserWork->reqList;
    for (;;) {
        r = (BrowserReqNode *)r->node.next;
        if (r == NULL || r->node.status == BNODE_FREE) {
            break;
        }
        if (strncmp(r->node.name, *url, 0x100) != 0) {
            continue;
        }
        switch (r->node.status) {
        case BNODE_DONE:
            switch (r->type) {
            case BREQ_PAGE:
                page = (BrowserPageNode *)r->cacheNode;
                if (page->node.status == BNODE_LOADING) {
                    page->size = r->len;
                    page->node.tag = r->node.tag;
                    HttpTaskPush(r->req);
                    r->req = NULL;
                }
                bs_route_commit((BrowserNode *)gBrowserWork->histList, r, page->node.name);
                page->node.status = BNODE_DONE;
                BcCurrentPageResult.data = page->buf;
                BcCurrentPageResult.result = r->result;
                BcCurrentPageResult.errStep = r->errStep;
                BcCurrentPageResult.w = 0;
                BcCurrentPageResult.h = 0;
                break;
            case BREQ_IMAGE:
                img = (BrowserImgNode *)r->cacheNode;
                if (img->node.status == BNODE_LOADING) {
                    img->data = r->buf;
                    img->size = r->len;
                    img->node.tag = r->node.tag;
                    r->result = ImgCache_MakeTexture(img);
                    if (r->result != 0) {
                        r->node.status = BNODE_FAILED;
                        r->errStep = 0;
                        return NULL;
                    }
                    HttpTaskPush(r->req);
                    r->req = NULL;
                    img->node.status = BNODE_CACHED;
                    return NULL;
                }
                img->node.tag = r->node.tag;
                img->node.status = BNODE_DONE;
                BcCurrentPageResult.data = &img->handles;
                BcCurrentPageResult.result = r->result;
                BcCurrentPageResult.errStep = r->errStep;
                BcCurrentPageResult.w = img->w;
                BcCurrentPageResult.h = img->h;
                break;
            }
            reset_browser_request_slot(r);
            return &BcCurrentPageResult;
        case BNODE_FAILED:
            switch (r->type) {
            case BREQ_PAGE:
                page = (BrowserPageNode *)r->cacheNode;
                switch (r->result) {
                case 4:
                    bs_route_commit((BrowserNode *)gBrowserWork->histList, r, page->node.name);
                    switch (r->errStep) {
                    case 0:
                    case 1:
                        strncpy(gBrowserWork->errorText, BsStrtblGet(2, 1), 0x200);
                        break;
                    case 2:
                        strncpy(gBrowserWork->errorText, BsStrtblGet(2, 2), 0x200);
                        break;
                    case 3:
                        strncpy(gBrowserWork->errorText, BsStrtblGet(2, 3), 0x200);
                        break;
                    case 4:
                        strncpy(gBrowserWork->errorText, BsStrtblGet(2, 4), 0x200);
                        CpInetHttpResolvCacheInitialize();
                        break;
                    case 5:
                        strncpy(gBrowserWork->errorText, BsStrtblGet(2, 5), 0x200);
                        break;
                    case 6:
                        strncpy(gBrowserWork->errorText, BsStrtblGet(2, 6), 0x200);
                        break;
                    case 7:
                        strncpy(gBrowserWork->errorText, BsStrtblGet(2, 7), 0x200);
                        break;
                    case 8:
                        strncpy(gBrowserWork->errorText, BsStrtblGet(2, 8), 0x200);
                        break;
                    }
                    BcCurrentPageResult.data = gBrowserWork->errorText;
                    break;
                case 9:
                    BsUrlCopy_SS((char *)gBrowserWork->urlLower, (char *)page->buf);
                    BcCurrentPageResult.data = gBrowserWork->urlLower;
                    break;
                case 8:
                    bs_route_commit((BrowserNode *)gBrowserWork->histList, r, NULL);
                    strncpy(gBrowserWork->errorText, BsStrtblGet(2, 0), 0x200);
                    BcCurrentPageResult.data = gBrowserWork->errorText;
                    break;
                case 2:
                    BcCurrentPageResult.data = NULL;
                    break;
                case 1:
                    BcCurrentPageResult.data = NULL;
                    break;
                case 5:
                    BcCurrentPageResult.data = NULL;
                    break;
                case 7:
                    BcCurrentPageResult.data = NULL;
                    break;
                case 10:
                    BcCurrentPageResult.data = NULL;
                    break;
                case 11:
                    BcCurrentPageResult.data = NULL;
                    break;
                case 0:
                case 3:
                case 6:
                default:
                    BcCurrentPageResult.data = NULL;
                    break;
                }
                BcCurrentPageResult.result = r->result;
                BcCurrentPageResult.errStep = r->errStep;
                if (page != NULL) {
                    PageCache_Free(page);
                }
                break;
            case BREQ_IMAGE:
                img = (BrowserImgNode *)r->cacheNode;
                BcCurrentPageResult.data = NULL;
                BcCurrentPageResult.result = r->result;
                BcCurrentPageResult.errStep = r->errStep;
                if (img != NULL) {
                    if (r->result != 7) {
                        ImgCache_Free((BrowserNode *)img);
                    } else if (img->handles != 0) {
                        img->node.status = BNODE_DONE;
                    } else {
                        ImgCache_Free((BrowserNode *)img);
                    }
                }
                break;
            }
            if (r->req != NULL) {
                HttpTaskPush(r->req);
                r->req = NULL;
            }
            reset_browser_request_slot(r);
            return &BcCurrentPageResult;
        }
    }
    return NULL;
}

/* BsRequestCancelAll: lobby web browser, request cancel all.
   Cancels every request: running ones are told to stop, queued and finished ones fail with result 7.
   File 1 JP/US + File 2 only.
   Both games. */
void BsRequestCancelAll(void) {
    BrowserReqNode *r = (BrowserReqNode *)gBrowserWork->reqList;

    for (;;) {
        r = (BrowserReqNode *)r->node.next;
        if (r == NULL || r->node.status == BNODE_FREE) {
            break;
        }
        switch (r->node.status) {
        case BNODE_FAILED:
            break;
        case BNODE_DONE:
        case BNODE_QUEUED:
            r->node.status = BNODE_FAILED;
            r->result = 7;
            r->errStep = 0;
            break;
        case BNODE_LOADING:
            RUNNING(r)->cancel = 1;
            break;
        }
    }
}
