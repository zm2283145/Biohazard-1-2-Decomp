// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > stream joint > func_00140808_f2.c */
/* CRI stream joints on the IOP: making a memory joint.
   From a matched decomp.me scratch (decomp.me/scratch/5zn1C). */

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

/* Has the IOP make a joint over the dtsize bytes at data, and returns its handle there. */
// src: DECOMPME 5zn1C.c SJMEM_CreateRmt
SJ SJMEM_CreateRmt(Sint8 *data, Sint32 dtsize) {
    sjrmt_sbuf[0] = (Sint32)data;
    sjrmt_sbuf[1] = dtsize;

    DTX_CallUrpc(SJRMT_MEM_CREATE, sjrmt_sbuf, 2, sjrmt_rbuf, 1);

    return (SJ)sjrmt_rbuf[0];
}
