// cc: ee-gcc2.9-991111 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > sony > libusbkb > libusbkb.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/libusbkb.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define data_001CE5D8 semaid_rpc
#define data_001E41C0 USBKB
#define data_001E4260 cdUsbKeybd
#define data_001E42C0 SDATA
#define data_001E4300 RDATA
#define func_001BEF28 rpccall_end

typedef unsigned int u_int;

typedef unsigned short u_short;

typedef unsigned char u_char;

typedef void (*sceSifEndFunc)(void *);

typedef struct {
	void *paddr;
	u_int pid;
	int tid;
	u_int mode;
	u_int command;
	void *buff;
	void *cbuff;
	sceSifEndFunc func;
	void *para;
	void *serve;
} sceSifClientData;

typedef struct {
	int rep;			/* 0x00 (0x10): the key-repeat state: 1 or 2 while one repeats */
	int tick;			/* 0x04 (0x14): vblanks, counted by the INTC 3 handler */
	int sta;			/* 0x08 (0x18): the repeat's start, SetRepeat's */
	int interval;			/* 0x0C (0x1C): and its interval */
	u_short last;			/* 0x10 (0x20): the last key read, the one that repeats */
	u_short buf[4];			/* 0x12 (0x22): the key-code ring */
	int wp;				/* 0x1C (0x2C): its write position */
	int rp;				/* 0x20 (0x30): its read position */
	int n;				/* 0x24 (0x34): the codes in it */
} UsbKbRing;

typedef struct {
	int ledmode;			/* 0x00: SetLEDMode's */
	int codetype;			/* 0x04: SetCodeType's (< 2) */
	int arrange;			/* 0x08: SetArrangement's (< 3) */
	int rmode;			/* 0x0C: SetReadMode's (< 2) */
	UsbKbRing r;			/* 0x10: reached through its own pointer (addiu 16) */
} UsbKbDev;

typedef struct {
	u_int led;			/* 0x00 */
	u_int mkey;			/* 0x04: the modifier keys */
	int len;			/* 0x08: the codes */
	u_short keycode[62];		/* 0x0C */
} UsbKbData;

typedef struct {
	int max;			/* 0x00: keyboards the IOP side serves */
	UsbKbDev *dev;			/* 0x04 */
	UsbKbData old;			/* 0x08: the last packet read (packet-mode off) */
	int cmd;			/* 0x90: the pending command */
	int no;				/* 0x94 */
	void *result;			/* 0x98 */
	int intc;			/* 0x9C */
} UsbKbState;

typedef struct {
	int max_connect;
	int now_connect;
	u_char status[127];
} UsbKbInfo;

extern UsbKbState data_001E41C0;

extern sceSifClientData data_001E4260;

extern u_char data_001E42C0[16];

extern u_char data_001E4300[144];

extern int data_001CE5D8;

extern int WaitSema(int);

extern int scePrintf(const char *, ...);

extern int sceSifCallRpc(sceSifClientData *, u_int, u_int, void *, int, void *, int, sceSifEndFunc, void *);

extern int DeleteSema(int);

extern int RemoveIntcHandler(int, int);

extern int DisableIntc(int);

extern int DIntr(void);

extern int EIntr(void);

void func_001BEF28(void *);

const char D_00238D98[] = "libusbkb.a : RemoveIntcHandler() --> error\n";

const char D_00238DC8[] = "libusbkb.a : DeleteSema() --> error\n";

// src: SOCOM2 src/lib/sdk/libusbkb.c sceUsbKbEnd
int sceUsbKbEnd(void)  {
	int err = 0;
	int intr, ret;

	intr = DIntr();
	ret = RemoveIntcHandler(3, data_001E41C0.intc);
	if (ret == 0)
		DisableIntc(3);
	if (intr)
		EIntr();
	if (ret < 0) {
		err = 1;
		scePrintf(D_00238D98 /* "libusbkb.a : RemoveIntcHandler() --> error\n" */);
	}
	if (data_001CE5D8 != -1) {
		if (DeleteSema(data_001CE5D8) < 0) {
			err++;
			scePrintf(D_00238DC8 /* "libusbkb.a : DeleteSema() --> error\n" */);
		} else
			data_001CE5D8 = -1;
	}
	if (err)
		return -1;
	return 0;
}

const char D_00238DF0[] = "sceUsbKbGetInfo: sceSifCallRpc -> %d\n";

// src: SOCOM2 src/lib/sdk/libusbkb.c sceUsbKbGetInfo
int sceUsbKbGetInfo(UsbKbInfo *info)  {
	int ret;

	if (data_001CE5D8 == -1)
		return -1;
	WaitSema(data_001CE5D8);
	if ((ret = sceSifCallRpc(&data_001E4260, 1, 1, data_001E42C0, 16, data_001E4300, 144,
	                         func_001BEF28, 0)) != 0) {
		scePrintf(D_00238DF0 /* "sceUsbKbGetInfo: sceSifCallRpc -> %d\n" */, ret);
		return -2;
	}
	data_001E41C0.cmd = 1;
	data_001E41C0.result = info;
	return 0;
}

