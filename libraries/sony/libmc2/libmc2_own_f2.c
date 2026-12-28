// cc: ee-gcc2.9-991111-01+as210 -O2 -G0 -fdata-sections
/* FILE 2 ONLY | libraries > sony > libmc2 > libmc2_own_f2.c */
/* The small functions of File 2's memory card library (libmc2) and its Dbc socket table that no donor has: the
   table lookups and the wrappers around the sockets. Built as the library was, with the compiler of Syphon Filter's
   libmc2 and the later assembler (it fills the branch delay slots). Members are named by offset until their use is
   shown; the functions keep their address names. */

#include "sdk/libmc2.h"

void func_00187F80();
s32 func_00181D30();
s32 sceDbcGetConnection();

s32 D_00216010 = 0;

char D_00229F80[32] = "Sony PS2 Memory Card Format";

char D_00229FA0[16] = " 1.2.0.0";

char f2_D_00229FB0[32] = "libmc2: Fatal Error [%08x]\n";

char f2_D_00229FF0[16] = "** PANIC!\n";

char D_00229F60[16] = {
    46, 0, 0, 0, 0, 0, 0, 0, 46, 46, 0, 0, 0, 0, 0, 0,
};

s32 D_00216320[6] = {
    0, 0, 0x49497350, 0x6462696C, 0x20206362, 0x30303832,
};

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
    char magic[0x1C];   /* 0x00: "Sony PS2 Memory Card Format" on a formatted card */
    char version[0xC];  /* 0x1C: "1.2.0.0": func_001831D8 reads the first two digits */
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    u16 unk2E;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3C;
    s32 unk40;
    s32 unk44;
    s32 unk48;
    s32 unk4C;
    s32 unk50[32];
    u32 unkD0[32];
    u8 unk150;
    u8 unk151;
    u16 unk152;
    s32 unk154;
    s32 unk158;
    s32 unk15C;
    s32 unk160;
    s32 unk164;
    s32 unk168;
    s32 unk16C;
    s32 unk170;
    s32 unk174;
    s32 unk178;
    s32 unk17C;
    s32 unk180;
} Mc2Port;

Mc2Port D_00216018[2] = {0};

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
    __builtin_memcpy(D_002772C8[i].cwd, D_00229F78, 2);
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

