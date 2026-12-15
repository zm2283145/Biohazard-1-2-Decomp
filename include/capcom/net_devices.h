#ifndef NET_DEVICES_H
#define NET_DEVICES_H

#include "capcom/common_9.h"
#include "capcom/sif_2.h"

/*
 * The network devices: the list the IOP's USB device searcher reports
 * (DeviceUpdateStatus), the IRX drivers each kind needs (Net_LoadDrivers,
 * DeviceRollbackDriver), and Net_Start, which starts the network: the settings'
 * reset, the AVE TCP module, the network adaptor and the device searcher.
 */

void DeviceGetOptionalStatus(s16 *outVendor, s16 *outProduct, s16 *outKbReady, s16 *outSpeed);
void module_loadhigh(char *path, s32 argc, char *argv, s32 startResult, s32 tries);
void DeviceSelectInitialize(void);
s32 NetDev_MatchesDefault(s8 *vendor, s8 *product);
s32 DeviceRollbackDriver(void);
s32 Net_LoadDriverType1(void);
s32 Net_LoadDrivers(void);
s32 DeviceUpdateStatus(void);
void bind_rpc_blocking(SifClientData *client, u32 serverId);
s32 Net_Init(void);
s32 Net_Start(void);

#endif