const char D_00238E18[] = "sceUsbKbRead: sceSifCallRpc -> %d\n";

// src: SOCOM2 src/lib/sdk/libusbkb.c sceUsbKbRead
int sceUsbKbRead(u_int no, void *data)  {
	int ret;

	if (data_001CE5D8 == -1)
		return -1;
	if (no >= data_001E41C0.max)
		return -11;
	data_001E42C0[0] = no;
	WaitSema(data_001CE5D8);
	if ((ret = sceSifCallRpc(&data_001E4260, 2, 1, data_001E42C0, 16, data_001E4300, 80,
	                         func_001BEF28, 0)) != 0) {
		scePrintf(D_00238E18 /* "sceUsbKbRead: sceSifCallRpc -> %d\n" */, ret);
		return -2;
	}
	data_001E41C0.cmd = 2;
	data_001E41C0.no = no;
	data_001E41C0.result = data;
	return 0;
}

const char D_00238E40[] = "sceUsbKbGetLocation: sceSifCallRpc -> %d\n";

// src: SOCOM2 src/lib/sdk/libusbkb.c sceUsbKbGetLocation
int sceUsbKbGetLocation(int no, void *location)  {
	int ret;

	if (data_001CE5D8 == -1)
		return -1;
	if (no >= data_001E41C0.max)
		return -11;
	data_001E42C0[0] = no;
	WaitSema(data_001CE5D8);
	if ((ret = sceSifCallRpc(&data_001E4260, 3, 1, data_001E42C0, 16, data_001E4300, 16,
	                         func_001BEF28, 0)) != 0) {
		scePrintf(D_00238E40 /* "sceUsbKbGetLocation: sceSifCallRpc -> %d\n" */, ret);
		return -2;
	}
	data_001E41C0.cmd = 3;
	data_001E41C0.no = no;
	data_001E41C0.result = location;
	return 0;
}

const char D_00238E70[] = "sceUsbKbSetLEDStatus: sceSifCallRpc -> %d\n";

// src: SOCOM2 src/lib/sdk/libusbkb.c sceUsbKbSetLEDStatus
int sceUsbKbSetLEDStatus(int no, u_char led)  {
	int ret;

	if (data_001CE5D8 == -1)
		return -1;
	if (no >= data_001E41C0.max)
		return -11;
	data_001E42C0[0] = no;
	data_001E42C0[1] = led;
	WaitSema(data_001CE5D8);
	if ((ret = sceSifCallRpc(&data_001E4260, 4, 1, data_001E42C0, 16, data_001E4300, 16,
	                         func_001BEF28, 0)) != 0) {
		scePrintf(D_00238E70 /* "sceUsbKbSetLEDStatus: sceSifCallRpc -> %d\n" */, ret);
		return -2;
	}
	data_001E41C0.cmd = 4;
	data_001E41C0.no = no;
	data_001E41C0.result = 0;
	return 0;
}

const char D_00238EA0[] = "sceUsbKbSetLEDMode: sceSifCallRpc -> %d\n";

// src: SOCOM2 src/lib/sdk/libusbkb.c sceUsbKbSetLEDMode
int sceUsbKbSetLEDMode(int no, u_int mode)  {
	int ret;

	if (data_001CE5D8 == -1)
		return -1;
	if (no >= data_001E41C0.max)
		return -11;
	if (mode >= 3)
		return -12;
	data_001E41C0.dev[no].ledmode = mode;
	data_001E42C0[0] = no;
	data_001E42C0[1] = mode;
	WaitSema(data_001CE5D8);
	if ((ret = sceSifCallRpc(&data_001E4260, 5, 1, data_001E42C0, 16, data_001E4300, 16,
	                         func_001BEF28, 0)) != 0) {
		scePrintf(D_00238EA0 /* "sceUsbKbSetLEDMode: sceSifCallRpc -> %d\n" */, ret);
		return -2;
	}
	data_001E41C0.cmd = 5;
	data_001E41C0.no = no;
	data_001E41C0.result = 0;
	return 0;
}

void func_001BEF28(void *p);

#ifdef VERSION_F2
unsigned int __tbl_semaid_rpc_f2_0[2] __asm__("semaid_rpc") __attribute__((section(".data.semaid_rpc"))) = {
    0xFFFFFFFFU, 0x00000000U,
};
#else
unsigned int __tbl_semaid_rpc_f1_0[18] __asm__("semaid_rpc") __attribute__((section(".data.semaid_rpc"))) = {
    0xFFFFFFFFU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};
#endif
