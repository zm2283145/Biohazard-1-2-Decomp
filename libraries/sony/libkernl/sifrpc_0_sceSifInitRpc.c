// cc: ee-gcc2.9-991111 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > sony > libkernl > sifrpc_0_sceSifInitRpc.c */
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
#define UNCACHED(p) ((void *)((unsigned int)(p) | 0x20000000))
#define RPC_PACKETS 32
#define SIF_SYSREG_RPCINIT 0x80000002
#define SIF_SREG_RPCINIT 0

typedef struct {
    sceSifRpcPktHeader rpch;
    union {
        sceSifRpcBindReq bind;
        sceSifRpcCallReq call;
        sceSifRpcOtherDataReq rdata;
        char body[SIF_CMD_PACKET_SIZE - sizeof(sceSifRpcPktHeader)];
    } req;
} sceSifRpcPacket;

extern int _sceSifInitCheck[];

extern sceSifRpcPacket _packet_buffer[RPC_PACKETS];

extern sceSifRpcRendPkt _free_buffer[RPC_PACKETS];

extern sceSifRpcRendPkt _free_buffer2[RPC_PACKETS];

extern sceSifRpcState _data_table;

void _request_end(sceSifRpcRendPkt *rend, sceSifRpcState *state);

void _request_bind(sceSifRpcBindPkt *bind, sceSifRpcState *state);

void _request_call(sceSifRpcCallPkt *call);

void _request_rdata(sceSifRpcOtherDataPkt *request, sceSifRpcState *state);

// src: DW4 src/sony/libkernl/sifrpc.c sceSifInitRpc
void sceSifInitRpc(unsigned int mode)  {
    sceSifCmdHdr *packet;

    DIntr();
    if (_sceSifInitCheck[0]) {
        EIntr();
        return;
    }
    _sceSifInitCheck[0] = 1;
    EIntr();
    sceSifInitCmd();
    DIntr();
    _data_table.pkt_table = UNCACHED(_packet_buffer);
    _data_table.pkt_table_len = RPC_PACKETS;
    _data_table.unused1 = 0;
    _data_table.unused2 = 0;
    _data_table.rdata_table = UNCACHED(_free_buffer);
    _data_table.rdata_table_len = RPC_PACKETS;
    _data_table.client_table = UNCACHED(_free_buffer2);
    _data_table.client_table_len = RPC_PACKETS;
    _data_table.rdata_table_idx = 0;
    _data_table.pid = 1;
    sceSifAddCmdHandler(SIF_CMD_RPC_END, (sceSifCmdHandler)_request_end, &_data_table);
    sceSifAddCmdHandler(SIF_CMD_RPC_BIND, (sceSifCmdHandler)_request_bind, &_data_table);
    sceSifAddCmdHandler(SIF_CMD_RPC_CALL, (sceSifCmdHandler)_request_call, &_data_table);
    sceSifAddCmdHandler(SIF_CMD_RPC_RDATA, (sceSifCmdHandler)_request_rdata, &_data_table);
    EIntr();
    if (sceSifGetReg(SIF_SYSREG_RPCINIT)) {
        return;
    }
    packet = (sceSifCmdHdr *)&_packet_buffer[1];
    packet->opt = 1;
    sceSifSendCmd(SIF_CMD_INIT_CMD, packet, sizeof(sceSifCmdHdr), 0, 0, 0);
    while (!sceSifGetSreg(SIF_SREG_RPCINIT)) {
    }
    sceSifSetReg(SIF_SYSREG_RPCINIT, 1);
}

void _request_end(sceSifRpcRendPkt *rend, sceSifRpcState *state);

void _request_rdata(sceSifRpcOtherDataPkt *request, sceSifRpcState *state);

void _request_bind(sceSifRpcBindPkt *bind, sceSifRpcState *state);

void _request_call(sceSifRpcCallPkt *call);

int _sceSifInitCheck[2] = {
    0, 0,
};
