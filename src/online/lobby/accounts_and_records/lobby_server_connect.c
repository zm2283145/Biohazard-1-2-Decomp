/* BOTH GAMES | online > lobby > accounts and records > lobby_server_connect.c */
/* NETWK.BIN: the steps that connect the game to the lobby server and retry when the connection fails. */
#include "common.h"
#include "capcom/types_4.h"
#include "capcom/sk_g.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_ver.h"
#include "netwk_lobby_screens.h"

s32 CpInetTcpGetStatus(s32, void *);
s32 CpInetTcpRecv(s32, void *, s16);
void LobbyRecv_Reset(void);

/* Reads one lobby message from sock: the 12 header bytes into hdr, then the payload (hdr bytes 4-5, big-endian,
   long) into data, part by part when it is longer than max. Returns -1 on a socket error, 1 when the message is
   complete, the part number when data filled up, else 0. The receive state is the one LobbyRecv_Reset clears.
   Both games. */
s32 receive_lobby_packet(s32 sock, u8 *hdr, u8 *data, u32 max) {
    s32 got;
    s32 n;
    s32 r;

    if (CpInetTcpGetStatus(sock, gLobbyTcpStatus) < 0) {
        return -1;
    }
    if (gLobbyTcpStatus[0] != 4) {
        return -1;
    }
    if (gLobbyRecvHdrDone == 0 && D_0031E83A[0] >= 0xCU) {
        if (CpInetTcpRecv(sock, hdr, 0xC) != 0xC) {
            return -1;
        }
        gLobbyRecvHdrDone = 1;
        gLobbyRecvSize = (u16)(hdr[4] << 8);
        gLobbyRecvSize += hdr[5];
        gLobbyRecvSize = (u16)gLobbyRecvSize;
        D_0031E83A[0] -= 0xC;
        gLobbyRecvGot = 0;
    }
    if (gLobbyRecvHdrDone != 0) {
        got = gLobbyRecvGot;
        n = gLobbyRecvSize - got;
        if (n == 0) {
            LobbyRecv_Reset();
            return 1;
        }
        if (D_0031E83A[0] < n) {
            n = D_0031E83A[0];
        }
        if (max - got < n) {
            n = max - got;
        }
        if (0 < n) {   /* match: n > 0 compiles to blez */
            r = CpInetTcpRecv(sock, data + got, n);
            if (r < 0) {
                return -1;
            }
            gLobbyRecvGot += r;
            if (gLobbyRecvSize == gLobbyRecvGot) {
                LobbyRecv_Reset();
                return 1;
            }
            if (gLobbyRecvGot == max) {
                gLobbyRecvGot = 0;
                gLobbyRecvSize -= max;
                return ++gLobbyRecvPart;
            }
        }
    }
    return 0;
}

/* Clears the state of the steps that connect to the lobby server.
   Both games. */
void LobbyConnect_Reset(void) {
    memset(D_0023C200, 0, 8);
}

s32 LobbyServer_Connect(s32);

/* Runs one step of the connection to the lobby server; returns 1 once it is connected, 0 while it is still working and
   -1 on failure.
   Both games. */
s32 poll_lobby_connect(void) {
    switch (LobbyServer_Connect(1)) {
    case -1:
        return -1;
    case -2:
        return 0;
    case 0:
        return 1;
    default:
        return -1;
    }
}

s32 InetDnsGetIPAddress();
s32 connect_ps2(u32, u16, s32);
#ifdef VERSION_F2
extern u8 D_008B90AC[], gAccountList[];
#endif

/* Connects to the lobby server of the chosen account: reads the account's "host:port" text, looks the host up, opens
   the connection and waits up to 20 seconds for it to open. Returns 0 once connected, -1 on failure and -2 while
   working.
   Both games. */
