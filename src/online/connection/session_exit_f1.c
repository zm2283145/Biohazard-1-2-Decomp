// cc: mwcps2-3.0.1-020123 -O3 -str readonly
/* FILE 1 ONLY | online > connection > session_exit_f1.c */
/* File 1: ending the online session before it starts: the empty CngExitSession.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/cng03.c. */
#include "capcom/types_4.h"
#include "capcom/net_state.h"
#include "cngnet.h"
void CnInetNetworkCleanup_online(void);

/* CngExitSession: in-game network library, exit session.
   Empty function; leaving a session needs nothing in File 1.
   File 1 only. */
// src: MH1 0x0022E430
void CngExitSession() {
    /* empty */
}

/* CngExitSession_online: in-game network library, exit session online.
   Shuts the online network library down.
   File 1 only. */
void CngExitSession_online(void) {
    CnInetNetworkCleanup_online();
}

extern NetDevice *CurDevice;
extern s32 UsbDeviceNum;
extern s32 TotalDeviceNum;
extern NetDevice DeviceWork[];
extern s32 SifRpcWork_buf[8];
extern s32 D_00318344[];
extern s32 D_00318348[];
extern s32 D_0031834C[];
int search_sif_call_rpc(int cmd);
void *memset(void *s, int c, unsigned int n);
s32 set_device_no(NetDevice *out, s32 vendor, s32 product, s32 unused, s32 status);

/* Re-reads the USB device list when the count changed; returns 1 if it did. */
s32 DeviceUpdateStatus(void);
/* draft: 12 words differ; count is kept in s0 and the product id pointer in s4, the original has them the other way
   round.
   File 1 only. */
#ifdef NON_MATCHING
s32 DeviceUpdateStatus(void) {
    s32 count;
    s32 *status;
    s32 i;
    s32 *productId;
    s32 *unused;
    s32 ret;

    if (CurDevice != 0) {
        return 0;
    }
    search_sif_call_rpc(0);
    count = SifRpcWork_buf[0];
    ret = 0;
    if (count != UsbDeviceNum) {
        productId = D_00318344;   /* the reply: vendor id, product id, an unused word, status */
        unused = D_00318348;
        status = D_0031834C;
        for (i = 0; i < 32; i++) {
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
        ret = 1;
    }
    return ret;
}
#endif

s32 CnInetNetworkStatusCheck(void);
void mcsls_run_game_move(void);
f32 CngNetTimeGet(void);
s32 mcsls_move(void);
void mcsls_init();
s32 InetConnectStart(void);
extern s32 D_0031E814[];
extern s8 D_0031F841[];
extern s8 InetGame[];
/* Runs the peer-to-peer session each frame: waits for the network, sets the player order, then keeps it up.
   File 1 only. */
// src: MH1 0x0022E450
void CngNetMcsP2PPoll(CNGP2P *p) {
    f32 t;
    s32 i;
    s32 r;

    t = CngNetTimeGet();
    t -= p->start;
    p->delta = t - p->elapsed;
    p->elapsed = t;
    r = CnInetNetworkStatusCheck();
    if (r == 2) {
        switch (p->state) {
        case 1:
            p->state = 2;
            break;
        case 2:
            r = InetConnectStart();
            if (r == 3) {
                p->num = InetGame[0];
                p->me = D_0031F841[0];
                for (i = 0; i < InetGame[0]; i++) {
                    p->order[i] = i;
                }
                p->isHost = D_0031F841[0] == 0 ? 1 : 0;
                p->start = CngNetTimeGet();
                p->elapsed = 0.0f;
                mcsls_init(D_0031E814[0], D_0031F841[0], InetGame[0]);
                mcsls_run_game_move();
                p->state = 3;
            } else if (r == 4) {
                p->state = 5;
            }
            break;
        case 3:
            if (mcsls_move() != 0) {
                p->state = 5;
            }
            break;
        case 4:
        case 5:
            break;
        }
    } else {
        switch (r) {
        case 4:
            p->state = 5;
            break;
        }
    }
}
