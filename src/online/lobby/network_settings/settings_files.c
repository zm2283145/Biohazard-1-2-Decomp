/* BOTH GAMES | online > lobby > network settings > settings_files.c */
/* NETWK.BIN: the network settings files (the "Yn" code; Monster Hunter's symbols give the
   names).

   Reads the settings files (BWNETCNF) from the memory card through libnetcnfif, turns them into the screens' work and
   back, finds the network adapter or modem among the IOP's devices, loads and unloads the IOP modules, and converts
   names between UTF-8 and Shift-JIS. */

#include "common.h"
#include "capcom/common_9.h"
#include "capcom/sif_2.h"
#include "capcom/yn.h"
#include "capcom/net_save.h"
#include "capcom/text.h"
#include "capcom/net_devices.h"
#include "capcom/libkernl_2.h"
#include "capcom/netcnfif.h"
#include "collection_f2.h"
#include "online_connection_decls.h"
#include "online_lobby_network_settings_decls.h"
#include "online_lobby_network_settings_types.h"
#include "netwk_ext_decls.h"
#include "settings_files_decls.h"

char D_005FB2C0[] = "sceNetcnfifCreateMc2Thread() failed.(%d)\n";
s32 load_iop_module(char *path, s32 argLen, char *args, s32 *result, s32 tries);

char D_005FB2F0[] = "sceNetcnfifDeleteMc2Thread() failed.(%d)\n";
char D_005FB320[] = "Netcnf_Interface";
char D_005FB340[] = "NET_configuration";
s32 delete_netcnf_cb_worker(s32);
s32 unload_iop_module(s32 id);
char *strcpy(char *dst, char *src);
void sceNetcnfifDataInit(NetcnfData *data);

s32 Yn_IsAddressSet(u8 *addr);
void yn_utf8_to_sjis(char *dstp, char *srcp);
s32 find_device_slot(char *vendor, char *product);
s32 yn_hard_status_check(char *vendor, char *product);
void sceNetcnfifGetList(char *path, s32 type, NetcnfEntry *list, s32 count);
s32 sceNetcnfifLoadEntry(char *path, s32 type, char *usrName, NetcnfData *data);
void yn_netcnf_set_current();
s32 yn_netcnf_magicno_check_sub();
char D_005FB370[] = "/BWNETCNF/BWNETDCNF";
char D_005FB388[] = "%d.%d.%d.%d";


/* match: the pause between two tries is seven nops in the original; C has no way to ask for them. */
#define YN_WAIT7() __asm__ volatile ("nop\n nop\n nop\n nop\n nop\n nop\n nop")

char D_005EB150[112] = {
    0x2D, 0x6E, 0x6F, 0x5F, 0x63, 0x68, 0x65, 0x63, 0x6B, 0x5F, 0x63, 0x61,
    0x70, 0x61, 0x63, 0x69, 0x74, 0x79, 0x00, 0x69, 0x63, 0x6F, 0x6E, 0x3D,
    0x63, 0x64, 0x72, 0x6F, 0x6D, 0x30, 0x3A, 0x5C, 0x4E, 0x45, 0x54, 0x49,
    0x43, 0x4F, 0x4E, 0x5C, 0x4A, 0x50, 0x4E, 0x5C, 0x53, 0x59, 0x53, 0x5F,
    0x4E, 0x45, 0x54, 0x2E, 0x49, 0x43, 0x4F, 0x3B, 0x31, 0x00, 0x69, 0x63,
    0x6F, 0x6E, 0x73, 0x79, 0x73, 0x3D, 0x63, 0x64, 0x72, 0x6F, 0x6D, 0x30,
    0x3A, 0x5C, 0x4E, 0x45, 0x54, 0x49, 0x43, 0x4F, 0x4E, 0x5C, 0x4A, 0x50,
    0x4E, 0x5C, 0x49, 0x43, 0x4F, 0x4E, 0x2E, 0x53, 0x59, 0x53, 0x3B, 0x31,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};

