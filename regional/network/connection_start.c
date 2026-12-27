/* What the US and PAL games change in the Japanese connection code: loading the network modules, the connection
   settings at start, the step that brings the network up, and the clock of an online game. The names are those of the
   Japanese functions in the same places (src/online/connection). */
#include "capcom/types_4.h"
#include "capcom/net_tcp.h"

typedef struct CNGMSG CNGMSG;

/* A name and its value, both as text. A pair of nulls ends the list. */
typedef struct SnapTextOption {
    char *name;
    char *value;
} SnapTextOption;

extern s8 InetGame[2];
extern s8 gInetGameCleared[2];      /* InetGame + 2 */
extern s16 gInetGameCounts[8];      /* InetGame + 4; the last is the line speed in hundreds of bps */
extern NetConnInfo PppStatusv;
extern NetDevice *CurDevice;
extern NetDevice DeviceWork[NET_DEV_COUNT];
extern s32 UsbDeviceNum;
extern s32 TotalDeviceNum;
extern s32 Device_driver_rollbacked;
extern s32 Device_get_usb_id_r_no;
extern s32 Sce_device_list[7];
extern char *INET_AVETCP_LOCATION;
extern char *INET_AVEPPP_LOCATION;
extern char *INET_IOPINT_LOCATION;
extern char *INET_AVEDHCP_LOCATION;
extern char *INET_DEVGLUE_LOCATION;
extern char *INET_SMAP_LOCATION;

extern s32 _local_ip_address;
extern s8 ave_env[5];
extern u8 LoadedDeviceType, SrvType, MyDialType, NdgNegoMode, PppRecognize;
extern s8 MyEtherInitMode;
extern u16 SrvPort;
extern u8 gSnapAddress[0x100];
extern u32 gSnapHostAddress;
extern u8 MyDialNumber[0xF0], MyDialOutline[0x10], MyDomain[0x100], MyUserName[0x100], MyPassword[0x100];
extern s32 MyDns1, MyDns2, MyIPAddr, MyNetmask, MyGateway;
extern s32 gUsNetState;
extern s32 gWebPort;
extern u8 gWebAddress[0x100];
extern s16 Ppp_dial_param;

extern u8 m_bTimerInitialized;
extern f32 total_time;

void *memset(void *dst, int value, u32 size);
char *strncpy(char *dst, const char *src, u32 size);
void CngNet_MSG_Clear(CNGMSG *message);
void CngNet_MSG_Write(CNGMSG *message, const void *data, int size);
void CngNet_MSG_Read(CNGMSG *message, void *data, int size);
void CngNet_MSG_WriteU16(CNGMSG *message, int value);
void CngNet_MSG_WriteU8(CNGMSG *message, int value);
u16 CngNet_MSG_ReadU16(CNGMSG *message);
void InetSramInitialize(void);
void DeviceSelectInitialize(void);
s32 DeviceRollbackDriver(void);
void InetConnectInitialize(void);
s32 InetConnectStart(void);
s32 CpInetGetStatus(void);
s32 InetDisconnectAll(s8 *step, s8 *timer);
int sceSifSearchModuleByName(const char *name);
s32 module_load_00232F60(char *path, s32 argc, char *argv, s32 startResult, s32 tries);
void rpc_initialize(void);

struct CNGMSG {
    s32 x00;
    s32 rd;
    u8 *base;
    s32 wr;
    s32 cap;
    s32 unused;
};

/* Empties a session queue. */
void CCnNetMsg_CnClear(CNGMSG *message) {
    CngNet_MSG_Clear(message);
    message->unused = 0;
}

void CCnNetMsg_CnWrite(CNGMSG *message, const void *data, int size) {
    CngNet_MSG_Write(message, data, size);
}

void CCnNetMsg_CnRead(CNGMSG *message, void *data, int size) {
    CngNet_MSG_Read(message, data, size);
}

void CCnNetMsg_CnWriteU16(CNGMSG *message, int value) {
    CngNet_MSG_WriteU16(message, value);
}

void CCnNetMsg_CnWriteU8(CNGMSG *message, int value) {
    CngNet_MSG_WriteU8(message, value);
}

u16 CCnNetMsg_CnReadU16(CNGMSG *message) {
    return CngNet_MSG_ReadU16(message);
}

/* These games use only the network adaptor, and its modules stay loaded, so the four device functions do nothing. */
s32 DeviceRollbackDriver(void) {
    return 0;
}

s32 DeviceLoadDriver2(void) {
    return 0;
}

