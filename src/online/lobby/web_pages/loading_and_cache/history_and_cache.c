/* BOTH GAMES | online > lobby > web pages > loading and cache > history_and_cache.c */
/* NETWK.BIN: the browser's page history, request queue and caches of pages and images.
   Mostly from Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/browser_cache.c. Two functions still listed by
   address keep plain names through the #defines below. */

#include "netwk_ver.h"
#include "capcom/common_9.h"
#include "capcom/nethttp.h"
#include "capcom/browser.h"
#include "netwk_browser.h"
#include "collection_f2.h"
#include "gamedecl.h"
#include "netwk_ext_decls.h"
#include "web_pages_loading_and_cache_decls.h"
#include "online_lobby_web_pages_pictures_decls.h"
#include "open_source_newlib_decls.h"
#include "history_and_cache_decls.h"


void bs_request_queue_free_node(void *list, void *node);
void ImgCache_FreeUsed(BrowserNode *list);
#ifdef VERSION_F2
#endif

/* match: static in this file, as in the game, so that their callers keep values in temporary registers across
 * the calls. */
static BrowserNode *bs_route_queue_forward(BrowserNode *list, BrowserNode *node);
static BrowserNode *bs_route_queue_back(BrowserNode *list, BrowserNode *node);
static BrowserNodeFlags *bs_route_current_page_status(void);
static s32 bs_page_status_flag_get(BrowserNodeFlags *tag, s32 flag);
static void bs_page_status_flag_set(BrowserNodeFlags *tag, u8 bit, s32 on);

#define HIST_LIST ((BrowserNode *)gBrowserWork->histList)
#define REQ_LIST ((BrowserNode *)gBrowserWork->reqList)

/*
 * Takes the first free node of a name list without moving it, copies the
 * URL name into it and marks it taken (BNODE_TAKEN). Returns the node, or NULL
 * when every node is in use. The request queue's makers (BrowserReq_Page,
 * BrowserReq_Post, BrowserReq_Image, the history moves) use it.
 * File 1 JP/US + File 2 only.
 * Both games.
 */
// src: MH2 0x00722360
// src: MH1 0x005E5F90
BrowserNode *bs_request_queue_add(BrowserNode *list, char *name) {
    BrowserNode *node;

    for (;;) {
        node = list->next;
        if (node == NULL) {
            return NULL;
        }
        list = node;
        if (node->status == BNODE_FREE) {
            break;
        }
    }
    BsUrlCopy_SS(node->name, name);
    node->status = BNODE_TAKEN;
    return node;
}

/* Takes a request off the queue and clears it.
   File 1 JP/US + File 2 only.
   Both games. */
void reset_browser_request_slot(BrowserReqNode *reqNode) {
    bs_request_queue_free_node(gBrowserWork->reqList, reqNode);
    reqNode->loadKind = 0;
    reqNode->type = 0;
    reqNode->referer = NULL;
    reqNode->cacheNode = 0;
    reqNode->buf = NULL;
    reqNode->len = 0;
    reqNode->errStep = 0;
    reqNode->result = 0;
}

/*
 * Takes the last node of a name list (a free one, or else the oldest),
 * moves it to the front, copies the URL name into it and marks it taken.
 * Returns the node. bs_route_commit uses it to add a page to the
 * history.
 * File 1 JP/US + File 2 only.
 * Both games.
 */
// src: MH2 0x007224B0
// src: MH1 0x005E60D0
BrowserNode *bs_route_queue_add(BrowserNode *list, char *name) {
    BrowserNode *prev = NULL;
    BrowserNode *last = list;
    BrowserNode *nextNode;

    for (;;) {
        nextNode = last->next;
        if (nextNode == NULL) {
            break;
        }
        prev = last;
        last = nextNode;
    }
    last->next = list->next;
    list->next = last;
    prev->next = NULL;
    BsUrlCopy_SS(last->name, name);
    last->status = BNODE_TAKEN;
    return last;
}

/*
 * Returns the node before node in the list (in the history: the next
 * newer page), or node itself when it is the first. The node must be in
 * the list: the walk does not stop otherwise.
 * File 1 JP/US + File 2 only.
 * Both games.
 */
