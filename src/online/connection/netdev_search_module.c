/* BOTH GAMES | online > connection > netdev_search_module.c */
/* Network devices: calls the IOP search module over SIF RPC.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/netdev07.c. */
#include "capcom/types_4.h"
#include "capcom/net_state.h"

extern u8 Search_sif[0x28];
extern u8 SifRpcWork_buf[0x40];

int sceSifCallRpc();
void *memset(void *, int, u32);


/* the USB modems the game knows, ended by a zero entry */
NetDevice Modem_device_list[4] = {
    { 2, 2, 0x572, 0x1272, 0, "Conexant", "V.90 Modem with USB Interface" },
    { 2, 2, 0x572, 0x1232, 0, "Conexant", "V.90 Modem with USB Interface" },
    { 2, 4, 0x5DB, 6, 0, "SUNTAC", "OnlineStation" },
    { 0 },
};

/* the USB Ethernet adaptors, ended by a zero entry */
NetDevice Ether_device_list[3] = {
    { 1, 6, 0x4BB, 0x913, 0, "I-O Data", "USB-ET/TX-S" },
    { 1, 6, 0x4BB, 0x920, 0, "I-O Data", "USB-ET/P2" },
    { 0 },
};

/* search_sif_call_rpc: search processor link (SIF) call remote call (RPC).
   Sends a command to the device search RPC server and returns its result, or -1 on failure.
   Both games. */
// src: MH1 0x00233130
int search_sif_call_rpc(int cmd) {
    int r;

    r = sceSifCallRpc(Search_sif, cmd, 0, SifRpcWork_buf, 0x40, SifRpcWork_buf, 0x40, 0, 0);
    if (r < 0) {
        return -1;
    }
    return r;
}

/* Fills out from the table entry for this USB vendor and product (the modems, then the Ethernet adaptors), with
   the given status; marks it unknown when neither table has it.
   Both games. */
// src: MH1 0x00233180
s32 set_device_no(NetDevice *out, s32 vendor, s32 product, s32 unused, s32 status) {
    NetDevice *p;
    s32 i;

    for (i = 0;; i++) {
        p = &Modem_device_list[i];
        if (p->vendorId == 0) {
            break;
        }
        if (p->vendorId == vendor && p->productId == product) {
            out->type = p->type;
            out->driver = p->driver;
            out->vendorId = vendor;
            out->productId = product;
            out->status = status;
            out->vendor = p->vendor;
            out->product = p->product;
            return 0;
        }
    }
    for (i = 0;; i++) {
        p = &Ether_device_list[i];
        if (p->vendorId == 0) {
            break;
        }
        if (p->vendorId == vendor && p->productId == product) {
            out->type = p->type;
            out->driver = p->driver;
            out->vendorId = vendor;
            out->productId = product;
            out->status = status;
            out->vendor = p->vendor;
            out->product = p->product;
            return 0;
        }
    }
    memset(out, 0xFF, sizeof(NetDevice));
    return -1;
}
