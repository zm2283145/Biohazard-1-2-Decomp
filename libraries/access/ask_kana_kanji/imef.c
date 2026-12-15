/* BOTH GAMES | libraries > access > ask kana kanji > imef.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): the ROM dictionary file, wide and narrow characters,
   dakuten and the dictionary's opening.
   C from Monster Hunter's decomp (mh1-xbox, MIT licence, Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors: LICENSES/borrowed-mh1.txt), src/main/ime/imef.c; MH1's names stay; where Outbreak's symbol lists use
   another name, a #define maps it.
   Build: every finished function here compiles to the game's bytes; the draft under NON_MATCHING do not yet.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.". */
#define power D_0023B790
#define goku_connect test_character_pair_class_against_owned_compressed_bitset
#define dic_fd D_0023B798
#define dic_rw D_0023B79C

#include "capcom/g_alias.h"
#include "capcom/types_4.h"

typedef long long s64;
typedef unsigned long long u64;
typedef struct NODE NODE;
typedef struct BS BS;
typedef struct KH KH;

typedef struct PW {
    s16 x00;
    u8 x02;
    u8 x03;
    s32 x04;
    u64 id;         /* 0x08 dictionary word id */
} PW;

extern struct KH {
    u8 flag;         
    u8 str[5];       
    u8 x06;
    u8 x07;
    PW *pw;          
    u16 x0C;
    u16 x0E;
    KH *next;        
};

typedef struct CH CH;
extern struct CH {
    s16 len;         
    u8 x02;
    u8 x03;
    s32 x04;
    u64 id;          
    u16 x10;
    u16 x12;
    CH *next;        
};

typedef struct PWM PWM;
extern struct PWM {
    s16 len;         
    u8 x02;
    u8 x03;
    u8 x04;
    u8 x05;
    PWM *next;       
};

typedef struct KL KL;
extern struct KL {
    BS *bs;          
    u16 pri;         
    KH *kh;          
    KL *next;        
};

typedef struct WD {
    u8 *yomi;       /* 0x00 */
    s16 len;        /* 0x04 */
    s8 x06;
    u8 x07;
    u8 x08;
    u8 *tango;      /* 0x0C */
} WD;

extern struct BS {
    s16 len;         
    u8 x02;
    u8 x03;
    PW *pw;          
    u16 x08;
    s16 x0A;
    BS *next;        
};

typedef struct HCHAR {
    s32 x00;
    void *ch;       /* 0x04 chmem list */
    BS *bs;         /* 0x08 bsmem list */
    KH *kh;         /* 0x0C candidate list */
    s32 x10;
    s8 x14;
    s8 x15;         /* bunsetu length */
    s8 x16;
    s8 x17;
    s8 x18;
    s8 x19;
    s8 x1A;
    s8 x1B;
} HCHAR;

typedef struct KANA {
    u16 ch;         /* 0x00 */
    u16 pad;
    s32 n;          /* 0x04 number of input chars */
} KANA;

typedef struct CNTAB {
    s16 a;
    s16 b;
} CNTAB;

typedef struct ASKROM {
    s64 rest;       /* 0x00 bytes left */
    u8 *cur;        /* 0x08 */
} ASKROM;

extern u16 asc2jis[256];
extern u8 spec_key_19[];
extern u16 spec_tran_20[];
extern u8 rmtype[256];
extern u8 btoudata[180];
extern u8 bitpool[992];
extern u8 power[8];
extern CNTAB cntab[114];
extern u8 offsetmap[256];
extern ASKROM gAskRom;
extern u8 *D_0023C110;
extern int D_0023C10C;
extern int dic_rw, dic_fd;

int ask_sjis2jis();
u16 to_zenkaku();
int to_hankaku();
int can_daku();
int can_handaku();
int to_ucode();
int g2jodo();
int getbit(s16);
int is_shift();
void *memcpy();
int close_dic();
void init_page();
void init_temp();
int open_dic();
int read_head();
int read_index();
void set_dicname();
int FAskRom_Open();
int FAskRom_Close();
int FAskRom_Read();
int FAskRom_Write();

typedef struct PAGE PAGE;
extern struct PAGE {
    s32 id;          
    s32 dirty;       
    PAGE *next;      
    u8 data[0x400];  
};

typedef struct ENTID {
    u8 cnt;         /* 0x00 */
    u8 rtime;       /* 0x01 */
    u16 a;          /* 0x02 */
    s16 b;          /* 0x04 */
    s16 c;          /* 0x06 */
} ENTID;

extern struct NODE {
    u8 *rec;         
    NODE *next;      
};

