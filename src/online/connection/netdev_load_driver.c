/* BOTH GAMES | online > connection > netdev_load_driver.c */
/* Network devices: loads the driver module for the device in use.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/netdev13.c. */
#include "capcom/types_4.h"
#include "capcom/net_state.h"


extern NetDevice *CurDevice;
extern s32 INET_AN986_LOCATION;
extern s32 INET_AVE_WRAPE_LOCATION;
extern s32 INET_LANEGG_LOCATION;
extern s32 INET_SMAP_LOCATION;
extern char lit_317_0036CDD0[];     /* "Capcom_USB_Device_Searcher" */
extern char lit_318_0036CDF0[];     /* "thpri=9" */
extern char lit_319_0036CDF8[];     /* "thpri=10" */

s32 module_loadhigh();
s32 module_unload_00232D00(s32 id);
void rpc_initialize();
int sceSifSearchModuleByName();

char lit_318_0036CDF0[32] =
    "thpri=9\0"
    "thpri=10";

char lit_317_0036CDD0[32] = "Capcom_USB_Device_Searcher";

/* Unloads the USB device searcher; for an Ethernet device then loads its adapter's driver and AVE's wrapper
   module, and starts the network library. Returns 1.
   Both games. */
// src: MH1 0x00233420
int DeviceLoadDriver2(void) {
    int r;

    r = sceSifSearchModuleByName(lit_317_0036CDD0);
    if (0 <= r) {
        module_unload_00232D00(r);
    }
    switch (CurDevice->type) {
    case NET_DEV_MODEM:
        break;
    case NET_DEV_ETHERNET:
        switch (CurDevice->driver) {
        case NET_DRV_AN986:
            module_loadhigh(INET_AN986_LOCATION, 8, lit_318_0036CDF0, 0, 0);
            break;
        case NET_DRV_LANEGG:
            module_loadhigh(INET_LANEGG_LOCATION, 8, lit_318_0036CDF0, 0, 0);
            break;
        case NET_DRV_SMAP:
            module_loadhigh(INET_SMAP_LOCATION, 9, lit_319_0036CDF8, 0, 0);
            break;
        }
        module_loadhigh(INET_AVE_WRAPE_LOCATION, 0, 0, 0, 0);
        rpc_initialize();
        break;
    case NET_DEV_PPP_OTHER:
        break;
    }
    return 1;
}

#ifdef VERSION_F2
s32 INET_AN986_LOCATION = 0x7D7430;
#else
s32 INET_AN986_LOCATION = 0x824AB0;
#endif

#ifdef VERSION_F2
s32 INET_SMAP_LOCATION = 0x7D7520;
#else
s32 INET_SMAP_LOCATION = 0x824BA0;
#endif

#ifdef VERSION_F2
#undef INET_AVE_WRAPE_LOCATION
s32 INET_AVE_WRAPE_LOCATION = 8221600;
#endif

#ifdef VERSION_F2
#undef INET_LANEGG_LOCATION
s32 INET_LANEGG_LOCATION = 8221792;
#endif