char D_005EB1C0[32] = {
    0x74, 0x68, 0x70, 0x72, 0x69, 0x3D, 0x31, 0x32, 0x33, 0x00, 0x74, 0x68,
    0x73, 0x74, 0x61, 0x63, 0x6B, 0x3D, 0x38, 0x4B, 0x42, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};

#ifdef VERSION_F2
char D_005FB260[32] = {
    "\143\144\162\157\155\060\072\134\115\117\104\125\114\105\123\134\116\105\124\103"
    "\116\106\056\111\122\130\073\061"
};

char D_005FB290[32] = {
    "\143\144\162\157\155\060\072\134\115\117\104\125\114\105\123\134\116\105\124\103"
    "\116\106\111\106\056\111\122\130\073\061"
};
#else
char D_005FB260[48] = {
    "\143\144\162\157\155\060\072\134\111\117\120\134\115\117\104\125\114\105\123\134"
    "\116\105\124\103\116\106\056\111\122\130\073\061"
};

char D_005FB290[48] = {
    "\143\144\162\157\155\060\072\134\111\117\120\134\115\117\104\125\114\105\123\134"
    "\116\105\124\103\116\106\111\106\056\111\122\130\073\061"
};
#endif

char D_005FB360[16] = "mc%d:%s";

/* Sets to 0 each of the 16 option bytes from 0xC7D of the saved network settings that is not 0, 1 or 2. The name is
   Capcom's (Monster Hunter's symbols); nothing here computes a checksum or touches a file.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x007D3440
// src: MH1 0x0028B2E0
void check_sum_set_cn_file(u8 *settings) {
    s32 i;

    i = 0;
    do {
        if (((s8 *)(settings + i))[0xC7D] < 0 || ((s8 *)(settings + i))[0xC7D] > 2) {
            ((s8 *)(settings + i))[0xC7D] = 0;
        }
        i++;
    } while (i < 16);
}

/* match: YnNetcnf.result by its offset; &((YnNetcnf *)work)->result compiles to other instructions */
#define RESULT_AT ((u32)&((YnNetcnf *)0)->result)

/* Loads the two network configuration modules and starts Sony's netcnfif library on a memory card thread, giving it
   room in the settings screens' work for its results. Returns -1 when the first result is an error.
   File 1 JP/US + File 2 only.
   Both games. */
s32 load_netcnf_modules(u8 *work) {
    load_iop_module(D_005FB260, 0x61, D_005EB150, 0, 0);
    load_iop_module(D_005FB290, 0x16, D_005EB1C0, 0, 0);
    sceNetcnfifInit();
    D_0023B838 = sceNetcnfifCreateMc2Thread(1);
    if (D_0023B838 < 0) {
        scePrintf(D_005FB2C0, D_0023B838);
    }
    while (sceNetcnfifAllocWorkarea(0x1000) < 0) {
    }
    while (sceNetcnfifCheck() != 0) {
    }
    while (sceNetcnfifGetResult((s32 *)(work + RESULT_AT)) < 0) {
    }
    if (*(s32 *)(work + RESULT_AT) < 0) {
        return -1;
    }
    sceNetcnfifSetFNoDecode(0);
    empty_adjacent_archive_startup_hook();
    return 0;
}

/* Stops netcnfif's thread and module use and unloads the two network configuration modules.
   File 1 JP/US + File 2 only.
   Both games. */
s32 yn_netcnf_exit(void) {
    s32 r = delete_netcnf_cb_worker(D_0023B838);

    if (r < 0) {
        scePrintf(D_005FB2F0, r);
    }
    sceNetcnfifTerm();
    r = sceSifSearchModuleByName(D_005FB320);
    if (0 <= r) {
        unload_iop_module(r);
    }
    r = sceSifSearchModuleByName(D_005FB340);
    if (0 <= r) {
        unload_iop_module(r);
    }
    return 0;
}

