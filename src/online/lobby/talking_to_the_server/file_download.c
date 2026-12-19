/* BOTH GAMES | online > lobby > talking to the server > file_download.c */
/* NETWK.BIN: downloading the lobby's files from the server: request
   0x6881 gives each file's size, request 0x6882 its data; the files go one after another into one buffer. */
#include "capcom/lbnet_proto.h"

extern s32 D_0068770C[];            /* where the first file goes */
extern u8 D_00687714[];             /* the number of files */
extern u8 D_00687718[];             /* the files: 0x20 NetPiece */
void service_six_phase_legacy_blob_chunk_controller(int);
int func_005D10B0(void);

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
        D_0068770C[0] = base;
        D_00687714[0] = 0;
        memset(D_00687718, 0, 0x180);
        CnetSys_w.burst[11].cb = cb;
        CnetSys_w.burst[11].state = 1;
        CnetSys_w.burst[11].run = service_six_phase_legacy_blob_chunk_controller;
        CnetSys_w.burst[11].x21 = 0;
        return 0;
    }
    return -1;
}

/* The files of the download: how many and their list.
   Both games. */
s32 cnLBS_Get_FileDownloadInfo(u8 *count, u8 **list) {
    *count = D_00687714[0];
    *list = D_00687718;
    return 0;
}

/* Asks for the list of files (request 0x6881); done gets the reply. Returns the request's slot, -1 if none is free.
   Both games. */
// src: MH1 0x005AD7E0 (the same code as cnLBS_LogoutLobbyServer, other symbols)
int func_005D0F80(void (*done)()) {
    int slot = __cnetSub_Set_BgProcess(1, 0, done);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = func_005D10B0();
        return slot;
    }
    return -1;
}

/* The answer to request 0x6881: the size of each file. Each goes right after the one before.
   Both games. */
void read_file_sizes_answer(void) {
    s32 i;
    NetPiece *file = (NetPiece *)D_00687718;
    u8 count;

    if (CnetSys_w.rres == 0) {
        s32 r;
        u32 base;
        u32 size;

        r = GetRecvData8(&count, recv_work);
        D_00687714[0] = count;
        for (i = 0; i < count; file++, i++) {
            r = GetRecvData32(file, r);
        }
        base = D_0068770C[0];
        file = (NetPiece *)D_00687718;
        size = 0;
        for (i = 0; i < count; i++, file++) {
            file->base = base + size;
            base = file->base;
            size = file->size;
        }
    }
    _cnet_Return_CallBack(0);
}
