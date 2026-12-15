// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libmc2 > libmc2_own_f2.c */
/* The small functions of File 2's memory card library (libmc2) and its Dbc socket table that no donor has: the
   table lookups and the wrappers around the sockets. Built as the library was, with the compiler of Syphon Filter's
   libmc2 and the later assembler (it fills the branch delay slots). Members are named by offset until their use is
   shown; the functions keep their address names. */

#include "sdk/libmc2.h"

void func_00187F80();
s32 func_00181D30();
s32 sceDbcGetConnection();

// src: SYPHON src/lib/func_002B5F48.c sceMc2CheckAsync
s32 sceMc2CheckAsync(s32 a, s32 b) {
    return func_00181D30(1, a, b);
}

s32 func_00181E00(s32 a, s32 b) {
    return func_00181D30(0, a, b);
}

s32 func_00187838(s32 i, s32 a, s32 b) {
    D_0027D048[i].unk1C = a;
    D_0027D048[i].unk20 = b;
    return 1;
}

s32 func_00187860(s32 i, DbcBlock *p) {
    D_0027D048[i].unk8 = *p;
    return 1;
}

s32 func_001886C0(u32 i) {
    if (i >= 2) {
        return 0;
    }
    return D_0027D048[i].used != 0;
}

s32 func_001887A0(s32 i) {
    if (D_0027D048[i].used == 0) {
        return -1;
    }
    return D_0027D048[i].unk4;
}

s32 func_00188530(s32 i) {
    return sceDbcGetConnection(D_0027D048[i].unk4) != 3;
}

s32 func_00188568(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (D_0027D048[i].used == 0) {
            return i;
        }
    }
    return -1;
}

/* One of D_00278800's entries (0x2010 bytes). */
typedef struct Mc2Queue {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    char unk10[0x2000];
} Mc2Queue;

extern Mc2Queue D_00278800[2];

/* Marks the two entries of D_00278800 unused. */
s32 func_00186AF8(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        D_00278800[i].unk0 = -1;
        D_00278800[i].unkC = 0;
    }
    return 1;
}

/* One memory card port of D_00216018 (0x184 bytes). */
typedef struct Mc2Port {
    char unk0[0x2A];
    u16 unk2A;
    char unk2C[0xA4];
    s32 unkD0[32];
    char unk150[0x20];
    s32 unk170;
    char unk174[0x10];
} Mc2Port;

extern Mc2Port D_00216018[];

/* func_00188118 and func_00188138 are called here before their definitions, so as functions returning int. */
s32 func_00186DC8(s32 port, s32 a1, s32 a2, s32 a3) {
    u16 k = D_00216018[port].unk2A;

    return func_00188118(port, a1, a2 * k, k * a3);
}

s32 func_00186E08(s32 port, s32 a1, s32 a2, s32 a3) {
    u16 k = D_00216018[port].unk2A;

    return func_00188138(port, a1, a2 * k, k * a3);
}

s32 func_00186E48(s32 i) {
    s32 r = 1;

    if (D_00278800[i].unk0 != -1) {
        r = func_00186E08(i, (s32)D_00278800[i].unk10, D_00278800[i].unk0, D_00278800[i].unkC);
        D_00278800[i].unk0 = -1;
        D_00278800[i].unkC = 0;
    }
    return r;
}

s32 func_001873D0(s32 port, s32 v) {
    s32 i;
    Mc2Port *q = &D_00216018[port];

    for (i = 0; i < 32; i++) {
        if (q->unkD0[i] == v) {
            return 1;
        }
    }
    return 0;
}

/* Calls func_00187F80 with the 0x14 member of slot i as the fifth argument. */
void func_00188118(s32 i, s32 a1, s32 a2, s32 a3) {
    func_00187F80(i, a1, a2, a3, D_0027D048[i].unk8.w[3]);
}

extern s32 D_0026DDC4;


s32 WaitSema();
void SyncDCache();
s32 DeleteSema();
void sceDbcDeleteSocket();

/* Waits for the reply buffer's semaphore, makes the buffer visible from memory and returns it; an empty reply clears
   its 8 member. */
