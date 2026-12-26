# Loading and cache

**You are in:** [start](../../../../README.md) > [src](../../../..) > [online](../../..) > [lobby](../..) > [web pages](..) > **loading and cache**

**This folder:** Getting pages: addresses, the request queue, the history and the cache, the browser's memory.

Built into NETWK.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [address_schemes.c](address_schemes.c)

| Function | What it does |
|---|---|
| `_my_tolower` | Puts the letters A to Z of p in lower case |
| `Url_FindScheme` | The place in D_0023B5F8 of the scheme that url starts with, in any case; -1 for none of them |
| `bs_url_cmp_list` | The place in list, which a null pointer ends, of the string that url starts with; -1 for none of them |
| `BsUrlSchemeGet` | url's scheme: 1 to 6 in UrlSchemeList's order, 0 for a relative address |

### [addresses.c](addresses.c)

| Function | What it does |
|---|---|
| `BsUrlCompare_SS` | Compares two URLs, as strncmp over a URL's length |
| `BsUrlCopy_SS` | Copies a URL, cut to BROWSER_URL_LEN - 1 characters and always terminated |
| `Browser_SetUrl` | Points work's URL at url (its callers pass gBrowserWork) |
| `BsUrlBaseSet` | Sets the base address that relative links are read against |
| `Url_ClearBase` | Clears the base address |
| `bs_url_end` | Returns the end of a URL's path: its '?', its '#' or its end |
| `Url_FindLastSlash` | Returns the last '/' before end, or NULL when there is none from start on |
| `bs_url_slash` | Returns the first '/' from p up to end, or NULL. File 1 JP/US + File 2 only |
| `bs_url_slash_slash` | Returns the first "//" in url up to end, or NULL. File 1 JP/US + File 2 only |
| `bs_url_dot_slash` | Returns the first "/./" in url up to end, or NULL. File 1 JP/US + File 2 only |
| `bs_url_dot_dot_slash` | Returns the first "/../" in url up to end, or NULL. File 1 JP/US + File 2 only |
| `BsUrlParse` | Resolves url in place against base, or against the page's base URL when base is NULL or empty: made absolute, "//" collapsed, "/../" and "/./" removed (for ... |
| `bs_url_extension` | The last '.' of the path's last segment, or NULL. File 1 JP/US + File 2 only |
| `bs_url_path` | The path of the address p: after "file://", else from the first '/' after the "//"; NULL when there is none |
| `Url_ExtToContentType` | Returns url's file type by its extension, case ignored: URL_TYPE_HTML (".htm", ".html"), _PNG, _BMP, _MMBBIN, or URL_TYPE_NONE. File 1 JP/US + File 2 only |
| `Url_ResolveRelative` | Makes url absolute in place: a relative url gets base's directory (or base's host, for a url starting with '/') in front; a directory (isBase, no file name) ... |

### [asking_for_a_page.c](asking_for_a_page.c)

| Function | What it does |
|---|---|
| `Browser_PostLogin` | Posts the user ID (the one typed in the page's form when it differs from the account's) and the connection ID to the page's address |
| `SetNextURL` | Makes url the page asked for |
| `return_to_start_address` | After the first page failed, goes back to the start address: sends the ids again when it is the session's, else loads it again, and returns 2 |
| `retry_page_load` | Reads the page's data again and returns 1 when that worked |

### [browser_dialog_tables_f2.c](browser_dialog_tables_f2.c)

**File 2 only.**

### [browser_memory.c](browser_memory.c)

| Function | What it does |
|---|---|
| `Browser_SetWorkArea` | Takes work as the browser's work area: clears it and points the browser's other pointers into it |
| `BsStrtblGet` | String idx of table kind (2 to 8), or 0 |
| `Browser_InitHeap` | Sets up the browser's heap in the first 0x1A000 bytes of its work: one list from the first cell to the last |
| `BrowserHeap_FindFreeCell` | The first unused cell of the browser's heap list |
| `_inet_mem_get_this_cell` | The heap list cell of the block at address id; 0 when there is none |
| `BsMemAlloc` | Takes size bytes (rounded up to 16) from the first gap in the browser's heap; returns the address or 0 |
| `BsMemFree` | Unlinks the heap list cell with the given id |

### [conn_error_tables_f1.c](conn_error_tables_f1.c)

**File 1 only.**

### [conn_error_tables_f2.c](conn_error_tables_f2.c)

**File 2 only.**

### [history_and_cache.c](history_and_cache.c)

