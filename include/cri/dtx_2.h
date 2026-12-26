#ifdef UPSTREAM_F2_PORT
/* Declarations for CRI's sound and movie library (ADX sound, Sofdec movies): the names, record layouts and function
   lists that the code in libraries/cri shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifndef DTX_H
#define DTX_H

#include "capcom/types_6.h"

#include "cri/structs_2.h"

#include "cri/cri_xpts.h"

/* The requests the sound output sends to the second processor's sound program with DTX_CallUrpc (the second
   processor is the IOP, the console's input/output chip, which drives the sound chip). By the functions that send
   them. */
#define PS2RNA_RPC_CREATE 8         /* make a sound output; the answer is its number there (PS2RNA_Create) */
#define PS2RNA_RPC_DESTROY 9        /* free a sound output (PS2RNA_Create on failure, PS2RNA_Destroy) */
#define PS2RNA_RPC_SETUP_VOICE 10   /* the number of voices and their memory (PS2RNA_Init) */
#define PS2RNA_RPC_OUT_MODE 0xB     /* the sound output mode (PS2RNA_SendOutMode) */
#define PS2RNA_RPC_INIT_SND 12      /* get the sound program ready (initialize_remote_PS2RNA_service_through_RPC_0c_candidate) */
#define PS2RNA_RPC_FINISH_SND 13    /* shut the sound program down (PS2RNA_FinishIopSnd) */
#define PS2RNA_RPC_DOLBY_ON 0xE     /* switch the extra Dolby output on (PS2RNA_StartAux) */
#define PS2RNA_RPC_DOLBY_OFF 0xF    /* switch it off (PS2RNA_StopAux) */

extern Sint32 dtx_send_sw;

void DTX_Init();
DTX DTX_Create(Sint32 id, void* eewk, void* iopwk, Sint32 wklen);
void DTX_Destroy(DTX dtx);
void DTX_SetRcvCbf(DTX dtx, RcvCbf func, void* object);
void DTX_SetSndCbf(DTX dtx, SndCbf func, void* object);
intptr_t DTX_CallUrpc(Uint32 call_id, intptr_t* snd_buf, Sint32 snd_buf_len, intptr_t* rcv_buf, Sint32 rcv_buf_len);
void DTX_Finish();
void DTX_ExecServer();

#endif

#else
#ifndef DTX_H
#define DTX_H

#include "capcom/types_6.h"

#include "cri/structs_2.h"

#include "cri/cri_xpts.h"

extern Sint32 dtx_send_sw;

void DTX_Init();
DTX DTX_Create(Sint32 id, void* eewk, void* iopwk, Sint32 wklen);
void DTX_Destroy(DTX dtx);
void DTX_SetRcvCbf(DTX dtx, RcvCbf func, void* object);
void DTX_SetSndCbf(DTX dtx, SndCbf func, void* object);
intptr_t DTX_CallUrpc(Uint32 call_id, intptr_t* snd_buf, Sint32 snd_buf_len, intptr_t* rcv_buf, Sint32 rcv_buf_len);
void DTX_Finish();
void DTX_ExecServer();

#endif

#endif
