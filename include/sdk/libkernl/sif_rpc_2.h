#ifdef UPSTREAM_F2_PORT
/* Declarations for Sony's PlayStation 2 libraries: the names, record layouts and function lists that the code in
   libraries/sony shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifndef SMT3_SIF_RPC_H
#define SMT3_SIF_RPC_H

#include "libgcc/common_10.h"

/* EE SIF RPC queue and server records shared by file and sound services. */

typedef struct sifRpcServerData_t sifRpcServerData_t;

typedef struct sifRpcDataQueue_t {
    s32 threadId;
    s32 active;
    sifRpcServerData_t *link;
    sifRpcServerData_t *start;
    sifRpcServerData_t *end;
    struct sifRpcDataQueue_t *next;
} sifRpcDataQueue_t;

typedef void *(*sifRpcFunc_t)(s32 function, void *request, s32 requestSize);

struct sifRpcServerData_t {
    s32 serviceId;
    sifRpcFunc_t handler;
    void *buffer;
    s32 size;
    sifRpcFunc_t callback;
    void *callbackBuffer;
    s32 size2;
    void *client;
    void *packetAddress;
    s32 rpcNumber;
    void *receiveBuffer;
    s32 receiveSize;
    s32 mode;
    s32 requestId;
    sifRpcServerData_t *link;
    sifRpcServerData_t *next;
    sifRpcDataQueue_t *queue;
};

SIZE_CHECK(sifRpcDataQueue_size_must_be_0x18, sifRpcDataQueue_t, 0x18);
SIZE_CHECK(sifRpcServerData_size_must_be_0x44, sifRpcServerData_t, 0x44);

extern void sceSifSetRpcQueue(sifRpcDataQueue_t *queue, s32 threadId);
#include "libgcc/sdk_libkernl_2.h"

extern void sceSifRpcLoop(sifRpcDataQueue_t *queue);

/* Shared transaction fields used by RPC completion. */
typedef struct rpcTransactionPrefix {
    void *packet;
    u32 sequence;
    s32 sema;
} rpcTransactionPrefix;

SIZE_CHECK(rpcTransactionPrefix_size_must_be_12, rpcTransactionPrefix, 12);

typedef struct rpcClient {
    rpcTransactionPrefix transaction;
    u32 unk_C;
    u32 serverId;
    void *buffer;
    void *cbuffer;
    void (*endFunction)(void *);
    void *endParam;
    void *server;
} rpcClient;

SIZE_CHECK(rpcClient_size_must_be_40, rpcClient, 40);

s32 sceSifBindRpc(rpcClient *client, u32 serverId, s32 mode);
s32 sceSifCallRpc(void *cd, u32 fno, u32 mode, void *send, s32 ssize, void *recv, s32 rsize, void *endfunc, void *endpara);
s32 sceSifCheckStatRpc(void *cd);
void sceSifInitRpc(s32 mode);

#endif

#else
#ifndef SMT3_SIF_RPC_H
#define SMT3_SIF_RPC_H

#include "libgcc/common_10.h"

/* EE SIF RPC queue and server records shared by file and sound services. */

typedef struct sifRpcServerData_t sifRpcServerData_t;

typedef struct sifRpcDataQueue_t {
    s32 threadId;
    s32 active;
    sifRpcServerData_t *link;
    sifRpcServerData_t *start;
    sifRpcServerData_t *end;
    struct sifRpcDataQueue_t *next;
} sifRpcDataQueue_t;

typedef void *(*sifRpcFunc_t)(s32 function, void *request, s32 requestSize);

struct sifRpcServerData_t {
    s32 serviceId;
    sifRpcFunc_t handler;
    void *buffer;
    s32 size;
    sifRpcFunc_t callback;
    void *callbackBuffer;
    s32 size2;
    void *client;
    void *packetAddress;
    s32 rpcNumber;
    void *receiveBuffer;
    s32 receiveSize;
    s32 mode;
    s32 requestId;
    sifRpcServerData_t *link;
    sifRpcServerData_t *next;
    sifRpcDataQueue_t *queue;
};

SIZE_CHECK(sifRpcDataQueue_size_must_be_0x18, sifRpcDataQueue_t, 0x18);
SIZE_CHECK(sifRpcServerData_size_must_be_0x44, sifRpcServerData_t, 0x44);

extern void sceSifSetRpcQueue(sifRpcDataQueue_t *queue, s32 threadId);
#include "libgcc/sdk_libkernl_2.h"

extern void sceSifRpcLoop(sifRpcDataQueue_t *queue);

/* Shared transaction fields used by RPC completion. */
typedef struct rpcTransactionPrefix {
    void *packet;
    u32 sequence;
    s32 sema;
} rpcTransactionPrefix;

SIZE_CHECK(rpcTransactionPrefix_size_must_be_12, rpcTransactionPrefix, 12);

typedef struct rpcClient {
    rpcTransactionPrefix transaction;
    u32 unk_C;
    u32 serverId;
    void *buffer;
    void *cbuffer;
    void (*endFunction)(void *);
    void *endParam;
    void *server;
} rpcClient;

SIZE_CHECK(rpcClient_size_must_be_40, rpcClient, 40);

s32 sceSifBindRpc(rpcClient *client, u32 serverId, s32 mode);
s32 sceSifCallRpc(void *cd, u32 fno, u32 mode, void *send, s32 ssize, void *recv, s32 rsize, void *endfunc, void *endpara);
s32 sceSifCheckStatRpc(void *cd);
void sceSifInitRpc(s32 mode);

#endif

#endif
