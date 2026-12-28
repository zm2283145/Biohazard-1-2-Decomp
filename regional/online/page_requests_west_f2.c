// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* US AND PAL FILE 2 ONLY | online > page_requests_west_f2.c */
/* NETHTTP.BIN: the browser's handlers for a page that comes from the application server
   (regional/network/app_client_f2.c). The Japanese disc asks the lobby server for it instead (http_test_13 to 16 of
   src/online/secure_web/cp_http.c). */
#include "nethttp/cp_http.h"

int App_Update(int *status);
int App_Exit(void);
int is_sjis(CpHttp *http, unsigned char *text, int size);
void euc_string_to_sjis_in_place(unsigned char *text);

extern CpHttp *gPageHttp;           /* the transfer waiting for a page of the application server */

/* what App_Update reports */
typedef struct {
    int state;                      /* 3 done, 4 failed */
    int error;
    int progress;
    int unkC;
    int length;                     /* of the page */
} AppStatus;

int App_InitPage(char *path, unsigned char *page);
int read_room_file_by_number(int number, unsigned char *out);
void SessionSocket_LockIfRunning(void);
void SessionSocket_UnlockIfRunning(void);

/* Asks the application server for the page: the url from its eleventh letter on.
   US and PAL File 2 only. */
void http_request_app_page(CpHttp *http) {
    if (http->abort) {
        CP_HTTP_END(http, 0x11, 0, 0x10);
        return;
    }
    switch (http->method) {
    default:
        CP_HTTP_END(http, 0x11, 0, 0x10);
        return;
    case 1:
        App_InitPage(http->url + 10, http->buf);
        memset(http->buf, 0, 4);
        break;
    case 2:
        for (;;) {                  /* a form cannot be sent this way */
        }
        break;
    }
    http->state++;
    gPageHttp = http;
}

/* Waits for the page and finishes the transfer.
   US and PAL File 2 only. */
void http_receive_app_page(CpHttp *http) {
    AppStatus status;

    App_Update(&status.state);
    switch (status.state) {
    case 3:
        status.progress = 100;
        App_Exit();
        http->buf[http->buf_size - 1] = 0;
        http->len = status.length;
        if (http->convert) {
#ifndef VERSION_F2_PAL
            if (!is_sjis(http, http->buf, http->len)) {
                euc_string_to_sjis_in_place(http->buf);
            }
#endif
            http->len = strlen((char *)http->buf);
        }
        http->state++;
        break;
    case 4:
        status.progress = 0;
        App_Exit();
        CP_HTTP_END(http, 0x11, 0, 0x10);
        return;
    }
}

/* Reads the room file whose number the url gives, with the session's socket free meanwhile.
   US and PAL File 2 only. */
void http_read_room_file(CpHttp *http) {
    int n;

    n = atoi(http->url + 9);
    SessionSocket_UnlockIfRunning();
    n = read_room_file_by_number(n, http->buf);
    SessionSocket_LockIfRunning();
    http->len = n;
    http->state++;
}