// src: MH2 0x00722520
// src: MH1 0x005E6140
static BrowserNode *bs_route_queue_forward(BrowserNode *list, BrowserNode *node) {
    if (list->next == node) {
        return node;
    }
    for (;;) {
        if (list->next == node) {
            return list;
        }
        list = list->next;
    }
}

/*
 * Returns the node after node when there is one and it is in use (in the
 * history: the next older page), else node itself.
 * File 1 JP/US + File 2 only.
 * Both games.
 */
// src: MH2 0x00722560
// src: MH1 0x005E6180
static BrowserNode *bs_route_queue_back(BrowserNode *list, BrowserNode *node) {
    BrowserNode *nextNode = node->next;

    if (nextNode == NULL) {
        return node;
    }
    return nextNode->status ? nextNode : node;
}

/*
 * Frees the first node of a name list: moves it to the end of the chain
 * and clears its name, status and tag. Returns cur, or the new first node
 * when cur was the one freed.
 * File 1 JP/US + File 2 only.
 * Both games.
 */
// src: MH2 0x00722590
BrowserNode *NameList_DropFirst(BrowserNode *list, BrowserNode *cur) {
    BrowserNode *last = list;
    BrowserNode *nextNode;
    BrowserNode *first;

    for (;;) {
        nextNode = last->next;
        if (nextNode == NULL) {
            /* match: what is left of an assert that the list has two names (its message compiled out of the release
               build); without the test the function is one instruction short */
            if (list == NULL || list->next == NULL) {
            }
            break;
        }
        last = nextNode;
    }
    first = list->next;
    list->next = first->next;
    last->next = first;
    first->next = NULL;
    memset(first->name, 0, sizeof(first->name));
    first->status = BNODE_FREE;
    memset(&first->tag, 0, 2);
    if (cur == first) {
        cur = list->next;
    }
    return cur;
}

/* History moves and the nodes' tags. */

/*
 * Frees every node in front of cur (in the history: the pages newer than
 * cur, the forward history) with NameList_DropFirst, and returns cur. The
 * goto loop is the form whose code matches the game's.
 * File 1 JP/US + File 2 only.
 * Both games.
 */
// src: MH2 0x00722640
// src: MH1 0x005E6260
BrowserNode *bs_route_queue_free_after(BrowserNode *list, BrowserNode *cur) {
loop:
    if (list->next != cur) {
        cur = NameList_DropFirst(list, cur);
        goto loop;
    }
    return cur;
}

void bs_route_commit(BrowserNode *list, BrowserReqNode *reqNode, char *name);

/* Sets bit in a node's tag flags when on is non-zero, else clears it.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x007227F0
// src: MH1 0x005E6380
static void bs_page_status_flag_set(BrowserNodeFlags *tag, u8 bit, s32 on) {
    if (on) {
        tag->flags |= bit;
    } else {
        tag->flags &= ~bit;
    }
}

/*
 * Returns the tag's flags masked by flag (non-zero when one of those bits
 * is set).
 * File 1 JP/US + File 2 only.
 * Both games.
 */
// src: MH2 0x00722830
// src: MH1 0x005E63C0
static s32 bs_page_status_flag_get(BrowserNodeFlags *tag, s32 flag) {
    return tag->flags & (flag & 0xFFFF) & 0xFF;
}


/*
 * Looks up a cache list (pages or images) for the node in use whose URL
 * matches name (BsUrlCompare_SS) and moves it to the front, so that the front
 * is the most recently used. Returns the node, or NULL when none matches.
 * File 1 JP/US + File 2 only.
 * Both games.
 */
// src: MH2 0x00722850
// src: MH1 0x005E63E0
BrowserNode *bs_cache_queue_check(BrowserNode *list, char *name) {
    BrowserNode *node;
    BrowserNode *prev;
    BrowserNode *found;
    BrowserNode *foundPrev;
    BrowserNode *nextNode;

    node = list;
    found = NULL;
    foundPrev = NULL;
    for (;;) {
        nextNode = node->next;
        if (nextNode == NULL) {
            break;
        }
        prev = node;
        node = nextNode;
        if (nextNode->status == BNODE_FREE) {
            continue;
        }
        if (BsUrlCompare_SS(nextNode->name, name) != 0) {
            continue;
        }
        found = nextNode;
        foundPrev = prev;
        break;
    }
    if (found != NULL) {
        if (found != list->next) {
            foundPrev->next = found->next;
            found->next = list->next;
            list->next = found;
        }
        return found;
    }
    return NULL;
}

