// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > not identified > func_001409F0_f2.c */
/* CRI stream joints on the IOP: giving a chunk back.
   From a matched decomp.me scratch (decomp.me/scratch/hqU8X). */
#define NULL	((void *)0)

typedef signed char Sint8;
typedef signed int Sint32;
typedef struct SJ_OBJ *SJ;

typedef struct {
	Sint8 *data;
	Sint32 len;
} SJCK;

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

extern Sint32 sjrmt_sbuf[4];

Sint32 DTX_CallUrpc(Sint32 fno, Sint32 *in, Sint32 nin, Sint32 *out, Sint32 nout);

/* Has the IOP put chunk ck back at the front of line id of its joint sj. */
// src: DECOMPME hqU8X.c SJRMT_UngetChunk
void SJRMT_UngetChunk(SJ sj, Sint32 id, SJCK *ck) {
    sjrmt_sbuf[0] = (Sint32)sj;
    sjrmt_sbuf[1] = id;
    sjrmt_sbuf[2] = (Sint32)ck->data;
    sjrmt_sbuf[3] = ck->len;

    DTX_CallUrpc(SJRMT_UNGET_CHUNK, sjrmt_sbuf, 4, NULL, 0);
}
