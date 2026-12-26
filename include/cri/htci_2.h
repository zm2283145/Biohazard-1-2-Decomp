#ifdef UPSTREAM_F2_PORT
/* Declarations for CRI's sound and movie library (ADX sound, Sofdec movies): the names, record layouts and function
   lists that the code in libraries/cri shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifndef HTCI_H
#define HTCI_H

int htCiSetFileSystem64(int enable);
int htCiSetLockHost(int lock);
void htCiGetInterface();

#endif

#else
#ifndef HTCI_H
#define HTCI_H

int htCiSetFileSystem64(int enable);
int htCiSetLockHost(int lock);
void htCiGetInterface();

#endif

#endif