/* The display name of the interface setting whose internal name is `name`, or NULL.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x00ACF9A0
// src: MH1 0x00533BD0
char *yn_netcnf_search_usr_name(YnNetcnf *n, char *name) {
    s32 i;

    for (i = 0; i < n->count[1]; i++) {
        if (strcmp(n->list1[i].sysName, name) == 0) {
            return n->list1[i].usrName;
        }
    }
    return NULL;
}

/* Fills Sony's interface data from the screens' work: PPPoE (user, password, packet size 1454), DHCP or a fixed
   address, and the DNS servers, given or left to the provider. The display name is the work's, turned to UTF-8.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x00ACFA60
// src: MH1 0x00533C90
void yn_netcnf_work_to_ifc(YnConfig *cfg, NetcnfData *data, char *name) {
    sceNetcnfifDataInit(data);
    data->auth = 0;
    if (cfg->ifcType3 == 1) {
        data->ifcType = 3;
    } else {
        data->ifcType = 1;
    }
    if (cfg->noPppoe == 0) {
        data->pppoe = 1;
        data->dhcp = 0;
        strcpy(data->authName, cfg->authName);
        strcpy(data->authKey, cfg->authKey);
        strcpy(data->peerName, D_005FB358 /* "*" */);
        data->fAuth = 1;
        data->auth = 4;
        data->prcNego = 0;
        data->accNego = 0;
        data->accmNego = 0;
        data->mtu = 1454;
        data->ifcType = 2;
        data->ifcIdleTimeout = 0;
    } else {
        data->pppoe = 255;
        if (cfg->fixedIp == 0) {
            data->dhcp = 1;
            strcpy(data->dhcpHostname, cfg->dhcpHostname);
        } else {
            data->dhcp = 0;
            yn_netcnf_num_to_ip(data->address, cfg->address);
            yn_netcnf_num_to_ip(data->netmask, cfg->netmask);
            yn_netcnf_num_to_ip(data->gateway, cfg->gateway);
        }
    }
    if (cfg->dnsSet != 0) {
        if (Yn_IsAddressSet(cfg->dns1) != 0) {
            yn_netcnf_num_to_ip(data->dns1Address, cfg->dns1);
        }
        if (Yn_IsAddressSet(cfg->dns2) != 0) {
            yn_netcnf_num_to_ip(data->dns2Address, cfg->dns2);
        }
        if (data->dns1Address[0] == 0) {
            memset(data->dns1Address, 0, 256);
            memset(data->dns2Address, 0, 256);
            data->dns1Nego = 1;
            data->dns2Nego = 1;
        }
        if (data->dns2Address[0] == 0) {
            memset(data->dns2Address, 0, 256);
        }
    } else if (data->dhcp != 1) {
        data->dns1Nego = 1;
        data->dns2Nego = 1;
    }
    yn_sjis_to_utf8(name, cfg->name);
}

/* Fills the screens' work, cleared first, from Sony's interface data: the PPPoE user and password, or the DHCP host
   name or fixed addresses, and the DNS servers when set, with the display name turned to Shift-JIS.
   File 1 JP/US + File 2 only.
   Both games. */
void yn_netcnf_ifc_to_work(YnConfig *cfg, NetcnfData *data, char *name)
{
    memset(cfg, 0, 2592);
    cfg->ifcType = data->ifcType;
    if (data->pppoe == 1) {
        strcpy(cfg->authName, data->authName);
        strcpy(cfg->authKey, data->authKey);
    } else {
        cfg->noPppoe = 1;
        if (data->dhcp != 255) {
            if (data->dhcp == 1) {
                strcpy(cfg->dhcpHostname, data->dhcpHostname);
            } else {
                cfg->fixedIp = 1;
                Yn_ParseAddress((u8 *)data->address, cfg->address);
                Yn_ParseAddress((u8 *)data->netmask, cfg->netmask);
                Yn_ParseAddress((u8 *)data->gateway, cfg->gateway);
            }
        }
    }
    if (data->dns1Address[0] != 0) {
        cfg->dnsSet = 1;
        Yn_ParseAddress((u8 *)data->dns1Address, cfg->dns1);
        Yn_ParseAddress((u8 *)data->dns2Address, cfg->dns2);
    }
    if (Yn_IsAddressSet(cfg->dns1) == 0) {
        cfg->dnsSet = 0;
        {
            s32 i;

            for (i = 0; i < 4; i++) {
                cfg->dns1[i] = 0;
                cfg->dns2[i] = 0;
            }
        }
    }
    yn_utf8_to_sjis(cfg->name, name);
}

