/* BOTH GAMES | online > lobby > web pages > browser steps > watching_the_connection.c */
/* NETWK.BIN: the browser watching for the network connection going away. */
#include "common.h"
#include "netwk_browser.h"
#include "web_pages.h"

extern s32 D_0023C05C;
extern u8 D_0023C0BC, D_0023C0C8;
extern char D_005F2F60[];
#ifdef VERSION_F2
extern u8 f2_D_0024B324, f2_D_0024B328;
#endif

void Browser_StartLeaving(void);
s32 CpInetGetStatus(void);
int strlen(const char *);
int strncmp(const char *, const char *, u32);
void To_ReqCancelWait(s32);
void To_NetErrorDialog(s32);
void BsRequestCancelAll(void);

/* Unless the login is being saved: starts leaving the browser when that was asked for; else, the first time the
   network fails (CpInetGetStatus gives 1 or 2) and the browser was not opened on the lobby server's own address
   (lbs://): in top mode 0 cancels the request or puts up the error dialog, as the load state asks; in top mode 1
   cancels all requests and goes to step 6 (from step 5), or else ends the browser with result -1. File 2 does all
   this only in the browser's mode 1. */
void Browser_CheckConnection(void) {
#ifdef VERSION_F2
    if (D_0023C094[1] != 4 && D_0023C090[1] == 1) {
#else
    if (D_0023C094[1] != 4) {
#endif
        if (D_0023C0BC != 0) {
            Browser_StartLeaving();
            return;
        }
        if (*(s32 *)((u8 *)D_0023C08C + 0x68F90) == 0) {
            switch (CpInetGetStatus()) {
            case 1:
            case 2:
                *(s32 *)((u8 *)D_0023C08C + 0x68F90) = 1;
#ifdef VERSION_F2
                f2_D_0024B324 = 0;
#endif
                if (strncmp((char *)D_0023C08C->unk4F7A0, D_005F2F60, strlen(D_005F2F60)) != 0) {
                    D_0023C08C->unk60DCA = 1;
                    D_0023C08C->unk68E84 = 2;
#ifdef VERSION_F2
                    *((u8 *)D_0023C08C + 0x60DCC) = 2;
#endif
                    switch (D_0023C0C8) {
                    case 0:
#ifdef VERSION_F2
                        if (f2_D_0024B328 != 0 && D_0023C090[0x2E] == 1) {
#else
                        if (D_0023C090[0x2E] == 1) {
#endif
                            To_ReqCancelWait(0xD);
                        } else if (D_0023C090[0x2E] == 8) {
                            To_ReqCancelWait(0xE);
                        } else {
                            To_NetErrorDialog(0);
                            D_0023C094[2] = 1;
                        }
                        break;
                    case 1:
                        if (D_0023C090[2] == 5) {
                            BsRequestCancelAll();
                            D_0023C090[1] = 1;
                            D_0023C090[2] = 6;
                        } else {
                            D_0023C05C = -1;
                            D_0023C090[1] = 3;
                        }
                        break;
                    }
                }
                break;
            case 0:
            case 3:
                break;
            }
        }
    }
}
