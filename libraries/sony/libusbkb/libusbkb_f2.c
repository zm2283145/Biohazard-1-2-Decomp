// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libusbkb > libusbkb_f2.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/libusbkb.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define data_001E41C0 USBKB

typedef unsigned int u_int;

typedef unsigned short u_short;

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

extern UsbKbState data_001E41C0;

/* Sets which kind of key codes a keyboard returns: -11 for a keyboard that does not exist, -12 for an unknown
   kind, else 0. */
// src: SOCOM2 src/lib/sdk/libusbkb.c sceUsbKbSetCodeType
int sceUsbKbSetCodeType(int no, u_int type)  {
	if (no >= data_001E41C0.max)
		return -11;
	if (type >= 2)
		return -12;
	data_001E41C0.dev[no].codetype = type;
	return 0;
}
