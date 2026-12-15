// cc: ee-gcc2.96 -O2
/* FILE 2 ONLY | libraries > cri > not identified > func_0015EAC0_f2.c */
/* CRI Sofdec player library: the seek flag.
   From a matched decomp.me scratch (decomp.me/scratch/GITdW). */

typedef int Sint32;
typedef float Float32;
typedef unsigned int undefined4;

typedef enum {
	MWSFD_DEC_SVR_IDLE		= 0,
	MWSFD_DEC_SVR_MAIN		= 1,
	MWSFD_DEC_SVR_END
} MwsfdDecSvr;

typedef struct {
	Float32		vhz;
	Sint32		disp_cycle;
	Sint32		disp_latency;
	MwsfdDecSvr	dec_svr;
	Sint32		rsv[4];
} MwsfdInitPrm;

typedef struct {
    /* 0x0  */ undefined4 field_0x0;
    /* 0x4  */ MwsfdInitPrm iprm;
    /* 0x24 */ undefined4 field_0x24;
    /* 0x28 */ void* usr_malloc_fn;
    /* 0x2C */ void* usr_free_fn;
    /* 0x30 */ undefined4 field_0x30;
    /* 0x34 */ Sint32 seek_flg;
    /* 0x38 */ Sint32 use_pic_usr;
    /* 0x3C */ Sint32 pause_bdr;
    /* 0x40 */ char _pad1[0x14];
    /* 0x54 */ Sint32 mwsfd_svr_flg;
    /* 0x58 */ char _pad2[0xC];
    /* 0x64 */ Sint32 error_code;
    /* the players follow */
} MWSFD_LIBWORK;

MWSFD_LIBWORK* MWSFLIB_GetLibWorkPtr(void);

/* Stores the library's seek flag. */
// src: DECOMPME GITdW.c MWSFLIB_SetSeekFlg
void MWSFLIB_SetSeekFlg(Sint32 seek_flg) {
    MWSFLIB_GetLibWorkPtr()->seek_flg = seek_flg;
}
