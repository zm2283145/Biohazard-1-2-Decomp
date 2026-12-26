#ifdef UPSTREAM_F2_PORT
#ifndef NET_STATE_H
#define NET_STATE_H

#include "capcom/types_4.h"

/* The numbers the CpInet layer keeps in its state words and the device table: kept apart from net_tcp.h so that
   the small CpInet files can use them without its declarations. */

/* NetDevice.type. */
#define NET_DEV_ETHERNET 1          /* a LAN adaptor (AN986, LANEGG or SMAP driver) */
#define NET_DEV_MODEM 2             /* a modem, through PPP */
#define NET_DEV_PPP_OTHER 3         /* another PPP device: DeviceLoadDriver loads OSTMDM or the device glue and its driver */

/* NetDevice.driver for an Ethernet device: which IRX drives it. */
#define NET_DRV_AN986 1
#define NET_DRV_SMAP 5              /* the network adaptor */
#define NET_DRV_LANEGG 6

/* NetDevice.driver for a modem: the numbers are the modem's own, and 5 is another modem here than for Ethernet. */
#define NET_MODEM_CXTMDM 2          /* a Conexant modem */
#define NET_MODEM_OSTMDM 4          /* an OnlineStation (Suntac) modem */
#define NET_MODEM_CXTMDM_B 5        /* a second Conexant kind: the same dial script as NET_MODEM_CXTMDM */
#define NET_MODEM_ATERMAS 7         /* NEC Aterm (ATERMAS driver), through the device glue */
#define NET_MODEM_ATERMCS 8         /* NEC Aterm (ATERMCS driver) */
#define NET_MODEM_MINIJPS2 9        /* the MINIJPS2 driver */

/* Inet_interface_status: the interface's state, which CpInetInterfaceGetStatus returns */
#define NET_IF_DOWN 0               /* CpInetTerminate, CpInetTcpTerminate */
#define NET_IF_UP 1                 /* CpInetTcpInitialize */
#define NET_IF_CONNECTING 2         /* CpInetPppStart, CpInetNdgStart */
#define NET_IF_CONNECTED 3          /* CpInetPppIfUp, CpInetNdgIfUp */
#define NET_IF_CLOSED 4             /* CpInetPppIfDown, CpInetNdgIfDown */
#define NET_IF_STOPPING 5           /* CpInetPppFinish, CpInetNdgFinish */

/* Inet_interface_problem_status: why CpInetInterfaceProblem saw the connection fail */
#define NET_IF_ERR_QUERY 1          /* the DHCP or PPP status query failed */
#define NET_IF_ERR_LINK_LOST 2      /* a device change, or the PPP phase no longer up */

/* Initialized_flags's flags: which parts are started, so that each is stopped once */
#define NET_STARTED_IF 0            /* CpInetTcpInitialize, CpInetTcpTerminate */
#define NET_STARTED_PPP 1           /* CpInetPppInitialize, CpInetPppCleanup */
#define NET_STARTED_ETH 2           /* CpInetNdgInitialize, CpInetNdgCleanup */
#define NET_STARTED_CONNECTED 3     /* connected, until closed */
#define NET_STARTED_DNS 4           /* CpInetDnsInitialize, CpInetDnsDispose */
#define NET_STARTED_ROUTE 5         /* CpInetRouteAdd, CpInetRouteDel */
#define NET_STARTED_DHCP 6          /* CpInetDhcpInitialize, CpInetDhcpDispose */
#define NET_STARTED_COUNT 7

/* A network device (28 bytes): an entry of the list of attached devices (35 entries, cleared to 255 when no device
   is in use), of the tables of known modems and Ethernet adaptors, and the device in use. set_device_no copies the
   type, driver and names from the known device whose vendor and product ids match the IOP's answer. */
typedef struct NetDevice {
    s32 type;                   /* 0x00: NET_DEV_*; -1: unused */
    s32 driver;                 /* 0x04: NET_DRV_* for Ethernet, NET_MODEM_* for a modem */
    s32 vendorId;               /* 0x08: matched against the IOP's answer */
    s32 productId;              /* 0x0C: the same */
    s32 status;                 /* 0x10: from the IOP; then the id of a changed Ethernet device (-1: none) or the modem's USB device id */
    char *vendor;               /* 0x14 */
    char *product;              /* 0x18 */
} NetDevice;

/* The device table: 32 slots for USB devices, then three more; the last holds Sony's network adaptor when its
   module is loaded. */
#define NET_DEV_COUNT 35
#define NET_DEV_SCE_SLOT 34