typedef struct SYN {
    u8 x00;
    u8 x01;
    u8 x02;
    u8 x03;
    u16 x04;
} SYN;

typedef struct SYNR {
    s16 x00;
    s16 x02;
    s16 x04;
    s16 x06;
    s64 id;         /* 0x08 */
    s16 x10;
    s16 x12;
    s16 x14;
    SYN syn[32];    /* 0x16 */
} SYNR;

typedef struct SRCH {
    s16 page;       /* 0x00 */
    s16 off;        /* 0x02 */
    s16 x04;
    s16 x06;
    s32 x08;
    u8 *ent;        /* 0x0C */
} SRCH;

int FAskRom_Open(void);

// src: MH1 0x0023F910
int FAskRom_Close(void) {
    return 0;
}

// src: MH1 0x0023F920
int FAskRom_Read(fd, buf, n)
int fd;
void *buf;
int n; {
    int len;

    len = gAskRom.rest;
    if (len >= n) {
        len = n;
    }
    memcpy(buf, gAskRom.cur, len);
    gAskRom.rest = gAskRom.rest - len;
    gAskRom.cur = gAskRom.cur + len;
    return len;
}

// src: MH1 0x0023F9A0
int FAskRom_Write(fd, buf, n)
int fd;
void *buf;
int n; {
    int len;

    len = gAskRom.rest;
    if (n < len) {
        len = n;
    }
    memcpy(gAskRom.cur, buf, n);
    gAskRom.rest = gAskRom.rest - len;
    gAskRom.cur = gAskRom.cur + len;
    return len;
}

// src: MH1 0x0023FA20
int FAskRom_Seek(fd, off, whence)
int fd;
s64 off;
int whence;
{
    s64 r;

    switch (whence) {
    case 0:
        if (off < 0) {
            return -1;
        }
        gAskRom.rest = D_0023C10C - off;
        gAskRom.cur = D_0023C110 + off;
        break;
    case 1:
        r = gAskRom.rest - off;
        if (r < 0 || r > D_0023C10C) {
            return -1;
        }
        gAskRom.rest = r;
        gAskRom.cur = gAskRom.cur + off;
        break;
    case 2:
        if (off > 0) {
            return -1;
        }
        gAskRom.rest = 0 - off;
        gAskRom.cur = D_0023C110 + D_0023C10C + off - 1;
        break;
    }
    r = gAskRom.cur - D_0023C110;
    return r;
}

// src: MH1 0x0023FB40
u16 to_zenkaku(c)
u16 c; {
    u16 r;

    r = asc2jis[c & 0xFF];
    if ((r & 0xFF00) == 0x2500 && !(c & 0x100)) {
        r = (r & 0xFF) | 0x2400;
        return r;
    }
    return r;
}

// src: MH1 0x0023FB90
u16 to_zenkaku_spec(int c) {
    u8 *k;
    u16 *t;
    u16 r;

    k = spec_key_19;
    t = spec_tran_20;
    while (*k != 0) {
        if ((*k & 0xFF) == (c & 0xFF)) {
            r = *t;
            if ((r & 0xFF00) == 0x2500 && !((u16)c & 0x100)) {
                return (r & 0xFF) | 0x2400;
            }
            return r;
        }
        k++;
        t++;
    }
    return 0;
}

// src: MH1 0x0023FC20
int ext_jis(int c, u16 hi) {
    return ((c & 0xFF) | ((hi & 0x100) + 0x2400)) & 0xFFFF;
}

// src: MH1 0x0023FC40
int to_hankaku(out, code)
u8 *out;
int code; {
    int c;
    int u;

    c = code & 0xFFFF;
    switch (c & 0xFF00) {
    case 0x2300:
    case 0x0:
        out[0] = c;
        return 1;
    case 0x2500:
        code = (u16)(code & 0x24FF);
    case 0x2400:
    case 0x2100:
        u = to_ucode(code) & 0xFF;
        if (u < 0x98 || u >= 0xF7) {
            out[0] = u;
            return 1;
        }
        {
            u16 t = asc2jis[0x78 + u];
            out[0] = t;
            if (t & 0x8000) {
                out[1] = 0xDE;
                return 2;
            }
            if (t & 0x4000) {
                out[1] = 0xDF;
                return 2;
            }
            return 1;
        }
    default:
        out[0] = 0x20;
        return 1;
    }
}

// src: MH1 0x0023FD60
int can_daku(int c) {
    u8 buf[4];

    if (is_shift() != 0) {
        c = ask_sjis2jis(c) & 0xFFFF;
    }
    if (to_hankaku(buf, c) != 1) {
        return 0;
    }
    return (rmtype[buf[0]] & 0xF) == 0xA;
}

