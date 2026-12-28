// cc: ee-gcc2.9-991111 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > sony > libkernl > fileio.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/fileio.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define data_001CCD48 ee_retbuf_sel
#define data_001DBF88 D_0023EF08
#include "sdk/stdarg_4.h"

typedef unsigned int u_int;

extern struct SemaParam {
	int currentCount;
	int maxCount;
	int initCount;
	int numWaitThreads;
	u_int attr;
	u_int option;
};

extern int CreateSema(struct SemaParam *);

extern int DeleteSema(int);

extern int SignalSema(int);

extern int WaitSema(int);

typedef struct _sif_rpc_data {
	void *paddr;
	u_int pid;
	int tid;
	u_int mode;
} sceSifRpcData;

typedef void (*sceSifEndFunc)(void *);

typedef struct _sif_client_data {
	struct _sif_rpc_data rpcd;
	u_int command;
	void *buff;
	void *cbuff;
	sceSifEndFunc func;
	void *para;
	struct _sif_serve_data *serve;
} sceSifClientData;

extern int sceSifCallRpc(sceSifClientData *, u_int, u_int, void *, int, void *, int,
			 sceSifEndFunc, void *);

#define	UNCACHED(p)	((u_int)(p) | 0x20000000)

extern struct _sceFsIob {
	int i_fd;		 
	int i_flag;		 
	int pad[2];
};

extern struct _sceFsCall {
	int sema;
	int *result;
	int rsize;
	union {
		char name[1024];
		int arg[256];
		void *ptr[256];
	} u;
};

extern void sceSifWriteBackDCache(void *, int);

extern void *memcpy(void *, const void *, unsigned int);

extern volatile int _sceFs_q[32];

extern int _fs_init;

extern int _fs_fsq_semid;

extern struct _sceFsCall _send_data;

extern int _rcv_data_rpc[];

extern sceSifClientData _cd;

extern char D_0023FBD0[];

/* the game's label is 16 bytes into _rcv_data_cmd */
#define _rcv_data_cmd (D_0023FBD0 - 16)

int sceFsInit(void);

struct _sceFsIob *get_iob(int fd);

extern int data_001CCD48;

int _sceFsWaitS(int no);

void _sceFsSigSema(void);

void *scePowerOffHandler(void (*func)(void *), void *addr);

int sceFsInit(void);

extern struct _sceFsIoctl {
	int sema;
	int *result;
	int rsize;
	int fd;
	int request;
	char arg[1024];
	int f1044;
	int f1048;
	int arglen;
};

extern void *data_001DBF88;

extern int data_001CCD48;

// src: SOCOM2 src/lib/sdk/fileio.c sceIoctl
int sceIoctl(int fd, int request, void *arg)  {
	struct _sceFsIoctl *p = (struct _sceFsIoctl *)&_send_data;
	struct _sceFsIob *io;
	int i, sema, ret;
	struct SemaParam s;
	int result;
	int one = 1;

	io = get_iob(fd);
	_sceFsWaitS(5);
	data_001DBF88 = arg;
	if (!_fs_init)
		sceFsInit();
	if (io == 0 || io->i_flag == 0) {
		_sceFsSigSema();
		return -9;
	}
	p->f1044 = 0;
	p->f1048 = 0;
	switch (request) {
	case 1:
		one = 1;
		WaitSema(_fs_fsq_semid);
		for (i = 0; i < 32; i++)
			if (_sceFs_q[i] != -1)
				break;
		if (i == 32)
			*(int *)data_001DBF88 = 0;
		else
			*(int *)data_001DBF88 = 1;
		SignalSema(_fs_fsq_semid);
		_sceFsSigSema();
		return 0;
	case 2:
		*(int *)arg = *(int *)UNCACHED(_rcv_data_cmd + 16 + data_001CCD48 * 1088);
		_sceFsSigSema();
		return 0;
	case 3:
		*(long *)arg = *(long *)UNCACHED(_rcv_data_cmd + 16 + data_001CCD48 * 1088);
		_sceFsSigSema();
		return 0;
	}
	p->fd = io->i_fd;
	p->request = request;
	if (arg == 0)
		p->arglen = 0;
	else {
		p->arglen = 1024;
		memcpy(p->arg, arg, 1024);
	}
	s.initCount = 0;
	s.maxCount = 1;
	s.option = 0;
	sema = CreateSema(&s);
	p->sema = sema;
	p->result = &result;
	p->rsize = 4;
	sceSifWriteBackDCache(&_send_data, sizeof(struct _sceFsIoctl));
	if (sceSifCallRpc(&_cd, 5, 0, &_send_data, sizeof(struct _sceFsIoctl), _rcv_data_rpc, 4, 0, 0) < 0) {
		DeleteSema(sema);
		_sceFsSigSema();
		return -11;
	}
	ret = *(int *)UNCACHED(_rcv_data_rpc);
	_sceFsSigSema();
	if (ret == 0) {
		DeleteSema(sema);
		return -11;
	}
	WaitSema(sema);
	DeleteSema(sema);
	return result;
}

#ifdef VERSION_F2
unsigned int __tbl__fs_iob_semid_f2_0[2] __asm__("_fs_iob_semid") __attribute__((section(".data._fs_iob_semid"))) = {
    0xFFFFFFFFU, 0xFFFFFFFFU,
};
#else
unsigned int __tbl__fs_iob_semid_f1_0[2] __asm__("_fs_iob_semid") __attribute__((section(".data._fs_iob_semid"))) = {
    0xFFFFFFFFU, 0xFFFFFFFFU,
};
#endif