s32 DeviceLoadDriver(void) {
    return 0;
}

s32 DeviceUpdateStatus(void) {
    return 0;
}

/* Resets the network settings and loads the TCP module. When the network adaptor's module is there, takes the adaptor
   as the device in use and loads the modules it needs. Waits for each step. */
int DeviceModuleInitialize_blocking(void) {
    InetSramInitialize();
    DeviceSelectInitialize();
    Device_driver_rollbacked = 0;
    Device_get_usb_id_r_no = 0;
    module_load_00232F60(INET_AVETCP_LOCATION, 1, "", 0, 0);
    if (0 <= sceSifSearchModuleByName("dev9")) {
        DeviceWork[NET_DEV_SCE_SLOT].type = Sce_device_list[0];
        DeviceWork[NET_DEV_SCE_SLOT].driver = Sce_device_list[1];
        DeviceWork[NET_DEV_SCE_SLOT].vendorId = Sce_device_list[2];
        DeviceWork[NET_DEV_SCE_SLOT].productId = Sce_device_list[3];
        DeviceWork[NET_DEV_SCE_SLOT].vendor = (char *)Sce_device_list[5];
        DeviceWork[NET_DEV_SCE_SLOT].product = (char *)Sce_device_list[6];
        DeviceWork[NET_DEV_SCE_SLOT].status = 0x21;   /* meaning unknown, as in the Japanese games */
    }
    if (DeviceWork[NET_DEV_SCE_SLOT].type != -1) {
        CurDevice = &DeviceWork[NET_DEV_SCE_SLOT];
        module_load_00232F60(INET_DEVGLUE_LOCATION, 1, "", 0, 0);
        module_load_00232F60(INET_AVEDHCP_LOCATION, 0, 0, 0, 0);
        module_load_00232F60(INET_AVEPPP_LOCATION, 1, "", 0, 0);
        module_load_00232F60(INET_SMAP_LOCATION, 9, "thpri=10", 0, 0);
        module_load_00232F60(INET_IOPINT_LOCATION, 0, 0, 0, 0);
        rpc_initialize();
    }
    return 0;
}

#ifdef VERSION_F2
extern s64 gNetTimeLast;

s64 GetTimerSystemTime(void);
void TimerBusClock2USec(s64 clocks, u32 *seconds, u32 *microseconds);

/* Seconds since the first call, from the system timer. */
f32 CngNetTimeGet(void) {
    s64 now = GetTimerSystemTime();
    s64 passed;
    u32 seconds;
    u32 microseconds;

    if (m_bTimerInitialized == 0) {
        gNetTimeLast = now;
        m_bTimerInitialized = 1;
        return total_time;
    }
    passed = now - gNetTimeLast;
    gNetTimeLast = now;
    if (passed != 0) {
        TimerBusClock2USec(passed, &seconds, &microseconds);
        total_time += (f32)seconds + 0.000001f * (f32)microseconds;
    }
    return total_time;
}
#endif

/* Stores this machine's local IP address. */
void CpInetSetLocalIpAddr(int address) {
    _local_ip_address = address;
}

/* Sets the step CnInetNetworkAveTcpPoll runs next. */
void CnInetNetworkAveTcpEnvSet(s8 step) {
    ave_env[0] = step;
}

/* One step of bringing the network up from the menu: 0 starts, 1 waits for the connection, 2 watches the link,
   3 disconnects; 4 and 5 are the failed and closed states. */
int CnInetNetworkAveTcpPoll(void) {
    switch (ave_env[0]) {
    case 0:
        InetConnectInitialize();
        ave_env[0]++;
        break;
    case 1:
        switch (InetConnectStart()) {
        case 2:
            CpInetSetLocalIpAddr(MyIPAddr);
            ave_env[0]++;
            break;
        case 4:
            ave_env[0] = 4;
            break;
        case 0:
            break;
        }
        break;
    case 2:
        if (CpInetGetStatus() != 0) {
            ave_env[0] = 4;
            return 4;
        }
        break;
    case 3:
        if (InetDisconnectAll(ave_env + 3, ave_env + 4) != 0) {
            DeviceRollbackDriver();
            ave_env[0] = 5;
        }
        break;
    case 4:
    case 5:
        break;
    }
    return ave_env[0];
}

/* Loads the network modules at boot, waiting for each step. */
void CngNetPS2ModuleBootInitialize(void) {
    DeviceModuleInitialize_blocking();
}