/* Fills Sony's device data from the screens' work: the adapter's vendor and product, the kind of device and the
   Ethernet speed setting.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x00ACFDA0
// src: MH1 0x00533FD0
void yn_netcnf_work_to_dev(YnConfig *cfg, NetcnfData *data) {
    sceNetcnfifDataInit(data);
    strcpy(data->vendor, cfg->vendor);
    strcpy(data->product, cfg->product);
    if (cfg->ifcType3 == 1) {
        data->devType = 3;
    } else {
        data->devType = 1;
    }
    switch (cfg->phyConfig) {
    case 0:
    default:
        data->phyConfig = 1;
        break;
    case 1:
        data->phyConfig = 2;
        break;
    case 2:
        data->phyConfig = 3;
        break;
    case 3:
        data->phyConfig = 5;
        break;
    case 4:
        data->phyConfig = 6;
        break;
    }
}

/* Copies the adapter's vendor and product from the device data into the screens' work, and the Ethernet speed
   setting (0 for automatic or unknown).
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x00ACFE90
// src: MH1 0x005340C0
void yn_netcnf_dev_to_work(YnConfig *cfg, NetcnfData *data) {
    strcpy(cfg->vendor, data->vendor);
    strcpy(cfg->product, data->product);
    switch (data->phyConfig) {
    case 1:
    default:
        cfg->phyConfig = 0;
        break;
    case 2:
        cfg->phyConfig = 1;
        break;
    case 3:
        cfg->phyConfig = 2;
        break;
    case 5:
        cfg->phyConfig = 3;
        break;
    case 6:
        cfg->phyConfig = 4;
        break;
    }
}

/* For each combination setting on the card, records its data, vendor and product, what kind of device that is and
   which attached device matches. Leaves the interface settings selected.
   File 1 JP/US + File 2 only.
   Both games. */
#ifdef VERSION_F1_US
extern char D_us_00625E70[];
extern char D_us_00625E80[];
#endif

void yn_netcnf_setup_devwork(YnNetcnf *n, YnCombo *combo)
{
    s32 i;

    yn_netcnf_set_current(n, 1);
    for (i = 0; i < n->count[0]; i++) {
        combo->vendor = n->data[i].vendor;
        combo->product = n->data[i].product;
        combo->data = &n->data[i];
        if (combo->vendor == NULL || combo->product == NULL) {
            combo->kind = 0;
            combo->device = -1;
        } else {
#ifdef VERSION_F1_US    /* US File 1 knows one adaptor by name and takes any other as the second kind */
            if (strcmp(combo->vendor, D_us_00625E70) == 0 && strcmp(combo->product, D_us_00625E80) == 0) {
                combo->kind = 1;
            } else {
                combo->kind = 2;
            }
#else
            combo->kind = yn_hard_status_check(combo->vendor, combo->product);
#endif
            combo->device = find_device_slot(combo->vendor, combo->product);
        }
        combo++;
    }
}

/* Returns the index of the first combo whose data matches the work settings' device identity, login and addresses, or
   -1.
   File 1 JP/US + File 2 only.
   Both games. */
