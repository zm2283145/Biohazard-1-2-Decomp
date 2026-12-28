/* BOTH GAMES | online > connection > device_and_session_start.c */
/* Start-up of the network devices (loading the IOP modules and reading the device list, blocking), and the start of
   the peer-to-peer session of an online game (CngNetMcsP2PInit, CngSessionStart_online).
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/netdev12.c. */
#include "capcom/types_4.h"

#include "cngnet.h"
#include "capcom/net_state.h"

extern NetDevice DeviceWork[NET_DEV_COUNT];

extern s32 Device_driver_rollbacked;

extern s32 Device_get_usb_id_r_no;

extern s32 INET_AVETCP_LOCATION;

extern s32 INET_USBSRCH_LOCATION;

extern s32 Sce_device_list[];

extern u8 Search_sif[];

extern char lit_347_0036CE08[];

extern char lit_456_0036CE10[];

void InetSramInitialize();
f32 CngNetTimeGet(void);
void CnInetNetworkInitialize_online(void);
extern s8 InetGame[];
extern u8 ConnWork[];
extern s32 D_0031E814[];            /* +4: the session's socket */
void mcsls_init();
void mcsls_run_game_move(void);

void DeviceSelectInitialize();

s32 DeviceUpdateStatus(void);

void bind_rpc_blocking();

void module_load_00232F60();

s32 module_loadhigh();

int sceSifSearchModuleByName();

#ifdef VERSION_F2
u32 INET_OSTMDM_A_LOCATION[2] = {
    0x007D7280U, 0x007D72B0U,
};

u32 INET_AVEPPP_LOCATION[4] = {
    0x007D72E0U, 0x007D7310U, 0x007D7340U, 0x007D7370U,
};
#else
u32 INET_OSTMDM_A_LOCATION[4] = {
    0x00824900U, 0x00824930U, 0x00824960U, 0x00824990U,
};
#endif

/* Sets up the network devices at start-up: resets all network settings, loads the AVE TCP module, copies Sony's
   device list into the device table when its module is loaded, loads the USB device searcher, binds its RPC
   server and reads the device list. Waits for each step. Returns 0.
   Both games. */
// src: MH1 0x00233A00
int DeviceModuleInitialize_blocking(void) {
    InetSramInitialize();
    DeviceSelectInitialize();
    Device_driver_rollbacked = 0;
    Device_get_usb_id_r_no = 0;
    module_load_00232F60(INET_AVETCP_LOCATION, 1, lit_347_0036CE08, 0, 0);
    if (0 <= sceSifSearchModuleByName(lit_456_0036CE10)) {
        DeviceWork[NET_DEV_SCE_SLOT].type = Sce_device_list[0];
        DeviceWork[NET_DEV_SCE_SLOT].driver = Sce_device_list[1];
        DeviceWork[NET_DEV_SCE_SLOT].vendorId = Sce_device_list[2];
        DeviceWork[NET_DEV_SCE_SLOT].productId = Sce_device_list[3];
        DeviceWork[NET_DEV_SCE_SLOT].vendor = (char *)Sce_device_list[5];
        DeviceWork[NET_DEV_SCE_SLOT].product = (char *)Sce_device_list[6];
        DeviceWork[NET_DEV_SCE_SLOT].status = 0x21;   /* meaning unknown (unknowns.tsv) */
    }
    module_loadhigh(INET_USBSRCH_LOCATION, 0, 0, 0, 0);
    bind_rpc_blocking(Search_sif, 0x01270010);
    DeviceUpdateStatus();
    return 0;
}

extern u8 aRecvBuff[], aSendBuff[], aRecvUserBuff[];
#ifdef VERSION_F2
void f2_func_001CC130(void);
#endif

/* Sets up the three message buffers of a peer-to-peer session (8 KiB each) and resets its state.
   Both games. */
// src: MH1 0x0022E2D0
void CngNetMcsP2PInit(CNGP2P *p) {
#ifdef VERSION_F2
    f2_func_001CC130();
#endif
    CngNet_MSG_Init(&p->rxm, aRecvBuff, 8192);
    CngNet_MSG_Init(&p->txm, aSendBuff, 8192);
    CngNet_MSG_Init(&p->usrm, aRecvUserBuff, 8192);
    p->state = 0;
    p->me = -1;
    p->ip[0] = 0;
    p->x17C = 0;
}

/* CngSessionStart_online: in-game network library, session start online.
   Joins the session the server set up: the members in order, ourselves, and the mcs session on its socket.
   Both games. */
// src: MH1 0x0022E350
#pragma push
#pragma opt_common_subs off
/* CngSessionStart_online: in-game network library, session start online.
   Joins the session the server set up: the members in order, ourselves, and the mcs session on its socket.
   Both games. */
// src: MH1 0x0022E350
void CngSessionStart_online(CNGP2P *p) {
    int i;

    p->start = CngNetTimeGet();
    p->elapsed = CngNetTimeGet();
    p->delta = CngNetTimeGet();
    CnInetNetworkInitialize_online();
    p->num = InetGame[0];
    p->me = InetGame[1];
    for (i = 0; i < ((char *)InetGame)[0]; i++) {
        p->order[i] = i;
    }
    p->isHost = (InetGame[1] == 0) ? CNG_TRUE : CNG_FALSE;
    p->start = CngNetTimeGet();
    p->elapsed = 0;
    mcsls_init(D_0031E814[0], InetGame[1], InetGame[0]);
    mcsls_run_game_move();
    p->state = 3;
}
#pragma pop

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

char D_00234CE8[8] = "SCE";

char D_00234CF0[32] = "Ethernet (Network Adaptor)";

/* Records of 7: type, driver, vendor and product numbers, a spare, vendor and product names. The last one is empty. */
s32 Sce_device_list[14] = {
    1, 5, 1, 2, 0, (s32)D_00234CE8, (s32)D_00234CF0,
    0, 0, 0, 0, 0, 0, 0,
};

char lit_456_0036CE10[16] = "dev9";