Mc2Reply *func_001876A8(void) {
    WaitSema(D_0026DDC4);
    SyncDCache(&D_0027F140, (char *)&D_0027F140 + 0x7F);
    if (D_0027F140.unk0 <= 0) {
        D_0027F140.unk8 = 0;
    }
    return &D_0027F140;
}

s32 func_001877C0(void) {
    s32 i;

    if (D_0026DDC4 >= 0) {
        DeleteSema(D_0026DDC4);
    }
    for (i = 0; i < 2; i++) {
        if (D_0027D048[i].used != 0) {
            sceDbcDeleteSocket(D_0027D048[i].unk4);
            D_0027D048[i].used = 0;
        }
    }
    return 1;
}


s32 func_00182858(s32 i) {
    D_002772C8[i].unk800 = -1;
    D_002772C8[i].unk804 = -1;
    D_002772C8[i].unk894 = 0;
    D_002772C8[i].unk888 = 1;
    D_002772C8[i].unk88C = 0;
    D_002772C8[i].unk890 = 0;
    /* match: the tag's address is formed from the table's start and the slot's offset */
    *(Mc2Tag *)((char *)&D_002772C8[0].unk808 + i * 0x898) = D_00229F78;
    return 1;
}

u32 func_00182B88();   /* (a, b, *err): reads a FAT entry */
s32 func_00182670();
s32 func_00182278();
s32 func_00182208();

/* The result of func_00182B88 with its top bit cleared; the end mark -1 sets the error 0x81010059, and an error already
   set gives 0. */
u32 func_00182BD0(s32 a, s32 b, s32 *err) {
    u32 r;

    r = func_00182B88(a, b, err);
    if (*err != 0) {
        return 0;
    }
    if (r == 0xFFFFFFFF) {
        *err = 0x81010059;
        return r;
    }
    r &= 0x7FFFFFFF;
    return r;
}

s32 func_00184048(s32 a, s32 b, s32 c) {
    if (func_00182670(a, b) == 0 || func_00182278(c) == 0) {
        return 0x81010016;
    }
    return func_00182208(c) != 0 ? 0 : 0x8101005B;
}

extern s32 D_00216320;
extern char D_00229FD8[];

typedef struct Mc2SemaParam {
    s32 unk0;
    s32 maxCount;
    s32 initCount;
    s32 unkC;
    s32 unk10;
    s32 option;
} Mc2SemaParam;

s32 CreateSema();

/* Creates the semaphore D_0026DDC4 and sets up the two Dbc socket slots; 0 when the semaphore can't be made. */
s32 func_00187730(void) {
    Mc2SemaParam sp;
    s32 i;

    D_00216320 = 0;
    sp.maxCount = 0x7F;
    sp.option = (s32)D_00229FD8;
    sp.initCount = 0;
    D_0026DDC4 = CreateSema(&sp);
    if (D_0026DDC4 < 0) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        D_0027D048[i].used = 0;
        D_0027D048[i].unk8.w[0] = 0x200;
        D_0027D048[i].unk8.w[1] = 0x10;
        D_0027D048[i].unk8.w[2] = 0x4000;
    }
    return 1;
}

/* Follows the FAT chain that starts at entry b and counts its entries; an error from func_00182B88 is returned
   as it is, a chain entry without the top bit (and not the end mark) is the error 0x81019002. */
s32 func_001830F0(s32 a, u32 b) {
    s32 err;
    s32 n;

    if (b == 0xFFFFFFFF) {
        return 0;
    }
    n = 1;
    /* match: written with gotos; every while, for and do spelling tried puts the step block after the loop head. */
    goto test;
step:
    n++;
    b &= 0x7FFFFFFF;
test:
    b = func_00182B88(a, b, &err);
    if (err != 0) {
        return err;
    }
    if (b == 0xFFFFFFFF) {
        return n;
    }
    if ((s32)b < 0) {
        goto step;
    }
    return 0x81019002;
}

extern s32 D_00216010;
extern s32 D_0026B1AC;
extern s32 D_0026B1A4;

s32 func_00188758();
s32 WaitSema();
s32 SignalSema();
s32 func_00188530(s32 i);
s32 func_00186B50();
s32 func_00186B70();
s32 func_00187D40(s32 slot);

