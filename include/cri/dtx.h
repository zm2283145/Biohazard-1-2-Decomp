#ifdef UPSTREAM_F2_PORT
/* Declarations for CRI's sound and movie library (ADX sound, Sofdec movies): the names, record layouts and function
   lists that the code in libraries/cri shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
/* CRI DTX: a data exchange between the EE and an IOP-side server over SIF DMA and RPC; each exchange
 * hands the send callback a buffer to fill and the receive callback the IOP's answer; src/cri/dtx.c. */
#ifndef DW4_CRI_DTX_H
#define DW4_CRI_DTX_H

#ifdef __cplusplus
extern "C" {
#endif

typedef struct DtxObj DtxObj;

typedef void (*DtxCbf)(void *obj, void *buf, int size);

/* nonzero: DTX_ExecHndl sends to the IOP; ADXT_Init and ADXT_Finish switch it */
extern int dtx_send_sw;

DtxObj *DTX_Open(unsigned int id);
void DTX_Close(DtxObj *dtx);
DtxObj *DTX_Create(unsigned int id, char *eewk, int iopwk, int wklen);
void DTX_Destroy(DtxObj *dtx);
void DTX_SetRcvCbf(DtxObj *dtx, DtxCbf func, void *obj);
void DTX_SetSndCbf(DtxObj *dtx, DtxCbf func, void *obj);
void DTX_ExecHndl(DtxObj *dtx);
void DTX_Init(void);
void DTX_Finish(void);
int DTX_CallUrpc(int fno, int *send, int nsend, int *recv, int nrecv);
void DTX_ExecServer(void);

#ifdef __cplusplus
}
#endif

#endif

#else
/* CRI DTX: a data exchange between the EE and an IOP-side server over SIF DMA and RPC; each exchange
 * hands the send callback a buffer to fill and the receive callback the IOP's answer; src/cri/dtx.c. */
#ifndef DW4_CRI_DTX_H
#define DW4_CRI_DTX_H

#ifdef __cplusplus
extern "C" {
#endif

typedef struct DtxObj DtxObj;

typedef void (*DtxCbf)(void *obj, void *buf, int size);

/* nonzero: DTX_ExecHndl sends to the IOP; ADXT_Init and ADXT_Finish switch it */
extern int dtx_send_sw;

DtxObj *DTX_Open(unsigned int id);
void DTX_Close(DtxObj *dtx);
DtxObj *DTX_Create(unsigned int id, char *eewk, int iopwk, int wklen);
void DTX_Destroy(DtxObj *dtx);
void DTX_SetRcvCbf(DtxObj *dtx, DtxCbf func, void *obj);
void DTX_SetSndCbf(DtxObj *dtx, DtxCbf func, void *obj);
void DTX_ExecHndl(DtxObj *dtx);
void DTX_Init(void);
void DTX_Finish(void);
int DTX_CallUrpc(int fno, int *send, int nsend, int *recv, int nrecv);
void DTX_ExecServer(void);

#ifdef __cplusplus
}
#endif

#endif

#endif
