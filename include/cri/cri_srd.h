#ifdef UPSTREAM_F2_PORT
/* Declarations for CRI's sound and movie library (ADX sound, Sofdec movies): the names, record layouts and function
   lists that the code in libraries/cri shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
/* CRI SRD (sector read): the one read request at a time that the DVD and host file systems queue for the
 * file-system server, and the host-file calls it serialises; src/cri/srd.c. */
#ifndef DW4_CRI_CRI_SRD_H
#define DW4_CRI_CRI_SRD_H

#include "sdk/libcdvd.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct SrdObj SrdObj;

/* nonzero: reads use srd_spindlctrl as the disc spindle speed */
extern int srd_spindlctrl_sw;
extern unsigned char srd_spindlctrl;

SrdObj *SRD_Create(void);
void SRD_Destroy(SrdObj *srd);
int SRD_ReqRdDvd(SrdObj *srd, int lsn, int sectors, void *buf, sceCdRMode *mode);
int SRD_ReqRdHst(SrdObj *srd, int fd, long long sector, long long size, void *buf);
char SRD_GetStat(SrdObj *srd);
void SRD_Break(SrdObj *srd);
void SRD_WaitComplete(SrdObj *srd);
void SRD_WaitCompleteVoid(void);
int SRD_IsExecute(void);
void SRD_ExecServer(void);
void SRD_WaitForExecServer(void);
void SRD_SetHistory(int value);
void SRD_SetFilesystem64(int mode);
int SRD_GetFilesystem64(void);
void SRD_SetLockHost(int sw);
int SRD_GetLockHost(void);
int SRD_SetDvdSeekPos(int lsn);
long long SRD_SceLseek(int fd, long long offset, int whence);
int SRD_SceIoctl(int fd, int cmd, int *result);
int SRD_SceOpen(const char *name, int flags);
int SRD_SceClose(int fd);
int SRD_SceRead(int fd, void *buf, int size);

#ifdef __cplusplus
}
#endif

#endif

#else
/* CRI SRD (sector read): the one read request at a time that the DVD and host file systems queue for the
 * file-system server, and the host-file calls it serialises; src/cri/srd.c. */
#ifndef DW4_CRI_CRI_SRD_H
#define DW4_CRI_CRI_SRD_H

#include "sdk/libcdvd.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct SrdObj SrdObj;

/* nonzero: reads use srd_spindlctrl as the disc spindle speed */
extern int srd_spindlctrl_sw;
extern unsigned char srd_spindlctrl;

SrdObj *SRD_Create(void);
void SRD_Destroy(SrdObj *srd);
int SRD_ReqRdDvd(SrdObj *srd, int lsn, int sectors, void *buf, sceCdRMode *mode);
int SRD_ReqRdHst(SrdObj *srd, int fd, long long sector, long long size, void *buf);
char SRD_GetStat(SrdObj *srd);
void SRD_Break(SrdObj *srd);
void SRD_WaitComplete(SrdObj *srd);
void SRD_WaitCompleteVoid(void);
int SRD_IsExecute(void);
void SRD_ExecServer(void);
void SRD_WaitForExecServer(void);
void SRD_SetHistory(int value);
void SRD_SetFilesystem64(int mode);
int SRD_GetFilesystem64(void);
void SRD_SetLockHost(int sw);
int SRD_GetLockHost(void);
int SRD_SetDvdSeekPos(int lsn);
long long SRD_SceLseek(int fd, long long offset, int whence);
int SRD_SceIoctl(int fd, int cmd, int *result);
int SRD_SceOpen(const char *name, int flags);
int SRD_SceClose(int fd);
int SRD_SceRead(int fd, void *buf, int size);

#ifdef __cplusplus
}
#endif

#endif

#endif