/* Queues one request: returns 0 once it is stored and the worker's semaphore signalled, or an error word. */
s32 func_00181018(s32 a) {
    if (D_00216010 == 0) {
        return 0x81018001;
    }
    a = func_00188758(a);
    if (a < 0) {
        return 0x81018002;
    }
    WaitSema(D_0026B1AC);
    if (D_0026AC80.unk4 != 0) {
        SignalSema(D_0026B1AC);
        return 0x81010010;
    }
    D_0026AC80.unk0 = a;
    D_0026AC80.unk4 = 0x64;
    SignalSema(D_0026B1A4);
    SignalSema(D_0026B1AC);
    return 0;
}

s32 func_00183FA0(s32 port) {
    if (func_00188530(port) == 0) {
        return 0x81010013;
    }
    if (func_00186B50(port) == 0 || D_002772C8[port].unk888 == 1) {
        return 0x81019003;
    }
    if (D_002772C8[port].unk88C == 0) {
        return 0x8101002F;
    }
    if (func_00186B70(port) == 0) {
        return 0x81010013;
    }
    func_00187D40(port);
    return 0;
}


/* Picks the newer of the two reply buffers (D_0027F140 and the one 0x80 bytes after it) once the semaphore says a
   reply is in; D_00216320 holds the last count taken. Gives the first buffer, with its 8 member cleared, when
   neither is newer. */
Mc2Reply *func_001875D8(void) {
    Mc2Reply *a = &D_0027F140;
    Mc2Reply *b = (Mc2Reply *)((char *)&D_0027F140 + 0x80);

    D_00216320 = 0;
    WaitSema(D_0026DDC4);
    SyncDCache(a, (char *)a + 0xFF);
    if (D_00216320 < a->unk0 && b->unk0 < a->unk0) {
        D_00216320 = a->unk0;
        return a;
    }
    if (b->unk0 > D_00216320 && a->unk0 < b->unk0) {
        D_00216320 = b->unk0;
        return &D_0027F1C0;
    }
    a->unk8 = 0;
    return a;
}

s32 sceDbcSendData3();
void *memset();
void sceMc2SifCallback();

/* Sends the reply request to the socket of slot i and returns the 8 member of the reply; 0 when the socket's
   connection is not up (3). */
s32 func_00187B78(s32 i) {
    s32 req;

    if (sceDbcGetConnection(D_0027D048[i].unk4) == 3) {
        return 0;
    }
    D_0027D0C0.unk14 = 0;
    D_0027D0C0.unk18 = 0;
    req = 0x2080;
    memset(&D_0027F140, 0, 0x100);
    D_00216324 = 0xD;
    while (sceDbcSendData3(D_0027D048[i].unk4, D_00216324, &req, &D_0027D0C0, sceMc2SifCallback) != 1) {
    }
    return func_001875D8()->unk8;
}

s32 func_00184320();
s32 func_00184918();

/* Runs the four steps of a read in turn (check the port, look the file up, read its entry, load the data); each
   step's error word stops it. 0x81010011 from the entry read means more data follows. */
s32 func_00186A30(s32 port, s32 name) {
    u32 info[0x80];
    u32 buf[0x20];
    s32 err;

    err = func_00183FA0(port);
    if (err != 0) {
        return err;
    }
    err = func_00184048(port, name, buf);
    if (err != 0) {
        return err;
    }
    err = func_00184320(port, buf, info, 0, 0);
    if (err != 0x81010011) {
        return err;
    }
    if (!(*(u16 *)info & 0x20)) {
        return 0x81010014;
    }
    {
        s32 r = func_00184918(port, info[4], info[1], &err);

        return err != 0 ? err : r;
    }
}

u32 strlen();
char *strcpy();

/* Queues the operation 0xC with a path (shorter than 0x80) and one argument; the errors are those of
   func_00181018, 0x8101005B for a path that is too long. */
