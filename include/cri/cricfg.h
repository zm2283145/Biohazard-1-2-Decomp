#ifdef UPSTREAM_F2_PORT
/* Declarations for CRI's sound and movie library (ADX sound, Sofdec movies): the names, record layouts and function
   lists that the code in libraries/cri shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
/* CRI CFG: a small table of named integer settings the other CRI libraries read at start-up;
 * src/cri/cricfg.c. */
#ifndef DW4_CRI_CRICFG_H
#define DW4_CRI_CRICFG_H

#ifdef __cplusplus
extern "C" {
#endif

void CRICFG_Init(void);
void CRICFG_Finish(void);
int CRICFG_Write(const char *name, int value);
int CRICFG_Read(const char *name, int *value);

#ifdef __cplusplus
}
#endif

#endif

#else
/* CRI CFG: a small table of named integer settings the other CRI libraries read at start-up;
 * src/cri/cricfg.c. */
#ifndef DW4_CRI_CRICFG_H
#define DW4_CRI_CRICFG_H

#ifdef __cplusplus
extern "C" {
#endif

void CRICFG_Init(void);
void CRICFG_Finish(void);
int CRICFG_Write(const char *name, int value);
int CRICFG_Read(const char *name, int *value);

#ifdef __cplusplus
}
#endif

#endif

#endif
