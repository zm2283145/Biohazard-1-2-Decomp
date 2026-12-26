/* Declarations for Sony's network settings library (libnetcnfif): the request numbers its driver answers and the
   record it keeps for reading memory cards. The driver, netcnfif.irx, runs on the console's second processor (the
   IOP). The library sends it numbered requests and collects the answers; the online menus use it to list, load, save
   and delete the player's saved connection settings.
   Each request is named after the function that sends it (libraries/sony/libnetcnfif and libraries/sony/netgui).
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifndef SDK_LIBNETCNFIF_H
#define SDK_LIBNETCNFIF_H

/* The driver's service number: sceNetcnfifSetup connects to it, and the library's own card service (the job that
   reads memory cards for the driver) answers under the same number. */
#define NETCNFIF_SERVICE 0x80001101

/* netcnfif_driver, declared by each request file: the connection record to the driver (a sceSifClientData).
   sceNetcnfifSetup fills it in when it connects, and every request is sent through it. Name: worked out from what it
   is. */

/* The request numbers, sent with sce_call_rpc or sceSifCallRpc. */
#define NETCNFIF_REQ_GET_COUNT              0   /* sceNetcnfifGetCount: how many saved settings of one kind */
#define NETCNFIF_REQ_GET_LIST               1   /* sceNetcnfifGetList: the list of saved settings */
#define NETCNFIF_REQ_LOAD_ENTRY             2   /* sceNetcnfifLoadEntry: load one saved setting */
#define NETCNFIF_REQ_ADD_ENTRY              3   /* sceNetcnfifAddEntry: save a new setting */
#define NETCNFIF_REQ_EDIT_ENTRY             4   /* sceNetcnfifEditEntry: change a saved setting */
#define NETCNFIF_REQ_DELETE_ENTRY           5   /* sceNetcnfifDeleteEntry: delete a saved setting */
#define NETCNFIF_REQ_SET_LATEST_ENTRY       6   /* sceNetcnfifSetLatestEntry: mark a setting as the last one used */
#define NETCNFIF_REQ_DELETE_ALL             7   /* sceNetcnfifDeleteAll: delete every saved setting */
#define NETCNFIF_REQ_CHECK_CAPACITY         8   /* sceNetcnfifCheckCapacity: is there room on the card */
#define NETCNFIF_REQ_CHECK_ADDITIONAL_AT    9   /* sceNetcnfifCheckAdditionalAT: check a modem's extra commands */
#define NETCNFIF_REQ_CHECK_SPECIAL_PROVIDER 10  /* sceNetcnfifCheckSpecialProvider */
#define NETCNFIF_REQ_START_CARD_SERVICE     11  /* sceNetcnfifCreateCallbackThread: the card service is ready */
#define NETCNFIF_REQ_STOP_CARD_SERVICE      15  /* sceNetcnfifDeleteCallbackThread: the card service stops */
#define NETCNFIF_REQ_GET_ADDR               100 /* sceNetcnfifGetAddr: where the driver keeps its settings copy */
#define NETCNFIF_REQ_ALLOC_WORKAREA         101 /* sceNetcnfifAllocWorkarea: give the driver memory to work in */
#define NETCNFIF_REQ_FREE_WORKAREA          102 /* sceNetcnfifFreeWorkarea: take that memory back */
#define NETCNFIF_REQ_SET_ENV                103 /* sceNetcnfifSetEnv: make the loaded settings the ones in use */

/* The request area `buf` (0x310 bytes): what each request sends the driver. The driver writes its answer back into
   the same memory, and sceNetcnfifGetResult copies it out. */
typedef struct NetcnfifRequest {
    int data;           /* 0x000: a number the request carries (sceNetcnfifGetList: how many entries fit) */
    int noDecode;       /* 0x004: a copy of _f_no_decode: 1 reads settings files as they are, without unscrambling */
    int type;           /* 0x008: which kind of setting (a provider's or a network device's) */
    int addr;           /* 0x00C: where in memory the driver puts what it sends back */
    char fname[0x100];  /* 0x010: the settings file's name */
    char name[0x100];   /* 0x110: the setting's name */
    char name2[0x100];  /* 0x210: a second setting name (sceNetcnfifEditEntry's new name) */
} NetcnfifRequest; /* each request file declares the area itself: extern NetcnfifRequest buf; */

