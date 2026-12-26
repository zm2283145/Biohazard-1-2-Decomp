#ifdef UPSTREAM_F2_PORT
/* Declarations for CRI's sound and movie library (ADX sound, Sofdec movies): the names, record layouts and function
   lists that the code in libraries/cri shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifndef DVCI_H
#define DVCI_H

#include "cri/structs_2.h"

#include "cri/cri_xpt_2.h"

#include "cri/libcdvd_2.h"

void dvci_call_errfn(void* obj, const Char8* msg);
Sint32 dvCiCdSearchFile(sceCdlFILE* fp, const Char8* fname);
void dvci_to_large_to_yen(Char8* path);
CVFSDevice* dvCiGetInterface();

#endif

#else
#ifndef DVCI_H
#define DVCI_H

#include "cri/structs_2.h"

#include "cri/cri_xpt_2.h"

#include "cri/libcdvd_2.h"

void dvci_call_errfn(void* obj, const Char8* msg);
Sint32 dvCiCdSearchFile(sceCdlFILE* fp, const Char8* fname);
void dvci_to_large_to_yen(Char8* path);
CVFSDevice* dvCiGetInterface();

#endif

#endif
