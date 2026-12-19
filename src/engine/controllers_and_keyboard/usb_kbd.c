/* BOTH GAMES | engine > controllers and keyboard > usb_kbd.c */
/* USB keyboard (for chat): is a keyboard in the port.
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/usb_kbd.c. */
/* The donor's names for symbols the game's lists name otherwise. */
#define UsbKb_IsConnected usbKbConnectChk

#include "capcom/common_9.h"
#include "capcom/model_2.h"
#include "capcom/kbd.h"
#include "capcom/usb_kbd.h"
#include "capcom/libc.h"

s32 sceUsbKbGetInfo(void *p);

s32 sceUsbKbSync(s32 a, s32 *st);

extern UsbKbInfo gUsbKbInfo;

/* UsbKb_IsConnected: USB keyboard, is connected.
   0 when keyboard port is connected (gUsbKbInfo, read again), else -1.
   Both games. */
// src: MH2 0x002F9D00
// src: MH1 0x0023D7F0
s32 UsbKb_IsConnected(s32 port) {
    s32 status;

    if (sceUsbKbGetInfo(&gUsbKbInfo) != 0) {
        return -1;
    }
    sceUsbKbSync(0, &status);
    if (status != 0) {
        return -1;
    }
    if (gUsbKbInfo.connected[port] == 0) {
        return -1;
    }
    return 0;
}