s32 func_00181710(s32 a, char *path, s32 arg) {
    s32 *sem;

    if (D_00216010 == 0) {
        return 0x81018001;
    }
    a = func_00188758(a);
    if (a < 0) {
        return 0x81018002;
    }
    if (strlen(path) >= 0x80) {
        return 0x8101005B;
    }
    WaitSema(D_0026B1AC);
    if (D_0026AC80.unk4 != 0) {
        SignalSema(D_0026B1AC);
        return 0x81010010;
    }
    D_0026AC80.unk0 = a;
    D_0026AC80.unk4 = 0xC;
    strcpy(D_0026AC80.unk41C, path);
    D_0026AC80.unkC = arg;
    /* match: taking the address in its own statement keeps the store of arg ahead of the address's lui. */
    sem = &D_0026B1A4;
    SignalSema(*sem);
    SignalSema(D_0026B1AC);
    return 0;
}

/* The same with two paths, operation 9. */
s32 func_00181910(s32 a, char *path1, char *path2) {
    if (D_00216010 == 0) {
        return 0x81018001;
    }
    a = func_00188758(a);
    if (a < 0) {
        return 0x81018002;
    }
    if (strlen(path1) >= 0x80 || strlen(path2) >= 0x80) {
        return 0x8101005B;
    }
    WaitSema(D_0026B1AC);
    if (D_0026AC80.unk4 != 0) {
        SignalSema(D_0026B1AC);
        return 0x81010010;
    }
    D_0026AC80.unk0 = a;
    D_0026AC80.unk4 = 9;
    strcpy(D_0026AC80.unk41C, path1);
    strcpy(D_0026AC80.unk49C, path2);
    SignalSema(D_0026B1A4);
    SignalSema(D_0026B1AC);
    return 0;
}

/* The same with one path and no argument, operation 0xF. */
s32 func_00181A30(s32 a, char *path) {
    if (D_00216010 == 0) {
        return 0x81018001;
    }
    a = func_00188758(a);
    if (a < 0) {
        return 0x81018002;
    }
    if (strlen(path) >= 0x80) {
        return 0x8101005B;
    }
    WaitSema(D_0026B1AC);
    if (D_0026AC80.unk4 != 0) {
        SignalSema(D_0026B1AC);
        return 0x81010010;
    }
    D_0026AC80.unk0 = a;
    D_0026AC80.unk4 = 0xF;
    strcpy(D_0026AC80.unk41C, path);
    SignalSema(D_0026B1A4);
    SignalSema(D_0026B1AC);
    return 0;
}

/* Sends a request of kind 1 with the argument a, copying the slot's block, and tells whether the reply's 8 member is
   set; 0 when the socket's connection is not up. */
s32 func_00188400(s32 i, s32 a) {
    s32 req;

    if (sceDbcGetConnection(D_0027D048[i].unk4) == 3) {
        return 0;
    }
    D_0027D0C0.unk0 = 0;
    D_0027D0C0.unk4 = 1;
    D_0027D0C0.unk8 = D_0027D048[i].unk8.w[0];
    D_0027D0C0.unkC = D_0027D048[i].unk8.w[1];
    D_0027D0C0.unk10 = D_0027D048[i].unk8.w[2];
    D_0027D0C0.unk14 = 0;
    D_0027D0C0.unk18 = 0;
    D_0027D0C0.unk1C = 0;
    D_0027D0C0.unk20 = a;
    req = 0x2080;
    memset(&D_0027F140, 0, 0x100);
    SyncDCache(&D_0027F140, (char *)&D_0027F140 + 0xFF);
    D_00216324 = 9;
    while (sceDbcSendData3(D_0027D048[i].unk4, D_00216324, &req, &D_0027D0C0, sceMc2SifCallback) != 1) {
    }
    return func_001875D8()->unk8 != 0;
}

/* Sends a request of kind 0 and tells whether the reply's 8 member is set; 0 when the socket's connection is not
   up. */
s32 func_00187C50(s32 i) {
    s32 req;

    if (sceDbcGetConnection(D_0027D048[i].unk4) == 3) {
        return 0;
    }
    D_0027D0C0.unk14 = 0;
    D_0027D0C0.unk18 = 0;
    req = 0x2080;
    memset(&D_0027F140, 0, 0x100);
    SyncDCache(&D_0027F140, (char *)&D_0027F140 + 0xFF);
    D_00216324 = 0xC;
    while (sceDbcSendData3(D_0027D048[i].unk4, D_00216324, &req, &D_0027D0C0, sceMc2SifCallback) != 1) {
    }
    return func_001875D8()->unk8 != 0;
}

