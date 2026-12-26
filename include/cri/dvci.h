#ifdef UPSTREAM_F2_PORT
/* Declarations for CRI's sound and movie library (ADX sound, Sofdec movies): the names, record layouts and function
   lists that the code in libraries/cri shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
/* CRI DVCI: the cvFs device that reads files from the DVD through SRD, with a cache of file locations
 * loaded from a file list; src/cri/dvci.c. */
#ifndef DW4_CRI_DVCI_H
#define DW4_CRI_DVCI_H

#include "cri/cri_cvfs.h"

#ifdef __cplusplus
extern "C" {
#endif

CvFsVtbl *dvCiGetInterface(void);
void dvCiSetOutputDebugLevel(int value);
int dvCiGetOutputDebugLevel(void);
void dvCiSetDvdLayer(unsigned int layer);
int dvCiGetDvdLayer(void);
int dvCiLoadFcache(const char *path, char *buf, unsigned int size, int nameLen);
int dvCiSetFcache(char *list, int listlen, char *buf, unsigned int size, int nameLen);
int dvCiIsExistFcache(const char *name);
void dvCiSetRdMode(int trycount, int spindlctrl, int datapattern, int mode);
void dvCiSetRootDir(const char *path);
char *dvCiGetRootDir(void);

int dvCiSetSeekPos(int lsn);

#ifdef __cplusplus
}
#endif

#endif

#else
/* CRI DVCI: the cvFs device that reads files from the DVD through SRD, with a cache of file locations
 * loaded from a file list; src/cri/dvci.c. */
#ifndef DW4_CRI_DVCI_H
#define DW4_CRI_DVCI_H

#include "cri/cri_cvfs.h"

#ifdef __cplusplus
extern "C" {
#endif

CvFsVtbl *dvCiGetInterface(void);
void dvCiSetOutputDebugLevel(int value);
int dvCiGetOutputDebugLevel(void);
void dvCiSetDvdLayer(unsigned int layer);
int dvCiGetDvdLayer(void);
int dvCiLoadFcache(const char *path, char *buf, unsigned int size, int nameLen);
int dvCiSetFcache(char *list, int listlen, char *buf, unsigned int size, int nameLen);
int dvCiIsExistFcache(const char *name);
void dvCiSetRdMode(int trycount, int spindlctrl, int datapattern, int mode);
void dvCiSetRootDir(const char *path);
char *dvCiGetRootDir(void);

int dvCiSetSeekPos(int lsn);

#ifdef __cplusplus
}
#endif

#endif

#endif
