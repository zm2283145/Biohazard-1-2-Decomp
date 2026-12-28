/* BOTH GAMES | online > connection > netdev_load_selected_driver.c */
/* Network devices: loads the driver for the selected device.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/netdev14.c. */
#include "capcom/types_4.h"
#include "capcom/net_state.h"


extern NetDevice *CurDevice;
extern s32 Device_driver_rollbacked;
extern s32 INET_ATERMCS_LOCATION;
extern s32 INET_AVEDHCP_LOCATION;
extern s32 INET_AVEPPP_LOCATION;
extern s32 INET_AVE_WRAPM_LOCATION;
extern s32 INET_CXTMDM_LOCATION;
extern s32 INET_MINIJPS2_LOCATION;
extern s32 INET_OSTMDM_A_LOCATION;
extern s8 LoadedDeviceType;
extern char lit_317_0036CDD0[];     /* "Capcom_USB_Device_Searcher" */
extern char lit_347_0036CE08[];     /* "" */

void module_load_00232F60();
s32 module_unload_00232D00(s32 id);
void rpc_initialize();
int sceSifSearchModuleByName();

#ifndef VERSION_F2
u32 INET_USBSRCH_LOCATION[4] = {
    0x008249C0U, 0x008249F0U, 0x00824A20U, 0x00824A50U,
};
#endif

#ifdef VERSION_F2
s32 INET_DEVGLUE_LOCATION = 0x7D7400;
#else
u32 INET_LANEGG_LOCATION = 0x00824AE0U;
#endif

#ifdef VERSION_F2
s32 INET_ATERMAS_LOCATION = 0x7D7490;

s32 INET_CXTMDM_LOCATION = 0x7D7250;

s32 INET_AVEDHCP_LOCATION = 0x7D73D0;
#else
s32 INET_ATERMAS_LOCATION = 0x824B10;
#endif

#ifndef VERSION_F2
unsigned int gAqHandle[2] = {
    0x008B49C0U, 0x008248D0U,
};
#endif

#ifdef VERSION_F2
u32 D_0024ABAC = 0x007D74F0U;
#endif

#ifndef VERSION_F2
#undef INET_DEVGLUE_LOCATION
u32 INET_DEVGLUE_LOCATION = 0x00824A80U;
#endif

/* Unloads the USB device searcher and loads the modules the selected device needs: for a modem or another PPP
   device its driver, AVE's PPP and wrapper; for Ethernet AVE's DHCP and PPP. Does nothing once the driver has been
   rolled back. Returns 1.
   Both games. */
// src: MH1 0x00233540
int DeviceLoadDriver(void) {
    int r;

    if (Device_driver_rollbacked != 0) {
        return 1;
    }
    r = sceSifSearchModuleByName(lit_317_0036CDD0);
    if (0 <= r) {
        module_unload_00232D00(r);
    }
    switch (CurDevice->type) {
    case NET_DEV_MODEM:
        switch (CurDevice->driver) {
        case NET_MODEM_CXTMDM:
            module_load_00232F60(INET_CXTMDM_LOCATION, 0, 0, 0, 0);
            break;
        case NET_MODEM_OSTMDM:
            module_load_00232F60(INET_OSTMDM_A_LOCATION, 0, 0, 0, 0);
            break;
        }
        module_load_00232F60(INET_AVEPPP_LOCATION, 1, lit_347_0036CE08, 0, 0);
        module_load_00232F60(INET_AVE_WRAPM_LOCATION, 0, 0, 0, 0);
        rpc_initialize();
        LoadedDeviceType = NET_DEV_MODEM;
        break;
    case NET_DEV_ETHERNET:
        module_load_00232F60(INET_DEVGLUE_LOCATION, 1, lit_347_0036CE08, 0, 0);
        module_load_00232F60(INET_AVEDHCP_LOCATION, 0, 0, 0, 0);
        module_load_00232F60(INET_AVEPPP_LOCATION, 1, lit_347_0036CE08, 0, 0);
        LoadedDeviceType = NET_DEV_ETHERNET;
        break;
    case NET_DEV_PPP_OTHER:
        switch (CurDevice->driver) {
        case NET_MODEM_OSTMDM:
            module_load_00232F60(INET_OSTMDM_A_LOCATION, 0, 0, 0, 0);
            break;
        default:
            module_load_00232F60(INET_DEVGLUE_LOCATION, 1, lit_347_0036CE08, 0, 0);
            switch (CurDevice->driver) {
            case NET_MODEM_ATERMAS:
                module_load_00232F60(INET_ATERMAS_LOCATION, 0, 0, 0, 0);
                break;
            case NET_MODEM_ATERMCS:
                module_load_00232F60(INET_ATERMCS_LOCATION, 0, 0, 0, 0);
                break;
            case NET_MODEM_MINIJPS2:
                module_load_00232F60(INET_MINIJPS2_LOCATION, 0, 0, 0, 0);
                break;
            }
            break;
        }
        module_load_00232F60(INET_AVEPPP_LOCATION, 1, lit_347_0036CE08, 0, 0);
        module_load_00232F60(INET_AVE_WRAPM_LOCATION, 0, 0, 0, 0);
        rpc_initialize();
        LoadedDeviceType = NET_DEV_MODEM;
        break;
    }
    return 1;
}

#ifdef VERSION_F2
s32 INET_ATERMCS_LOCATION = 0x7D74C0;
#else
s32 INET_ATERMCS_LOCATION = 0x824B40;
#endif

#ifndef VERSION_F2
s32 INET_MINIJPS2_LOCATION = 0x00824B70;
#endif