/* Sends a request of kind 4 with the slot's block and returns the reply's 8 member. */
s32 func_00187A78(s32 i) {
    s32 req;

    if (sceDbcGetConnection(D_0027D048[i].unk4) == 3) {
        return 0;
    }
    D_0027D0C0.unk8 = D_0027D048[i].unk8.w[0];
    D_0027D0C0.unkC = D_0027D048[i].unk8.w[1];
    D_0027D0C0.unk10 = D_0027D048[i].unk8.w[2];
    D_0027D0C0.unk14 = 0;
    D_0027D0C0.unk18 = 0;
    req = 0x2080;
    memset(&D_0027F140, 0, 0x100);
    D_00216324 = 4;
    while (sceDbcSendData3(D_0027D048[i].unk4, D_00216324, &req, &D_0027D0C0, sceMc2SifCallback) != 1) {
    }
    return func_001875D8()->unk8;
}

/* Sends a request of kind 0xA; when the reply's 8 member is set, copies its two words at 0xC to *out. */
s32 func_00187E78(s32 i, Mc2Pair *out) {
    s32 req;
    Mc2Reply *r;

    if (sceDbcGetConnection(D_0027D048[i].unk4) == 3) {
        return 0;
    }
    D_0027D0C0.unk14 = 0;
    D_0027D0C0.unk18 = 0;
    req = 0x2080;
    memset(&D_0027F140, 0, 0x100);
    D_00216324 = 0xA;
    while (sceDbcSendData3(D_0027D048[i].unk4, D_00216324, &req, &D_0027D0C0, sceMc2SifCallback) != 1) {
    }
    r = func_001875D8();
    if (r->unk8 == 0) {
        return 0;
    }
    *out = r->unkC;
    return r->unk8;
}

/* A request of kind 0xB for the sectors from a1: gives n, or 0 when the connection is down or the reply says no. */
s32 func_001882C8(s32 i, s32 sec, s32 n) {
    s32 req;

    if (sceDbcGetConnection(D_0027D048[i].unk4) == 3) {
        return 0;
    }
    D_0027D0C0.unk0 = sec;
    D_0027D0C0.unk4 = n;
    D_0027D0C0.unk8 = D_0027D048[i].unk8.w[0];
    D_0027D0C0.unkC = D_0027D048[i].unk8.w[1];
    D_0027D0C0.unk10 = D_0027D048[i].unk8.w[2];
    D_0027D0C0.unk14 = 0;
    D_0027D0C0.unk18 = 0;
    D_0027D0C0.unk1C = 0;
    D_0027D0C0.unk20 = 0;
    D_0027D0C0.unk24 = D_0027D048[i].unk8.w[3];
    req = 0x2080;
    memset(&D_0027F140, 0, 0x100);
    D_00216324 = 0xB;
    while (sceDbcSendData3(D_0027D048[i].unk4, D_00216324, &req, &D_0027D0C0, sceMc2SifCallback) != 1) {
    }
    if (func_001875D8()->unk8 == 0) {
        return 0;
    }
    return n;
}

/* Reads the card's page and block sizes and its size: sends a request of kind 3 and sets the slot's block from the
   reply's bytes (its 0x14 word becomes 1). Copies the block to *dst and gives 1; 0 when the connection is down or the
   reply says no. */