#ifdef VERSION_F2
extern u8 gAppLanguage;
extern u8 gAppTicket[0x80];
extern s32 gAppTicketSize;
#ifdef VERSION_F2_PAL
extern u8 gAppExtraText[0x100];
extern s32 gAppExtraSize;
#else
int sceScfGetLanguage(void);
#endif
extern char gSnapRetriesName[0x20], gSnapRetries[0x10], gSnapLatencyName[0x20], gSnapLatency[0x10];
extern SnapTextOption gSnapTextOptions[4];
#endif

/* Clears the device table and the connection settings. File 2 also sets the options of its connection to the SNAP
   server: how often it tries again, and the first guess of the delay. */
void InetSramInitialize(void) {
    CurDevice = 0;
    memset(DeviceWork, 0xFF, sizeof(DeviceWork));
    UsbDeviceNum = -1;
    TotalDeviceNum = -1;
    LoadedDeviceType = 0;
    SrvType = 0;
    memset(gSnapAddress, 0, sizeof(gSnapAddress));
    gSnapHostAddress = 0;
    SrvPort = 0;
    MyEtherInitMode = 0;
    MyDialType = 0;
    memset(MyDialNumber, 0, sizeof(MyDialNumber));
    memset(MyDialOutline, 0, sizeof(MyDialOutline));
    memset(MyDomain, 0, sizeof(MyDomain));
    MyDns1 = 0;
    MyDns2 = 0;
    memset(MyUserName, 0, sizeof(MyUserName));
    memset(MyPassword, 0, sizeof(MyPassword));
#ifndef VERSION_F2
    gUsNetState = -1;
#endif
    NdgNegoMode = 0;
    PppRecognize = 0;
    MyIPAddr = 0;
    MyNetmask = 0;
    MyGateway = 0;
#ifdef VERSION_F2
#ifndef VERSION_F2_PAL
    gAppLanguage = sceScfGetLanguage();
#endif
    memset(gAppTicket, 0, sizeof(gAppTicket));
    gAppTicketSize = 0;
    gUsNetState = -1;
#endif
    gWebPort = 0;
    memset(gWebAddress, 0, sizeof(gWebAddress));
#ifdef VERSION_F2
#ifdef VERSION_F2_PAL
    memset(gAppExtraText, 0, sizeof(gAppExtraText));
    gAppExtraSize = 0;
#endif
    strncpy(gSnapRetriesName, "MAX_RETRIES", sizeof(gSnapRetriesName));
    strncpy(gSnapRetries, "48", sizeof(gSnapRetries));
    strncpy(gSnapLatencyName, "INITIAL_LATENCY", sizeof(gSnapLatencyName));
    strncpy(gSnapLatency, "1600", sizeof(gSnapLatency));
    gSnapTextOptions[0].name = gSnapRetriesName;
    gSnapTextOptions[0].value = gSnapRetries;
    gSnapTextOptions[1].name = gSnapLatencyName;
    gSnapTextOptions[1].value = gSnapLatency;
    gSnapTextOptions[2].name = "PS2_DVD_INIT";
    gSnapTextOptions[2].value = "1";
    gSnapTextOptions[3].name = 0;
    gSnapTextOptions[3].value = 0;
#endif
}

#ifdef VERSION_F2_PAL
/* Stores the language the player chose. */
void App_SetLanguage(int language) {
    gAppLanguage = language;
}
#endif

/* The session no longer uses the lobby's socket. */
void LobbyToMcsInitSocket(s32 sock) {
}

#ifndef VERSION_F2
/* Starts the online session after the lobby: stores the number of players, our player number and the line speed (from
   PPP for modem devices, else 99900 bps), and clears the session's counts. */
void LobbyToMcsInit(s8 players, s8 me) {
    PppStatusv.speed = 99900;
    switch (CurDevice->type) {
    case NET_DEV_MODEM:
    case NET_DEV_PPP_OTHER:
        CpInetPppGetStatus(&PppStatusv);
        break;
    default:
        break;
    }
    InetGame[0] = players;
    InetGame[1] = me;
    gInetGameCleared[0] = 0;
    gInetGameCleared[1] = 0;
    gInetGameCounts[0] = 0;
    gInetGameCounts[1] = 0;
    gInetGameCounts[2] = 0;
    gInetGameCounts[3] = 0;
    gInetGameCounts[4] = 0;
    gInetGameCounts[5] = 0;
    gInetGameCounts[6] = 0;
    gInetGameCounts[7] = PppStatusv.speed / 100;
}
#endif

/* Fixes the dial type to the one that worked. */
int _decide_dialtype(void) {
    MyDialType = Ppp_dial_param;
    return 0;
}