| Function | What it does |
|---|---|
| `bs_request_queue_add` | Takes the first free node of a name list without moving it, copies the URL name into it and marks it taken (BNODE_TAKEN) |
| `reset_browser_request_slot` | Takes a request off the queue and clears it |
| `bs_route_queue_add` | Takes the last node of a name list (a free one, or else the oldest), moves it to the front, copies the URL name into it and marks it taken |
| `bs_route_queue_forward` | Returns the node before node in the list (in the history: the next newer page), or node itself when it is the first |
| `bs_route_queue_back` | Returns the node after node when there is one and it is in use (in the history: the next older page), else node itself |
| `NameList_DropFirst` | Frees the first node of a name list: moves it to the end of the chain and clears its name, status and tag |
| `bs_route_queue_free_after` | Frees every node in front of cur (in the history: the pages newer than cur, the forward history) with NameList_DropFirst, and returns cur |
| `bs_page_status_flag_set` | Sets bit in a node's tag flags when on is non-zero, else clears it |
| `bs_page_status_flag_get` | Returns the tag's flags masked by flag (non-zero when one of those bits is set) |
| `bs_cache_queue_check` | Looks up a cache list (pages or images) for the node in use whose URL matches name (BsUrlCompare_SS) and moves it to the front, so that the front is the most ... |
| `bs_cache_queue_get_last` | Returns the last node in use of a cache list (the least recently used), or NULL when the list holds nothing |
| `NameCache_Release` | Frees a node of a cache list: moves it to the end of the chain and clears its name, status and tag, as NameList_Release does for the other lists |
| `bs_cache_queue_get` | Takes the first free node of a cache list, moves it to the front, copies the URL name into it and marks it taken (BNODE_TAKEN) |
| `bs_route_commit` | Moves the history for a request that has finished (or failed in a way that still counts): forward and back move the current page one step, a reload gives it ... |
| `BsRouteForward` | Queues the load of the next newer page of the history, or a reload of the current one when there is none |
| `BsRouteForwardCheck` | 1 when the history has a page newer than the current one |
| `BrowserHist_Back` | Queues the load of the next older page of the history, or a reload of the current one when there is none |
| `BrowserHist_CanBack` | 1 when the history has a page older than the current one |
| `bs_route_current_page_status` | The current history page's tag |
| `BrowserReq_Reload` | Queues a reload of the current history page with a new load serial and the page's flags |
| `PageCache_Free` | Frees a node of the page cache and clears its page |
| `ImgCache_Free` | Frees a node of the image cache and its texture |
| `ImgCache_Clear` | Frees every image of the cache |
| `BsRouteReloadCheck` | Returns 0 when the current page came from a form post (BTAG_POSTED), as a post is not sent again; else 1 |
| `clear_form_query` | Clears the form's query |
| `ImgCache_FreeUsed` | Frees the used nodes of an image cache list, the least recently used first |
| `bs_request_set_task_core` | Fills an HttpReq for a request: the URL, the proxy mode and the two proxy URLs, no-cache, the reply buffer and its size, the user names and passwords, POST ... |
| `BsRequestCancelHtml` | The history moves back to where it was before a page that failed to load |
| `BrowserForm_Add` | Adds name=value to the form's query, converted to EUC unless the page came in Shift-JIS. Returns the query's new length, or -1 when it does not fit |
| `BrowserReq_Image` | Queues the load of an image of the current page; it fails at once when the URL is of no known file type |
| `PageCache_Get` | Finds or makes the page cache node for url; NULL when a posted page is no longer cached on a history move or a reload |
| `ImgCache_MakeTexture` | Makes the texture of a loaded image, freeing older images while texture memory runs out |
| `BrowserReq_Post` | Queues a form post with a new load serial and BTAG_POSTED, so that the page is not fetched again from the history |
| `BrowserReq_TakeHttpResult` | Takes the outcome of a request's HTTP request once it has finished |
| `ImgCache_Get` | Finds or makes the image cache node for name: a loaded image, or NULL while another request is loading it or when a reload finds it from an older load |

### [request_queue.c](request_queue.c)

| Function | What it does |
|---|---|
| `bs_request_queue_free_node` | Clears a node of the queue that starts at head and moves it to the queue's end, where it is free again |
| `BsRouteCurrent` | The address of the page shown |
| `BrowserReq_Page` | Queues the load of the page at \*url |
| `start_page_request` | Starts a queued page request: resolves its URL against the current page, takes the page cache node and, unless it is cached already, an HTTP request to fill it |
| `bs_request_set_task_image` | Starts a queued image request, as start_page_request does a page's; without a cache node it stays queued |
| `BrowserReq_UpdateAll` | Runs the request queue for a frame: steps each running request and takes what came of it, and starts the queued ones while an HTTP request is free |
| `BsRequestCheck` | Takes the result of the request for \*url once it has ended: a finished page goes into the history and its text is the result; a finished picture gets its ... |
| `BsRequestCancelAll` | Cancels every request: running ones are told to stop, queued and finished ones fail with result 7 |

### [resizing_a_memory_block.c](resizing_a_memory_block.c)

| Function | What it does |
|---|---|
| `BsMemRealloc` | Gives block p a new size (rounded up to 16 bytes, and 16 more when it already is): a new block with the old one's contents |

### [setting_up_the_lists.c](setting_up_the_lists.c)

| Function | What it does |
|---|---|
| `BrowserCache_Init` | Empties the browser's page, image, history and request lists and links their free nodes |

### [text_encodings.c](text_encodings.c)

| Function | What it does |
|---|---|
| `percent_encode_text` | Writes every byte of s as %XX to d; returns the length written |
| `sjis_pair_to_euc_row_cell` | A double-byte character from Shift-JIS to EUC-JP. File 2 also turns a second byte of 0xA0 into 0xFE of the row before |
| `euc2sjis_sub` | Converts one double-byte character from EUC-JP to Shift-JIS. File 1 JP/US + File 2 only |
| `sjis_string_to_euc_in_place` | Converts s from Shift-JIS to EUC-JP in place; half-width katakana become '_'. File 1 JP/US + File 2 only |
| `euc_string_to_sjis_in_place` | Rewrites an EUC string as Shift-JIS in place; codes 0x8EA1 to 0x8EFE (half-width kana) lose the 0x8E. match: euc2sjis_sub is static here, so mwcc keeps len, i ... |

Made by `tools/signs.py`.