s32 func_001878A0(s32 i, DbcBlock *dst) {
    s32 req;
    Mc2Reply *r;
    u8 *b;

    if (sceDbcGetConnection(D_0027D048[i].unk4) == 3) {
        return 0;
    }
    req = 0x2080;
    D_0027D0C0.unk8 = 0;
    D_0027D0C0.unkC = 0;
    D_0027D0C0.unk10 = 0;
    D_0027D0C0.unk14 = 0;
    D_0027D0C0.unk18 = 0;
    D_0027D0C0.unk1C = 0;
    D_0027D0C0.unk20 = 0;
    D_0027D0C0.unk24 = 0;
    memset(&D_0027F140, 0, 0x100);
    SyncDCache(&D_0027F140, (char *)&D_0027F140 + 0xFF);
    D_00216324 = 3;
    while (sceDbcSendData3(D_0027D048[i].unk4, D_00216324, &req, &D_0027D0C0, sceMc2SifCallback) != 1) {
    }
    r = func_001875D8();
    if (r->unk8 == 0) {
        return 0;
    }
    b = (u8 *)r;
    D_0027D048[i].unk8.w[0] = b[0xC] + (b[0xD] << 8);
    D_0027D048[i].unk8.w[1] = b[0xE] + (b[0xF] << 8);
    D_0027D048[i].unk8.w[2] = b[0x10] + (b[0x11] << 8) + (b[0x12] << 16) + (b[0x13] << 24);
    D_0027D048[i].unk8.w[3] = 1;
    *dst = D_0027D048[i].unk8;
    return 1;
}

s32 func_001828C0();
s32 func_001829E0();

/* Reads the FAT entry n through the slot's one-sector cache, loading the sector first when it is not the cached one.
   The error word is 0x8101006F when the sector can't be read, and the result then 0. */
s32 func_00182A70(s32 slot, s32 n, s32 *err) {
    s32 lo = n % 256;
    s32 sec = func_001828C0(slot, n, err);

    if (*err != 0) {
        return 0;
    }
    if (D_002772C8[slot].unk800 != sec) {
        if (func_001829E0(slot) == 0) {
            *err = 0x8101006F;
            return 0;
        }
        if (func_00186DC8(slot, (s32)D_002772C8[slot].unk400, sec, 1) == 0) {
            *err = 0x8101006F;
            return 0;
        }
        D_002772C8[slot].unk800 = sec;
    }
    sec = D_002772C8[slot].unk400[lo];
    *err = 0;
    return sec;
}

/* A date and time of the card's format, copied whole. */
typedef struct Mc2Date {
    u8 b[8];
} Mc2Date;

/* A directory entry as the FAT code reads it (0x200 bytes). */
typedef struct Mc2Dirent {
    u16 mode;
    u16 unk2;
    s32 size;
    Mc2Date created;
    s32 unk10;
    s32 unk14;
    Mc2Date modified;
    char unk20[0x20];
    char name[0x20];
    char unk60[0x1A0];
} Mc2Dirent;

/* What the caller gets for a file: the dates, the size, the mode and the name. */
typedef struct Mc2Stat {
    Mc2Date created;
    Mc2Date modified;
    s32 size;
    u16 mode;
    u16 unk16;
    char name[0x20];
} Mc2Stat;

s32 func_00183FA0();
s32 func_00184048();
s32 func_00184320();

#ifdef NON_MATCHING /* 33 differ: scheduling of the loop set-up */
extern u32 D_0027C840[];

/* Lists the first (up to 16) clusters of the card, from the second on, that hold anything but erased words
   (0xFFFFFFFF) in their first 0x800 bytes' worth of pages: reads each one into D_0027C840 and writes its number to
   out. info is the card's block from func_001878A0 (page size, pages per cluster, number of pages). Always 1. */
s32 func_00187460(s32 port, DbcBlock *info, s32 *out) {
    u32 per;
    u32 *buf = D_0027C840;
    s32 clusters;
    s32 n;
    s32 i;
    s32 k;
    s32 used;

    clusters = info->w[2] / info->w[1];
    n = 0;
    for (i = 1; i < clusters && n < 16; i++) {
        used = 0;
        per = 0x800u / info->w[0];
        func_00187F80(port, buf, i * info->w[1], per, 0);
        for (k = 0; k < (info->w[0] * per) >> 2; k++) {
            if (buf[k] != 0xFFFFFFFF) {
                used = 1;
                break;
            }
        }
        if (used > 0) {
            out[n] = i;
            n++;
        }
    }
    return 1;
}
#endif

#ifdef NON_MATCHING /* 53 differ: the original keeps the port's entry address in a saved register and the product port * 0x898 in a saved register and on the stack */
/* Where the search for a free cluster starts: the first member of each 0x898-byte entry of the table at D_00277B58. */
typedef struct Mc2FreeCursor {
    s32 unk0;
    char unk4[0x894];
} Mc2FreeCursor;