/* The buffer of the calls to the IOP's USB device searcher (64 bytes, sent and received): the command's argument
   goes in word 0; the answer is the device count, or for one place its vendor id, product id, an unused word and
   its status in words 0-3 (vendor -1: nothing there). */
extern u32 SifRpcWork_buf[16];

#endif

#else
#ifndef NET_STATE_H
#define NET_STATE_H

#include "capcom/types_4.h"

/* The numbers the CpInet layer keeps in its state words and the device table: kept apart from net_tcp.h so that
   the small CpInet files can use them without its declarations. */

/* NetDevice.type. */
#define NET_DEV_ETHERNET 1          /* a LAN adaptor (AN986, LANEGG or SMAP driver) */
#define NET_DEV_MODEM 2             /* a modem, through PPP */
#define NET_DEV_PPP_OTHER 3         /* another PPP device: DeviceLoadDriver loads OSTMDM or the device glue and its driver */

/* NetDevice.driver for an Ethernet device: which IRX drives it. */
#define NET_DRV_AN986 1
#define NET_DRV_SMAP 5              /* the network adaptor */
#define NET_DRV_LANEGG 6

/* NetDevice.driver for a modem: the numbers are the modem's own, and 5 means another modem here than for Ethernet. */
#define NET_MODEM_CXTMDM 2          /* a Conexant modem */
#define NET_MODEM_OSTMDM 4          /* an OnlineStation (Suntac) modem */
#define NET_MODEM_CXTMDM_B 5        /* a second Conexant kind: the same dial script as NET_MODEM_CXTMDM */
#define NET_MODEM_ATERMAS 7         /* NEC Aterm (ATERMAS driver), through the device glue */
#define NET_MODEM_ATERMCS 8         /* NEC Aterm (ATERMCS driver) */
#define NET_MODEM_MINIJPS2 9        /* the MINIJPS2 driver */

/* Inet_interface_status: the interface's state, which CpInetInterfaceGetStatus returns */
#define NET_IF_DOWN 0               /* CpInetTerminate, CpInetTcpTerminate */
#define NET_IF_UP 1                 /* CpInetTcpInitialize */
#define NET_IF_CONNECTING 2         /* CpInetPppStart, CpInetNdgStart */
#define NET_IF_CONNECTED 3          /* CpInetPppIfUp, CpInetNdgIfUp */
#define NET_IF_CLOSED 4             /* CpInetPppIfDown, CpInetNdgIfDown */
#define NET_IF_STOPPING 5           /* CpInetPppFinish, CpInetNdgFinish */

/* Inet_interface_problem_status: why CpInetInterfaceProblem saw the connection fail */
#define NET_IF_ERR_QUERY 1          /* the DHCP or PPP status query failed */
#define NET_IF_ERR_LINK_LOST 2      /* a device change, or the PPP phase no longer up */

/* Initialized_flags's flags: which parts are started, so that each is stopped once */
#define NET_STARTED_IF 0            /* CpInetTcpInitialize, CpInetTcpTerminate */
#define NET_STARTED_PPP 1           /* CpInetPppInitialize, CpInetPppCleanup */
#define NET_STARTED_ETH 2           /* CpInetNdgInitialize, CpInetNdgCleanup */
#define NET_STARTED_CONNECTED 3     /* connected, until closed */
#define NET_STARTED_DNS 4           /* CpInetDnsInitialize, CpInetDnsDispose */
#define NET_STARTED_ROUTE 5         /* CpInetRouteAdd, CpInetRouteDel */
#define NET_STARTED_DHCP 6          /* CpInetDhcpInitialize, CpInetDhcpDispose */
#define NET_STARTED_COUNT 7

/* A network device (28 bytes): an entry of the list of attached devices (35 entries, cleared to 255 when no device
   is in use), of the tables of known modems and Ethernet adaptors, and the device in use. set_device_no copies the
   type, driver and names from the known device whose vendor and product ids match the IOP's answer. */
typedef struct NetDevice {
    s32 type;                   /* 0x00: NET_DEV_*; -1: unused */
    s32 driver;                 /* 0x04: NET_DRV_* for Ethernet, NET_MODEM_* for a modem */
    s32 vendorId;               /* 0x08: matched against the IOP's answer */
    s32 productId;              /* 0x0C: the same */
    s32 status;                 /* 0x10: from the IOP; then the id of a changed Ethernet device (-1: none) or the modem's USB device id */
    char *vendor;               /* 0x14 */
    char *product;              /* 0x18 */
} NetDevice;

/* The device table: 32 slots for USB devices, then three more; the last holds Sony's network adaptor when its
   module is loaded. */
#define NET_DEV_COUNT 35
#define NET_DEV_SCE_SLOT 34

#endif

#endif
