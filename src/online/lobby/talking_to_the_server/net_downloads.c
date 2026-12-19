/* BOTH GAMES | online > lobby > talking to the server > net_downloads.c */
/* NETWK.BIN: downloading files from the lobby server: the request for each part of a file, its answer, and the
 * download job's callbacks for the file list and for each part.
 * Start at __cnet_CallBack_Result_DlFileList, the answer that starts the downloads.
 *
 * From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/net_downloads.c. */
#include "capcom/lbnet_proto.h"
#include "netwk_front.h"
#include "netwk_ver.h"

/* One file of the list that answers request 0x6881. */
typedef struct {
    u32 size;
    u32 got;                        /* bytes received so far */
    u32 base;                       /* where it goes */
} NetPiece;

/* A view of the files at D_00687718 from the start of the lobby work. */
typedef struct {
    u8 unk0[BY_GAME(0x3C068, 0x3676C)];
    NetPiece piece[1];
} NetPieceTable;

/* the last part received: its file, offset and length */
extern u8 D_00687898[];
extern u32 D_0068789C[], D_006878A0[];

int __cnet_SendReq_DlData(u8 file, int off, int n); /* the definition takes int */

/* Asks for n bytes of a file from off on (request 0x6882); done gets the reply. Returns the request's slot, -1 if none
   is free.
   Both games. */
// src: MH2 0x007018F0
int cnLBS_Read_DlData(u8 file, int off, int n, void (*done)()) {
    int slot = __cnetSub_Set_BgProcess(1, 0, done);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_DlData(file, off, n);
        return slot;
    }
    return -1;
}

/* The answer to request 0x6882: puts the part of the file in its place and counts it.
   match: the table is reached from CnetSys_w; by its own address the code is three instructions shorter.
   Both games. */
void _cnet_RecvFromLbs_AnswerDlData(void) {
    u8 file;
    u32 off;
    u32 len;

    if (CnetSys_w.rres == 0) {
        int r;
        NetPiece *piece;
        u32 dst;

        r = GetRecvData8(&file, recv_work);
        r = GetRecvData32(&off, r);
        r = GetRecvData32(&len, r);
        piece = &((NetPieceTable *)&CnetSys_w)->piece[file];
        dst = piece->base + off;
        piece->got += len;
        GetRecvDataOption3(dst, (u16)len, r);
        D_00687898[0] = file;
        D_0068789C[0] = off;
        D_006878A0[0] = len;
    }
    _cnet_Return_CallBack(0);
}

/* The answer to the request for the list of files to download: tells the download job the list has arrived (1), so it
   goes on to download the files, or that the request failed (2).
   Both games. */
void __cnet_CallBack_Result_DlFileList(CNET_RES res) {
    if (res.val == 0) {
        CnetSys_w.burst[11].res = 1;
        return;
    }
    CnetSys_w.burst[11].res = 2;
}

/* The answer to one part of a file being downloaded: counts the part, or sets the count to 100 when it failed.
   Both games. */
void __cnet_CallBack_Result_DlData(NetResult res) {
    if (res.val == 0) {
        CnetSys_w.burst[11].res++;
    } else {
        CnetSys_w.burst[11].res = 100;
    }
}
