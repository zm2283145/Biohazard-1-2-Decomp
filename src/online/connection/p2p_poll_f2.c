// cc: mwcps2-3.0.1-020123 -O3 -str readonly
/* FILE 2 ONLY | online > connection > p2p_poll_f2.c */
/* File 2's copy of the peer-to-peer session's frame update. It is built with the compiler of File 1's copy
   (session_exit_f1.c), not File 2's usual one, so it has a file of its own. */
#include "capcom/types_4.h"
#include "capcom/net_state.h"
#include "cngnet.h"
f32 CngNetTimeGet(void);
int CnInetNetworkStatusCheck(void);
s32 InetConnectStart(void);
void mcsls_init(int sock, int me, int num);
void mcsls_run_game_move(void);
int mcsls_move(void);
void mcsls_critical_error(int code);
extern s8 InetGame[];
extern s8 D_0031F841[];
extern s32 D_0031E814[];

/* Runs the peer-to-peer session each frame: waits for the network, sets the player order, then keeps it up. Unlike
   File 1's copy, a network error (status 4) also records a critical session error.
   File 2 only. */
// src: File 1's CngNetMcsP2PPoll (MH1 0x0022E450)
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
            mcsls_critical_error(5);
            break;
        }
    }
}