s32 yn_netcnf_pastdata_check(YnConfig *cfg, YnCombo *combo, s32 count)
{
    NetcnfData *d;
    s32 i;
    char *devVendor;
    char *devProduct;
    u8 *ifcDhcp;
    char *ifcHost;
    u8 *ifcPppoe;
    s32 addr;
    char name[524];
    /* match: the original frame keeps 0x30 unused bytes above the interface data */
    struct {
        NetcnfData data;
        u8 gap[48];
    } ifc;
    NetcnfData dev;

    name[0] = 0;
    yn_netcnf_work_to_ifc(cfg, &ifc.data, name);
    yn_netcnf_work_to_dev(cfg, &dev);
    i = 0;
    devVendor = dev.vendor;
    devProduct = dev.product;
    ifcDhcp = &ifc.data.dhcp;
    ifcHost = ifc.data.dhcpHostname;
    ifcPppoe = &ifc.data.pppoe;
    for (; i < count; combo++, i++) {
        d = combo->data;
        if (d != NULL
            && strcmp(d->vendor, devVendor) == 0
            && strcmp(d->product, devProduct) == 0
            && d->dhcp == *ifcDhcp
            && strcmp(d->dhcpHostname, ifcHost) == 0
            && d->pppoe == *ifcPppoe
            && strcmp(d->authName, ifc.data.authName) == 0
            && strcmp(d->authKey, ifc.data.authKey) == 0) {
            addr = 0;
            Yn_ParseAddress((u8 *)d->address, (u8 *)&addr);
            if (addr == *(s32 *)cfg->address) {
                addr = 0;
                Yn_ParseAddress((u8 *)d->netmask, (u8 *)&addr);
                if (addr == *(s32 *)cfg->netmask) {
                    addr = 0;
                    Yn_ParseAddress((u8 *)d->gateway, (u8 *)&addr);
                    if (addr == *(s32 *)cfg->gateway) {
                        addr = 0;
                        Yn_ParseAddress((u8 *)d->dns1Address, (u8 *)&addr);
                        if (addr == *(s32 *)cfg->dns1) {
                            addr = 0;
                            Yn_ParseAddress((u8 *)d->dns2Address, (u8 *)&addr);
                            if (addr == *(s32 *)cfg->dns2) {
                                return i;
                            }
                        }
                    }
                }
            }
        }
    }
    return -1;
}

/* 0 when two proxy settings are the same (in use, both addresses and both ports), else -1.
   File 1 JP/US + File 2 only.
   Both games. */
s32 yn_netcnf_pastproxy_check(u8 *a, u8 *b) {
    if (((YnEntryKey *)a)->use != ((YnEntryKey *)b)->use) {
        return -1;
    }
    if (strncmp(((YnEntryKey *)a)->http, ((YnEntryKey *)b)->http, 0xFF) != 0) {
        return -1;
    }
    if (((YnEntryKey *)a)->httpPort != ((YnEntryKey *)b)->httpPort) {
        return -1;
    }
    if (strncmp(((YnEntryKey *)a)->https, ((YnEntryKey *)b)->https, 0xFF) != 0) {
        return -1;
    }
    return -(((YnEntryKey *)a)->httpsPort != ((YnEntryKey *)b)->httpsPort);
}

/* 1 when any of the four bytes of the IP address is not 0.
   File 1 JP/US + File 2 only.
   Both games. */
s32 Yn_IsAddressSet(u8 *a) {
    s32 i;

    for (i = 0; i < 4; a++, i++) {
        if (*a != 0) {
            return 1;
        }
    }
    return 0;
}

/* Selects which of the card's three lists of settings the calls that follow read: 0 combinations, 1 interfaces, 2
   devices.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x00AD0350
// src: MH1 0x00534580
void yn_netcnf_set_current(YnNetcnf *n, s32 type) {
    n->type = type;
    switch (type) {
    case 0:
        n->list = n->list0;
        n->curData = &n->cur[0];
        n->countp = &n->count[0];
        break;
    case 1:
        n->list = n->list1;
        n->curData = &n->cur[1];
        n->countp = &n->count[1];
        break;
    case 2:
        n->list = n->list2;
        n->curData = &n->cur[2];
        n->countp = &n->count[2];
        break;
    }
}

/* Asks netcnfif how many settings of the selected kind the file on the card holds, waits and stores the count;
   returns it, or netcnfif's error.
   File 1 JP/US + File 2 only.
   Both games. */