extern s32 D_00216320[];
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

    D_00216320[0] = 0;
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

    D_00216320[0] = 0;
    WaitSema(D_0026DDC4);
    SyncDCache(a, (char *)a + 0xFF);
    if (D_00216320[0] < a->unk0 && b->unk0 < a->unk0) {
        D_00216320[0] = a->unk0;
        return a;
    }
    if (b->unk0 > D_00216320[0] && a->unk0 < b->unk0) {
        D_00216320[0] = b->unk0;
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

/* A date and time of the card's format, copied whole (Syphon's libmc2 names the parts). */
typedef struct Mc2Date {
    u8 zero;
    u8 sec;
    u8 min;
    u8 hour;
    u8 day;
    u8 month;
    u16 year;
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
    u8 unk60;           /* a file with it set is not written (func_001858D0) */
    char unk61[0x19F];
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
    s32 page;

    clusters = info->w[2] / info->w[1];
    n = 0;
    for (i = 1; i < clusters; i++) {
        if (n >= 16) {
            return 1;
        }
        used = 0;
        page = i * info->w[1];
        per = 0x800u / info->w[0];
        func_00187F80(port, buf, page, per, 0);
        for (k = 0; k < (info->w[0] * per) >> 2; k++) {
            if (buf[k] != 0xFFFFFFFF) {
                used = 1;
                break;
            }
        }
        if (used > 0) {
            *out++ = i;
            n++;
        }
    }
    return 1;
}

/* Where the search for a free cluster starts: the first member of each 0x898-byte entry of the table at D_00277B58. */
typedef struct Mc2FreeCursor {
    s32 unk0;
    char unk4[0x894];
} Mc2FreeCursor;

extern Mc2FreeCursor D_00277B58[];

/* Finds a cluster of the card in port whose FAT entry has the top bit clear, from where the last search ended and
   then once from the start; its number, 0x8101001C in *err when there is none. */
// src: SYPHON src/lib/mc2fat/mc2fat.c _sceMcFatGetFreeClust
s32 func_00182D68(s32 port, s32 *err) {
    Mc2Port *card = &D_00216018[port];
    s32 i;

    *err = 0;
    while (1) {
        for (i = D_00277B58[port].unk0; i < card->unk170; i++) {
            s32 entry = func_00182A70(port, i, err);

            if (*err != 0) {
                return 0;
            }
            if (!(entry & 0x80000000)) {
                *err = 0;
                D_00277B58[port].unk0 = i;
                return i;
            }
        }
        if (D_00277B58[port].unk0 == 0) {
            break;
        }
        D_00277B58[port].unk0 = 0;
    }
    *err = 0x8101001C;
    return 0;
}

/* What func_001831D8 gives the caller about a card. */
typedef struct Mc2CardInfo {
    s32 type;       /* 2 for a memory card */
    s32 formatted;
    s32 free;       /* free clusters */
} Mc2CardInfo;

s32 func_00182F70(s32 port, Mc2Dirent *out, s32 cluster, s32 pos);
s32 func_00182E98(s32 port, s32 *err);
s32 func_00183180(s32 port, Mc2Port *card);
s32 func_00186B30(s32 port, s32 *spec);
s32 func_00186B90(s32 port);
s32 func_00187418(s32 port, s32 cluster);
s32 func_00187B78(s32 port);
s32 strncmp();
s32 strcmp();
extern char D_00229F60[];   /* "." */
extern char D_00229F68[];   /* ".." */
/* match: aligned, as the string literal the original used was (the copy below is made word by word) */
extern char D_00229F80[] __attribute__((aligned(4)));   /* "Sony PS2 Memory Card Format" */

/* Checks the card in port and, when it is new, reads its superblock: a card of version 1.1 or later with the format's
   name and a root directory that starts with "." and "..", whose usable end it sets. *info (when given) gets the type,
   whether it is formatted and its free clusters. 0x81019003 the first time after a new card is found. */
// src: SYPHON src/lib/func_002B7360.c _sceMcFatGetInfo
s32 func_001831D8(s32 port, Mc2CardInfo *info) {
    s32 spec[2];
    Mc2Dirent ent;
    s32 err;
    Mc2Port *card = &D_00216018[port];
    s32 type;
    s32 cluster, count, i, limit, n;

    if (!func_00188530(port)) {
        return 0x81010013;
    }
    if (info) {
        info->formatted = 0;
        info->type = 0;
        info->free = 0;
    }
    type = func_00186B50(port);
    if (type == 0) {
        return 0x81010013;
    }
    if (type == 2) {
        func_00187B78(port);
        D_002772C8[port].unk888 = 1;
    }
    if (D_002772C8[port].unk888) {
        if (!func_00186B30(port, spec)) {
            return 0x8101006F;
        }
        if (spec[0] == 0) {
            return 0x8101006F;
        }
        D_002772C8[port].unk894 = 0;
        D_002772C8[port].unk800 = -1;
        D_002772C8[port].unk804 = -1;
        D_002772C8[port].unk890 = 0;
        __builtin_memcpy(D_002772C8[port].cwd, D_00229F78, 2);
        if (!func_00186B90(port)) {
            return 0x8101006F;
        }
        if (info) {
            info->type = 2;
        }
        if (strncmp(card->magic, D_00229F80, 0x1B)) {
            if (info) {
                info->formatted = 0;
            }
            return 0x8101002F;
        }
        n = (card->version[0] - '0') * 10;
        n += card->version[2] - '0';
        if (n < 11) {
            return 0x81010086;
        }
        func_00183180(port, card);
        func_00187838(port, card->unk44, card->unk40);
        func_00187D40(port);
        cluster = card->unk34;
        limit = card->unk30 / 1000 * 1000 + 1;
        count = 0;
        for (i = 0; i < card->unk38; i++) {
            if (count == limit) {
                card->unk170 = cluster - card->unk34;
            }
            if (func_00187418(port, cluster) == 0) {
                count++;
            }
            cluster++;
        }
        err = func_00182F70(port, &ent, card->unk3C, 0);
        if (err) {
            return err;
        }
        if (!(ent.mode & 0x8000)) {
            return 0x8101002F;
        }
        if (strcmp(ent.name, D_00229F60)) {
            return 0x8101002F;
        }
        err = func_00182F70(port, &ent, card->unk3C, 1);
        if (err) {
            return err;
        }
        if (!(ent.mode & 0x8000)) {
            return 0x8101002F;
        }
        if (strcmp(ent.name, D_00229F68)) {
            return 0x8101002F;
        }
        D_002772C8[port].unk88C = 1;
    }
    if (!D_002772C8[port].unk88C) {
        return 0x8101002F;
    }
    if (info) {
        n = func_00182E98(port, &err);
        if (err) {
            return err;
        }
        info->formatted = D_002772C8[port].unk88C;
        info->free = n;
        info->type = 2;
    }
    if (D_002772C8[port].unk888) {
        D_002772C8[port].unk888 = 0;
        return 0x81019003;
    }
    return 0;
}

char *func_00182508(char *str, char *delim);
s32 func_001840A8(s32 port, Mc2Dirent *out, s32 *pos, char *name, s32 cluster, s32 count);

/* Follows path from the root directory, one name at a time. 0x81010011 when found: *st gets the entry, *x the
   cluster of its directory and *y its place there. 0x81010002 when only the last name is missing: *st gets the
   directory it would go in. 0x8101000D when a name on the way is hidden (mode 0x2000). */
// src: SYPHON src/lib/func_002B84E0.c _sceMcFatSearchFile
s32 func_00184320(s32 port, char *path, Mc2Dirent *st, s32 *x, s32 *y) {
    Mc2Dirent buf;
    Mc2Dirent dir;
    char name[0x20];
    s32 pos;
    Mc2Port *card = &D_00216018[port];
    char *p;
    s32 last;
    s32 r;

    last = 0;
    r = func_00182F70(port, &buf, card->unk3C, 0);
    if (r) {
        return r;
    }
    if (strlen(buf.name) >= 0x20) {
        return 0x81019002;
    }
    if (strcmp(buf.name, D_00229F60)) {
        return 0x81019002;
    }
    if (strcmp(path, D_00229F78) == 0) {
        *st = buf;
        return 0x81010011;
    }
    p = func_00182508(path, D_00229F78);
    while (1) {
        strcpy(name, p);
        p = func_00182508(0, D_00229F78);
        if (p == 0) {
            last = 1;
        }
        dir = buf;
        r = func_001840A8(port, &buf, &pos, name, dir.unk10, dir.size);
        if (buf.mode & 0x2000) {
            return 0x8101000D;
        }
        if (last == 1) {
            break;
        }
        if (r) {
            if (r == 0x81010002) {
                return 0x81019FFF;
            }
            return r;
        }
    }
    if (r == 0) {
        if (st) {
            *st = buf;
        }
        if (y) {
            *y = pos;
        }
        if (x) {
            *x = dir.unk10;
        }
        return 0x81010011;
    }
    if (r == 0x81010002) {
        if (st) {
            *st = dir;
        }
        if (y) {
            *y = 0;
        }
        if (x) {
            *x = dir.unk10;
        }
        return 0x81010002;
    }
    return r;
}

s32 func_00184770();

extern Mc2Dirent D_00278400[];  /* the two-entry directory cluster buffer */
s32 func_00187390();
s32 func_001873B0();
s32 func_00182C38();

/* Puts entry into the first unused place among a directory's entries (after the first skip of them), adding a
   cluster to the directory when it is full, and raises the count of its parent's entry; returns the place, -1 with
   *err on failure. Syphon's _CreateEntry.
   match: the parent's update is written out twice (once where a free place is found, once after a new cluster), with
   no goto: the compiler joins the two copies itself, and it moves the first copy's failure blocks to the end. */
/* @bug: when the directory has no parent entry, the new-cluster path returns 0x81019002 itself instead of -1 with
   *err set, as the other path does. */
// src: SYPHON src/lib/func_002B8C10.c _CreateEntry
s32 func_00184A48(s32 port, Mc2Dirent *entry, u32 cluster, s32 skip, s32 *err) {
    Mc2Dirent buf;
    Mc2Dirent parent;
    s32 count = 0;
    s32 root = cluster == 0;
    s32 i;
    u32 old;
    s32 r;
    Mc2Dirent *p;

    parent.unk10 = -1;
    for (;;) {
        if (!func_00187390(port, D_00278400, cluster, 1)) {
            *err = 0x8101006F;
            return -1;
        }
        for (i = 0, p = D_00278400; i < 2; i++, p++, count++) {
            if (p->mode & 0x8000) {
                if (!strcmp(p->name, D_00229F60)) {
                    parent = *p;
                }
            }
            if (!(p->mode & 0x8000) || skip == 0) {
                *p = *entry;
                if (!func_001873B0(port, D_00278400, cluster, 1)) {
                    *err = 0x8101006F;
                    return -1;
                }
                if (skip == 0) {
                    if (parent.unk10 == -1) {
                        *err = 0x81019002;
                        return -1;
                    }
                    r = func_00182F70(port, &buf, parent.unk10, parent.unk14);
                    *err = r;
                    if (r) {
                        return -1;
                    }
                    buf.size++;
                    r = func_00184770(port, &buf, parent.unk10, parent.unk14);
                    *err = r;
                    if (r) {
                        return -1;
                    }
                }
                *err = 0;
                return count;
            }
            skip -= skip > 0;
        }
        if (!root && count >= 20) {
            *err = 0x81010017;
            return -1;
        }
        old = cluster;
        cluster = func_00182B88(port, old, err);
        if (*err) {
            return -1;
        }
        if (cluster == -1) {
            cluster = func_00182D68(port, err);
            if (*err) {
                return -1;
            }
            func_00182C38(port, old, cluster | 0x80000000, err);
            if (*err) {
                return -1;
            }
            func_00182C38(port, cluster, -1, err);
            if (*err) {
                return -1;
            }
            p = D_00278400;
            *p++ = *entry;
            p->mode = 0;
            if (!func_001873B0(port, D_00278400, cluster, 1)) {
                *err = 0x8101006F;
                return -1;
            }
            if (parent.unk10 == -1) {
                return 0x81019002;
            }
            r = func_00182F70(port, &buf, parent.unk10, parent.unk14);
            *err = r;
            if (r) {
                return -1;
            }
            buf.size++;
            r = func_00184770(port, &buf, parent.unk10, parent.unk14);
            *err = r;
            if (r) {
                return -1;
            }
            *err = 0;
            return count;
        }
        cluster &= 0x7FFFFFFF;
    }
}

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
    ent.modified.year = year + 2000;
    ent.modified.month = (clock[6] >> 4) * 10 + (clock[6] & 0xF);
    ent.modified.day = (clock[5] >> 4) * 10 + (clock[5] & 0xF);
    ent.modified.hour = (clock[3] >> 4) * 10 + (clock[3] & 0xF);
    ent.modified.min = (clock[2] >> 4) * 10 + (clock[2] & 0xF);
    ent.modified.sec = (clock[1] >> 4) * 10 + (clock[1] & 0xF);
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
    ent.modified.year = year + 2000;
    ent.modified.month = (clock[6] >> 4) * 10 + (clock[6] & 0xF);
    ent.modified.day = (clock[5] >> 4) * 10 + (clock[5] & 0xF);
    ent.modified.hour = (clock[3] >> 4) * 10 + (clock[3] & 0xF);
    ent.modified.min = (clock[2] >> 4) * 10 + (clock[2] & 0xF);
    ent.modified.sec = (clock[1] >> 4) * 10 + (clock[1] & 0xF);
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


s32 func_00182628();
s32 func_00184918();
s32 func_00182388();
char *strrchr();
void *memcpy();

/* A BCD byte of the console's clock as a number. */
static __inline__ s32 bcd_to_int(u32 v) {
    s32 tens = (v >> 4) * 10;

    return tens + (v & 0xF);
}

/* Makes a file or directory entry at path (mode 0 means 0x8417, a file); a directory also gets its first cluster
   with "." and "..". 0x81019004 for a directory deeper than one level, 0x81010017 when the parent is full,
   0x8101001C when the card has no room, 0x8101006F when a write fails. */
// src: SYPHON src/lib/mc2fat/mc2fat.c _sceMcFatCreateFile
s32 func_00185138(s32 port, char *path, s32 mode) {
    Mc2Dirent parent;
    Mc2Dirent ent;
    char full[0x80];
    u8 rtc[8];
    s32 err;
    s32 root;
    s32 count;
    s32 free;
    s32 cl;
    s32 dir;
    s32 index;
    Mc2Dirent *p;

    err = func_00183FA0(port);
    if (err) {
        return err;
    }
    err = func_00184048(port, path, full);
    if (err) {
        return err;
    }
    mode = mode ? mode : 0x8417;
    if ((mode & 0x20) && func_00182628(full) >= 2) {
        return 0x81019004;
    }
    dir = mode & 0x20;
    root = func_00182628(full) == 1;
    err = func_00184320(port, full, &parent, 0, 0);
    if (err != 0x81010002) {
        return err;
    }
    //! @bug `count` is read here before it is assigned
    if (!root && parent.size - count >= 20) {
        return 0x81010017;
    }
    free = func_00182E98(port, &err);
    if (err) {
        return err;
    }
    count = func_00184918(port, parent.unk10, parent.size, &err);
    if (err) {
        return err;
    }
    {
        s32 required = dir ? 2 : 1;

        if (count > 0) {
            free++;
        }
        if (free < required) {
            return 0x8101001C;
        }
    }
    if (mode & 0x20) {
        cl = func_00182D68(port, &err);
        if (err) {
            return err;
        }
        func_00182C38(port, cl, -1, &err);
        if (err) {
            return err;
        }
    }
    func_00187E78(port, rtc);
    memset(&ent, 0, 0x200);
    ent.mode = mode;
    ent.unk10 = dir ? cl : -1;
    ent.size = dir ? 2 : 0;
    ent.created.year = bcd_to_int(rtc[7]) + 2000;
    ent.created.month = bcd_to_int(rtc[6]);
    ent.created.day = bcd_to_int(rtc[5]);
    ent.created.hour = bcd_to_int(rtc[3]);
    ent.created.min = bcd_to_int(rtc[2]);
    ent.created.sec = bcd_to_int(rtc[1]);
    ent.unk2 = 0;
    ent.created.zero = 0;
    ent.unk14 = 0;
    ent.modified = ent.created;
    *(s32 *)ent.unk20 = 0;
    __builtin_memcpy(ent.name, strrchr(full, '/') + 1, 32);
    index = func_00184A48(port, &ent, parent.unk10, parent.size, &err);
    if (index < 0) {
        return err;
    }
    if (mode & 0x20) {
        p = D_00278400;
        memset(p, 0, 0x200);
        p->mode = 0x8427;
        p->created.year = bcd_to_int(rtc[7]) + 2000;
        p->created.month = bcd_to_int(rtc[6]);
        p->created.day = bcd_to_int(rtc[5]);
        p->created.hour = bcd_to_int(rtc[3]);
        p->created.min = bcd_to_int(rtc[2]);
        p->created.sec = bcd_to_int(rtc[1]);
        p->unk14 = index;
        p->size = 0;
        p->unk2 = 0;
        p->unk10 = 0;
        p->modified = p->created;
        __builtin_memcpy(p->name, D_00229F60, 2);
        p++;
        memset(p, 0, 0x200);
        p->mode = 0x8427;
        p->created.year = bcd_to_int(rtc[7]) + 2000;
        p->created.month = bcd_to_int(rtc[6]);
        p->created.day = bcd_to_int(rtc[5]);
        p->created.hour = bcd_to_int(rtc[3]);
        p->created.min = bcd_to_int(rtc[2]);
        p->created.sec = bcd_to_int(rtc[1]);
        p->size = 0;
        p->unk2 = 0;
        p->created.zero = 0;
        p->unk10 = 0;
        p->unk14 = 0;
        p->modified = p->created;
        *(s32 *)p->unk20 = 0;
        __builtin_memcpy(p->name, D_00229F68, 3);
        if (!func_001873B0(port, D_00278400, ent.unk10, 1)) {
            return 0x8101006F;
        }
    }
    err = func_00184F18(port, parent.unk10, rtc);
    if (err) {
        return err;
    }
    if (!func_001829E0(port)) {
        return 0x8101006F;
    }
    if (func_00186E48(port) == 0) {
        return 0x8101006F;
    }
    return err;
}

/* Writes len bytes of data at offset off of the file at path, adding clusters to its chain as needed, then sets its
   size, its modified time and that of its directory; gives len, or an error word (0x81010016 when off is past the
   end, 0x8101001C when the card has no room). */
// src: SYPHON src/lib/mc2fat/mc2fat.c _sceMcFatWriteFile
s32 func_001858D0(s32 port, char *path, char *data, s32 off, s32 len) {
    Mc2Dirent st;
    char full[0x80];
    u8 rtc[8];
    s32 parent;
    s32 index;
    s32 err;
    s32 io;
    s32 total;
    s32 position;
    s32 n;
    u32 cl;
    u32 old;
    s32 need;
    s32 have;
    char *p;
    u32 cache;   /* the cluster buffer's address */

    err = func_00183FA0(port);
    if (err) {
        return err;
    }
    err = func_00184048(port, path, full);
    if (err) {
        return err;
    }
    err = func_00184320(port, full, &st, &parent, &index);
    if (err != 0x81010011) {
        return err;
    }
    if (st.unk60) {
        return 0x81019002;
    }
    {
        s32 type = st.mode & 0xF000;

        if (type != 0x8000 && type != 0xA000) {
            return 0x81019002;
        }
    }
    {
        s32 kind = st.mode & 0xF00;

        if (kind != 0x400 && kind != 0) {
            return 0x81019002;
        }
    }
    if (!(st.mode & 2)) {
        return 0x8101000D;
    }
    if (st.mode & 0x20) {
        return 0x81010002;
    }
    if (st.size < off) {
        return 0x81010016;
    }
    need = (off + len + 0x3FF) / 0x400;
    have = func_001830F0(port, st.unk10);
    if (have < 0) {
        return have;
    }
    if (have < need) {
        s32 space = func_00182E98(port, &err);

        if (err) {
            return err;
        }
        if (space < need - have) {
            return 0x8101001C;
        }
    }
    if (st.unk10 == 0xFFFFFFFF) {
        cl = func_00182D68(port, &err);
        if (err) {
            return err;
        }
        func_00182C38(port, cl, -1, &err);
        if (err) {
            return err;
        }
        func_00187E78(port, rtc);
        st.unk10 = cl;
        //! @bug `position` is read here before it is first assigned
        if (st.size < position) {
            st.size = position;
        }
        st.modified.year = bcd_to_int(rtc[7]) + 2000;
        st.modified.month = bcd_to_int(rtc[6]);
        st.modified.day = bcd_to_int(rtc[5]);
        st.modified.hour = bcd_to_int(rtc[3]);
        st.modified.min = bcd_to_int(rtc[2]);
        st.modified.sec = bcd_to_int(rtc[1]);
        err = func_00184770(port, &st, parent, index);
        if (err) {
            return err;
        }
        io = func_001829E0(port);
        if (!io) {
            return 0x8101006F;
        }
        io = func_00186E48(port);
        if (!io) {
            return 0x8101006F;
        }
    }
    total = len;
    cl = st.unk10;
    cache = (u32)D_00278400;
    p = data;
    position = off;
    while (1) {
        if (off < 0x400) {
            if (off > 0 || (off + len < 0x400 && position < st.size)) {
                io = func_00187390(port, D_00278400, cl, 1);
                if (!io) {
                    return 0x8101006F;
                }
            }
            if (0x400 - off >= len) {
                /* match: the offset is the first operand of the address add, as with an integer address */
                memcpy((void *)(off + cache), p, len);
                io = func_001873B0(port, cache, cl, 1);
                if (!io) {
                    return 0x8101006F;
                }
                position += len;
                break;
            }
            memcpy((void *)(off + cache), p, 0x400 - off);
            io = func_001873B0(port, cache, cl, 1);
            if (!io) {
                return 0x8101006F;
            }
            position += 0x400 - off;
            p += 0x400 - off;
            len -= 0x400 - off;
            off = 0;
        }
        old = cl;
        cl = func_00182B88(port, old, &io);
        if (io) {
            return io;
        }
        if (cl == -1) {
            cl = func_00182D68(port, &err);
            if (err) {
                return err;
            }
            func_00182C38(port, cl, -1, &err);
            if (err) {
                return err;
            }
            func_00182C38(port, old, cl | 0x80000000, &err);
            if (err) {
                return err;
            }
        }
        off = off ? off - 0x400 : off;
        cl &= 0x7FFFFFFF;
    }
    func_00187E78(port, rtc);
    if (st.size < position) {
        st.size = position;
    }
    st.mode |= 0x80;
    st.modified.year = bcd_to_int(rtc[7]) + 2000;
    st.modified.month = bcd_to_int(rtc[6]);
    st.modified.day = bcd_to_int(rtc[5]);
    st.modified.hour = bcd_to_int(rtc[3]);
    st.modified.min = bcd_to_int(rtc[2]);
    st.modified.sec = bcd_to_int(rtc[1]);
    err = func_00184770(port, &st, parent, index);
    if (err) {
        return err;
    }
    err = func_00184F18(port, parent, rtc);
    if (err) {
        return err;
    }
    io = func_001829E0(port);
    if (!io) {
        return 0x8101006F;
    }
    io = func_00186E48(port);
    return io ? total : 0x8101006F;
}

/* One directory entry as func_00186208 hands it out (0x38 bytes). */
typedef struct Mc2DirOut {
    Mc2Date created;
    Mc2Date modified;
    s32 size;
    u16 mode;
    u16 pad;
    char name[0x20];
} Mc2DirOut;

/* Lists the entries of a directory whose names fit the pattern at the end of path, after the first skip of them, up
   to max into out; with max 0 or less they are only counted. *count gets the number. The root's "." and ".." are left
   out; a "." entry gets the directory's own mode. */
// src: SYPHON src/lib/func_002BA220.c _sceMcFatGetDir
s32 func_00186208(s32 port, char *path, s32 skip, s32 max, Mc2DirOut *out, s32 *count) {
    char buf[0x80];
    char dir[0x80];
    char pat[0x40];
    Mc2Dirent ent;
    Mc2Dirent st;
    s32 err;
    s32 done = 0;
    s32 root;
    s32 n;
    s32 i;
    u32 cl;

    if (!func_00188530(port)) {
        return 0x81010013;
    }
    if (D_002772C8[port].unk88C == 0) {
        return 0x8101006F;
    }
    if (!func_00182670(port, path, buf) || !strcmp(buf, D_00229F78)) {
        return 0x81010016;
    }
    strcpy(dir, buf);
    *strrchr(dir, '/') = 0;
    strcpy(pat, &dir[strlen(dir) + 1]);
    if (strlen(dir) == 0) {
        err = func_00184320(port, D_00229F78, &st, 0, 0);
        root = 1;
        if (err != 0x81010011) {
            return err;
        }
    } else {
        err = func_00184320(port, dir, &st, 0, 0);
        root = 0;
        if (err != 0x81010011) {
            return err;
        }
    }
    if (!(st.mode & 0x20)) {
        return 0x81010014;
    }
    err = func_00182F70(port, &ent, st.unk10, 0);
    if (err) {
        if (err == 0x81010002) {
            err = 0x81019002;
        }
        return err;
    }
    if (!(ent.mode & 0x8000) || strcmp(ent.name, D_00229F60)) {
        return 0x81019002;
    }
    err = func_00182F70(port, &ent, st.unk10, 1);
    if (err) {
        if (err == 0x81010002) {
            err = 0x81019002;
        }
        return err;
    }
    if (!(ent.mode & 0x8000) || strcmp(ent.name, D_00229F68)) {
        return 0x81019002;
    }
    if (st.size < 2) {
        return 0x81019002;
    }
    n = 0;
    if (skip >= st.size) {
        if (count) {
            *count = 0;
        }
        return 0;
    }
    cl = st.unk10;
    if (root) {
        st.size -= 2;
        if (st.size == 0) {
            if (count) {
                *count = 0;
            }
            return 0;
        }
        cl = func_00182BD0(port, cl, &err);
        if (err == 0x81010059) {
            return 0x81019002;
        }
        if (err) {
            return err;
        }
    }
    while (!done && st.size) {
        if (!func_00187390(port, D_00278400, cl, 1)) {
            return 0x8101006F;
        }
        for (i = 0; i < 2; i++) {
            ent = D_00278400[i];
            ent.name[0x1F] = 0;
            if (ent.mode & 0x8000) {
                if (!(ent.mode & 0x2000)) {
                    if (func_00182388(ent.name, pat) == 1) {
                        if (skip == 0) {
                            if (out && max > 0) {
                                out->created = ent.created;
                                out->modified = ent.modified;
                                out->size = ent.size;
                                out->mode = ent.mode;
                                strcpy(out->name, ent.name);
                                if (!strcmp(ent.name, D_00229F60)) {
                                    out->mode = st.mode;
                                }
                                strcmp(ent.name, D_00229F68); /* the original compares with ".." and ignores it */
                                out++;
                            }
                            n++;
                            if (max > 0 && n >= max) {
                                done = 1;
                                break;
                            }
                        } else {
                            skip--;
                        }
                    }
                }
            }
            if (--st.size == 0) {
                done = 1;
                break;
            }
        }
        if (done == 1) {
            break;
        }
        cl = func_00182BD0(port, cl, &err);
        if (err == 0x81010059) {
            return 0x81019002;
        }
        if (err) {
            return err;
        }
    }
    if (count) {
        *count = n;
    }
    return 0;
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
   the slot's number, or -1. sceMc2CreateSocket passes its work area too, which this does not read. */
s32 func_001885A0(s32 *in, void *work) {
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

s32 func_00186E08();
s32 func_00186CA8();
s32 strcat();
extern char D_00229FA0[];
extern char f2_D_00229FB0[];

/* Formats the card in a port: writes a new superblock (clusters, the indirect and plain allocation tables with bad
   blocks left out), then the root directory with its "." and ".." entries stamped with the clock. Returns 0, or a
   memory card error code. (_sceMcFatFormat by its place and calls; the name is a guess.)
   File 2 only. */
s32 func_00183570(s32 port) {
    DbcBlock info;
    u8 rtc[8];
    /* match: an unused 16-byte local. The original's frame has 16 bytes between rtc (sp+0x10) and err (sp+0x30)
       that no instruction reads or writes; ee-gcc 2.9 keeps a slot for an unused array, so the source had one. What
       it was for is not known. */
    s32 pad[4];
    s32 err;
    Mc2Port *sb = &D_00216018[port];
    Mc2Dirent *ent;
    s32 i, j, k, r, cl, fat_clusters, ifc_clusters, limit, block_clusters, n;

    if (!func_00188530(port)) {
        return 0x81010013;
    }
    D_002772C8[port].unk894 = 0;
    D_002772C8[port].unk800 = -1;
    D_002772C8[port].unk804 = -1;
    D_002772C8[port].unk890 = 0;
    __builtin_memcpy(D_002772C8[port].cwd, D_00229F78, 2);
    if (!func_00186B30(port, info.w)) {
        return 0x8101006F;
    }
    if (!func_00186B90(port)) {
        return 0x8101006F;
    }
    if (strncmp(sb->magic, D_00229F80, 0x1B)) {
        for (i = 0; i < 32; i++) {
            sb->unkD0[i] = -1;
        }
        if (!func_00187460(port, &info, sb->unkD0)) {
            return 0x8101006F;
        }
    }
    memset(sb, 0, 0x28);
    __builtin_memcpy(sb->magic, D_00229F80, 28);
    strcat(sb->magic, D_00229FA0);
    sb->unk28 = info.w[0];
    sb->unk2A = 0x400 / info.w[0];
    sb->unk2C = info.w[1];
    sb->unk2E = 0xFF00;
    sb->unk30 = info.w[2] / sb->unk2A;
    sb->unk150 = 2;
    sb->unk151 = 0x2B;
    sb->unk154 = 0x400;
    sb->unk158 = 0x100;
    sb->unk3C = 0;
    sb->unk48 = 0;
    sb->unk4C = 0;
    sb->unk170 = 0;
    sb->unk15C = sb->unk2C / sb->unk2A;
    sb->unk164 = 0;
    sb->unk168 = 0;
    sb->unk16C = 0;
    sb->unk174 = -1;
    sb->unk178 = -1;
    sb->unk17C = -1;
    sb->unk180 = -1;
    sb->unk40 = info.w[2] / info.w[1] - 1;
    while (func_001873D0(port, sb->unk40)) {
        sb->unk40--;
    }
    sb->unk44 = sb->unk40 - 1;
    while ((r = func_001873D0(port, sb->unk44))) {
        sb->unk44--;
    }
    func_00187838(port, sb->unk44, sb->unk40);
    fat_clusters = (sb->unk30 * 4 - 1) / 1024 + 1;
    block_clusters = info.w[1] * info.w[0] / 1024;
    ifc_clusters = (fat_clusters * 4 - 1) / 1024 + 1;
    if (ifc_clusters > 32) {
        ifc_clusters = 32;
        fat_clusters = 0x2000;
    }
    cl = block_clusters;
    memset(sb->unk50, 0, 0x80);
    for (i = 0; i < ifc_clusters; i++) {
        do {
            r = func_00187418(port, cl);
            if (r == 1) {
                cl++;
            }
        } while (r);
        sb->unk50[i] = cl++;
    }
    k = 0;
    j = 0;
    for (i = 0; i < 256; i++) {
        D_002772C8[port].unk0[i] = -1;
    }
    for (i = 0; i < 256; i++) {
        D_002772C8[port].unk400[i] = -1;
    }
    for (i = fat_clusters - 1; i >= 0; i--) {
        while (func_00187418(port, cl)) {
            cl++;
        }
        if (!func_00186E08(port, D_002772C8[port].unk400, cl, 1)) {
            return 0x8101006F;
        }
        D_002772C8[port].unk0[j++] = cl;
        if (j >= 0x100 || i == 0) {
            if (!func_00186E08(port, D_002772C8[port].unk0, sb->unk50[k++], 1)) {
                return 0x8101006F;
            }
            for (j = 0; j < 256; j++) {
                D_002772C8[port].unk0[j] = -1;
            }
            j = 0;
        }
        cl++;
    }
    sb->unk34 = cl;
    n = 0;
    sb->unk38 = sb->unk44 * sb->unk2C / sb->unk2A - cl;
    limit = sb->unk30 / 1000 * 1000 + 1;
    for (i = 0; i < sb->unk38; i++, cl++) {
        if (n == limit) {
            sb->unk170 = cl - sb->unk34;
        }
        if (func_00187418(port, cl) == 1) {
            func_00182C38(port, i, -3, &err);
            if (err) {
                return err;
            }
        } else {
            if (n == 0) {
                sb->unk34 = cl;
            }
            func_00182C38(port, i, 0x7FFFFFFF, &err);
            if (err) {
                return err;
            }
            n++;
        }
    }
    if (n < limit) {
        return 0x81019001;
    }
    sb->unk38 = sb->unk44 * sb->unk2C / sb->unk2A - sb->unk34;
    cl = func_00182D68(port, &err);
    if (err) {
        return err;
    }
    if (cl) {
        scePrintf(f2_D_00229FB0, cl);
        return 0x81019001;
    }
    func_00187E78(port, rtc);
    ent = D_00278400;
    memset(ent, 0, 0x200);
    ent->mode = 0x8427;
    ent->size = 2;
    ent->created.year = bcd_to_int(rtc[7]) + 2000;
    ent->created.month = bcd_to_int(rtc[6]);
    ent->created.day = bcd_to_int(rtc[5]);
    ent->created.hour = bcd_to_int(rtc[3]);
    ent->created.min = bcd_to_int(rtc[2]);
    ent->created.sec = bcd_to_int(rtc[1]);
    ent->unk2 = 0;
    ent->created.zero = 0;
    ent->unk10 = 0;
    ent->unk14 = 0;
    ent->modified = ent->created;
    *(s32 *)ent->unk20 = 0;
    __builtin_memcpy(ent->name, D_00229F60, 2);
    ent++;
    memset(ent, 0, 0x200);
    ent->mode = 0xA426;
    ent->created.year = bcd_to_int(rtc[7]) + 2000;
    ent->created.month = bcd_to_int(rtc[6]);
    ent->created.day = bcd_to_int(rtc[5]);
    ent->created.hour = bcd_to_int(rtc[3]);
    ent->created.min = bcd_to_int(rtc[2]);
    ent->created.sec = bcd_to_int(rtc[1]);
    ent->size = 0;
    ent->unk2 = 0;
    ent->created.zero = 0;
    ent->unk10 = 0;
    ent->unk14 = 0;
    ent->modified = ent->created;
    *(s32 *)ent->unk20 = 0;
    __builtin_memcpy(ent->name, D_00229F68, 3);
    r = func_001873B0(port, D_00278400, 0, 1);
    if (!r) {
        return 0x8101006F;
    }
    func_00182C38(port, 0, -1, &err);
    if (err) {
        return err;
    }
    if (!func_00186E48(port)) {
        return 0x8101006F;
    }
    if (!func_001829E0(port)) {
        return 0x8101006F;
    }
    if (!func_00186CA8(port)) {
        return 0x8101006F;
    }
    D_002772C8[port].unk888 = 1;
    err = func_001831D8(port, 0);
    if (err == 0x81019003) {
        err = 0;
    }
    return err;
}

Mc2SockName f2_D_0022A030 = {
    { 0x434D, 0x5332, 0x434F, 0x454B, 84 },
};
