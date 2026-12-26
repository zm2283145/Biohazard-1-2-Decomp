#ifdef UPSTREAM_F2_PORT
/* Declarations for CRI's sound and movie library (ADX sound, Sofdec movies): the names, record layouts and function
   lists that the code in libraries/cri shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifndef HTCI_SUB_H
#define HTCI_SUB_H

#include "cri/cri_xpt_2.h"

Sint32 htci_load_flist(const Char8* flist, Sint8* buf);
int htCiLoadFcache();
int htCiSetOpenMode(int mode);
int htCiSetRootDir(char* root);

#endif

#else
#ifndef HTCI_SUB_H
#define HTCI_SUB_H

#include "cri/cri_xpt_2.h"

Sint32 htci_load_flist(const Char8* flist, Sint8* buf);
int htCiLoadFcache();
int htCiSetOpenMode(int mode);
int htCiSetRootDir(char* root);

#endif

#endif
