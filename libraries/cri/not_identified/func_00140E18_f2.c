// cc: ee-gcc2.96 -O2 -G0 -g2
/* FILE 2 ONLY | libraries > cri > not identified > func_00140E18_f2.c */
/* CRI SJX: sending stream data to the IOP.
   From a matched decomp.me scratch (decomp.me/scratch/iOA45). */
#define sjx_sndcbf func_00140E18
#define SJCK_LEN_MAX (0x7fffffff)
#define SJ_GetChunk(sj,id,nbyte,ck) (*(sj)->vtbl->GetChunk)(sj, id, nbyte, ck)
#define SJX_MAX_OBJ 32

typedef char Sint8;
typedef signed short Sint16;
typedef signed int Sint32;

typedef struct {
    Sint8 *data;
    Sint32 len;
} SJCK;

typedef struct {
    struct _sj_vtbl *vtbl;
} SJ_OBJ;

typedef SJ_OBJ *SJ;

typedef struct _sj_vtbl {
    void (*QueryInterface)();
    void (*AddRef)();
    void (*Release)();
    void (*Destroy)(SJ sj);
    struct _UUID *(*GetUuid)(SJ sj);
    void (*Reset)(SJ sj);
    void (*GetChunk)(SJ sj, Sint32 id, Sint32 nbyte, SJCK *ck);
    void (*UngetChunk)(SJ sj, Sint32 id, SJCK *ck);
    void (*PutChunk)(SJ sj, Sint32 id, SJCK *ck);
    Sint32 (*GetNumData)(SJ sj, Sint32 id);
    Sint32 (*IsGetChunk)(SJ sj, Sint32 id, Sint32 nbyte, Sint32 *rbyte);
    void (*EntryErrFunc)(SJ sj, void (*func)(void *obj, Sint32 ecode), void *obj);
} SJ_IF;

typedef struct {
    Sint32 unk0;
    SJ sj;
} SJX_UNK_0;

typedef struct {
    Sint8 unk0;
    Sint8 id;
    Sint16 unk2;
    SJX_UNK_0 *unk4;
    SJCK chunk;
} SJX_UNK_1;

typedef struct {
    Sint32 count;
    Sint32 reserved4;
    Sint32 reserved8;
    Sint32 reservedC;
    SJX_UNK_1 items[0];
} SJX_UNK_2;

typedef struct {
    Sint8 unk0;
    Sint8 unk1;
    Sint16 unk2;
    SJ sj;
    Sint32 unk8;
    Sint32 unkC;
    SJX_UNK_0 * unk10;
} SJX_OBJ;

typedef SJX_OBJ* SJX;

extern SJX_OBJ sjx_obj[SJX_MAX_OBJ];

void SJCRS_Lock(void);
void SJCRS_Unlock(void);

/* Fills the message that goes to the IOP (arg1) with the chunks waiting in every SJX in use, up to 128 of them. */
// src: DECOMPME iOA45.c sjx_sndcbf
void sjx_sndcbf(void* object, void* arg1, Sint32 arg2) {
    SJCK chunk;
    SJX sjx;
    Sint32 j;
    Sint32 i;
    SJX_UNK_2* head = arg1;
    SJX_UNK_1* items = head->items;

    j = 0;

    SJCRS_Lock();

    for (i = 0; i < SJX_MAX_OBJ; i++) {
        sjx = &sjx_obj[i];

        if (sjx->unk0 != 1) {
            continue;
        }

        while (1) {
            if (j == 0x80) {
                goto end;
            }

            SJ_GetChunk(sjx->sj, sjx->unkC, SJCK_LEN_MAX, &chunk);

            if (chunk.len == 0) {
                break;
            }

            items[j].unk0 = 0;
            items[j].unk4 = sjx->unk10;
            items[j].id = sjx->unkC;
            items[j].chunk = chunk;
            items[j].unk2 = sjx->unk2;
            j++;
        }
    }

end:
    SJCRS_Unlock();
    head->count = j;
}
