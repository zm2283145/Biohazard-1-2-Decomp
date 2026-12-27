// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* FILE 2 ONLY | libraries > cri > system > dtx_svr_proc_f2.c */
/* CRI DTX: the thread that answers the IOP's calls.
   From a matched decomp.me scratch (decomp.me/scratch/wZhJw). */

typedef struct _sif_rpc_data {
	void		*paddr;	/* packet address */
	unsigned int	pid;	/* packet id */
	int		tid;	/* thread id */
	unsigned int	mode;	/* call mode */
} sceSifRpcData;

typedef void (* sceSifEndFunc)(void *);

typedef struct _sif_client_data {
	struct _sif_rpc_data	rpcd;
	unsigned int	command;
	void		*buff;
	void		*cbuff;
	sceSifEndFunc	func;
	void		*para;
	struct _sif_serve_data		*serve;
} sceSifClientData;

typedef void * (* sceSifRpcFunc)(unsigned int,void *,int);

typedef struct _sif_serve_data {
	unsigned int    command;
	sceSifRpcFunc	func;
	void            *buff;
	int		size;
	sceSifRpcFunc	cfunc;
	void            *cbuff;
	int		csize;
	sceSifClientData *client;
	void		*paddr;
	unsigned int	fno;
	void		*receive;
	int		rsize;
	int		rmode;
	unsigned int	rid;
	struct _sif_serve_data	*link;
	struct _sif_serve_data	*next;
	struct _sif_queue_data	*base;
} sceSifServeData;

typedef struct _sif_queue_data {
	int             key;
	int             active;
	struct _sif_serve_data	*link;
	struct _sif_serve_data	*start;
	struct _sif_serve_data	*end;
	struct _sif_queue_data	*next;
} sceSifQueueData;

extern volatile int dtx_proc_init_flag;
extern int dtx_rpc_id;

extern int GetThreadId(void);
extern void sceSifRegisterRpc(sceSifServeData *, unsigned int, sceSifRpcFunc, void *, sceSifRpcFunc, void *,
                              sceSifQueueData *);
extern void sceSifRpcLoop(sceSifQueueData *);
extern void sceSifSetRpcQueue( sceSifQueueData *, int);
void *dtx_rpc_func(unsigned int fno, void *data, int size);

sceSifServeData dtx_sd = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

unsigned int dtx_svrbuf[64] = { 0 };

/* Registers the DTX call server and answers calls for ever. */
// src: DECOMPME wZhJw.c dtx_svr_proc
int dtx_svr_proc(void) {
    sceSifQueueData qd;
    sceSifQueueData qd1;

    sceSifSetRpcQueue(&qd, GetThreadId());
    sceSifSetRpcQueue(&qd1, GetThreadId());
    sceSifRegisterRpc(&dtx_sd, dtx_rpc_id, dtx_rpc_func, dtx_svrbuf, 0, 0, &qd);
    dtx_proc_init_flag = 1;
    sceSifRpcLoop(&qd);
    return 0;
}