extern Mc2FreeCursor D_00277B58[];

/* Finds a cluster of the card in port whose FAT entry has the top bit clear, from where the last search ended and
   then once from the start; its number, 0x8101001C in *err when there is none. */
s32 func_00182D68(s32 port, s32 *err) {
    s32 i;
    s32 v;

    *err = 0;
    for (;;) {
        for (i = D_00277B58[port].unk0; i < D_00216018[port].unk170; i++) {
            v = func_00182A70(port, i, err);
            if (*err != 0) {
                return 0;
            }
            if ((v & 0x80000000) == 0) {
                *err = 0;
                D_00277B58[port].unk0 = i;
                return i;
            }
        }
        if (D_00277B58[port].unk0 == 0) {
            *err = 0x8101001C;
            return 0;
        }
        D_00277B58[port].unk0 = 0;
    }
}
#endif

s32 func_00182F70();
s32 func_00184770();
s32 strcmp();
extern char D_00229F60[];

/* Sets the modified time of the directory whose dot entry is at position pos to the time in clock (the BCD
   second, minute, hour, day, month and year of the console's clock: bytes 1 to 3 and 5 to 7). The dot entry gives
   where the directory's own entry is; 0x81019002 when pos is not a dot entry. */
s32 func_00184F18(s32 port, s32 pos, u8 *clock) {
    Mc2Dirent ent;
    Mc2Dirent dot;
    s32 r;
    s32 year;

    r = func_00182F70(port, &dot, pos, 0);
    if (r != 0) {
        return r;
    }
    if (strcmp(dot.name, D_00229F60) != 0) {
        return 0x81019002;
    }
    r = func_00182F70(port, &ent, dot.unk10, dot.unk14);
    if (r != 0) {
        return r;
    }
    year = (clock[7] >> 4) * 10 + (clock[7] & 0xF);
    *(u16 *)&ent.modified.b[6] = year + 2000;
    ent.modified.b[5] = (clock[6] >> 4) * 10 + (clock[6] & 0xF);
    ent.modified.b[4] = (clock[5] >> 4) * 10 + (clock[5] & 0xF);
    ent.modified.b[3] = (clock[3] >> 4) * 10 + (clock[3] & 0xF);
    ent.modified.b[2] = (clock[2] >> 4) * 10 + (clock[2] & 0xF);
    ent.modified.b[1] = (clock[1] >> 4) * 10 + (clock[1] & 0xF);
    return func_00184770(port, &ent, dot.unk10, dot.unk14);
}

s32 func_00186E48();

/* Sets the mode bits 0x180F (the others of a file's mode stay) of the file at path and its modified time to the
   console's clock now. The file has to exist (0x81010014 for an entry without the bit 0x20). */
s32 func_00186728(s32 port, char *path, u16 mode) {
    char full[0x80];
    Mc2Dirent ent;
    u8 clock[8];
    s32 pos;
    s32 flag;
    s32 r;
    s32 year;

    r = func_00183FA0(port);
    if (r != 0) {
        return r;
    }
    r = func_00184048(port, path, full);
    if (r != 0) {
        return r;
    }
    r = func_00184320(port, full, &ent, &pos, &flag);
    if (r != 0x81010011) {
        return r;
    }
    if (!(ent.mode & 0x20)) {
        return 0x81010014;
    }
    ent.mode = (ent.mode & 0xE7F0) | (mode & 0x180F);
    func_00187E78(port, (Mc2Pair *)clock);
    year = (clock[7] >> 4) * 10 + (clock[7] & 0xF);
    *(u16 *)&ent.modified.b[6] = year + 2000;
    ent.modified.b[5] = (clock[6] >> 4) * 10 + (clock[6] & 0xF);
    ent.modified.b[4] = (clock[5] >> 4) * 10 + (clock[5] & 0xF);
    ent.modified.b[3] = (clock[3] >> 4) * 10 + (clock[3] & 0xF);
    ent.modified.b[2] = (clock[2] >> 4) * 10 + (clock[2] & 0xF);
    ent.modified.b[1] = (clock[1] >> 4) * 10 + (clock[1] & 0xF);
    r = func_00184770(port, &ent, pos, flag);
    if (r != 0) {
        return r;
    }
    return func_00186E48(port) != 0 ? 0 : 0x8101006F;
}

