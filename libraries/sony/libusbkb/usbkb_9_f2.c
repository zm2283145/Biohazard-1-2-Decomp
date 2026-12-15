// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libusbkb > usbkb_9_f2.c */
/* main: Sony and C runtime library code (usbkb). */
#define SetResult_SetLEDMode func_001DD170
#define SetResult_SetLEDStatus func_001DD150

extern unsigned char SDATA[]; /* the request sent to the keyboard driver */
extern unsigned char RDATA[]; /* its answer */

/* Checks the answer to a request to set the LEDs: 0 when the driver repeats the LED status sent, else -1. */
// src: SYPHON src/lib/usbkb/usbkb_5.c SetResult_SetLEDStatus
int SetResult_SetLEDStatus(void) {
    return RDATA[1] == SDATA[1] ? 0 : -1;
}

/* Checks the answer to a request to set the LED mode: 0 when the driver repeats the mode sent, else -1. */
// src: SYPHON src/lib/usbkb/usbkb_5.c SetResult_SetLEDMode
int SetResult_SetLEDMode(void) {
    return RDATA[1] == SDATA[1] ? 0 : -1;
}
