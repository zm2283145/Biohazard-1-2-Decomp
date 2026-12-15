// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > system > DTX_Open_f1.c */
/* CRI DTX: data exchange with the IOP.
   From a matched decomp.me scratch (decomp.me/scratch/pnKT1). */
#define NULL	((void *)0)

typedef signed char Sint8;
typedef unsigned int Uint32;
typedef signed int Sint32;

typedef struct {
	unsigned int	data;
	unsigned int	addr;
	unsigned int	size;
	unsigned int	mode;
} sceSifDmaData;

typedef struct
{
	Sint32 ftlen;
	Sint32 dtlen;
	Sint32 rsv2;
	Sint32 rsv3;
	Sint32 rsv4;
	Sint32 rsv5;
	Sint32 rsv6;
	Sint32 rsv7;
	Sint32 rsv8;
	Sint32 rsv9;
	Sint32 rsv10;
	Sint32 rsv11;
	Sint32 rsv12;
	Sint32 rsv13;
	Sint32 rsv14;
	Sint32 ticket_no;
} DTX_FOOTER;

typedef void (*DTX_RCVCBF)(void *obj, void *dt, Sint32 dtlen);
typedef void (*DTX_SNDCBF)(void *obj, void *dt, Sint32 dtlen);

typedef struct dtx_obj
{
	Sint8 used;
	Sint8 wait_flag;
	Sint8 send_flag;
	Sint8 rsv;
	struct dtx_obj *dtxsvr;
	Sint32 ticket_no;
	Sint8 *dt;
	Sint32 dtlen;
	DTX_FOOTER *ftr;
	Sint8 *trdt;
	Sint32 trlen;
	DTX_RCVCBF rcvcbf;
	void *rcvcbo;
	DTX_SNDCBF sndcbf;
	void *sndcbo;
	sceSifDmaData dma;
	Sint32 dma_id;
} DTX_OBJ;

typedef DTX_OBJ *DTX;

extern DTX_OBJ dtx_clnt[8];

/* The client with the given number, or NULL when it is not 0 to 7. */
// src: DECOMPME pnKT1.c DTX_Open
DTX DTX_Open(Sint32 id) {
    if ((Uint32)id >= 8)
    {
        return NULL;
    }

    return &dtx_clnt[id];
}
