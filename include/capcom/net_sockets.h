#ifndef NET_SOCKETS_H
#define NET_SOCKETS_H

#include "capcom/common_9.h"

/*
 * The BSD-style socket calls the HTTP library uses, over AVE's TCP and DNS
 * (sceNetGlueSocket, sceNetGlueConnect, sceNetGlueRecv, sceNetGlueSend, sceNetGlueShutdown,
 * sceNetGlueGethostbyname, ipaddr_from_string), with their cache of looked-up hosts and
 * the semaphore that guards them.
 */

s32 ipaddr_from_string(s8 *str);
s32 *sceNetGlueGethostbyname(s8 *name);
void CpInetHttpResolvCacheInitialize(void);
extern s32 Inet_http_static_sema;

#endif
