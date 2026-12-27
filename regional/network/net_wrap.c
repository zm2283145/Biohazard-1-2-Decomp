// cc: mwcps2-3.0b52-030722 -O3,p -str readonly
/* The US and PAL network library's calls to the AVE TCP wrapper on the IOP, beside those the Japanese games also make
   (ave_wrap.c). Each fills the send buffer, makes the call and reads its reply from the receive buffer. */

/* The Japanese Ave_SifCallRpc takes no buffers. */
#define Ave_SifCallRpc Ave_SifCallRpcJapan
#include "capcom/ave.h"
#undef Ave_SifCallRpc

/* The wrapper's call numbers. */
enum {
    WRAP_TCP_LISTEN = 0x08,
    WRAP_TCP_ACCEPT = 0x0A,
    WRAP_TCP_SEND = 0x10,
    WRAP_TCP_RECEIVE = 0x13,
    WRAP_TCP_CALLER = 0x16,
    WRAP_TCP_FLUSH = 0x17,
    WRAP_UDP_OPEN = 0x18,
    WRAP_UDP_SEND = 0x19,
    WRAP_UDP_CLOSE = 0x1A,
    WRAP_UDP_RECEIVE = 0x1B
};

#define WRAP_BUFFER_SIZE 0x1000
#define WRAP_TCP_HEAD 0x26
#define WRAP_TCP_SEND_MOST 0xC00

/* What the wrapper says about the player who called. */
typedef struct WrapCaller {
    s16 handle;
    s16 caller;
    u32 address;
    u16 port;
} WrapCaller;

typedef struct WrapUdpSend {
    s16 handle;
    s16 padding;
    u32 address;
    u16 port;
    s16 size;
    u8 data[1];
} WrapUdpSend;

/* One received packet. The next one follows its data and padding. A handle of -1 ends the list. */
typedef struct WrapUdpPacket {
    s16 handle;
    s16 size;
    u16 port;
    u16 padding;
    u32 address;
    u8 data[1];
} WrapUdpPacket;

#define PACKET_HEAD 12
#define PACKET_LENGTH(packet) ((packet)->size + PACKET_HEAD + (packet)->padding)

extern AveWrapBuf SifRpcSend;
extern AveWrapBuf SifRpcRecv;
extern u8 gUdpPackets[];
extern u8 *gUdpNext;

int Ave_SifCallRpc(int cmd, void *send, int ssize, void *recv, int rsize);
void *memcpy(void *, const void *, u32);
void *memset(void *, int, u32);
int printf(const char *, ...);
void FlushCache(int mode);

#define WRAP_CALL(cmd, ssize, rsize) Ave_SifCallRpc(cmd, &SifRpcSend, ssize, &SifRpcRecv, rsize)

s16 NetTcp_Listen(u32 address, u16 port, u16 localPort) {
    AvePayload *payload;
    s16 result;

    Ave_SifCallRpcSemaWait();
    payload = &SifRpcSend.data;
    payload->tcpOpen.addr = address;
    payload->tcpOpen.port = port;
    payload->tcpOpen.openArg = localPort;
    WRAP_CALL(WRAP_TCP_LISTEN, 40, 32);
    result = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return result;
}

s16 NetTcp_Accept(s16 handle) {
    AvePayload *payload;
    s16 result;

    Ave_SifCallRpcSemaWait();
    payload = &SifRpcSend.data;
    payload->tcpIo.sock = handle;
    WRAP_CALL(WRAP_TCP_ACCEPT, 34, 32);
    result = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return result;
}

/* Sends at most 3072 bytes. Returns how many were sent. */
s16 NetTcp_Send(s16 handle, void *data, s16 size) {
    AvePayload *payload;
    s16 result;

    Ave_SifCallRpcSemaWait();
    if (size <= 0) {
        return 0;
    }
    if (size > WRAP_TCP_SEND_MOST) {
        size = WRAP_TCP_SEND_MOST;
    }
    payload = &SifRpcSend.data;
    payload->tcpIo.sock = handle;
    payload->tcpIo.len = size;
    memcpy(payload->tcpIo.data, data, size);
    WRAP_CALL(WRAP_TCP_SEND, size + WRAP_TCP_HEAD, size + WRAP_TCP_HEAD);
    result = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return result;
}

