/* BOTH GAMES | include > request_queue_decls.h */
#ifndef REQUEST_QUEUE_DECLS_H
#define REQUEST_QUEUE_DECLS_H

#include "common.h"
#include "capcom/browser.h"
#include "capcom/nethttp.h"

extern BrowserNode *BcRoute_cur; /* the page shown, in the history */
extern u8 BcCurrentPage[]; /* [0]: the last navigation, enum BrowserNav */
/* BcCurrentPage + 4: what BsRequestCheck returns (MH1's CURPAGE->data, err, result, w, h). */
extern BrowserResult BcCurrentPageResult;
void reset_browser_request_slot(BrowserReqNode *reqNode);
void bs_route_commit(BrowserNode *list, BrowserReqNode *reqNode, char *name);
void PageCache_Free(BrowserPageNode *page);
void ImgCache_Free(BrowserNode *node);
s32 ImgCache_MakeTexture(BrowserImgNode *img);
/* match: BsRequestCheck was built against this declaration; the function (lb_z121.c) takes the CpHttp record. */
int HttpTaskPush(HttpReq *req);

#endif