/*
 * Returns the last node in use of a cache list (the least recently used),
 * or NULL when the list holds nothing. The page and image caches free it
 * to make room.
 * File 1 JP/US + File 2 only.
 * Both games.
 */
// src: MH2 0x00722920
// src: MH1 0x005E64B0
BrowserNode *bs_cache_queue_get_last(BrowserNode *list) {
    BrowserNode *oldest = NULL;

    if (list->next->status == BNODE_FREE) {
        return NULL;
    }
    for (;;) {
        list = list->next;
        if (list == NULL) {
            break;
        }
        if (list->status != BNODE_FREE) {
            oldest = list;
        }
    }
    return oldest;
}

/*
 * Frees a node of a cache list: moves it to the end of the chain and
 * clears its name, status and tag, as NameList_Release does for the other
 * lists. Does nothing when the node is not in the list.
 * File 1 JP/US + File 2 only.
 * Both games.
 */
// src: MH2 0x00722960
void NameCache_Release(BrowserNode *list, BrowserNode *node) {
    BrowserNode *prev = NULL;
    BrowserNode *nextNode;

    for (;;) {
        nextNode = list->next;
        if (nextNode == NULL) {
            break;
        }
        if (nextNode == node) {
            prev = list;
        }
        list = nextNode;
    }
    if (prev != NULL) {
        if (node->next != NULL) {
            prev->next = node->next;
            list->next = node;
            node->next = NULL;
        }
        memset(node->name, 0, sizeof(node->name));
        node->status = BNODE_FREE;
        memset(&node->tag, 0, 2);
    }
}

/*
 * Takes the first free node of a cache list, moves it to the front, copies
 * the URL name into it and marks it taken (BNODE_TAKEN). Returns the node, or
 * NULL when every node is in use.
 * File 1 JP/US + File 2 only.
 * Both games.
 */
// src: MH2 0x007229F0
// src: MH1 0x005E6580
BrowserNode *bs_cache_queue_get(BrowserNode *list, char *name) {
    BrowserNode *node = list;
    BrowserNode *candidate;
    BrowserNode *prev;

    for (;;) {
        candidate = node->next;
        if (candidate == NULL) {
            return NULL;
        }
        prev = node;
        node = candidate;
        if (candidate->status == BNODE_FREE) {
            break;
        }
    }
    if (prev != list) {
        prev->next = candidate->next;
        candidate->next = list->next;
        list->next = candidate;
    }
    BsUrlCopy_SS(candidate->name, name);
    candidate->status = BNODE_TAKEN;
    return candidate;
}

/*
 * Moves the history for a request that has finished (or failed in a way that still counts): forward and back move
 * the current page one step, a reload gives it the request's new tag, and any other load drops the forward history
 * and adds name as the new current page with the request's tag. list is the history list.
 * File 1 JP/US + File 2 only.
 * Both games.
 */
// src: MH2 bs_route_commit
void bs_route_commit(BrowserNode *list, BrowserReqNode *reqNode, char *name) {
    switch (reqNode->loadKind) {
    case BLOAD_FORWARD:
        BcRoute_cur = bs_route_queue_forward(list, BcRoute_cur);
        break;
    case BLOAD_BACK:
        BcRoute_cur = bs_route_queue_back(list, BcRoute_cur);
        break;
    case BLOAD_RELOAD:
        BcRoute_cur->tag = reqNode->node.tag;
        break;
    default:
        BcRoute_cur = bs_route_queue_free_after(list, BcRoute_cur);
        BcRoute_cur = bs_route_queue_add(list, name);
        BcRoute_cur->tag = reqNode->node.tag;
        break;
    }
}