/* One saved connection setting, as the driver loads it (Sony's sceNetcnfifData_t, 0x1340 = 4,928 bytes):
   sceNetcnfifDataInit fills in its defaults and sceNetcnfifDataDump prints it. The texts are the network's names
   and numbers; "ifc" is the internet provider's part, "dev" the network device's (modem or network adapter). */
typedef struct NetcnfData {
    char attachIfc[0x100];       /* 0x000: the provider part's name */
    char attachDev[0x100];       /* 0x100: the device part's name */
    char dhcpHostname[0x100];    /* 0x200: the name the console gives itself when it asks for an address */
    char address[0x100];         /* 0x300: the console's network address, when fixed */
    char netmask[0x100];         /* 0x400 */
    char gateway[0x100];         /* 0x500: the machine the console sends outside traffic through */
    char dns1Address[0x100];     /* 0x600: the first name server (turns site names into addresses) */
    char dns2Address[0x100];     /* 0x700: the second */
    char phoneNumbers[3][0x100]; /* 0x800: up to three numbers to dial (modem) */
    char authName[0x100];        /* 0xB00: the user name for the provider */
    char authKey[0x100];         /* 0xC00: the password */
    char peerName[0x100];        /* 0xD00 */
    char vendor[0x100];          /* 0xE00: the device's maker */
    char product[0x100];         /* 0xF00: the device's model */
    char chatAdditional[0x100];  /* 0x1000: extra modem commands (sceNetcnfifCheckAdditionalAT checks them) */
    char outsideNumber[0x100];   /* 0x1100: the number dialled first to reach an outside line */
    char outsideDelay[0x100];    /* 0x1200: the pause after it */
    int ifcType;                 /* 0x1300: from here on, numbered choices; -1 is "not chosen" */
    int mtu;                     /* 0x1304: the largest block the network takes at once */
    int ifcIdleTimeout;          /* 0x1308: hang up after this long idle (provider) */
    int devType;                 /* 0x130C: the kind of device */
    int phyConfig;               /* 0x1310: the network adapter's line speed setting */
    int dialingType;             /* 0x1314: tone or pulse dialling */
    int devIdleTimeout;          /* 0x1318: hang up after this long idle (device) */
    int p0;                      /* 0x131C */
    unsigned char dhcp;          /* 0x1320: from here on, one-byte switches; 0xFF is "not chosen" */
    unsigned char dns1Nego;      /* 0x1321 */
    unsigned char dns2Nego;      /* 0x1322 */
    unsigned char fAuth;         /* 0x1323 */
    unsigned char auth;          /* 0x1324 */
    unsigned char pppoe;         /* 0x1325: the network adapter's broadband sign-in (PPPoE) */
    unsigned char prcNego;       /* 0x1326 */
    unsigned char accNego;       /* 0x1327 */
    unsigned char accmNego;      /* 0x1328 */
    unsigned char p1[3];
    int p4[5];                   /* 0x132C */
} NetcnfData;

/* The library's record of its memory card connection (the "socket": an open line to one card). The driver reads
   settings files through it (my_open, my_read, my_close). The first 16 bytes are what sceMc2CreateSocket is given
   (the order of include/sdk/libmc2.h's Mc2SocketParam). */
typedef struct NetcnfifCardLink {
    int flag;    /* 0x00: the options word handed to sceMc2CreateSocket; create_mc2_socket sets 2 */
    int port;    /* 0x04: the card port the library opened itself, 2 or 3; -1 when it opened none */
    int slot;    /* 0x08: the slot of that port, always 0 */
    int pad[5];  /* 0x0C: not used here */
    int socket;  /* 0x20: the open connection's number, the library's own or one the game had open */
    int users;   /* 0x24: how many opened files use the connection; it closes at 0 */
} NetcnfifCardLink; /* 0x28 bytes */

extern NetcnfifCardLink netcnfif_card_link;
extern int netcnfif_card_socket; /* the same word as netcnfif_card_link.socket, under its own name in the game */

#endif
