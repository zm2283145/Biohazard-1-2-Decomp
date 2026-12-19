/* BOTH GAMES | online > connection > net_sockets.c */
/* BSD-style htons and inet_aton for the network code.
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/net_sockets.c. */

#include "capcom/common_9.h"
#include "capcom/sif_2.h"
#include "capcom/net_tcp.h"
#include "capcom/ave.h"
#include "capcom/net_sockets.h"
#include "capcom/libkernl_2.h"

s32 ipaddr_from_string(s8 *str);

/* htons(): x's low 16 bits with the two bytes swapped.
   Both games. */
// src: MH2 0x00308DE0
// src: MH1-SYM 0x00236B00
s32 sceNetGlueHtons(s32 host16) {
    s32 val;

    val = host16 & 0xFFFF;
    return (((val << 8) & 0xFF00) | ((val >> 8) & 0xFF)) & 0xFFFF;
}

/*
 * inet_aton(): *out = ipaddr_from_string(str). Returns 1 when that is non-zero, else 0.
 * Both games.
 */
// src: MH2 0x00308E00
// src: MH1-SYM 0x00236B20
s32 sceNetGlueInetAton(char *str, s32 *out) {
    *out = ipaddr_from_string((s8 *)str);
    return *out != 0;
}