/* BsRouteForward: lobby web browser, route forward.
 * Queues the load of the next newer page of the history, or a reload of the current one when there is none.
 * Returns the URL to load.
 * File 1 JP/US + File 2 only.
 * Both games. */
// src: MH2 BsRouteForward
char *BsRouteForward(void) {
    BrowserNode *dest;
    BrowserReqNode *reqNode;

    dest = bs_route_queue_forward(HIST_LIST, BcRoute_cur);
    reqNode = (BrowserReqNode *)bs_request_queue_add(REQ_LIST, dest->name);
    reqNode->node.status = BNODE_QUEUED;
    if (dest == BcRoute_cur) {
        reqNode->loadKind = BLOAD_RELOAD;
        reqNode->type = BREQ_PAGE;
        reqNode->referer = BcRoute_cur->name;
        reqNode->node.tag = dest->tag;
        BcCurrentPage[0] = BNAV_RELOAD;
    } else {
        reqNode->loadKind = BLOAD_FORWARD;
        reqNode->type = BREQ_PAGE;
        reqNode->referer = BcRoute_cur->name;
        reqNode->node.tag = dest->tag;
        BcCurrentPage[0] = BNAV_FORWARD;
    }
    return dest->name;
}

/* BsRouteForwardCheck: lobby web browser, route forward check.
   1 when the history has a page newer than the current one.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 BsRouteForwardCheck
s32 BsRouteForwardCheck(void) {
    BrowserNode *cur = BcRoute_cur;

    return cur != bs_route_queue_forward(HIST_LIST, cur);
}

/* Queues the load of the next older page of the history, or a reload of the current one when there is none.
 * Returns the URL to load.
 * File 1 JP/US + File 2 only.
 * Both games. */
// src: MH2 BrowserHist_Back
char *BrowserHist_Back(void) {
    BrowserNode *dest;
    BrowserReqNode *reqNode;

    dest = bs_route_queue_back(HIST_LIST, BcRoute_cur);
    reqNode = (BrowserReqNode *)bs_request_queue_add(REQ_LIST, dest->name);
    reqNode->node.status = BNODE_QUEUED;
    if (dest == BcRoute_cur) {
        reqNode->loadKind = BLOAD_RELOAD;
        reqNode->type = BREQ_PAGE;
        reqNode->referer = BcRoute_cur->name;
        reqNode->node.tag = dest->tag;
        BcCurrentPage[0] = BNAV_RELOAD;
    } else {
        reqNode->loadKind = BLOAD_BACK;
        reqNode->type = BREQ_PAGE;
        reqNode->referer = dest->name;
        reqNode->node.tag = dest->tag;
        BcCurrentPage[0] = BNAV_BACK;
    }
    return dest->name;
}

/* 1 when the history has a page older than the current one.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 BrowserHist_CanBack
s32 BrowserHist_CanBack(void) {
    BrowserNode *cur = BcRoute_cur;

    return cur != bs_route_queue_back(HIST_LIST, cur);
}

/* The current history page's tag.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x005E6C60
static BrowserNodeFlags *bs_route_current_page_status(void) {
    return &BcRoute_cur->tag;
}

/* BrowserReq_Reload: browser request, reload.
   Queues a reload of the current history page with a new load serial and the page's flags. Returns its URL.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 BrowserReq_Reload
char *BrowserReq_Reload(void) {
    BrowserReqNode *reqNode;

    reqNode = (BrowserReqNode *)bs_request_queue_add(REQ_LIST, BcRoute_cur->name);
    reqNode->node.status = BNODE_QUEUED;
    reqNode->loadKind = BLOAD_RELOAD;
    reqNode->type = BREQ_PAGE;
    reqNode->referer = BcRoute_cur->name;
    reqNode->node.tag.serial = ++gPageLoadSerial[0];
    reqNode->node.tag.flags = bs_route_current_page_status()->flags;
    BcCurrentPage[0] = BNAV_RELOAD;
    return BcRoute_cur->name;
}

/* Frees a node of the page cache and clears its page.
   File 1 JP/US + File 2 only.
   Both games. */