// src: MH1 0x0023FDE0
int can_handaku(int c) {
    u8 buf[4];

    if (is_shift() != 0) {
        c = ask_sjis2jis(c) & 0xFFFF;
    }
    if (to_hankaku(buf, c) != 1) {
        return 0;
    }
    return (rmtype[buf[0]] & 0xF) == 0xB;
}

// src: MH1 0x0023FE60
int srch_ucode(int code) {
    u8 *p;

    for (p = btoudata; p < btoudata + 180; p += 4) {
        if (*(u16 *)p == (u16)code) {
            return p[2];
        }
        if (*(u16 *)p > (u16)code) {
            break;
        }
    }
    return 0;
}

// src: MH1 0x0023FED0
static int getbit(s16 n) {
    return bitpool[n >> 3] & power[n & 7];
}

// src: MH1 0x0023FF10
static int g2jodo(int c) {
    c = c & 0xFF;
    if (c > 0 && c < 0xE) {
        return (c + 0x7F) & 0xFF;
    }
    return 0;
}

// src: MH1 0x0023FF50
int goku_connect(int a, int b, int c) {
    s16 om;
    CNTAB *cn;

    if ((u8)c < 0x80) {
        return 0;
    }
    if ((u8)a < 0x2D && b != 0) {
        a = g2jodo(a) & 0xFF;
        if (a == 0) {
            return 0;
        }
    }
    om = offsetmap[a & 0xFF];
    if (om == 0xFF) {
        return 0;
    }
    if ((u8)c >= 0xC0) {
        cn = &cntab[(u8)c - 0xC0];
    } else {
        cn = &cntab[(u8)c - 0x41];
    }
    if ((u8)a < 0x80 || (u8)a >= 0xC0) {
        return getbit(cn->a + (s16)om);
    }
    return getbit(cn->b + (s16)om + (b & 0xFF) - 1);
}

// src: MH1 (mh1-xbox src/main/ime/ime_nm.c)
int dic_open(char *name)
{
    int r;

    if (dic_fd != -1) {
        return -4;
    }
    if (*name == 0) {
        return -1;
    }
    set_dicname(name);
    r = open_dic();
    if (r != 0) {
        if (r == -1) {
            return -7;
        }
        return -8;
    }
    if (read_head() == -1) {
        close_dic();
        return -2;
    }
    if (read_index() == -1) {
        close_dic();
        return -2;
    }
    init_page();
    init_temp();
    if (dic_rw == 0x8000) {
        return -6;
    }
    return 3;
}

#ifdef NON_MATCHING   /* about 6 words off: the compare chain of the second case group is scheduled with filled delay slots in the original; the callee g2jodo is static above (the original's register use) */
/* MH1's setu_end: a character code (a0) is tested against lists of codes, with the kind byte flag deciding the answer. */
// src: MH1 main/ime/ime_nm.c setu_end
int setu_end(int a0, int flag)
{
    if ((a0 & 0xFF) >= 0xC0) {
        return 1;
    }
    if ((a0 & 0xFF) <= 0x7F) {
        if ((a0 & 0xFF) <= 0x2C && (flag & 0xFF)) {
            a0 = g2jodo(a0) & 0xFF;
            if (a0 == 0) {
                return 0;
            }
        } else {
            if ((a0 & 0xFF) == 0xD || ((a0 & 0xFF) >= 0x13 && (a0 & 0xFF) <= 0x34) || (a0 & 0xFF) == 0x38) {
                return 1;
            }
            return 0;
        }
    }
    switch (a0 & 0xFF) {
    case 0x8B:
    case 0x8D:
    case 0x93:
    case 0x96:
    case 0x99:
    case 0x9A:
    case 0x9B:
    case 0x9E:
    case 0xA1:
    case 0xA2:
    case 0xA7:
    case 0xA8:
    case 0xB1:
        if (((flag & 0xFF) > 4 && (flag & 0xFF) <= 8) || (flag & 0xFF) >= 0xA) {
            return 1;
        }
        return 0;
    case 0x97:
        if ((flag & 0xFF) == 8) {
            return 0;
        }
    case 0x8E:
    case 0x92:
    case 0x94:
    case 0x95:
    case 0x98:
    case 0xA0:
        if ((flag & 0xFF) > 4) {
            return 1;
        }
        return 0;
    default:
        if ((flag & 0xFF) == 4 || (u32)((flag & 0xFF) - 7) < 2 || (flag & 0xFF) > 0x9) {
            return 1;
        }
        return 0;
    }
}
#endif
