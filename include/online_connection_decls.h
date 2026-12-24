/* BOTH GAMES | include > online_connection_decls.h */
#ifndef ONLINE_CONNECTION_DECLS_H
#define ONLINE_CONNECTION_DECLS_H

#include "common.h"
#include "cngnet.h"
#include "capcom/aqcmd.h"

s16 Ave_DnsGetTicket(char *name);
s16 Ave_PppSetOption(s16 option, s16 len, void *src);
s16 Ave_SifBindRpc(void);
s16 Ave_TcpClose(s16 sock);
int CCnNetMsgBob_CnReadU16(void *a);
int CCnNetMsgBob_CnReadU8(void *a);
void CCnNetMsg_CnClear(CCnNetMsg *m);
int CCnNetMsg_CnGetBuffSizeLeft(CCnNetMsg *m);
int CCnNetMsg_CnGetMsgSize(CCnNetMsg *m);
int CCnNetMsg_CnGetReadSize(CCnNetMsg *m);
u8 * CCnNetMsg_CnGetReadTopPtr(CCnNetMsg *m);
void CCnNetMsg_CnPurgeData(CCnNetMsg *m, int n);
void CCnNetMsg_CnReadSeek(CCnNetMsg *m, int n);
void CCnNetMsg_CnReadTop(CCnNetMsg *m);
int CCnNetMsg_CnReadU16(void *a);
int CCnNetMsg_CnReadU8(void *a);
void CCnNetMsg_CnWrite(CNGMSG *m, u8 *src, s32 n);
void CCnNetMsg_CnWriteNetTime(CCnNetMsg *m, f32 t);
void CCnNetMsg_CnWriteU16(CCnNetMsg *m, u16 v);
void CCnNetMsg_CnWriteU8(CCnNetMsg *m, int v);
void CCnNetMsg_Construct(void *dst, void *src);
int CnInetMcsInitialize(int sock);
void CnInetNetworkAveTcpEnvSet(s8 v);
int CnInetNetworkAveTcpPoll(void);
void CnInetNetworkCleanup_online(void);
void CnInetNetworkInitialize_online(void);
int CnInetNetworkStatusCheck(void);
int CngGetConnectID(CNGP2P *s);
u8 * CngGetSessionInfo(CNGP2P *s);
int CngGetTrafficLevel(CNGP2P *s);
void CngHostIPSet(CNGP2P *s, char *ip);
s8 CngIsHost(CNGP2P *s);
u8 CngNetAQBuffCheck(CNGAQ *q);
void CngNetAQBuffInit(CNGAQ *q, u8 *buf, int size, u8 esize);
int CngNetAQConnectIdGet(CNGAQ *q);
u8 * CngNetAQDataSearch(CNGAQ *q);
u8 CngNetAQDisconnectUserIDGet(CNGAQ *q);
void CngNetAQDropOutSet(CNGAQ *q, int n);
void CngNetAQHostIPSet(CNGAQ *q, char *ip);
void CngNetAQInit(CNGAQ *q);
s8 CngNetAQIsHost(CNGAQ *q);
u8 CngNetAQJoinNumGet(CNGAQ *q);
f32 CngNetAQNetTimeGet(CNGAQ *q);
int CngNetAQPacketMake(CNGAQ *q);
int CngNetAQPacketReceive(CNGAQ *q);
int CngNetAQPacketSend(CNGAQ *q, u8 mode);
int CngNetAQPoll(CNGAQ *q);
void CngNetAQSendBuffInit(CNGAQ *q, u8 *buf, int size);
void CngNetAQSendBuffReset(CNGAQ *q);
int CngNetAQSessionCheck(CNGAQ *q);
void CngNetAQSessionExit(CNGAQ *q);
void CngNetAQSessionExit_online(CNGAQ *q);
void CngNetAQSessionInit_online(CNGAQ *q);
void CngNetMcsP2PInit(CNGP2P *p);
void CngNetMcsP2PPoll(CNGP2P *p);
void CngNetPS2ModuleBootInitialize(void);
u16 CngNetSwapByteU16(u16 v);
f32 CngNetTimeGet(void);
u16 CngNet_MSGBOB_ReadU16(CNGMSG *m);
void CngNet_MSG_Clear(CNGMSG *m);
int CngNet_MSG_GetReadSize(CNGMSG *m);
void CngNet_MSG_Init(CNGMSG *m, u8 *buf, int cap);
void CngNet_MSG_Read(CNGMSG *m, u8 *dst, int n);
f32 CngNet_MSG_ReadFloat32(CNGMSG *m);
void CngNet_MSG_ReadTop(CNGMSG *m);
u16 CngNet_MSG_ReadU16(CNGMSG *m);
u32 CngNet_MSG_ReadU32(CNGMSG *m);
u8 CngNet_MSG_ReadU8(CNGMSG *m);
void CngNet_MSG_Write(CNGMSG *m, u8 *src, int n);
void CngNet_MSG_WriteFloat32(CNGMSG *m, f32 v);
void CngNet_MSG_WriteU16(CNGMSG *m, u16 v);
void CngNet_MSG_WriteU8(CNGMSG *m, u8 v);
void CngReceiveBuffAdjust(CNGMSG *m);
int CngRecvMsg(CNGP2P *s, u8 *id, CNGMSG *out);
int CngSendMsg(CNGP2P *s, int a1, CNGMSG *msg);
void CngSessionStart_online(CNGP2P *p);
s32 CngSessionStatGet(CNGP2P *p);
f32 CngSessionTimeGet(CNGP2P *s);
void CpInetDelayThread(int ms);
s16 CpInetDnsGetTicket(char *name);
s16 CpInetDnsReleaseTicket(s16 id);
s32 CpInetGetStatus(void);
void CpInetHttpInitialize(void);
void CpInetHttpSignalThread(void);
int CpInetInitialize(void);
s32 CpInetTcpConnected(void);
void CpInetTcpDelayCloseReset(void);
int CpInetTcpGetOption(int sock, s32 *buf);
int CpInetTcpSetOption(int sock, s32 *buf);
int DeviceLoadDriver(void);
int DeviceLoadDriver2(void);
int DeviceModuleInitialize_blocking(void);
extern s32 Device_driver_rollbacked;
s32 InetConnectAll(void);
void InetConnectInitialize(void);
s32 InetConnectStart(void);
s32 InetDnsCacheInitialize(void);
s32 InetDnsGetIPAddress(s8 *state, s16 *timer, u32 *addr, char *name);
void InetDnsSetAll(void);
void InetSramInitialize(void);
extern int Inet_rpc_sema[4];
void LobbyToMcsInit(s8 num, s8 me, char *name);
void LobbyToMcsInitSocket(s32 sock);
extern struct NetAuthCfg Ppp_dial_param; /* the dial type (flag) and the dial prefix; capcom/net_tcp.h */
extern s32 UsbDeviceNum;
extern CNGLIB cng_net_lib_w;
s32 common_error(s32 result);
void copy_saved_option_bytes(void *dst);
int mcsls_app_pull(u8 **data, int *tag);
void mcsls_app_purge(void);
void mcsls_app_push(u8 *data, int n);
int mcsls_app_push_is_ready(int n);
void mcsls_critical_error(int code);
int mcsls_get_error_code(void);
int mcsls_get_execute_state(void);
void mcsls_init(int sock, s8 me, u8 num);
int mcsls_move(void);
void mcsls_run_game_move(void);
void mcsls_send(void);
void mcsls_send_command_app_data(u8 *data, int n, int tag);
void mcsls_send_command_ping(int id);
void mcsls_send_command_syncfrag(int flag);
int mcsls_send_size_get(CCnNetMsg *q);
void mcsls_set_error(int err, int errA, int errB);
void mcsls_set_status(int st);
void mcsls_syssend_command_drop2(int dropped, int master);
s32 module_load_00232F60(const char *path, s32 len, const char *args, s32 *result, s32 tries);
s32 module_unload_00232D00(s32 id);
u32 parse_ipv4_string(char *s);
int rpc_initialize(void);
int search_sif_call_rpc(int cmd);
void swapb(u8 *buf, int n);
void tmplCCnNetMsg_CnClear(CNGMSG *m, u8 *buf, s32 cap);
extern s16 Inet_rpc_non_blocking_call_result[8];
extern s16 Inet_rpc_non_blocking_call_enable[8];
extern u8 InetBuf[0x1000];
extern s32 MyDns1; /* the first DNS server set by hand (0: none) */
extern s32 MyDns2; /* the second */
extern s32 gNetDhcpBuf[2]; /* the DNS servers DHCP gave */
void CpInetHttpResolvCacheInitialize();
extern s32 gNetHostCacheNext;
extern s16 gNetDnsReq; /* the DNS query's ticket */
extern char lit_365_0036CF10[33]; /* "%03x NETR:%02d %02d %02d  ERR:%d" */
extern char lit_295_0036CD70[23]; /* "Capcom_AVE_TCP_Wrapper" */
extern char lit_296_0036CD90[19]; /* "INET_LANEGG_driver" */
extern char lit_297_0036CDB0[17]; /* "INET_SMAP_driver" */
extern s32 gHostCacheNext;
extern s32 INET_AN986_LOCATION;
extern s32 INET_AVE_WRAPE_LOCATION;
extern s32 INET_LANEGG_LOCATION;
extern s32 INET_SMAP_LOCATION;
extern char lit_318_0036CDF0[]; /* "thpri=9" */
extern char lit_319_0036CDF8[]; /* "thpri=10" */
extern s32 _local_ip_address;
extern s8 ave_env[0x10];
int CpInetInterfaceProblem(s32 id, s32 ether);
void AQSwap(AQNODE **a, AQNODE **b);
int CngNetAQdataToObj(AQUNIT *w, void *m, u8 mode);
void CngExitSession_online();
int CpInetInterfaceGetStatus(void);
int SlashToBackslash(char *path);
void * memmove(void *dst, const void *src, u32 n);

#endif
