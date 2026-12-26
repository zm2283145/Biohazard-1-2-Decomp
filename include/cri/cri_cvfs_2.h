#ifdef UPSTREAM_F2_PORT
/* Declarations for CRI's sound and movie library (ADX sound, Sofdec movies): the names, record layouts and function
   lists that the code in libraries/cri shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifndef CRI_CVFS_H
#define CRI_CVFS_H

#include "cri/structs_2.h"

#include "cri/cri_xpts.h"

void* cvFsOpen(const Char8* fname, void* arg1, Sint32 arg2);
void cvFsClose(CVFSHandle*);
void cvFsSeek(CVFSHandle*, Sint32, Sint32);
Sint32 cvFsTell(CVFSHandle*);
Sint32 cvFsGetStat(CVFSHandle*);
Sint32 cvFsReqRd(CVFSHandle*, Sint32, void*);
void cvFsExecServer();
void cvFsAddDev(const Char8* device_name, CVFSDevice* (*device_provider)(), Sint32 arg2);
void cvFsEntryErrFunc(void (*function)(void*, const Char8*), void* object);
void cvFsSetDefDev(const Char8* device_name);

#endif

#else
#ifndef CRI_CVFS_H
#define CRI_CVFS_H

#include "cri/structs_2.h"

#include "cri/cri_xpts.h"

void* cvFsOpen(const Char8* fname, void* arg1, Sint32 arg2);
void cvFsClose(CVFSHandle*);
void cvFsSeek(CVFSHandle*, Sint32, Sint32);
Sint32 cvFsTell(CVFSHandle*);
Sint32 cvFsGetStat(CVFSHandle*);
Sint32 cvFsReqRd(CVFSHandle*, Sint32, void*);
void cvFsExecServer();
void cvFsAddDev(const Char8* device_name, CVFSDevice* (*device_provider)(), Sint32 arg2);
void cvFsEntryErrFunc(void (*function)(void*, const Char8*), void* object);
void cvFsSetDefDev(const Char8* device_name);

#endif

#endif
