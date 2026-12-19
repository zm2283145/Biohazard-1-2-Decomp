/* BOTH GAMES | online > lobby > web pages > loading and cache > request_queue.c */
/* NETWK.BIN: the queue of requests for pages and pictures.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_tu_browser.c, src/lobby/f/lb_am.c.

   The names are those projects'; a #define gives the one the game's symbol lists use. */
#define BsProxyUseFlag D_0023C0B8
#define BcImageBuf D_0023C064

#include "capcom/nethttp.h"
#include "capcom/common_9.h"
#include "capcom/browser.h"
#include "netwk_browser.h"
#include "capcom/lobby_f.h"

extern BrowserNode *BcRoute_cur;    /* the page shown, in the history */
extern u8 BcCurrentPage[];          /* [0]: the last navigation, enum BrowserNav */
extern u8 gPageLoadSerial[];             /* [0]: counts the page loads */
BrowserNode *bs_request_queue_add(BrowserNode *head, char *url);
extern s8 BsProxyUseFlag;
extern char BsProxyUrlstr[];
extern char BsProxyUrlstr_S[];
void BsUrlCopy_SS(char *dst, char *src);
char *BsUrlParse(char *base, char *url);
BrowserPageNode *PageCache_Get(char *url, s32 loadKind, BrowserNodeFlags *tag);
HttpReq *HttpTaskPull(void);
void bs_request_set_task_core(HttpReq *req, char *url, s8 proxyFlags, char *proxyUrl, char *sslProxyUrl,
                              s8 noCache, u8 *buf, s32 bufSize, char *referer, s32 user, s32 pass, s32 proxyUser,
                              s32 proxyPass, s8 post, s32 postData, s8 toSjis);
extern u8 *BcImageBuf[1];           /* the buffer of each HTTP request, by its number (0x46 in it) */
BrowserNode *ImgCache_Get(char *url, s32 loadKind, BrowserNodeFlags *tag);

/* The running request of a queue entry: BrowserReqNode.req with Outbreak's layout. */
#define RUNNING(r) ((NetBsReqHandler *)(r)->req)
s32 HttpTaskPullCheck(void);
void BrowserReq_TakeHttpResult(BrowserReqNode *r);

/* Clears a node of the queue that starts at head and moves it to the queue's end, where it is free again.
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
   Both games. */
// src: MH1 0x005E6D60
char *BsRouteCurrent(void) {
    return BcRoute_cur->name;
}

/* BrowserReq_Page: browser request, page.
   Queues the load of the page at *url.
   Both games. */
void BrowserReq_Page(char **url) {
    BrowserReqNode *r = (BrowserReqNode *)bs_request_queue_add((BrowserNode *)D_0023C08C->reqList, *url);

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
                                 r->referer, 0, 0, 0, 0, r->loadKind == BLOAD_POST, (s32)D_0023C08C->formData, 1);
        break;
    case BNODE_FAILED:
        break;
    }
}

/* Starts a queued image request, as start_page_request does a page's; without a cache node it stays queued.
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
   Both games. */
void BrowserReq_UpdateAll(void) {
    BrowserReqNode *r = (BrowserReqNode *)D_0023C08C->reqList;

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

/* BsRequestCancelAll: lobby web browser, request cancel all.
   Cancels every request: running ones are told to stop, queued and finished ones fail with result 7.
   Both games. */
void BsRequestCancelAll(void) {
    BrowserReqNode *r = (BrowserReqNode *)D_0023C08C->reqList;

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
