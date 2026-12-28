/* BOTH GAMES | online > lobby > talking to the server > file_download.c */
/* NETWK.BIN: downloading the lobby's files from the server: request
   0x6881 gives each file's size, request 0x6882 its data; the files go one after another into one buffer. */
#include "capcom/lbnet_proto.h"

extern s32 gDownloadBase[];            /* where the first file goes */
extern u8 gDlFileCount[];             /* the number of files */
extern u8 gDlFiles[];             /* the files: 0x20 NetPiece */
void Download_RunJob(int);
int Lbs_RequestFileList(void);

/* One file of the list that answers request 0x6881. */
typedef struct {
    u32 size;
    u32 got;                        /* bytes received so far */
    u32 base;                       /* where it goes */
} NetPiece;

/* Starts the job that gets the list of files and downloads them one after another to base, reporting to cb; -1 while it
   is already going on.
   Both games. */
s32 async_request_begin(s32 base, void (*cb)()) {
    if (CnetSys_w.burst[11].state == 0) {
        gDownloadBase[0] = base;
        gDlFileCount[0] = 0;
        memset(gDlFiles, 0, 0x180);
        CnetSys_w.burst[11].cb = cb;
        CnetSys_w.burst[11].state = 1;
        CnetSys_w.burst[11].run = Download_RunJob;
        CnetSys_w.burst[11].x21 = 0;
        return 0;
    }
    return -1;
}

/* The files of the download: how many and their list.
   Both games. */
s32 cnLBS_Get_FileDownloadInfo(u8 *count, u8 **list) {
    *count = gDlFileCount[0];
    *list = gDlFiles;
    return 0;
}

/* Asks for the list of files (request 0x6881); done gets the reply. Returns the request's slot, -1 if none is free.
   Both games. */
// src: MH1 0x005AD7E0 (the same code as cnLBS_LogoutLobbyServer, other symbols)
int func_005D0F80(void (*done)()) {
    int slot = __cnetSub_Set_BgProcess(1, 0, done);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = Lbs_RequestFileList();
        return slot;
    }
    return -1;
}

/* The answer to request 0x6881: the size of each file. Each goes right after the one before.
   Both games. */
void read_file_sizes_answer(void) {
    s32 i;
    NetPiece *file = (NetPiece *)gDlFiles;
    u8 count;

    if (CnetSys_w.rres == 0) {
        s32 r;
        u32 base;
        u32 size;

        r = GetRecvData8(&count, recv_work);
        gDlFileCount[0] = count;
        for (i = 0; i < count; file++, i++) {
            r = GetRecvData32(file, r);
        }
        base = gDownloadBase[0];
        file = (NetPiece *)gDlFiles;
        size = 0;
        for (i = 0; i < count; i++, file++) {
            file->base = base + size;
            base = file->base;
            size = file->size;
        }
    }
    _cnet_Return_CallBack(0);
}

extern u32 D_0068771C[];            /* the files' bytes received so far (NetPiece.got) */
void __cnet_CallBack_Result_DlFileList();
void __cnet_CallBack_Result_DlData();

/* Burst job 11's steps: asks for the list of files, then downloads each file 0x200 bytes at a time to where it goes,
   moving to the next file once the last part has arrived, and reports to the callback how it went.
   Both games. */
void Download_RunJob(int unused) {
    CNET_RES res;
    CNET_BURST *const b = &CnetSys_w.burst[11];
    u32 n;
    s32 off;
    s32 phase;
    void (*cb)();

    if (b->state != 0) switch (phase = b->x21) {
    case 0:
        b->x21 = phase + 1;
        b->a08 = 0;
        b->a0C = 0;
        b->res = 0;
        b->cnt = 0;
        gDlFileCount[0] = 0;
        memset(gDlFiles, 0, 0x180);
        func_005D0F80(__cnet_CallBack_Result_DlFileList);
        break;
    case 1:
        if (b->res == 1) {
            b->res = 0;
            if (gDlFileCount[0] == 0) {
#ifdef VERSION_F1_US    /* US File 1 ends the job as an error when the list is empty */
                b->x21 = 5;
#else
                b->x21 = 4;
#endif
            } else {
                b->x21++;
            }
        } else if (b->res == 2) {
            b->x21 = 5;
        }
        break;
    case 2:
        b->res = 0;
        n = b->a08;
        off = b->a0C;
        if (__cnetSub_Get_RestBgWork() > 0) {
            cnLBS_Read_DlData((u8)n, off, 0x200, __cnet_CallBack_Result_DlData);
            b->a0C += 0x200;
            if (off + 0x200 >= ((NetPiece *)gDlFiles)[n].size) {
                b->x21++;
            }
        }
        break;
    case 3:
        n = b->a08;
        if (((NetPiece *)gDlFiles)[n].size <= D_0068771C[n * 3]) {
            if (gDlFileCount[0] > n + 1) {
                b->a08 = n + 1;
                b->a0C = 0;
                b->x21 = 2;
            } else {
                b->x21++;
            }
        }
        break;
    case 4:
        res.val = 0;
        b->state = 0;
        b->x21 = 0;
        cb = b->cb;
        cb(res, &res);
        break;
    case 5:
        res.val = -1;
        b->state = 0;
        b->x21 = 0;
        cb = b->cb;
        cb(res, &res);
        break;
    }
}
