/* BOTH GAMES | online > connection > netdev_rpc_init.c */
/* Network devices: initialises the CpInet RPC.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/netdev09.c. */
#include "capcom/types_4.h"
#include "capcom/net_state.h"

extern NetDevice *CurDevice;
extern s32 UsbDeviceNum;
extern s32 TotalDeviceNum;
extern NetDevice DeviceWork[35];
extern u32 SifRpcWork_buf[8];
int search_sif_call_rpc(int cmd);
void *memset(void *s, int c, unsigned int n);
s32 set_device_no(NetDevice *out, s32 vendor, s32 product, s32 unused, s32 status);

/* Re-reads the USB device list when the count changed: asks the IOP's device searcher for the count, then for each
   of the 32 USB places its answer (vendor id, product id, an unused word and the status), and counts the other
   devices (places 32-34) into TotalDeviceNum. Returns 1 if the count changed.
   Both games. */
s32 DeviceUpdateStatus(void) {
    s32 count;
    s32 i;
    u32 *status;
    u32 *unused;
    u32 *productId;

    if (CurDevice != 0) {
        return 0;
    }
    search_sif_call_rpc(0);
    count = SifRpcWork_buf[0];
    if (count != UsbDeviceNum) {
        i = 0;
        status = &SifRpcWork_buf[3];
        unused = &SifRpcWork_buf[2];
        productId = &SifRpcWork_buf[1];
        for (; i < 32; i++) {
            SifRpcWork_buf[0] = i;
            search_sif_call_rpc(1);
            if (SifRpcWork_buf[0] == -1) {
                memset(&DeviceWork[i], 0xFF, sizeof(NetDevice));
            } else {
                set_device_no(&DeviceWork[i], SifRpcWork_buf[0], *productId, *unused, *status);
            }
        }
        UsbDeviceNum = count;
        TotalDeviceNum = count;
        for (i = 32; i < 35; i++) {
            if (DeviceWork[i].type != -1) {
                TotalDeviceNum++;
            }
        }
        return 1;
    }
    return 0;
}

typedef struct {
    u8 unk0[0x24];
    void *serve;
} SifRpcClient;

int CpInetInitialize();
int sceSifBindRpc(SifRpcClient *client, int id, int mode);

/* Binds client to the IOP's RPC server id, retrying until the server is there.
   match: the original stores 0x10000 in a volatile on the stack, reads it back and stores 0: what is left of a wait
   between tries.
   Both games. */
// src: MH1 0x00233940
void bind_rpc_blocking(SifRpcClient *client, int id) {
    volatile int i;

    for (;;) {
        if (sceSifBindRpc(client, id, 0) >= 0 && client->serve != 0) {
            break;
        }
        i = 0x10000;
        i *= 0;
    }
}

/* rpc_initialize: remote call (RPC) initialize.
   Starts the network library.
   Both games. */
// src: MH1 0x002339E0
int rpc_initialize(void) {
    CpInetInitialize();
    return 0;
}
