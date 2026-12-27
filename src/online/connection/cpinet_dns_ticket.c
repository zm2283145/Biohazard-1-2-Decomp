// cc: mwcps2-3.0b52-030722 -O4,p
/* BOTH GAMES | online > connection > cpinet_dns_ticket.c */
/* CpInet: getting and releasing a DNS lookup ticket.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/cpinet02.c. */
#include "capcom/types_4.h"
#include "capcom/ave.h"

s16 Ave_DnsGetTicket(char *name);

s16 Ave_DnsReleaseTicket(s16 id);

/* CpInetDnsGetTicket: network layer, DNS get ticket.
   Asks the network library for a DNS ticket; any failure is returned as -1.
   Both games. */
// src: MH1 0x00235AD0
#ifdef VERSION_F1_US
s32 CpInetDnsGetTicket(char *name) {
    s32 r = Ave_DnsGetTicket(name);
#else
s16 CpInetDnsGetTicket(char *name) {
    s16 r = Ave_DnsGetTicket(name);
#endif

    switch (r) {
#ifndef VERSION_F1_US
    case AVE_ERR_RPC:
#endif
    case -1:
        r = -1;
        break;
    }
    return r;
}

/* CpInetDnsReleaseTicket: network layer, DNS release ticket.
   Gives a DNS ticket back to the network library; any failure is returned as -1.
   Both games. */
// src: MH1 0x00235B20
#ifdef VERSION_F1_US
s32 CpInetDnsReleaseTicket(s16 id) {
    s32 r = Ave_DnsReleaseTicket(id);
#else
s16 CpInetDnsReleaseTicket(s16 id) {
    s16 r = Ave_DnsReleaseTicket(id);
#endif

    switch (r) {
#ifndef VERSION_F1_US
    case AVE_ERR_RPC:
#endif
    case -1:
        r = -1;
        break;
    }
    return r;
}