s32 yn_netcnf_get_num(YnNetcnf *n) {
    while (sceNetcnfifGetCount(n->path, n->type) < 0) {
    }
    while (sceNetcnfifCheck() != 0) {
    }
    sceNetcnfifGetResult(&n->result);
    *n->countp = n->result;
    if (n->result < 0) {
        return n->result;
    }
    return *n->countp;
}

/* Reads the selected kind's list of settings, waiting for it; returns the count, or netcnfif's result when that is 0
   or less.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x00AD0510
// src: MH1 0x00534740
s32 yn_netcnf_get_list(YnNetcnf *n) {
    if (*n->countp == 0) {
        return 0;
    }
    FlushCache(0);
    sceNetcnfifGetList(n->path, n->type, n->list, *n->countp);
    while (sceNetcnfifCheck() != 0) {
    }
    sceNetcnfifGetResult(&n->result);
    if (n->result <= 0) {
        return n->result;
    }
    return *n->countp;
}

/* Reads every combination setting on the card into the work: counts and lists them, then loads each one.
   File 1 JP/US + File 2 only.
   Both games. */
void yn_netcnf_net_allload(YnNetcnf *n) {
    s32 i;

    memset(n->data, 0, sizeof(n->data));
    yn_netcnf_set_current(n, 0);
    yn_netcnf_get_num(n);
    yn_netcnf_get_list(n);
    for (i = 0; i < n->count[0]; i++) {
        NetcnfData *data = &n->data[i];

        sceNetcnfifDataInit(data);
        FlushCache(0);
        while (sceNetcnfifLoadEntry(n->path, n->type, n->list[i].usrName, data) < 0) {
        }
        while (sceNetcnfifCheck() != 0) {
        }
    }
}

/* Checks the game's mark in the settings file: tries the first entry of the first list that has one (interfaces,
   then devices, then combinations) and returns -1 when the file's magic number is wrong, else 0.
   File 1 JP/US + File 2 only.
   Both games. */
s32 yn_netcnf_magicno_check(YnNetcnf *n) {
    n->savedType = n->type;
    yn_netcnf_set_current(n, 1);
    if (yn_netcnf_get_num(n) > 0) {
        yn_netcnf_get_list(n);
        return yn_netcnf_magicno_check_sub(n);
    }
    yn_netcnf_set_current(n, 2);
    if (yn_netcnf_get_num(n) > 0) {
        yn_netcnf_get_list(n);
        return yn_netcnf_magicno_check_sub(n);
    }
    yn_netcnf_set_current(n, 0);
    if (yn_netcnf_get_num(n) > 0) {
        yn_netcnf_get_list(n);
        return yn_netcnf_magicno_check_sub(n);
    }
    return 0;
}

/* Loads the first entry of the selected list and returns -1 when netcnfif answers -15 (wrong magic number), else 0;
   then selects the list that was selected before.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x00AD0840
// src: MH1 0x00534A20
s32 yn_netcnf_magicno_check_sub(YnNetcnf *n) {
    NetcnfData data;

    sceNetcnfifDataInit(&data);
    FlushCache(0);
    while (sceNetcnfifLoadEntry(n->path, n->type, n->list->usrName, &data) < 0) {
    }
    while (sceNetcnfifCheck() != 0) {
    }
    sceNetcnfifGetResult(&n->result);
    yn_netcnf_set_current(n, n->savedType);
    return -(n->result == -15);
}

/* Writes into n the path of the network settings file on the memory card in `slot` (mc0: or mc1:,
   /BWNETCNF/BWNETDCNF).
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x00AD0910
// src: MH1 0x00534AF0
void yn_netcnf_get_filename(YnNetcnf *n, s32 slot) {
    sprintf(n->path, D_005FB360 /* "mc%d:%s" */, slot, D_005FB370 /* "/BWNETCNF/BWNETDCNF" */);
}

