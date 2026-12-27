/* BOTH GAMES | online > connection > net_devices.c */
/* The network devices in use: listing them and starting and stopping the Ethernet device.
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/net_devices.c. */

#include "capcom/common_9.h"
#include "capcom/sif_2.h"
#include "capcom/yn.h"                /* NetDevice */
#include "capcom/net_tcp.h"
#include "capcom/net_devices.h"
#include "capcom/net_settings.h"
#include "capcom/libkernl_2.h"

void *memset(void *p, s32 c, u32 n);

extern s32 TotalDeviceNum;

extern s32 UsbDeviceNum;

extern NetDevice *CurDevice;
/* The device table, 35 entries. yn.h declares it under the name gNetDevs; the lobby files give it other types. */
extern NetDevice DeviceWork[35];

extern s16 gUsbKbReady;

s32 module_unload_00232D00(s32 id);
void module_loadhigh(char *path, s32 argc, char *argv, s32 startResult, s32 tries);
extern SifClientData Search_sif;
extern s32 Device_driver_rollbacked;
extern char *INET_USBSRCH_LOCATION;
extern char lit_295_0036CD70[23];   /* "Capcom_AVE_TCP_Wrapper" */
extern char lit_296_0036CD90[19];   /* "INET_LANEGG_driver" */
extern char lit_297_0036CDB0[17];   /* "INET_SMAP_driver" */
s32 DeviceUpdateStatus(void);
void bind_rpc_blocking();

char lit_295_0036CD70[23] = "Capcom_AVE_TCP_Wrapper";

char lit_296_0036CD90[19] = "INET_LANEGG_driver";

char lit_297_0036CDB0[17] = "INET_SMAP_driver";

/*
 * The device in use, for the lobby: its vendor and product ids, whether the USB keyboard
 * is ready, and for modem-type devices (types 2 and 3) the link speed / 100 (otherwise 0).
 * Both games.
 */
// src: MH2 0x00309B90
// src: MH1 0x00232C50
void DeviceGetOptionalStatus(s16 *outVendor, s16 *outProduct, s16 *outKbReady, s16 *outSpeed) {
    NetConnInfo info;

    *outVendor = CurDevice->vendorId;
    *outProduct = CurDevice->productId;
    *outKbReady = gUsbKbReady & 1;
    *outSpeed = 0;
    switch (CurDevice->type) {
    case NET_DEV_MODEM:
    case NET_DEV_PPP_OTHER:
        CpInetPppGetStatus(&info);
        *outSpeed = info.speed / 100;
        break;
    }
}

/*
 * When no device is in use, clears the device list and sets both counts to -1, so the next
 * DeviceUpdateStatus reads it again. Only the first 32 bytes of the device list are filled with 255.
 * Both games.
 */
// src: MH2 0x00309FD0
// src: MH1 0x00233280
void DeviceSelectInitialize(void) {
    if (CurDevice == 0) {
        memset(&DeviceWork, 255, 32U);
        UsbDeviceNum = -1;
        TotalDeviceNum = -1;
    }
}

/*
 * Releases the Ethernet device in use and remembers that it did. For every Ethernet driver except the
 * AN986 it unloads the AVE TCP wrapper module, stops the TCP layer, unloads the driver module (only
 * LANEGG and SMAP have one), reloads the USB device searcher, binds its RPC server again, forgets the device and
 * re-reads the device list. Returns 0, or -1 for modem-type devices and the AN986 driver kind.
 * Both games.
 */
// src: MH2 0x0030A140
// src: MH1 0x002332C0
s32 DeviceRollbackDriver(void) {
    s32 modId;

    Device_driver_rollbacked = 1;
    switch (CurDevice->type) {
    case NET_DEV_MODEM:
        return -1;
    case NET_DEV_ETHERNET:
        switch (CurDevice->driver) {
        case NET_DRV_AN986:
            return -1;
        }
        if (0 <= (modId = sceSifSearchModuleByName(lit_295_0036CD70))) {
            module_unload_00232D00(modId);
        }
        modId = -1;
        CpInetTerminate();
        switch (CurDevice->driver) {
        case NET_DRV_LANEGG:
            modId = sceSifSearchModuleByName(lit_296_0036CD90);
            break;
        case NET_DRV_SMAP:
            modId = sceSifSearchModuleByName(lit_297_0036CDB0);
            break;
        }
        if (0 <= modId) {
            module_unload_00232D00(modId);
        }
        module_loadhigh(INET_USBSRCH_LOCATION, 0, 0, 0, 0);
        bind_rpc_blocking(&Search_sif, 0x1270010);
        CurDevice = 0;
        DeviceSelectInitialize();
        DeviceUpdateStatus();
        break;
    case NET_DEV_PPP_OTHER:
        return -1;
    }
    return 0;
}
