// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* US FILE 1 ONLY | online > page_requests_us_f1.c */
/* NETHTTP.BIN: the browser's handlers for a page that comes from the application server (regional/network/app_client.c).
   The Japanese disc asks the lobby server for it instead (http_test_13 to 16 of src/online/secure_web/cp_http.c). */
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
} AppStatus;

/* the client's login, from gAppLogin on */
extern char *gAppLogin;
extern signed char gAppLoginKind, gAppLoginMode;
extern char *gAppLoginPassword;
extern unsigned char gAppLoginFlags, gAppLoginD, gAppLoginE, gAppLoginF;
extern unsigned char *gAppPage;
extern char *gAppPath;
extern char gAppUserName[], gAppUserPassword[];
extern unsigned char gOptionsNetwork[];

int App_Init(void);
void DeviceGetOptionalStatus(short *a, short *b, short *flags, short *d);

/* Asks the application server for the page: the url from its eleventh letter on.
   US File 1 only. */
void http_request_app_page(CpHttp *http) {
    short a = 0;
    short b = 0;
    short flags = 0;
    short d = 0;

    if (http->abort) {
        CP_HTTP_END(http, 0x11, 0, 0x10);
        return;
    }
    switch (http->method) {
    default:
        CP_HTTP_END(http, 0x11, 0, 0x10);
        return;
    case 1:
        gAppLoginKind = 1;
        gAppLogin = gAppUserName;
        gAppLoginMode = 1;
        gAppLoginPassword = gAppUserPassword;
        gAppLoginFlags = 0;
        gAppLoginD = 0;
        gAppLoginE = 0;
        gAppLoginF = 0;
        App_Init();
        DeviceGetOptionalStatus(&a, &b, &flags, &d);
        if (gOptionsNetwork[0] != 0) {
            flags |= 4;
        }
        gAppLoginFlags = flags;
        memset(http->buf, 0, 4);
        gAppPage = http->buf;
        gAppPath = http->url + 10;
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
   US File 1 only. */
void http_receive_app_page(CpHttp *http) {
    AppStatus status;

    App_Update(&status.state);
    switch (status.state) {
    case 3:
        status.progress = 100;
        App_Exit();
        http->buf[3] = 0;
        http->len = strlen((char *)http->buf);
        if (http->convert) {
            if (!is_sjis(http, http->buf, http->len)) {
                euc_string_to_sjis_in_place(http->buf);
            }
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