s32 LobbyServer_Connect(s32 unused) {
    u32 addr = 0;
    u8 *p;
    s32 i;

    switch (*(s16 *)D_0023C200) {
    case 0:
        D_006A7C90[0] = 0;
        D_0023C1D4 = 0;
        D_0023C1D8 = 0;
        D_0023C206 = 0;
        memset(D_006A7C90, 0, 0x40);
        for (i = 0; i < 10; i++) {
            if (strncmp((char *)D_008B8EE0, gAccountTexts + i * 0x101 + 0x603, 0xC) == 0) {
                strncpy((char *)D_006A7C90, gAccountTexts + i * 0x62 + 0x22F, 0x40);
#ifdef VERSION_F2
                memcpy(D_008B90AC, gAccountList + i * 0x104 + 0xD, 0x40);
#endif
                break;
            }
        }
        for (p = D_006A7C90;; p++) {
            if (*p == ':') {
                break;
            }
            if (*p == 0) {
                break;
            }
        }
        if (*p == ':') {
            *p++ = 0;
            while (*p != ' ' && *p != 0) {
                D_0023C1D4 *= 10;
                D_0023C1D4 += (u16)(*p++ - '0');
            }
        }
        *(s16 *)D_0023C200 = 1;
        return -2;
    case 1:
        switch (InetDnsGetIPAddress(&D_0023C206, &D_0023C1D8, &addr, D_006A7C90)) {
        case 0:
            return -2;
        case 1:
            D_0023C206 = 0;
            break;
        case -1:
            D_0023C206 = 0;
            return -1;
        }
        if ((gConnSocket[0] = connect_ps2(addr, (u16)(((D_0023C1D4 << 8) & 0xFF00) | ((D_0023C1D4 >> 8) & 0xFF)), 0)) < 0) {
            return -1;
        }
        D_0023C204 = 0;
        *(s16 *)D_0023C200 = 2;
        D_0023C202 = 0x3C;
        return -2;
    case 2:
        if (0 < --D_0023C202) {
            return -2;
        }
        D_0023C202 = 0x3C;
        D_0023C204++;
        if (D_0023C204 > 0x14) {
            CpInetTcpAbort(gConnSocket[0]);
            CpInetTcpDelete(gConnSocket);
            D_0023C202 = 0;
            D_0023C204 = 0;
            return -1;
        }
        if (CpInetTcpGetStatus(gConnSocket[0], gLobbyTcpStatus) < 0) {
            CpInetTcpAbort(gConnSocket[0]);
            CpInetTcpDelete(gConnSocket);
            return -1;
        }
        if (gLobbyTcpStatus[0] != 4) {
            return -2;
        }
        D_0023C202 = 0;
        D_0023C204 = 0;
        *(s16 *)D_0023C200 = 0;
        return 0;
    }
    return -1;
}

/* Clears the retry counters of the connection to the game server.
   Both games. */
void LobbyConnect_ResetRetries(void) {
    memset(&gInetRetry, 0, 8);
}

/* Connection step 0: counts the attempt, resets the wait counters and closes the old socket.
   Both games. */
void LobbyConnect_StepStart(void) {
    gInetRetry.a++;
    gInetRetry.b = 0;
    gInetRetry.c = 0;
    CpInetTcpAbort(gConnSocket[0]);
    CpInetTcpDelete(gConnSocket);
}

void cnLBS_Get_GameServerAddress(u32 *, u16 *);

/* Connection step 1: opens a connection to the game server's address and waits 300 frames for it; after more than three
   tries it gives up (step 99).
   Both games. */
void LobbyConnect_StepOpenSocket(void) {
    u32 addr;
    u16 port;

    if (--gInetRetry.b <= 0) {
        gInetRetry.c++;
        gInetRetry.b = 0;
        if (gInetRetry.c > 3) {
            gInetRetry.a = 0x63;
            gInetRetry.b = 0;
            D_31F843[0] = 5;
            gInetRetry.c = 0;
        } else {
            cnLBS_Get_GameServerAddress(&addr, &port);
            if ((gConnSocket[0] = connect_ps2(addr, port, 0)) < 0) {
                gInetRetry.b = 0x12C;
            } else {
                gInetRetry.a++;
                gInetRetry.b = 0x12C;
            }
        }
    }
}

void LobbyToMcsInit(s8, s8, u8 *);
void LobbyToMcsInitSocket(s32);

/* Connection step 3: starts the lobby's message exchange on the new socket (LobbyToMcsInit) and allows 1,800 frames for
   the server's challenge.
   Both games. */
void LobbyConnect_StepStartMessages(void) {
    gInetRetry.a++;
    LobbyToMcsInit(gNetFrontVars.playerCount, D_0023C0B4, D_0062E752);
    LobbyToMcsInitSocket(gConnSocket[0]);
    gInetRetry.b = 0x708;
}

s32 receive_lobby_packet(s32, u8 *, u8 *, u32);
void mmbbc_encode(u8 *, u8 *, u16);
void Mcs_SetSendCommand(NetSendWork *, s32);
void SetSendCategory(NetSendWork *, s32);
void SetSendStringData(NetSendWork *, u8 *, s32);
void SetSendCommandLen(NetSendWork *);
s32 CpInetTcpSend(s32, void *, s16);

/* Connection step 4: waits for the server's challenge (message 0x1031) and answers it with the account's secret text
   encoded with the server's number. Gives up (step 99) when the time runs out, on a read error or on a short send.
   Both games. */
