#ifdef UPSTREAM_F2_PORT
/* Declarations for CRI's sound and movie library (ADX sound, Sofdec movies): the names, record layouts and function
   lists that the code in libraries/cri shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
/* CRI ADXMSG: the ADX libraries' console messages, filtered by a debug level; src/cri/adxmsg.c. */
#ifndef DW4_CRI_ADXMSG_H
#define DW4_CRI_ADXMSG_H

#ifdef __cplusplus
extern "C" {
#endif

int ADXPS2_GetOutputDebugLevel(void);
void ADXPS2_SetOutputDebugLevel(int level);
void ADXPS2_PrintfErr(const char *format, ...);
void ADXPS2_PrintfWarn(const char *format, ...);
void ADXMSG_PrintErr(const char *format, ...);

#ifdef __cplusplus
}
#endif

#endif

#else
/* CRI ADXMSG: the ADX libraries' console messages, filtered by a debug level; src/cri/adxmsg.c. */
#ifndef DW4_CRI_ADXMSG_H
#define DW4_CRI_ADXMSG_H

#ifdef __cplusplus
extern "C" {
#endif

int ADXPS2_GetOutputDebugLevel(void);
void ADXPS2_SetOutputDebugLevel(int level);
void ADXPS2_PrintfErr(const char *format, ...);
void ADXPS2_PrintfWarn(const char *format, ...);
void ADXMSG_PrintErr(const char *format, ...);

#ifdef __cplusplus
}
#endif

#endif

#endif