/* Parses a dotted address string into its four bytes (no checks).
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x00AD0940
void Yn_ParseAddress(u8 *str, u8 *addr) {
    u8 octet;

    octet = 0;
    for (; *str != 0; str++) {
        if (*str == '.') {
            *addr++ = octet;
            octet = 0;
        } else {
            octet *= 10;
            octet += *str - '0';
        }
    }
    *addr = octet;
}

/* Writes the four bytes of an IP address as text, "a.b.c.d".
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x00AD09B0
// src: MH1 0x00534B90
void yn_netcnf_num_to_ip(char *str, u8 *addr) {
    sprintf(str, D_005FB388 /* "%d.%d.%d.%d" */, addr[0], addr[1], addr[2], addr[3]);
}

/* Stops the network device in use, if any, and looks for the devices again.
   File 1 JP/US + File 2 only.
   Both games. */
void shutdown_net_interface(void) {
    if (CurDevice != 0) {
        DeviceRollbackDriver();
    }
    DeviceSelectInitialize();
    DeviceUpdateStatus();
}

/* The slot of the attached device with this vendor and product name, or -1.
   File 1 JP/US + File 2 only.
   Both games. */
s32 find_device_slot(char *vendor, char *product) {
    s32 i;
    DEVW *d;

    for (i = 0; i < 35; i++) {
        d = &DeviceWork[i];
        if (d->state != -1 && strcmp(d->vendor, vendor) == 0 && strcmp(d->product, product) == 0) {
            return i;
        }
    }
    return -1;
}

/* The state of the device with this vendor and product name: 0 not present, 1 ready, 2 present but not ready.
   File 1 JP/US + File 2 only.
   Both games. */
s32 yn_hard_status_check(char *vendor, char *product) {
    s32 i;
    DEVW *d;

    for (i = 0; i < 35; i++) {
        d = &((DEVW *)DeviceWork)[i];
        if (d->state != -1 && strcmp(d->vendor, vendor) == 0 && strcmp(d->product, product) == 0) {
            if (d->state == 1) {
                return 1;
            }
            return 2;
        }
    }
    return 0;
}

/* Takes device n into use and loads its driver, despite the name's "check". Returns 1 when it did, -2 when the
   device is not ready, and, with a device already in use, 0 when that is n and -1 when it is another.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x00A07600 (the code of yn_hard_select_set)
s32 yn_hard_type_check(s32 n) {
    s32 cur;
    DEVW *d;

    d = &((DEVW *)DeviceWork)[n];
    cur = CurDevice;
    if (cur != 0) {
        return -(cur != (s32)d);
    }
#ifdef VERSION_F1_US    /* US File 1 also wants the device marked usable */
    if (d->unk08 != 1) {
        return -2;
    }
#endif
    if (d->state != 1) {
        return -2;
    }
    CurDevice = (s32)d;
    DeviceLoadDriver(cur, d);
    DeviceLoadDriver2();
    return 1;
}

/* utf8_kana_to_sjis: UTF 8 kana to Shift-JIS text.
   The Shift-JIS kana for a UTF-8 kana's last two bytes.
   File 1 JP/US + File 2 only.
   Both games. */
static inline u16 utf8_kana_to_sjis(u16 code) {
    if (code >= 0x8181 && code < 0x81C0) {
        code += 0x11E;
    } else if (code >= 0x8280 && code < 0x8294) {
        code += 0x5E;
    } else if (code >= 0x82A1 && code < 0x82C0) {
        code += 0x9F;
    } else if (code >= 0x8380 && code < 0x83A0) {
        code -= 0x21;
    } else if (code >= 0x83A0 && code < 0x83B7) {
        code -= 0x20;
    } else {
        code = 0x815B;
    }
    return code;
}

/* Copies src to dst, turning three-byte UTF-8 kana into Shift-JIS. Any other three-byte character becomes the
   long-vowel dash.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 yn_utf8_to_sjis
void yn_utf8_to_sjis(char *dst, char *srcp) {
    u8 *src = (u8 *)srcp;
    s32 code;

    while ((code = *src) != 0) {
        if (code >= 0x80) {
#ifdef VERSION_F2_PAL
            code = src[1] << 8;
            src += 2;
            code += *src++;
#else
            code = (src[1] << 8) + src[2];
            src += 3;
#endif
            code = utf8_kana_to_sjis(code);
            dst[0] = code >> 8;
            dst[1] = code;
            dst += 2;
        } else {
            *dst = code;
            src++;
            dst++;
        }
    }
    *dst = 0;
}

/* sjis_kana_to_utf8: Shift-JIS text kana to UTF 8.
   The last two bytes of the UTF-8 kana for a Shift-JIS kana.
   File 1 JP/US + File 2 only.
   Both games. */
