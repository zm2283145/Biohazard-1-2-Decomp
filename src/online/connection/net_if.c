// cc: mwcps2-3.0b52-030722 -O3,p -str readonly
/* BOTH GAMES | online > connection > net_if.c */
/* Thin CpInet calls over the AVE wrapper: TCP, PPP, Ethernet (NDG), the interface and DHCP.
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/net_if.c. */

#include "capcom/common_9.h"
#include "capcom/sif_2.h"
#include "capcom/ave.h"
#include "capcom/net_tcp.h"
#include "capcom/net_sockets.h"

extern u8 D_003094AB[];     /* Initialized_flags[NET_STARTED_CONNECTED] (net_interface_ave.c) */
extern s32 Inet_interface_status[], Inet_interface_problem_status[];

/* match: declared s32 here (ave.h says s16): the call is then a tail call with no sign extension, as in the original */
s32 Ave_PppSetOption(s16 a, s16 len, void *src);

s32 common_error(s32 result);

/*
 * CpInetTcpOpen: network layer, TCP open.
 * Opens a TCP connection to dest's address and port (Ave_TcpOpen).
 * Returns the socket handle, or a negative AVE error.
 * Both games.
 */
// src: MH2 0x00307950
// src: MH1-SYM 0x002355C0
s32 CpInetTcpOpen(NetAddr *dest) {
    return common_error(Ave_TcpOpen(dest->addr, dest->port, dest->openArg));
}

/*
 * CpInetPppSetOption: network layer, dial-up connection (PPP) set option.
 * Sets AVE PPP option 1 (4 bytes) from *src. The dial-up passes 10.
 * Returns AVE's result.
 * Both games.
 */
// src: MH2 0x00307F10
// src: MH1 0x00235C20
s16 CpInetPppSetOption(void *src) {
    return Ave_PppSetOption(1, sizeof(s32), src);
}

/*
 * CpInetPppGetUsbDeviceID: network layer, dial-up connection (PPP) get USB device ID.
 * Returns the USB device id of the modem from AVE (Ave_PppGetUsbDeviceId)
 * when that call returns 1, else -1. The dial-up keeps it in the device
 * table and stops when it is negative.
 * Both games.
 */
// src: MH2 0x003080F0
// src: MH1 0x00235E00
s32 CpInetPppGetUsbDeviceID(void) {
    s32 deviceId;

    if (Ave_PppGetUsbDeviceId(&deviceId) == 1) {
        return deviceId;
    }
    return -1;
}

/*
 * Sets the interface's address and netmask from the pair in addrMask
 * (Ave_Ifconfig), with the broadcast address worked out from them.
 * Returns 0, or -1 when AVE fails.
 * Both games.
 */
// src: MH2 0x003086F0
// src: MH1 0x00236400
s32 CpInetNdgSetConfig(s32 *addrMask) {
    s32 netmask = addrMask[1];
    s32 addr = addrMask[0];

    /* @bug: the broadcast address comes out as all ones (255.255.255.255) for every address and netmask; the subnet's
       own broadcast address would be addr | ~netmask. Monster Hunter has the same line. */
    return -(Ave_Ifconfig(addr, netmask, addr | ~(addr & netmask)) < 0);
}

/*
 * CpInetNdgGetStatus: network layer, Ethernet (NDG) get status.
 * Reads AVE interface option 8 (4 bytes) into buf. Returns 0 when
 * exactly 4 bytes came back, else -1.
 * Both games.
 */
// src: MH2 0x00308810
// src: MH1 0x00236520
#ifdef VERSION_F1_US
#pragma push
#pragma optimization_level 4
#pragma optimize_for_size off
/* In the US and PAL builds the wrapper's result is the value itself: *buf gets it, and a negative one is an error. */
s32 CpInetNdgGetStatus(void *buf) {
    s16 result = Ave_DgGetOption();

    if (result < 0) {
        return -1;
    }
    *(s32 *)buf = result;
    return 0;
}
#pragma pop
#else
s32 CpInetNdgGetStatus(void *buf) {
    return -(Ave_DgGetOption(8, sizeof(s32), buf) != 4);
}
#endif

/*
 * Reads the address and netmask DHCP got into the pair in addrMask;
 * the broadcast address AVE also gives is dropped. Returns AVE's result.
 * Both games.
 */
// src: MH2 0x00308A00
// src: MH1 0x00236710
s32 CpInetDhcpGetIfInfo(s32 *addrMask) {
    s32 thirdWord;

    return Ave_DhcpGetIfInfo(addrMask, addrMask + 1, &thirdWord);
}

/*
 * CpInetDhcpGetDns: network layer, automatic network address (DHCP) get DNS.
 * Reads the domain name DHCP gave into domain and the two DNS servers
 * into dnsServers. Returns AVE's result.
 * Both games.
 */
// src: MH2 0x00308A30
// src: MH1 0x00236740
s32 CpInetDhcpGetDns(char *domain, s32 *dnsServers) {
    return Ave_DhcpGetDns(domain, dnsServers, dnsServers + 1);
}

/*
 * Gives the address DHCP lent (the first of addrMask) back to the
 * server (Ave_DhcpReleaseNb); the game passes 5 as dhcpParam. Returns AVE's result.
 * Both games.
 */
// src: MH2 0x00308A90
// src: MH1 0x002367A0
s32 CpInetDhcpReleaseNb(s32 *addrMask, s32 dhcpParam) {
    return Ave_DhcpReleaseNb(*addrMask, dhcpParam);
}

/*
 * Tells the AVE module to use the device with this id (Ave_DgSelectDevice).
 * Returns AVE's result, 0 when it accepted.
 * Both games.
 */
// src: MH2 0x00308B70
// src: MH1-SYM 0x00236880
s32 CpInetDevSelect(s32 deviceId) {
    return Ave_DgSelectDevice(deviceId);
}

/* CpInetPppIfUp: network layer, dial-up connection (PPP) if up.
   Marks the PPP interface as up, with no problem. Returns 0.
   match: the started flag (Initialized_flags[3]) has a symbol of its own here; written as a member of the array
   the compiler saves an instruction.
   Both games. */
// src: MH1 0x00236110 (CpInetPppIfUp: same body and the same place, just before CpInetPppIfDown)
s32 CpInetPppIfUp(void) {
    Inet_interface_problem_status[0] = 0;
    Inet_interface_status[0] = NET_IF_CONNECTED;
    D_003094AB[0] = 1;
    return 0;
}
