/* BOTH GAMES | online > secure web > lb_z07.c */
/* NETHTTP.BIN: shuts Capcom's HTTP client down: libhttps, then libhttp.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/lobby/f/lb_z07.c. */

void sceHTTPSTerminate(void);
void sceHTTPTerminate(void);

/* Both games. */
// src: MH1 0x005D9620
int HttpTaskCleanup(void) {
    sceHTTPSTerminate();
    sceHTTPTerminate();
    return 0;
}