void PageCache_Free(BrowserPageNode *page) {
    NameCache_Release((BrowserNode *)gBrowserWork->pageList, &page->node);
    memset(page->buf, 0, 0x8000);
    page->size = 0;
}

/* Frees a node of the image cache and its texture.
   File 1 JP/US + File 2 only.
   Both games. */
void ImgCache_Free(BrowserNode *node) {
    BrowserImgNode *img = (BrowserImgNode *)node;

    NameCache_Release((BrowserNode *)gBrowserWork->imgList, node);
    if (img->handles != 0) {
        resource_release_low_high_handles(img->handles);
    }
    img->handles = 0;
    img->data = NULL;
    img->size = 0;
    img->w = 0;
    img->h = 0;
}

/* Frees every image of the cache.
   File 1 JP/US + File 2 only.
   Both games. */
void ImgCache_Clear(void) {
    ImgCache_FreeUsed((BrowserNode *)gBrowserWork->imgList);
}

/*
 * BsRouteReloadCheck: lobby web browser, route reload check.
 * Returns 0 when the current page came from a form post (BTAG_POSTED), as
 * a post is not sent again; else 1. It also tests tag flag 2 and drops the
 * answer, as the game's code does.
 * File 1 JP/US + File 2 only.
 * Both games.
 */
// src: MH2 0x00723830
// src: MH1 0x005E6D00
s32 BsRouteReloadCheck(void) {
    if (bs_page_status_flag_get(bs_route_current_page_status(), 1) != 0) {
        return 0;
    }
    bs_page_status_flag_get(bs_route_current_page_status(), 2);
    return 1;
}


s32 BrowserForm_Add(char *name, char *value);


BrowserPageNode *PageCache_Get(char *url, s32 loadKind, BrowserNodeFlags *reqTag);

BrowserNode *ImgCache_Get(char *name, s32 unused, BrowserNodeFlags *reqTag);

s32 ImgCache_MakeTexture(BrowserImgNode *img);


/* Clears the form's query.
   File 1 JP/US + File 2 only.
   Both games. */
void clear_form_query(void) {
    memset(gBrowserWork->formData, 0, sizeof(gBrowserWork->formData));
}

/* Frees the used nodes of an image cache list, the least recently used first.
   File 1 JP/US + File 2 only.
   Both games. */
void ImgCache_FreeUsed(BrowserNode *list) {
    BrowserNode *n = bs_cache_queue_get_last(list);

    while (n != NULL) {
        ImgCache_Free(n);
        n = bs_cache_queue_get_last(list);
    }
#ifdef VERSION_F2
    flCompact();
#endif
}

/*
 * Fills an HttpReq for a request: the URL, the proxy mode and the two
 * proxy URLs, no-cache, the reply buffer and its size, the user names and
 * passwords, POST with the post data or GET, and whether to convert the
 * reply to Shift-JIS. The referer is kept only when it is an http:// or
 * https:// URL. start_page_request (a page) and bs_request_set_task_image call it.
 * File 1 JP/US + File 2 only.
 * Both games.
 */
// src: MH2 0x00724310
// src: MH1 0x005E76A0
void bs_request_set_task_core(HttpReq *http, char *targetUrl, s8 proxyMode, char *httpProxy, char *httpsProxy,
                              s8 bypassCache, u8 *replyBuf, s32 replySize, char *refererUrl, s32 userName,
                              s32 password, s32 proxyUserName, s32 proxyPassword, s8 isPost, s32 postBody,
                              s8 convertToSjis) {
    http->secure = 1;
    http->url = targetUrl;
    http->proxyFlags = proxyMode;
    http->proxyUrl = httpProxy;
    http->sslProxyUrl = httpsProxy;
    http->noCache = bypassCache;
    http->buf = (char *) replyBuf;
    http->bufSize = replySize;
    if (refererUrl == NULL) {
        http->referer = NULL;
    } else {
        switch ((u8)BsUrlSchemeGet(refererUrl)) {
        case URL_HTTP:
        case URL_HTTPS:
            http->referer = refererUrl;
            break;
        case URL_FILE:
        case URL_MEMORY:
        case URL_LBS:
        default:
            http->referer = NULL;
            break;
        }
    }
    http->user = (char *) userName;
    http->pass = (char *) password;
    http->proxyUser = (char *) proxyUserName;
    http->proxyPass = (char *) proxyPassword;
    if (isPost != 0) {
        http->method = 2;
        http->postData = (char *) postBody;
    } else {
        http->method = 1;
        http->postData = NULL;
    }
    http->toSjis = convertToSjis;
    http->cancel = 0;
}


