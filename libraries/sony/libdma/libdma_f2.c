// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libdma > libdma_f2.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/libdma.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define data_001D0870 ststbl

typedef unsigned int u_int;

typedef unsigned short u_short;

typedef unsigned char u_char;

typedef struct {
	unsigned DIR: 1;	/* direction */
	unsigned p0: 1;
	unsigned MOD: 2;	/* mode */
	unsigned ASP: 2;	/* address stack pointer */
	unsigned TTE: 1;	/* tag transfer enable */
	unsigned TIE: 1;	/* tag interrupt enable */
	unsigned STR: 1;	/* start */
	unsigned p1: 7;
	unsigned TAG: 16;
} tD_CHCR;

typedef struct {
	tD_CHCR chcr;	u_int p0[3];		/* channel control */
	void *madr;	u_int p1[3];		/* memory address */
	u_int qwc;	u_int p2[3];		/* transfer count */
	void *tadr;	u_int p3[3];		/* tag address */
	void *as0;	u_int p4[3];		/* address stack */
	void *as1;	u_int p5[3];
	u_int p6[4];
	u_int p7[4];
	void *sadr;	u_int p8[3];		/* scratchpad address */
} sceDmaChan;

typedef struct {
	u_char sts;		/* stall source */
	u_char std;		/* stall drain */
	u_char mfd;		/* MFIFO drain */
	u_char rcycle;		/* release cycle */
	u_short express;	/* express channel */
	u_short notify;		/* notify channel */
	u_short sqwc;		/* tag skip quad word count */
	u_short tqwc;		/* tag transfer quad word count */
	void *rbadr;		/* ring buffer address */
	u_int rbmsk;		/* ring buffer mask */
} sceDmaEnv;

#define D_CTRL		((volatile u_int *)0x1000E000)
#define D_PCR		((volatile u_int *)0x1000E020)
#define D_SQWC		((volatile u_int *)0x1000E030)
#define D_RBSR		((volatile u_int *)0x1000E040)
#define D_RBOR		((volatile u_int *)0x1000E050)
#define D_ENABLER	((volatile u_int *)0x1000F520)
#define D_ENABLEW	((volatile u_int *)0x1000F590)

extern int scePrintf(const char *fmt, ...);

extern int DIntr(void);

extern int EIntr(void);

u_int sceDmaPause(sceDmaChan *d);

extern u_char data_001D0870[10];

extern u_char stdtbl[10];

extern u_char mfdtbl[10];

extern sceDmaEnv sceDmaCurrentEnv;

void WaitDma(sceDmaChan *d);

extern char D_00219378[];

/* Waits until a DMA channel has passed an address; after n rounds (0: 0x1000000) it prints a message and pauses
   the channel. */
// src: SOCOM2 src/lib/sdk/libdma.c WatchDma
void WatchDma(sceDmaChan *d, void *addr, int n)  {
	int i = n ? n : 0x1000000;

	while (*(volatile u_int *)&d->madr < (u_int)addr) {
		if (--i < 0) {
			scePrintf(D_00219378 /* "libdma: sync timeout\n" */);
			sceDmaPause(d);
		}
	}
}

/* Turns a pointer into a DMA address: one to the scratchpad gets the SPR bit. */
// src: SOCOM2 src/lib/sdk/libdma.c CheckAddress
void *CheckAddress(void *addr)  {
	u_int a = (u_int)addr;

	if ((a >> 28) == 7) {
		/* match: in two statements; one expression uses other registers. */
		a &= 0x0FFFFFFF;
		a |= 0x80000000;
	}
	return (void *)a;
}

/* Checks a DMA environment and sets the DMA controller to it; returns 0, or -1 to -4 for the first setting out of
   range. */
// src: SOCOM2 src/lib/sdk/libdma.c sceDmaPutEnv
int sceDmaPutEnv(sceDmaEnv *env)  {
	u_int ctrl = *D_CTRL;
	u_int pcr = *D_PCR;
	u_int sqwc = *D_SQWC;
	u_int rbor = *D_RBOR;
	u_int rbsr = *D_RBSR;

	if (env->sts >= 10)
		return -1;
	if (env->std >= 10)
		return -2;
	if (env->mfd >= 10)
		return -3;
	if (env->rcycle >= 7)
		return -4;
	ctrl = (ctrl & ~0x30) | (data_001D0870[env->sts] << 4);
	ctrl = (ctrl & ~0xc0) | (stdtbl[env->std] << 6);
	ctrl = (ctrl & ~0x0c) | (mfdtbl[env->mfd] << 2);
	if (env->rcycle) {
		ctrl |= 2;
		ctrl = (ctrl & ~0x300) | ((env->rcycle - 1) << 8);
	} else
		ctrl &= ~2;
	pcr = (env->express << 16) | env->notify;
	sqwc = (env->tqwc << 16) | env->sqwc;
	rbor = (u_int)env->rbadr;
	rbsr = env->rbmsk;
	*D_CTRL = ctrl;
	*D_PCR = pcr;
	*D_SQWC = sqwc;
	*D_RBOR = rbor;
	*D_RBSR = rbsr;
	sceDmaCurrentEnv = *env;
	return 0;
}

/* Waits until the DMA channel is free, then receives data in chain mode. */
// src: SOCOM2 src/lib/sdk/libdma.c sceDmaRecv
void sceDmaRecv(sceDmaChan *d)  {
	WaitDma(d);
	d->qwc = 0;
	d->chcr.MOD = 1;
	d->chcr.DIR = 0;
	d->chcr.STR = 1;
}

/* Waits until the DMA channel is free, then receives size quadwords at addr in interleave mode. */
// src: SOCOM2 src/lib/sdk/libdma.c sceDmaRecvI
void sceDmaRecvI(sceDmaChan *d, void *addr, int size)  {
	addr = CheckAddress(addr);
	WaitDma(d);
	if ((u_int)d->madr != 0xffffffff)
		d->madr = addr;
	d->qwc = size;
	d->chcr.MOD = 2;
	d->chcr.DIR = 0;
	d->chcr.STR = 1;
}

/* Waits until a DMA channel has passed an address (mode 0), or returns at once whether it is still before it (mode
   1). */
// src: SOCOM2 src/lib/sdk/libdma.c sceDmaWatch
int sceDmaWatch(sceDmaChan *d, void *addr, int mode, int timeout)  {
	if (mode == 1)
		return (u_int)d->madr < (u_int)addr;
	WatchDma(d, addr, timeout);
	return 0;
}

/* Stops a DMA channel, with interrupts off and DMA suspended meanwhile; returns the channel's old control
   register. */
// src: SOCOM2 src/lib/sdk/libdma.c sceDmaPause
u_int sceDmaPause(sceDmaChan *d)  {
	int eie = DIntr();
	u_int enabler = *D_ENABLER;
	u_int chcr;

	if (!(enabler & 0x10000))
		*D_ENABLEW = enabler | 0x10000;
	*D_CTRL;
	chcr = *(volatile u_int *)&d->chcr;
	*(u_int *)&d->chcr = chcr & ~0x100;
	*D_ENABLEW = enabler;
	if (eie)
		EIntr();
	return chcr;
}