/* Returns how many bytes were received. */
s16 NetTcp_Receive(s16 handle, void *data, s16 size) {
    AvePayload *payload;

    Ave_SifCallRpcSemaWait();
    if (size + WRAP_TCP_HEAD > (u32)WRAP_BUFFER_SIZE) {
        size = WRAP_BUFFER_SIZE - WRAP_TCP_HEAD - 1;
    }
    memset(&SifRpcRecv, 0, 32);
    payload = &SifRpcSend.data;
    payload->tcpIo.sock = handle;
    payload->tcpIo.len = size;
    WRAP_CALL(WRAP_TCP_RECEIVE, size + WRAP_TCP_HEAD, size + WRAP_TCP_HEAD);
    FlushCache(0);
    payload = &SifRpcRecv.data;
    if (SifRpcRecv.result.len <= size) {
        size = SifRpcRecv.result.len;
    } else {
        printf("AvetcpReceive(): Receive too large data???\n");
    }
    if (size > 0) {
        memcpy(data, payload->tcpIo.data, size);
    }
    Ave_SifCallRpcSemaSignal();
    return size;
}

/* Tells who called a listening handle, once someone has. */
s16 NetTcp_Caller(s16 handle, s16 *caller, u32 *address, u16 *port) {
    WrapCaller *reply;
    s16 result;

    Ave_SifCallRpcSemaWait();
    SifRpcSend.data.tcpIo.sock = handle;
    WRAP_CALL(WRAP_TCP_CALLER, 34, 44);
    result = SifRpcRecv.result.code;
    if (result == 0) {
        reply = (WrapCaller *)&SifRpcRecv.data;
        *caller = reply->caller;
        *address = reply->address;
        *port = reply->port;
    }
    Ave_SifCallRpcSemaSignal();
    return result;
}

s16 NetTcp_Flush(s16 handle) {
    AvePayload *payload;
    s16 result;

    Ave_SifCallRpcSemaWait();
    payload = &SifRpcSend.data;
    payload->tcpIo.sock = handle;
    WRAP_CALL(WRAP_TCP_FLUSH, 34, 32);
    result = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return result;
}

s16 NetUdp_Open(u32 address, u16 port, u16 localPort) {
    AvePayload *payload;
    s16 result;

    Ave_SifCallRpcSemaWait();
    payload = &SifRpcSend.data;
    payload->tcpOpen.addr = address;
    payload->tcpOpen.port = port;
    payload->tcpOpen.openArg = localPort;
    WRAP_CALL(WRAP_UDP_OPEN, 40, 32);
    result = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return result;
}

/* Returns how many bytes were sent: none if the wrapper reports an error. */
s16 NetUdp_Send(s16 handle, s16 size, u32 address, u16 port, void *data) {
    WrapUdpSend *payload;
    s16 result;

    Ave_SifCallRpcSemaWait();
    if (size <= 0 || size > WRAP_BUFFER_SIZE) {
        return 0;
    }
    payload = (WrapUdpSend *)&SifRpcSend.data;
    payload->handle = handle;
    payload->size = size;
    payload->address = address;
    payload->port = port;
    payload->padding = (4 - (payload->size & 3)) & 3;
    memcpy(payload->data, data, size);
    WRAP_CALL(WRAP_UDP_SEND, size + 0x30, 32);
    result = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    if (result < 0) {
        printf("UdpSend1: %d\n", result);
        result = 0;
    }
    return result;
}

/* Hands over the next received packet. When there is none left, it first asks the wrapper for all that have come. */
s16 NetUdp_Receive(s16 *handle, u16 *size, u32 *address, u16 *port, void *data) {
    WrapUdpPacket *packet;
    s16 result;
    int length;

    Ave_SifCallRpcSemaWait();
    if (gUdpNext == gUdpPackets) {
        WRAP_CALL(WRAP_UDP_RECEIVE, 32, 0x1030);
        packet = (WrapUdpPacket *)&SifRpcRecv.data;
        if (SifRpcRecv.result.code == 0) {
            while (1) {
                if (packet->handle == -1) {
                    break;
                }
                memcpy(gUdpNext, packet, PACKET_LENGTH(packet));
                length = PACKET_LENGTH(packet);
                gUdpNext += length;
                packet = (WrapUdpPacket *)((u8 *)packet + length);
            }
        }
        ((WrapUdpPacket *)gUdpNext)->handle = -1;
        gUdpNext = gUdpPackets;
    }
    packet = (WrapUdpPacket *)gUdpNext;
    if (packet->handle != -1) {
        *handle = packet->handle;
        *size = packet->size;
        *address = packet->address;
        *port = packet->port;
        result = 0;
        memcpy(data, packet->data, packet->size);
        gUdpNext += PACKET_LENGTH(packet);
    } else {
        result = -1;
        gUdpNext = gUdpPackets;
    }
    Ave_SifCallRpcSemaSignal();
    return result;
}

s16 NetUdp_Close(s16 handle) {
    AvePayload *payload;
    s16 result;

    Ave_SifCallRpcSemaWait();
    payload = &SifRpcSend.data;
    payload->tcpIo.sock = handle;
    WRAP_CALL(WRAP_UDP_CLOSE, 34, 32);
    result = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return result;
}
