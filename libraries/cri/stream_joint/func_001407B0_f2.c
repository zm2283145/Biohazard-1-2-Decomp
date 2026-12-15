// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > stream joint > func_001407B0_f2.c */
/* CRI stream joints on the IOP: making a ring buffer.
   From a matched decomp.me scratch (decomp.me/scratch/ahEF8). */

typedef signed char Sint8;
typedef signed int Sint32;
typedef struct SJ_OBJ *SJ;

typedef enum {
	SJRMT_RBF_CREATE = 32,
	SJRMT_MEM_CREATE = 33,
	SJRMT_UNI_CREATE = 34,
	SJRMT_DESTROY = 35,
	SJRMT_GET_UUID = 36,
	SJRMT_RESET = 37,
	SJRMT_GET_CHUNK = 38,
	SJRMT_UNGET_CHUNK = 39,
	SJRMT_PUT_CHUNK = 40,
	SJRMT_GET_NUM_DATA = 41,
	SJRMT_IS_GET_CHUNK = 42,
	SJRMT_INIT = 43,
	SJRMT_FINISH = 44,
	SJRMT_CMD_END = 45
} SJRMT_CMD;

extern Sint32 sjrmt_rbuf[4];
extern Sint32 sjrmt_sbuf[4];

Sint32 DTX_CallUrpc(Sint32 fno, Sint32 *in, Sint32 nin, Sint32 *out, Sint32 nout);

/* Has the IOP make a ring buffer joint on buf, bsize bytes with xsize extra ones, and returns its handle there. */
// src: DECOMPME ahEF8.c SJRBF_CreateRmt
SJ SJRBF_CreateRmt(Sint8 *buf, Sint32 bsize, Sint32 xsize) {
    sjrmt_sbuf[0] = (Sint32)buf;
    sjrmt_sbuf[1] = bsize;
    sjrmt_sbuf[2] = xsize;

    DTX_CallUrpc(SJRMT_RBF_CREATE, sjrmt_sbuf, 3, sjrmt_rbuf, 1);

    return (SJ)sjrmt_rbuf[0];
}
