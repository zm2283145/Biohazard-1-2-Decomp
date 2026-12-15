// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > func_00130B18_f2.c */
/* CRI ADXSTM streams: the state of a stream's file.
   From a matched decomp.me scratch (decomp.me/scratch/1JC65). */

typedef signed char Sint8;
typedef signed short Sint16;
typedef signed int Sint32;
typedef struct SJ_OBJ *SJ;
typedef struct CVS_FS_OBJ *CVFS;
typedef void *ADXSTM;

typedef struct {
	Sint8 *data;
	Sint32 len;
} SJCK;

typedef enum {
	CVE_FS_ST_IDLE = 0,
	CVE_FS_ST_COMPLETE = 1,
	CVE_FS_ST_TRANS = 2,
	CVE_FS_ST_ERR = 3,
	CVE_FS_ST_NUM = 4
} CVE_FS_ST;

typedef struct _adxstm_file {
	Sint8 used;
	Sint8 stat;
	Sint8 rdflg;
	Sint8 errcnt;
	SJ sj;
	CVFS fp;
	Sint32 stpos;
	Sint32 fofst;
	Sint32 fsize;
	Sint32 maxsize;
	Sint32 minsize;
	Sint32 reqsct;
	SJCK reqck;
	Sint32 rdsct;
	Sint32 esct;
	Sint32 tbyte;
	void (*eosfunc)();
	void *eosobj;
	Sint32 bsize;
	Sint8 pauseflg;
	Sint8 rsv;
	Sint16 rsv2;
} ADXSTM_FILE;

typedef ADXSTM_FILE *ADXSTMF;

CVE_FS_ST cvFsGetStat(CVFS cvfs);

/* Stores the state of the stream's file, one of CVE_FS_ST. */
// src: DECOMPME 1JC65.c ADXSTM_GetCvdfsStat
void ADXSTM_GetCvdfsStat(ADXSTM stm, Sint32 *cvfsst) {
    ADXSTMF stmf;

    stmf = stm;
    *cvfsst = cvFsGetStat(stmf->fp);
}
