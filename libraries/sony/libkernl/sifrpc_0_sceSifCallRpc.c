// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > sifrpc_0_sceSifCallRpc.c */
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
#define SIF_RPCM_NOWBDC 0x02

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

// src: DW4 src/sony/libkernl/sifrpc.c sceSifCallRpc
int sceSifCallRpc(sceSifClientData *client, unsigned int fno, unsigned int mode, void *send, int ssize,
                  void *receive, int rsize, sceSifEndFunc end_function, void *end_param)  {
    struct SemaParam param;
    sceSifRpcPacket *packet;

    packet = _sceRpcGetPacket(&_data_table);
    if (packet == 0) {
        return -1;
    }
    client->rpcd.paddr = packet;
    client->rpcd.pid = packet->rpch.rpc_id;
    client->func = end_function;
    client->para = end_param;
    client->gp = GetGp();
    packet->req.call.fno = fno;
    packet->req.call.ssize = ssize;
    packet->req.call.receive = (unsigned int)receive;
    packet->req.call.rsize = rsize;
    packet->rpch.pkt_addr = packet;
    packet->req.call.serve = client->serve;
    packet->req.call.client = client;
    if (!(mode & SIF_RPCM_NOWBDC)) {
        if (send == receive) {
            sceSifWriteBackDCache(send, ssize < rsize ? rsize : ssize);
        } else {
            if (ssize > 0) {
                sceSifWriteBackDCache(send, ssize);
            }
            if (rsize > 0) {
                sceSifWriteBackDCache(receive, rsize);
            }
        }
    }
    if (mode & SIF_RPCM_NOWAIT) {
        if (end_function == 0) {
            packet->req.call.rmode = 0;
        } else {
            packet->req.call.rmode = 1;
        }
        client->rpcd.tid = -1;
        if (sceSifSendCmd(SIF_CMD_RPC_CALL, packet, SIF_CMD_PACKET_SIZE, send, client->buff, ssize)) {
            return 0;
        }
        _sceRpcFreePacket(&packet->rpch);
        return -2;
    }
    param.initCount = 0;
    param.maxCount = 1;
    client->rpcd.tid = CreateSema(&param);
    if (client->rpcd.tid < 0) {
        _sceRpcFreePacket(&packet->rpch);
        return -3;
    }
    packet->req.call.rmode = 1;
    if (!sceSifSendCmd(SIF_CMD_RPC_CALL, packet, SIF_CMD_PACKET_SIZE, send, client->buff, ssize)) {
        DeleteSema(client->rpcd.tid);
        _sceRpcFreePacket(&packet->rpch);
        return -2;
    }
    WaitSema(client->rpcd.tid);
    DeleteSema(client->rpcd.tid);
    return 0;
}
