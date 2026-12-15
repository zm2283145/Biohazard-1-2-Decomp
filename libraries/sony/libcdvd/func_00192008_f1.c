// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libcdvd > func_00192008_f1.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libcdvd/func_00192008.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_005C8DEC _sceCd_scmd_semid
#define D_005C9FC0 _sceCd_scmdrdata
#define D_005CA940 _sceCd_cd_scmd
#define flvecCalcDistance _sceCd_scmd_prechk
#define func_00192008 sceCdPowerOff
#define func_0019B140 SignalSema
#define func_0019EE30 sceSifCallRpc

extern int D_005C9FC0[2];
extern int D_005C8DEC;
extern char D_005CA940[];
int flvecCalcDistance(int);
void func_0019B140(int);
int func_0019EE30(void *,int,int,void *,int,void *,int,void *,void *);

/* Asks the disc drive to switch the console off (S command 33). *a gets the drive's status; returns 0 when the call
   fails. */
// src: PES6 src/overlays/ntgui2eu/sdk/libcdvd/func_00192008.c func_00192008
int func_00192008(int *a) {
 int *buf;
 int r;
 if(!flvecCalcDistance(33)) return 0;
 buf=D_005C9FC0;
 if(func_0019EE30(D_005CA940,33,0,0,0,buf,8,0,0)<0) {
 func_0019B140(D_005C8DEC); return 0;
 }
 *a=*(int *)((unsigned int)(buf+1)|0x20000000);
 r=*(int *)((unsigned int)buf|0x20000000);
 func_0019B140(D_005C8DEC);
 return r;
}
