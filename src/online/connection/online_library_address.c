/* BOTH GAMES | online > connection > online_library_address.c */
/* The online library's local address and AVE TCP environment setting.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/cng01.c. */

#include "capcom/types_4.h"
#include "capcom/net_state.h"
int DeviceModuleInitialize_blocking(void);

extern s32 _local_ip_address;

extern s8 ave_env[0x10];


extern NetDevice *CurDevice;
extern NetDevice DeviceWork[NET_DEV_COUNT];
extern s32 UsbDeviceNum, TotalDeviceNum;
extern u8 LoadedDeviceType, MyDialType, PppRecognize;
extern s8 MyEtherInitMode;
extern u8 SrvType, NdgNegoMode;
extern u16 SrvPort;
extern s32 SrvIPAddress, MyDns1, MyDns2, MyIPAddr, MyNetmask, MyGateway, D_0023BC14;
extern u8 SrvDomain[], MyDialNumber[], MyDialOutline[], MyDomain[], MyUserName[], MyPassword[];
void *memset(void *, int, u32);
void InetConnectInitialize(void);
int InetConnectStart(void);
int CpInetInterfaceProblem(s32 id, s32 ether);
int InetDisconnectAll(s8 *a, s8 *b);
s32 DeviceRollbackDriver(void);
#ifdef VERSION_F2
int CpInetGetStatus(void);
extern s32 MySnapHandle, MySnapPerformance;
extern u8 MySnapRegWeb[];
#endif

/* Stores this machine's local IP address.
   Both games. */
// src: MH1 0x0022E000
void CpInetSetLocalIpAddr(int a) {
    _local_ip_address = a;
}

/* Sets the step CnInetNetworkAveTcpPoll runs next (2 skips straight to watching the link, 5 closes).
   Both games. */
// src: MH1 0x0022E010
void CnInetNetworkAveTcpEnvSet(s8 v) {
    ave_env[0] = v;
}

/* One step of bringing the network up from the menu: 0 starts, 1 waits for the connection, 2 watches the link,
   3 disconnects; 4 and 5 are the failed and closed states.
   Both games. */
// src: MH1 0x0022E090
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
#ifdef VERSION_F2
        if (CpInetGetStatus() != 0) {
            ave_env[0] = 4;
            return 4;
        }
#else
        if (CpInetInterfaceProblem(CurDevice->type, MyEtherInitMode == 1) != 0) {
            ave_env[0] = 4;
            return 4;
        }
#endif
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

/* CngNetPS2ModuleBootInitialize: in-game network library, net PS2 module boot initialize.
   Loads the network modules and reads the device list at boot, waiting for each step.
   Both games. */
// src: MH1 0x0022E1B0
void CngNetPS2ModuleBootInitialize(void) {
    DeviceModuleInitialize_blocking();
}

/* Clears the online library's device table and connection settings.
   Both games. */
// src: MH1 0x0022E1C0
void InetSramInitialize(void) {
    CurDevice = 0;
    memset(DeviceWork, 0xFF, sizeof(DeviceWork));
    UsbDeviceNum = -1;
    TotalDeviceNum = -1;
    LoadedDeviceType = 0;
    SrvType = 0;
    memset(SrvDomain, 0, 256);
    SrvIPAddress = 0;
    SrvPort = 0;
    MyEtherInitMode = 0;
    MyDialType = 0;
    memset(MyDialNumber, 0, 240);
    memset(MyDialOutline, 0, 16);
    memset(MyDomain, 0, 256);
    MyDns1 = 0;
    MyDns2 = 0;
    memset(MyUserName, 0, 256);
    memset(MyPassword, 0, 256);
#ifdef VERSION_F2
    MySnapHandle = -1;
#endif
    NdgNegoMode = 0;
    PppRecognize = 0;
    MyIPAddr = 0;
    MyNetmask = 0;
    MyGateway = 0;
#ifdef VERSION_F2
    MySnapPerformance = 0;
    memset(MySnapRegWeb, 0, 256);
#else
    D_0023BC14 = 0;
#endif
}
