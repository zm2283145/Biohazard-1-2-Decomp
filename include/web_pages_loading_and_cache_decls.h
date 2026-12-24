/* BOTH GAMES | include > web_pages_loading_and_cache_decls.h */
#ifndef WEB_PAGES_LOADING_AND_CACHE_DECLS_H
#define WEB_PAGES_LOADING_AND_CACHE_DECLS_H

#include "common.h"
#include "netwk_browser.h"
#include "capcom/browser.h"
#include "capcom/nethttp.h"

s32 Browser_PostLogin(void);
void Browser_SetWorkArea(NetBrowserWork *work);
s32 BsMemAlloc(u32 size);
void BsMemFree(s32 id);
void BsRequestCancelAll(void);
void BsUrlBaseSet(char *url);
s32 BsUrlCompare_SS(const char *url, const char *other);
void BsUrlCopy_SS(char *dst, const char *src);
char * BsUrlParse(char *base, char *url);
void ImgCache_Clear(void);
NetMemCell * _inet_mem_get_this_cell(s32 id);
void bs_request_set_task_core(HttpReq *http, char *targetUrl, s8 proxyMode, char *httpProxy, char *httpsProxy,
    s8 bypassCache, u8 *replyBuf, s32 replySize, char *refererUrl, s32 userName, s32 password, s32 proxyUserName,
    s32 proxyPassword, s8 isPost, s32 postBody, s8 convertToSjis);
void Url_ClearBase(void);
void clear_form_query(void);
void euc_string_to_sjis_in_place(u8 *s);
s32 percent_encode_text(char *d, u8 *s);
s32 retry_page_load(void);
s32 return_to_start_address(void);
void sjis_string_to_euc_in_place(u8 *s);
extern u8 gPageLoadSerial[]; /* [0]: counts the page loads */
BrowserNode *bs_request_queue_add(BrowserNode *head, char *url);
extern char BsProxyUrlstr[];
extern char BsProxyUrlstr_S[];
BrowserPageNode *PageCache_Get(char *url, s32 loadKind, BrowserNodeFlags *tag);
HttpReq *HttpTaskPull(void);
BrowserNode *ImgCache_Get(char *url, s32 loadKind, BrowserNodeFlags *tag);

#endif