#ifdef VERSION_F2
/* File 2's lists name these two */
#endif

/* BsRequestCancelHtml: lobby web browser, request cancel HTML.
   The history moves back to where it was before a page that failed to load.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 BsRequestCancelHtml
void BsRequestCancelHtml(void) {
    switch (BcCurrentPage[0]) {
    case BNAV_NONE:
    case BNAV_RELOAD:
        break;
    case BNAV_PAGE:
    case BNAV_POST:
        BcRoute_cur = bs_route_queue_back(HIST_LIST, BcRoute_cur);
        BcRoute_cur = bs_route_queue_free_after(HIST_LIST, BcRoute_cur);
        break;
    case BNAV_FORWARD:
        BcRoute_cur = bs_route_queue_back(HIST_LIST, BcRoute_cur);
        break;
    case BNAV_BACK:
        BcRoute_cur = bs_route_queue_forward(HIST_LIST, BcRoute_cur);
        break;
    }
}

/* Adds name=value to the form's query, converted to EUC unless the page came in Shift-JIS. Returns the query's
 * new length, or -1 when it does not fit.
 * File 1 JP/US + File 2 only.
 * Both games. */
// src: MH2 BrowserForm_Add
s32 BrowserForm_Add(char *name, char *value) {
    char converted[256];
    s32 queryLen = strlen((char *)gBrowserWork->formData);
    s32 nameLen = strlen(name);
    s32 valueLen = strlen(value);

    if (queryLen + nameLen + valueLen + 2 > 0xFFF) {
        return -1;
    }
    if ((u32)valueLen > 255 || (u32)nameLen >= 256) {
        return -1;
    }
    if (queryLen != 0) {
        gBrowserWork->formData[queryLen] = '&';
        queryLen++;
    }
    if (bs_page_status_flag_get(bs_route_current_page_status(), BTAG_SJIS) == 0) {
        memset(converted, 0, sizeof(converted));
        strncpy(converted, name, sizeof(converted));
        sjis_string_to_euc_in_place((u8 *)converted);
        nameLen = strlen(converted);
        memcpy(gBrowserWork->formData + queryLen, converted, nameLen);
        queryLen += nameLen;
        gBrowserWork->formData[queryLen] = '=';
        queryLen++;
        memset(converted, 0, sizeof(converted));
        strncpy(converted, value, sizeof(converted));
        sjis_string_to_euc_in_place((u8 *)converted);
        queryLen += percent_encode_text((char *)&gBrowserWork->formData[queryLen], (u8 *)converted);
    } else {
        memcpy(gBrowserWork->formData + queryLen, name, nameLen);
        queryLen += nameLen;
        gBrowserWork->formData[queryLen] = '=';
        queryLen++;
        queryLen += percent_encode_text((char *)&gBrowserWork->formData[queryLen], (u8 *)value);
    }
    return queryLen;
}

/* BrowserReq_Image: browser request, image.
   Queues the load of an image of the current page; it fails at once when the URL is of no known file type.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 BrowserReq_Image
void BrowserReq_Image(char **url) {
    BrowserReqNode *reqNode;

    reqNode = (BrowserReqNode *)bs_request_queue_add(REQ_LIST, *url);
    reqNode->node.status = BNODE_QUEUED;
    reqNode->loadKind = BLOAD_PAGE;
    reqNode->type = BREQ_IMAGE;
    reqNode->referer = BsRouteCurrent();
    reqNode->node.tag = *bs_route_current_page_status();
    if ((u8)Url_ExtToContentType(*url) == 0) {
        reqNode->node.status = BNODE_FAILED;
        reqNode->result = 2;
        reqNode->errStep = 0;
        return;
    }
}

/* Finds or makes the page cache node for url; NULL when a posted page is no longer cached on a history move or
 * a reload.
 * File 1 JP/US + File 2 only.
 * Both games. */
