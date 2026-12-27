// cc: ee-gcc2.9-991111 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > sony > libusbkb > libusbkb_1.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/libusbkb.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define data_001CE5D8 semaid_rpc
#define data_001E41C0 USBKB
#define data_001E4260 cdUsbKeybd
#define data_001E4390 KeybdAtrb
#define func_001BF600 vblank_e_handler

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

extern int data_001CE5D8;

extern int scePrintf(const char *, ...);

extern struct SemaParam {
	int currentCount;
	int maxCount;
	int initCount;
	int numWaitThreads;
	u_int attr;
	u_int option;
};

extern int sceSifInitRpc(int);

extern int sceSifBindRpc(sceSifClientData *, u_int, int);

extern int CreateSema(struct SemaParam *);

extern int DeleteSema(int);

extern int AddIntcHandler(int, int (*)(int), int);

extern int EnableIntc(int);

extern int sceUsbKbSync(int mode, int *result);

int func_001BF600(int);

extern UsbKbDev data_001E4390[];

char D_00238D60[24] = "libusbkb : bind errr\n";

char D_00238D78[32] = "libusbkb : CreateSema Error\n";

// src: SOCOM2 src/lib/sdk/libusbkb.c sceUsbKbInit
int sceUsbKbInit(int *max)  {
	UsbKbInfo info;
	struct SemaParam sema;
	int result;
	u_int i;

	sceSifInitRpc(0);
	while (1) {
		if (sceSifBindRpc(&data_001E4260, 0x80000211, 0) < 0) {
			scePrintf(D_00238D60 /* "libusbkb : bind errr\n" */);
			return -1;
		}
		if (data_001E4260.serve != 0)
			break;
		i = 0x10000;
		while (i--)
			;
	}
	sema.initCount = 1;
	sema.maxCount = 1;
	if ((data_001CE5D8 = CreateSema(&sema)) == -1) {
		scePrintf(D_00238D78 /* "libusbkb : CreateSema Error\n" */);
		return -1;
	}
	if (sceUsbKbGetInfo(&info) != 0) {
		DeleteSema(data_001CE5D8);
		data_001CE5D8 = -1;
		return -1;
	}
	sceUsbKbSync(0, &result);
	if (result != 0) {
		DeleteSema(data_001CE5D8);
		data_001CE5D8 = -1;
		return -1;
	}
	if (info.max_connect <= 0) {
		DeleteSema(data_001CE5D8);
		data_001CE5D8 = -1;
		return -1;
	}
	if (info.max_connect >= 128) {
		DeleteSema(data_001CE5D8);
		data_001CE5D8 = -1;
		return -1;
	}
	data_001E41C0.max = info.max_connect;
	*max = info.max_connect;
	data_001E41C0.dev = data_001E4390;
	if (data_001E41C0.dev == 0) {
		DeleteSema(data_001CE5D8);
		data_001CE5D8 = -1;
		return -1;
	}
	for (i = 0; i < info.max_connect; i++) {
		data_001E41C0.dev[i].ledmode = 1;
		data_001E41C0.dev[i].codetype = 1;
		data_001E41C0.dev[i].arrange = 1;
		data_001E41C0.dev[i].rmode = 0;
		data_001E41C0.dev[i].r.rep = 0;
		data_001E41C0.dev[i].r.tick = 0;
		data_001E41C0.dev[i].r.sta = 0;
		data_001E41C0.dev[i].r.interval = 0;
		data_001E41C0.dev[i].r.last = 0;
		data_001E41C0.dev[i].r.wp = 0;
		data_001E41C0.dev[i].r.rp = 0;
		data_001E41C0.dev[i].r.n = 0;
	}
	data_001E41C0.old.len = 0;
	if ((data_001E41C0.intc = AddIntcHandler(3, func_001BF600, -1)) < 0) {
		DeleteSema(data_001CE5D8);
		data_001CE5D8 = -1;
		return -1;
	}
	EnableIntc(3);
	return 0;
}

int sceUsbKbGetInfo(UsbKbInfo *info);

int sceUsbKbSync(int mode, int *result);

int func_001BF600(int ca);
