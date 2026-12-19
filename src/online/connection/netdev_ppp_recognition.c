/* BOTH GAMES | online > connection > netdev_ppp_recognition.c */
/* Network devices: moves the PPP recognition setting to the next one to try.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/netdev04.c. */
#include "capcom/types_4.h"

extern u8 PppRecognize;

extern s16 Ppp_connection_param[8];

/* Moves the PPP connection parameter on (1, 3, 2, 0, then 1 again) after a failed attempt; returns -1 once it is back
   at PppRecognize, so every value has been tried.
   Both games. */
// src: MH1 0x00238070
int _reset_recognize(void) {
    switch (Ppp_connection_param[0]) {
    case 1:
        Ppp_connection_param[0] = 3;
        break;
    case 3:
        Ppp_connection_param[0] = 2;
        break;
    case 2:
        Ppp_connection_param[0] = 0;
        break;
    case 0:
        Ppp_connection_param[0] = 1;
        break;
    }
    return -(PppRecognize == Ppp_connection_param[0]);
}
