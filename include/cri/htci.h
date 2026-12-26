#ifdef UPSTREAM_F2_PORT
/* Declarations for CRI's sound and movie library (ADX sound, Sofdec movies): the names, record layouts and function
   lists that the code in libraries/cri shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
/* CRI HTCI: the cvFs device that reads host files through SRD, with a cache of open files loaded from a
 * file list; src/cri/htci.c. */
#ifndef DW4_CRI_HTCI_H
#define DW4_CRI_HTCI_H

#include "cri/cri_cvfs.h"

#ifdef __cplusplus
extern "C" {
#endif

CvFsVtbl *htCiGetInterface(void);
int htci_load_flist(const char *name, void *buf);
int htCiLoadFcache(const char *path, void *buf, unsigned int size, int nameLen);
int htCiIsExistFcache(const char *name);
void htCiSetOpenMode(int mode);
void htCiSetRootDir(const char *path);
char *htCiGetRootDir(void);
void htCiSetAccessName(const char *prefix);
char *htCiGetAccessName(void);
void htCiSetOutputDebugLevel(int value);
int htCiGetOutputDebugLevel(void);

void htCiSetFileSystem64(int sw);
int htCiGetFileSystem64(void);
void htCiSetLockHost(int sw);
int htCiGetLockHost(void);

#ifdef __cplusplus
}
#endif

#endif

#else
/* CRI HTCI: the cvFs device that reads host files through SRD, with a cache of open files loaded from a
 * file list; src/cri/htci.c. */
#ifndef DW4_CRI_HTCI_H
#define DW4_CRI_HTCI_H

#include "cri/cri_cvfs.h"

#ifdef __cplusplus
extern "C" {
#endif

CvFsVtbl *htCiGetInterface(void);
int htci_load_flist(const char *name, void *buf);
int htCiLoadFcache(const char *path, void *buf, unsigned int size, int nameLen);
int htCiIsExistFcache(const char *name);
void htCiSetOpenMode(int mode);
void htCiSetRootDir(const char *path);
char *htCiGetRootDir(void);
void htCiSetAccessName(const char *prefix);
char *htCiGetAccessName(void);
void htCiSetOutputDebugLevel(int value);
int htCiGetOutputDebugLevel(void);

void htCiSetFileSystem64(int sw);
int htCiGetFileSystem64(void);
void htCiSetLockHost(int sw);
int htCiGetLockHost(void);

#ifdef __cplusplus
}
#endif

#endif

#endif
