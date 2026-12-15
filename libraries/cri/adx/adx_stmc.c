// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adx_stmc.c */
/* CRI ADX and Sofdec, from fzero-gx-decomp (CC0): src/dol/adx/adx_stmc.c. */
#define fn_80059AB4 SVM_Unlock
#define fn_80059B44 SVM_Lock
#include "cri/types_3.h"

extern s32 fn_80059B44(void);
extern s32 fn_80059AB4(void);

typedef struct SJCK {
    unsigned char *data;
    int len;
} SJCK;

typedef struct SJ SJ;

typedef struct SJInterface SJInterface;

typedef void (*SJErrorCallback)(void *object, int error);

extern struct SJInterface {
    void *reserved[3];
    void (*destroy)(SJ *sj);
    const void *(*get_uuid)(SJ *sj);
    void (*reset)(SJ *sj);
    void (*get_chunk)(SJ *sj, int channel, int max_size, SJCK *chunk);
    void (*unget_chunk)(SJ *sj, int channel, SJCK *chunk);
    void (*put_chunk)(SJ *sj, int channel, SJCK *chunk);
    int (*get_num_data)(SJ *sj, int channel);
    int (*is_get_chunk)(SJ *sj, int channel, int size, int *available);
    void (*entry_error_func)(SJ *sj, SJErrorCallback callback, void *object);
};

extern struct SJ {
    const SJInterface *interface;
};

extern enum {
    ADXSTM_STATUS_STOP = 1,
    ADXSTM_STATUS_READING = 2,
    ADXSTM_STATUS_END = 3,
    ADXSTM_STATUS_ERROR = 4,
    ADXSTM_MAX_SECTORS = 0xFFFFF,
    ADXSTM_SECTOR_SIZE = 0x800,
    ADXSTM_NUM_OBJECTS = 40
};

typedef struct CvFsObject CvFsObject;

typedef struct StmExec_ADXStream StmExec_ADXStream;

typedef void (*StmExec_ADXStreamEosCallback)(void *object);

extern struct StmExec_ADXStream {
    s8 used;
    s8 status;
    s8 read_active;
    s8 retry_count;
    SJ *sj;
    CvFsObject *file;
    s32 file_offset;
    s32 file_size;
    s32 file_sectors;
    s32 maximum_buffer_size;
    s32 minimum_buffer_size;
    s32 request_sectors;
    SJCK request_chunk;
    s32 maximum_request_sectors;
    s32 eos_sector;
    s32 transferred_bytes;
    StmExec_ADXStreamEosCallback eos_callback;
    void *eos_object;
    s32 sj_buffer_size;
    s8 stop_requested;
    s8 bind_requested;
    s8 release_requested;
    s8 start_requested;
    s8 stop_pending;
    s8 file_open;
    s8 realtime;
    u8 reserved_4B[1];
    const char *filename;
    void *directory;
    s32 position;
    s32 transfer_limit;
};

typedef struct Fn8004A80C_Chunk {
    u8 *data;
    s32 len;
} Fn8004A80C_Chunk;

typedef struct Fn8004A80C_SJ Fn8004A80C_SJ;

typedef struct Fn8004A80C_SJVtbl {
    u8 pad_0[0x18];
    void (*GetChunk)(Fn8004A80C_SJ *sj, s32 id, s32 nbyte, Fn8004A80C_Chunk *ck);
    void (*UngetChunk)(Fn8004A80C_SJ *sj, s32 id, Fn8004A80C_Chunk *ck);
    void (*PutChunk)(Fn8004A80C_SJ *sj, s32 id, Fn8004A80C_Chunk *ck);
    s32 (*GetNumData)(Fn8004A80C_SJ *sj, s32 id);
} Fn8004A80C_SJVtbl;

extern struct Fn8004A80C_SJ {
    Fn8004A80C_SJVtbl *vtbl;
};

extern struct fn_8004AC4C_Arg0 {
    u8 pad_0[0x34];
    u32 unk_34;
    u32 unk_38;
};

extern struct fn_8004AE78_Arg0 {
    u8 pad_0[0x8];
    u32 unk_8;
};

extern struct fn_8004AEE4_Arg0 {
    u8 pad_0[0x1];
    s8 unk_1;
};

// src: FZERO src/dol/adx/adx_stmc.c fn_8004B180
void ADXSTM_BindFileNw(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    u32 v0;
    fn_80059B44();
    *(u32 *)((u8 *)arg0 + 12) = arg3;
    v0 = (arg4 << 11);
    *(u32 *)((u8 *)arg0 + 16) = v0;
    *(u32 *)((u8 *)arg0 + 76) = arg1;
    *(u32 *)((u8 *)arg0 + 80) = arg2;
    *(u8 *)((u8 *)arg0 + 65) = 1;
    fn_80059AB4();
}

typedef struct StmSource StmSource;

typedef struct StmSourceVtbl {
    u8 reserved_00[0x24];
    s32 (*get_count)(StmSource *src, s32 flag);
} StmSourceVtbl;

extern struct StmSource {
    StmSourceVtbl *vtbl;
};
