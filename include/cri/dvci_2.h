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