// src: MH2 PageCache_Get
BrowserPageNode *PageCache_Get(char *url, s32 loadKind, BrowserNodeFlags *reqTag) {
    BrowserPageNode *page;

    switch ((u8)BsUrlSchemeGet(url)) {
    case 4:
        if (loadKind == BLOAD_PAGE) {
            loadKind = BLOAD_REFETCH;
        }
        break;
    }
    page = (BrowserPageNode *)bs_cache_queue_check((BrowserNode *)gBrowserWork->pageList, url);
    switch (loadKind) {
    case BLOAD_FORWARD:
    case BLOAD_BACK:
        if (page == NULL && bs_page_status_flag_get(reqTag, BTAG_POSTED)) {
            return NULL;
        }
        /* falls through: a page that is cached is used as it is */
    case BLOAD_PAGE:
        if (page != NULL) {
            page->node.status = BNODE_CACHED;
            return page;
        }
        goto make;
    case BLOAD_RELOAD:
        if (bs_page_status_flag_get(reqTag, BTAG_POSTED)) {
            return NULL;
        }
        /* falls through: a page that is not posted is fetched again like the cases below */
    case 0:
    case BLOAD_REFETCH:
    case BLOAD_POST:
    default:
    make:
        if (page == NULL) {
            page = (BrowserPageNode *)bs_cache_queue_get((BrowserNode *)gBrowserWork->pageList, url);
            if (page == NULL) {
                PageCache_Free((BrowserPageNode *)bs_cache_queue_get_last((BrowserNode *)gBrowserWork->pageList));
                page = (BrowserPageNode *)bs_cache_queue_get((BrowserNode *)gBrowserWork->pageList, url);
            }
        }
        page->node.status = BNODE_LOADING;
        return page;
    }
}

/* Makes the texture of a loaded image, freeing older images while texture memory runs out.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 ImgCache_MakeTexture
s32 ImgCache_MakeTexture(BrowserImgNode *img) {
    s32 texResult;
    BrowserNode *oldest;

retry:
    texResult = -3;
    switch ((u8)Url_ExtToContentType(img->node.name)) {
    case 2:
        texResult = load_png_texture((u8 *)img->data, img->size, BY_GAME(3, 4), &img->w, &img->h);
        break;
    case 3:
        texResult = load_bmp_texture((u8 *)img->data, BY_GAME(3, 4), (u16 *)&img->w, (u16 *)&img->h);
        break;
    }
    switch (texResult) {
    case -1:
        oldest = bs_cache_queue_get_last((BrowserNode *)gBrowserWork->imgList);
        if (oldest == NULL) {
            img->node.status = BNODE_FAILED;
            img->handles = 0;
            return 6;
        }
        if (oldest->tag.serial == bs_route_current_page_status()->serial) {
            img->node.status = BNODE_FAILED;
            img->handles = 0;
            return 6;
        }
        ImgCache_Free(oldest);
        goto retry;
    case -2:
    case -3:
        img->node.status = BNODE_FAILED;
        img->handles = 0;
        return 6;
    default:
        img->handles = texResult;
        return 0;
    }
}

/* The fields of Outbreak's HTTP request that the browser reads. */
typedef struct NetHttpReply {
    u8 unk0[0x10];
    char *buf;                  /* 0x10: the reply */
    u8 unk14[0x34 - 0x14];
    s8 toSjis;                  /* 0x34 */
    s8 cancel;                  /* 0x35 */
    u8 unk36[2];
    s32 len;                    /* 0x38 */
    s8 errStep;                 /* 0x3C */
    s8 err;                     /* 0x3D */
    s8 httpErr;                 /* 0x3E */
    s8 sjis;                    /* 0x3F */
    u8 unk40[0x68 - 0x40];
    s8 used;                    /* 0x68: 2 = finished */
} NetHttpReply;

/* BrowserReq_Post: browser request, post.
 * Queues a form post with a new load serial and BTAG_POSTED, so that the page is not fetched again from the
 * history.
 * File 1 JP/US + File 2 only.
 * Both games. */
