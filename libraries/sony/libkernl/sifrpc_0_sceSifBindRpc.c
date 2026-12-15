// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > sifrpc_0_sceSifBindRpc.c */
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

// src: DW4 src/sony/libkernl/sifrpc.c sceSifBindRpc
int sceSifBindRpc(sceSifClientData *client, unsigned int sid, unsigned int mode)  {
    struct SemaParam param;
    sceSifRpcPacket *packet;

    client->command = 0;
    client->serve = 0;
    packet = _sceRpcGetPacket(&_data_table);
    if (packet == 0) {
        return -1;
    }
    client->rpcd.paddr = packet;
    client->rpcd.pid = packet->rpch.rpc_id;
    packet->req.bind.sid = sid;
    packet->rpch.pkt_addr = packet;
    packet->req.bind.client = client;
    if (!(mode & SIF_RPCM_NOWAIT)) {
        param.initCount = 0;
        param.maxCount = 1;
        client->rpcd.tid = CreateSema(&param);
        if (client->rpcd.tid < 0) {
            _sceRpcFreePacket(&packet->rpch);
            return -3;
        }
        if (!sceSifSendCmd(SIF_CMD_RPC_BIND, packet, SIF_CMD_PACKET_SIZE, 0, 0, 0)) {
            _sceRpcFreePacket(&packet->rpch);
            DeleteSema(client->rpcd.tid);
            return -2;
        }
        WaitSema(client->rpcd.tid);
        DeleteSema(client->rpcd.tid);
        return 0;
    }
    client->rpcd.tid = -1;
    if (!sceSifSendCmd(SIF_CMD_RPC_BIND, packet, SIF_CMD_PACKET_SIZE, 0, 0, 0)) {
        _sceRpcFreePacket(&packet->rpch);
        return -2;
    }
    return 0;
}
