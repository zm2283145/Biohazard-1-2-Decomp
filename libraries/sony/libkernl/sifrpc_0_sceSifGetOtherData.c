// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > sifrpc_0_sceSifGetOtherData.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/sifrpc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define _data_table D_0023EEC0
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

extern sceSifRpcState _data_table;

void *_sceRpcGetPacket(sceSifRpcState *state);

void _sceRpcFreePacket(sceSifRpcPktHeader *packet);

// src: DW4 src/sony/libkernl/sifrpc.c sceSifGetOtherData
int sceSifGetOtherData(sceSifReceiveData *rd, void *src, void *dest, int size, unsigned int mode)  {
    struct SemaParam param;
    sceSifRpcPacket *packet;

    packet = _sceRpcGetPacket(&_data_table);
    if (packet == 0) {
        return -1;
    }
    rd->rpcd.paddr = packet;
    rd->rpcd.pid = packet->rpch.rpc_id;
    packet->req.rdata.src = (unsigned int)src;
    packet->req.rdata.dest = (unsigned int)dest;
    packet->req.rdata.size = size;
    packet->rpch.pkt_addr = packet;
    packet->req.rdata.recv = rd;
    if (!(mode & SIF_RPCM_NOWAIT)) {
        param.initCount = 0;
        param.maxCount = 1;
        rd->rpcd.tid = CreateSema(&param);
        if (rd->rpcd.tid < 0) {
            _sceRpcFreePacket(&packet->rpch);
            return -3;
        }
        if (!sceSifSendCmd(SIF_CMD_RPC_RDATA, packet, SIF_CMD_PACKET_SIZE, 0, 0, 0)) {
            _sceRpcFreePacket(&packet->rpch);
            DeleteSema(rd->rpcd.tid);
            return -2;
        }
        WaitSema(rd->rpcd.tid);
        DeleteSema(rd->rpcd.tid);
        return 0;
    }
    rd->rpcd.tid = -1;
    if (!sceSifSendCmd(SIF_CMD_RPC_RDATA, packet, SIF_CMD_PACKET_SIZE, 0, 0, 0)) {
        _sceRpcFreePacket(&packet->rpch);
        return -2;
    }
    return 0;
}