// src: MH2 BrowserReq_Post
void BrowserReq_Post(char **url) {
    BrowserReqNode *reqNode;

    reqNode = (BrowserReqNode *)bs_request_queue_add(REQ_LIST, *url);
    reqNode->node.status = BNODE_QUEUED;
    reqNode->loadKind = BLOAD_POST;
    reqNode->type = BREQ_PAGE;
    reqNode->referer = BsRouteCurrent();
    reqNode->node.tag.serial = gPageLoadSerial[0] += 1;
    reqNode->node.tag.flags = 0;
    bs_page_status_flag_set(&reqNode->node.tag, BTAG_POSTED, 1);
    BcCurrentPage[0] = BNAV_POST;
}

/* BrowserReq_TakeHttpResult: browser request, take HTTP result.
   Takes the outcome of a request's HTTP request once it has finished.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 BrowserReq_TakeHttpResult
void BrowserReq_TakeHttpResult(BrowserReqNode *reqNode) {
    NetHttpReply *http = (NetHttpReply *)reqNode->req;

    if (http->used != 2) {
        return;
    }
    switch (http->err) {
    case 0:
        reqNode->node.status = BNODE_DONE;
        reqNode->buf = http->buf;
        reqNode->len = http->len;
        reqNode->result = 0;
        reqNode->errStep = http->errStep;
        if (http->toSjis != 0) {
            if (http->sjis != 0) {
                bs_page_status_flag_set(&reqNode->node.tag, BTAG_SJIS, 1);
            } else {
                bs_page_status_flag_set(&reqNode->node.tag, BTAG_SJIS, 0);
            }
        }
        if (http->httpErr != 0) {
            reqNode->errStep = 9;
        }
        break;
    case 4:
    case 5:
    case 6:
        reqNode->node.status = BNODE_FAILED;
        reqNode->result = 4;
        reqNode->errStep = http->errStep;
        break;
    case 1:
    case 2:
    case 3:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 16:
        reqNode->node.status = BNODE_FAILED;
        reqNode->result = 2;
        reqNode->errStep = http->errStep;
        break;
    case 15:
        reqNode->node.status = BNODE_FAILED;
        reqNode->result = 1;
        reqNode->errStep = http->errStep;
        break;
    case 17:
        reqNode->node.status = BNODE_FAILED;
        reqNode->result = 7;
        reqNode->errStep = http->errStep;
        break;
    case 18:
        reqNode->node.status = BNODE_FAILED;
        reqNode->buf = http->buf;
        reqNode->result = 9;
        reqNode->errStep = http->errStep;
        break;
    case 19:
        reqNode->node.status = BNODE_FAILED;
        reqNode->result = 10;
        reqNode->errStep = http->errStep;
        break;
    case 20:
        reqNode->node.status = BNODE_FAILED;
        reqNode->result = 11;
        reqNode->errStep = http->errStep;
        break;
    }
}

/* Finds or makes the image cache node for name: a loaded image, or NULL while another request is loading it or
 * when a reload finds it from an older load.
 * File 1 JP/US + File 2 only.
 * Both games. */
// src: MH2 ImgCache_Get
BrowserNode *ImgCache_Get(char *name, s32 unused, BrowserNodeFlags *reqTag) {
    BrowserNode *img;

    img = bs_cache_queue_check((BrowserNode *)gBrowserWork->imgList, name);
    if (img != NULL) {
        if (img->status == BNODE_DONE) {
            if (BcCurrentPage[0] == BNAV_RELOAD && img->tag.serial != reqTag->serial) {
                ImgCache_Free(img);
                return NULL;
            }
            img->status = BNODE_CACHED;
            return img;
        }
        return NULL;
    }
    if (img == NULL) {
        img = bs_cache_queue_get((BrowserNode *)gBrowserWork->imgList, name);
        if (img == NULL) {
            ImgCache_Free(bs_cache_queue_get_last((BrowserNode *)gBrowserWork->imgList));
            img = bs_cache_queue_get((BrowserNode *)gBrowserWork->imgList, name);
        }
    }
    img->status = BNODE_LOADING;
    return img;
}