/* Looks the path up and copies the entry's dates, size, mode and name to *out; the error word of the lookup, 0 when
   found. A NULL out only checks that it exists. */
s32 func_00185048(s32 port, char *path, Mc2Stat *out) {
    Mc2Dirent ent;
    char unused[0x20]; /* match: the original frame keeps 32 bytes after the entry that nothing touches */
    char full[0x80];
    s32 err;
    s32 r;

    err = func_00183FA0(port);
    if (err != 0) {
        return err;
    }
    err = func_00184048(port, path, full);
    if (err != 0) {
        return err;
    }
    r = func_00184320(port, full, &ent, 0, 0);
    if (r == 0x81010011) {
        r = 0;
    }
    err = r;
    if (out != 0 && err == 0) {
        strcpy(out->name, ent.name);
        out->created = ent.created;
        out->modified = ent.modified;
        out->size = ent.size;
        out->mode = ent.mode;
    }
    return err;
}


s32 scePrintf();

/* "** PANIC!\n" */
extern char f2_D_00229FF0[];

/* Sends the request; 0 when the connection is not up or the block's first two words are not set. Otherwise gives the
   reply's 8 member. */
s32 func_00187D40(s32 i) {
    s32 req;

    if (sceDbcGetConnection(D_0027D048[i].unk4) == 3) {
        return 0;
    }
    if (D_0027D048[i].unk8.w[0] == 0 || D_0027D048[i].unk8.w[1] == 0) {
        scePrintf(f2_D_00229FF0);
        return 0;
    }
    D_0027D0C0.unk8 = D_0027D048[i].unk8.w[0];
    D_0027D0C0.unkC = D_0027D048[i].unk8.w[1];
    D_0027D0C0.unk10 = D_0027D048[i].unk8.w[2];
    D_0027D0C0.unk14 = D_0027D048[i].unk20;
    D_0027D0C0.unk18 = D_0027D048[i].unk1C;
    D_0027D0C0.unk24 = D_0027D048[i].unk8.w[3];
    req = 0x2080;
    memset(&D_0027F140, 0, 0x100);
    D_00216324 = 6;
    while (sceDbcSendData3(D_0027D048[i].unk4, D_00216324, &req, &D_0027D0C0, sceMc2SifCallback) != 1) {
    }
    return func_001875D8()->unk8;
}

/* The socket's name, "MC2SOCKET" with its end mark, copied whole. */
typedef struct Mc2SockName {
    u16 h[5];
} Mc2SockName;

/* What sceDbcCreateSocket takes: the request words, the socket's name and the rest. */
typedef struct Mc2SockReq {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    Mc2SockName unk14;
    char unk1E[0x12];
} Mc2SockReq;

extern Mc2SockName f2_D_0022A030;

s32 func_00188568();
s32 sceDbcCreateSocket();

/* Makes a socket from the 4 words of in in the first free slot and sets the slot's block to its start values; gives
   the slot's number, or -1. */
s32 func_001885A0(s32 *in) {
    Mc2SockReq s;
    s32 i;
    s32 h;

    i = func_00188568();
    if (i < 0) {
        return -1;
    }
    s.unk0 = in[0];
    s.unk8 = in[1];
    s.unkC = in[2];
    s.unk10 = in[3];
    s.unk14 = f2_D_0022A030;
    s.unk4 = 2;
    s.unk0 |= 1;
    memset(&D_0027F140, 0, 0x100);
    h = sceDbcCreateSocket(&s, &D_0027F140, (char *)&D_0027F140 + 0x80);
    D_0027D048[i].unk4 = h;
    if (h < 0) {
        return -1;
    }
    D_0027D048[i].used = 1;
    D_0027D048[i].unk1C = 0;
    D_0027D048[i].unk20 = 0;
    D_0027D048[i].unk8.w[0] = 0x200;
    D_0027D048[i].unk8.w[1] = 0x10;
    D_0027D048[i].unk8.w[2] = 0x4000;
    return i;
}
