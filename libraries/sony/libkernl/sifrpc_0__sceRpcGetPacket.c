// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > sifrpc_0__sceRpcGetPacket.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/sifrpc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "sdk/sif.h"
#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl/eekernel_gp.h"
#include "sdk/libkernl.h"

typedef struct {
    sceSifRpcPktHeader rpch;
    union {
        sceSifRpcBindReq bind;
        sceSifRpcCallReq call;
        sceSifRpcOtherDataReq rdata;
        char body[SIF_CMD_PACKET_SIZE - sizeof(sceSifRpcPktHeader)];
    } req;
} sceSifRpcPacket;

// src: DW4 src/sony/libkernl/sifrpc.c _sceRpcGetPacket
void *_sceRpcGetPacket(sceSifRpcState *state)  {
    sceSifRpcPacket *packet;
    int i;
    unsigned int pid;

    DIntr();
    packet = state->pkt_table;
    for (i = 0; i < state->pkt_table_len; i++, packet++) {
        if (!(packet->rpch.rec_id & SIF_RPC_PKT_USED)) {
            packet->rpch.rec_id = (i << 16) | SIF_RPC_PKT_CLIENT | SIF_RPC_PKT_USED;
            state->pid++;
            if (state->pid == 1) {
                state->pid++;
                pid = 1;
            } else {
                pid = state->pid;
            }
            packet->rpch.pkt_addr = packet;
            packet->rpch.rpc_id = pid;
            EIntr();
            return packet;
        }
    }
    EIntr();
    return 0;
}