void LobbyConnect_StepAnswerChallenge(void) {
    u8 out[0x20];
    u8 coded[0x10];
    s32 size;

    if (gInetRetry.b-- < 0) {
        gInetRetry.a = 0x63;
        D_31F843[0] = 5;
        return;
    }
    switch (receive_lobby_packet(gConnSocket[0], recv_header, recv_work, 0x600)) {
    case 1:
    default:
        break;
    case 0:
        return;
    case -1:
        gInetRetry.a = 0x63;
        D_31F843[0] = 5;
        return;
    }
    switch ((u16)((u16)(recv_header[2] << 8) | recv_header[3])) {
    case 0x1031:
        mmbbc_encode(coded, D_008B5BC1, (u16)(recv_header[6] << 8) + recv_header[7]);
        Mcs_SetSendCommand(&send_work, 0x1031);
        SetSendCategory(&send_work, 2);
        send_work.head[6] = recv_header[6];
        send_work.head[7] = recv_header[7];
        SetSendStringData(&send_work, coded, 0xA);
        SetSendCommandLen(&send_work);
        memcpy(out, send_work.head, 0xC);
        memcpy(out + 0xC, send_work.body, send_work.len);
        size = send_work.len + 0xC;
        if (CpInetTcpSend(gConnSocket[0], out, size) != size) {
            gInetRetry.a = 0x63;
            D_31F843[0] = 5;
        } else {
            gInetRetry.a++;
        }
        break;
    }
}

/* Connection step 5: moves on to the next step.
   Both games. */
void LobbyConnect_StepAdvance(void) {
    gInetRetry.a = (s16) (gInetRetry.a + 1);
}

void start_game_from_lobby(void);

/* Connection step 6: the connection is ready, so it starts the game from the lobby.
   Both games. */
void LobbyConnect_StepStartGame(void) {
    start_game_from_lobby();
}

void release_scene_model_motion_caches_and_mode3_service_candidate(void);
void init_lobby_avatar_workspace(void);
void register_unique_render_callback_up(void (*)(void));
void draw_overlay_pool_and_avatars(void);
void Lobby_InitKeyboard(void);
void Lobby_LoadFontAndDictionary(void);

/* Connection failed (step 99): sets the lobby's avatars, widgets and keyboard up again and returns the account screens
   to their first state.
   Both games. */
void LobbyConnect_StepFailed(void) {
    D_008B910C[0] = 3;
    D_0023C290 = 1;
    release_scene_model_motion_caches_and_mode3_service_candidate();
    init_lobby_avatar_workspace();
    clear_overlay_callback_pool();
    register_unique_render_callback_up(draw_overlay_pool_and_avatars);
    Lobby_InitKeyboard();
    Lobby_LoadFontAndDictionary();
    AccountScreens_Restart();
}

void LobbyConnect_StepStart(void);
void LobbyConnect_StepOpenSocket(void);
void LobbyConnect_StepStartMessages(void);
void LobbyConnect_StepAdvance(void);
void LobbyConnect_StepStartGame(void);
void LobbyConnect_StepFailed(void);
void func_005BBD90(void);
void LobbyConnect_StepAnswerChallenge(void);

/* Runs the connection step the retry counter names; returns 1 after the last step (6) has run.
   Both games. */
s32 LobbyConnect_RunStep(void) {
    switch (*(s16 *)&gInetRetry) {
    case 0:
        LobbyConnect_StepStart();
        break;
    case 1:
        LobbyConnect_StepOpenSocket();
        break;
    case 2:
        func_005BBD90();
        break;
    case 3:
        LobbyConnect_StepStartMessages();
        break;
    case 4:
        LobbyConnect_StepAnswerChallenge();
        break;
    case 5:
        LobbyConnect_StepAdvance();
        break;
    case 6:
        LobbyConnect_StepStartGame();
        return 1;
    case 99:
        LobbyConnect_StepFailed();
        return 0;
    }
    return 0;
}

/* Waits for the TCP connection to open, stepping back to retry after a pause when it fails or takes too long.
   Both games. */
void func_005BBD90(void) {
    if (--gInetRetry.b <= 0) {
        gInetRetry.a--;
        gInetRetry.b = 0xA;
        CpInetTcpAbort(gConnSocket[0]);
        CpInetTcpDelete(gConnSocket);
    } else if (CpInetTcpGetStatus(gConnSocket[0], gLobbyTcpStatus) < 0) {
        gInetRetry.a--;
        gInetRetry.b += 0xA;
        CpInetTcpAbort(gConnSocket[0]);
        CpInetTcpDelete(gConnSocket);
    } else if (gLobbyTcpStatus[0] == 4) {
        gInetRetry.b = 0;
        gInetRetry.c = 0;
        gInetRetry.a++;
    }
}
