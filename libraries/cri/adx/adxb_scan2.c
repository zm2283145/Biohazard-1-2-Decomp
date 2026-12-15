// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxb_scan2.c */
/* CRI ADX decoder (ADXB): taking a handle, its data ID, its saved state and its key.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxb.c. */
#include "cri/adxb_ob.h" /* Outbreak's layout */
#include "cri/skg.h"
#include "cri/string_2.h"

extern AdxbObj adxb_obj[16];

short *adxb_DefGetWr(void *adxb, int *wpos, int *room, int *rest);
void adxb_DefAddWr(void *adxb, int a, int b);

/* Takes a free decoder and an expander for it and sets the buffer the samples go to; 0 when none is free. */
// src: DW4 src/cri/adxb.c ADXB_Create
AdxbObj *ADXB_Create(int maxnch, short *pcmbuf, int pcmbsize, int pcmbdist) {
    AdxbObj *p;
    int i;

    for (i = 0; i < 16; i++) {
        if (adxb_obj[i].used == 0) {
            break;
        }
    }
    if (i == 16) {
        return 0;
    }
    p = &adxb_obj[i];
    memset(p, 0, sizeof(*p));
    p->used = 1;
    p->xpd = ADXPD_Create();
    if (p->xpd == 0) {
        ADXB_Destroy(p);
        return 0;
    }
    p->maxnch = maxnch;
    p->pcmbuf = pcmbuf;
    p->pcmbsize = pcmbsize;
    p->pcmbdist = pcmbdist;
    p->getwrfunc = adxb_DefGetWr;
    p->getwrobj = p;
    p->addwrobj = p;
    p->addwrfunc = adxb_DefAddWr;
    p->ainf_len = 0;
    p->def_outvol = 0;
    p->def_pan[0] = -128;
    p->def_pan[1] = -128;
    memset(p->dataid, 0, 16);
    return p;
}

/* The data ID from the sound's header. */
// src: DW4 src/cri/adxb.c ADXB_GetDataId
char *ADXB_GetDataId(AdxbObj *obj) {
    return obj->dataid;
}

/* Saves the expander's history and keys in the handle. */
// src: DW4 src/cri/adxb.c ADXB_TakeSnapshot
void ADXB_TakeSnapshot(AdxbObj *obj) {
    ADXPD_GetDly(obj->xpd, obj->dly1, obj->dly2);
    ADXPD_GetExtPrm(obj->xpd, &obj->xp_key, &obj->xp_km, &obj->xp_ka);
}

/* Gives the expander back the saved history and keys. */
// src: DW4 src/cri/adxb.c ADXB_RestoreSnapshot
void ADXB_RestoreSnapshot(AdxbObj *rec) {
    ADXPD_SetDly(rec->xpd, rec->dly1, rec->dly2);
    ADXPD_SetExtPrm(rec->xpd, rec->xp_key, rec->xp_km, rec->xp_ka);
}

/* Sets the handle's key, made from a text. */
// src: DW4 src/cri/adxb.c ADXB_SetExtString
void ADXB_SetExtString(AdxbObj *block, const char *text) {
    unsigned short first;
    unsigned short second;
    unsigned short third;

    SKG_GenerateKey(text, strlen(text), &first, &second, &third);
    block->k0 = first;
    block->km = second;
    block->ka = third;
}