static inline u16 sjis_kana_to_utf8(u16 code) {
    if (code >= 0x829F && code < 0x82DE) {
        code -= 0x11E;
    } else if (code >= 0x82DE && code < 0x82F2) {
        code -= 0x5E;
    } else if (code >= 0x8340 && code < 0x835F) {
        code -= 0x9F;
    } else if (code >= 0x835F && code < 0x837F) {
        code += 0x21;
    } else if (code >= 0x8380 && code < 0x8397) {
        code += 0x20;
    } else {
        code = 0x83BC;
    }
    return code;
}

/* Copies src to dst, turning Shift-JIS kana into UTF-8, and cuts the result off before it reaches 256 bytes.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 yn_sjis_to_utf8
void yn_sjis_to_utf8(char *dstp, char *srcp) {
    u8 *dst = (u8 *)dstp;
    u8 *src = (u8 *)srcp;
    s32 n = 0;
    s32 code;

    while ((code = *src) != 0) {
        if (code >= 0x80) {
            if (n >= 0xFD) {
                break;
            }
            code = ((code & 0xFF) << 8) + src[1];
            src += 2;
            code = sjis_kana_to_utf8(code);
            dst[0] = 0xE3;
            n += 3;
            dst[1] = code >> 8;
#ifdef VERSION_F2_PAL
            dst += 2;
            *dst++ = code;
#else
            dst[2] = code;
            dst += 3;
#endif
        } else {
            if (n >= 0xFF) {
                break;
            }
            *dst = code;
            src++;
            dst++;
            n++;
        }
    }
    *dst = 0;
}

/* Stops and unloads a module.
   File 1 JP/US + File 2 only.
   Both games. */
s32 unload_iop_module(s32 id) {
    s32 ret;
    s32 result;

    while ((ret = sceSifStopModule(id, 0, 0, &result)) < 0) {
        YN_WAIT7();
    }
    if (0 <= ret) {
        while ((ret = sceSifUnloadModule(id)) < 0) {
            YN_WAIT7();
        }
    }
    return ret;
}

/* load_iop_module: load second processor (IOP) module.
   Loads a module, starting it too when result is given; tries == 0 retries for ever.
   File 1 JP/US + File 2 only.
   Both games. */
s32 load_iop_module(char *path, s32 argLen, char *args, s32 *result, s32 tries) {
    s32 ret;
    s32 i;

    if (result == 0) {
        if (tries == 0) {
            while ((ret = sceSifLoadModule(path, argLen, args)) < 0) {
                YN_WAIT7();
            }
        } else {
            for (i = 0; i < tries; i++) {
                ret = sceSifLoadModule(path, argLen, args);
                if (0 <= ret) {
                    return ret;
                }
                YN_WAIT7();
            }
        }
    } else {
        if (tries == 0) {
            while ((ret = sceSifLoadStartModule(path, argLen, args, result)) < 0) {
                YN_WAIT7();
            }
        } else {
            for (i = 0; i < tries; i++) {
                ret = sceSifLoadStartModule(path, argLen, args, result);
                if (0 <= ret) {
                    return ret;
                }
                YN_WAIT7();
            }
        }
    }
    return ret;
}

/* Sets how the settings screens start (mode), resets their step and makes font 1 active. The name is from the game's
   symbols; no font is chosen by the value.
   File 1 JP/US + File 2 only.
   Both games. */
s32 set_yn_font(s32 value) {
    D_0023C22C = value;
    gNetSettingsStep = 0;
    func_001B5F30();
    set_active_font_render_flag(1);
    return 0;
}

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

char D_005FB358[] = "*";
