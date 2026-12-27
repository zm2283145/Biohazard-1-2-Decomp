// cc: mwcps2-3.0b52-030722 -O4,p -str readonly
/* BOTH GAMES | online > connection > netppp.c */
/* The network interface's PPP dial-up start (built for speed, unlike the thin calls in net_if.c). */
#include "common.h"
#include "capcom/net_tcp.h"
#include "capcom/ave.h"

extern s32 Inet_interface_status[];


#ifdef VERSION_F1_US
/* CpInetPppStart: network layer, dial-up connection (PPP) start.
   The US and PAL builds pass the settings to the wrapper one by one, and send no modem options. */
int CpInetPppStart(NetDialArg *arg) {
    s16 authFlag;
    s16 lineMode;
    int v;

    switch (arg->cfg->auth->flag) {
    default:
        authFlag = 0;
        break;
    case 1:
        authFlag = 1;
        break;
    }
    switch (*arg->cfg->lineMode) {
    case 0:
        lineMode = 0;
        break;
    case 1:
        lineMode = 1;
        break;
    case 2:
        lineMode = 2;
        break;
    case 3:
        lineMode = 4;
        break;
    }
    v = Ave_PppStart(1, authFlag, arg->cfg->confText, arg->cfg->authName, arg->cfg->authKey,
                     arg->cfg->auth->authText, arg->cfg->chat0, arg->isPppoe, arg->phyMode, lineMode);
    Inet_interface_status[0] = NET_IF_CONNECTING;
    return (s16)v;
}
#else
/* CpInetPppStart: network layer, dial-up connection (PPP) start.
   Builds the AVE PPP start request from the dial-up settings in arg and starts the connection. Returns AVE's result.
   Both games. */
// src: MH1 0x00235E40
int CpInetPppStart(NetDialArg *arg) {
    AveConfig st;
    char dummy[4];
    int v;
    char **pp;

    dummy[0] = 0;
    st.unk0 = 1;
    st.isPppoe = arg->isPppoe;
    st.phyMode = arg->phyMode;
    st.chat0 = arg->cfg->chat0;
    st.chat1 = arg->cfg->chat1;
    st.confText = arg->cfg->confText;
    st.authName = arg->cfg->authName;
    st.authKey = arg->cfg->authKey;
    pp = &st.authText;
    *pp = arg->cfg->auth->authText;
    if (*pp == 0) {
        *pp = dummy;
    }
    switch (arg->cfg->modem->opt[0]) {
    case 6:
    default:
        st.modemOpt[0] = 6;
        break;
    case 4:
        st.modemOpt[0] = 5;
        break;
    case 3:
        st.modemOpt[0] = 4;
        break;
    case 2:
        st.modemOpt[0] = 3;
        break;
    case 1:
        st.modemOpt[0] = 2;
        break;
    case 0:
        st.modemOpt[0] = 0;
        break;
    }
    if (arg->cfg->modem->opt[1] != 1) {
        st.modemOpt[1] = 0;
    } else {
        st.modemOpt[1] = 1;
    }
    switch (arg->cfg->modem->opt[2]) {
    case 2:
    default:
        st.modemOpt[2] = 2;
        break;
    case 1:
        st.modemOpt[2] = 1;
        break;
    case 0:
        st.modemOpt[2] = 0;
        break;
    }
    switch (arg->cfg->modem->opt[3]) {
    case 1:
    default:
        st.modemOpt[3] = 3;
        break;
    case 0:
        st.modemOpt[3] = 2;
        break;
    }
    switch (arg->cfg->modem->opt[4]) {
    case 1:
    default:
        st.modemOpt[4] = 1;
        break;
    case 2:
        st.modemOpt[4] = 2;
        break;
    case 0:
        st.modemOpt[4] = 0;
        break;
    }
    if (arg->cfg->auth->flag != 1) {
        st.authFlag = 0;
    } else {
        st.authFlag = 1;
    }
    if (arg->cfg->auth->authKind != 1) {
        **pp = 0;
    }
    switch (*arg->cfg->lineMode) {
    case 0:
        st.lineMode = 0;
        break;
    case 1:
        st.lineMode = 1;
        break;
    case 2:
        st.lineMode = 2;
        break;
    case 3:
        st.lineMode = 4;
        break;
    }
    v = Ave_PppStart(&st);
    Inet_interface_status[0] = NET_IF_CONNECTING;
    return (s16)v;
}
#endif
