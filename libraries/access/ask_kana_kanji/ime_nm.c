// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | libraries > access > ask kana kanji > ime_nm.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): the functions of MH1's ime_nm.c that Outbreak has,
   from typing romaji to registering words.
   C from Monster Hunter's decomp (mh1-xbox, MIT licence, Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors: LICENSES/borrowed-mh1.txt), src/main/ime/ime_nm.c; MH1's names stay; where Outbreak's symbol lists use
   another name, a #define maps it.
   Build: every finished function here compiles to the game's bytes; the draft under NON_MATCHING do not yet.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.". */

#define alloc_pwmem alloc_temp_suffix_path
#define ask_jis2sjis row_cell_to_two_byte_code
#define henkan_mode D_0023C160
#define ikkatsu_mode D_0023C164
#define temp_page D_0023C158
#define ch_check func_0059FDA0
#define fl_check func_0059FD00
#define make_chmem build_base_chain
#define hchar_addchmem append_base_chain_to_slot_word4
#define add_dummy_chmem append_literal_base_with_all_ones_key
#define dic_snssyn func_0059BD30
#define entbuf D_00694580
#define concat_bslen func_0059FBE0
#define goku_connect test_character_pair_class_against_owned_compressed_bitset
#define pluswd D_005E7A70
#define null_chmem D_005E8230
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

extern HCHAR hchar[80];
extern u64 wdsbuf[128];
extern u8 kana_ustr[39];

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

extern KANA kana_buf[39];
extern u16 inpc_buf[100];
extern u16 *cinpc_buf, *qinpc_buf, *pinpc_buf;
extern KANA *ekana_buf, *pkana_buf;
extern u8 rmtype[256];
extern int dic_rw, dic_fd;

void change_kind();
int kouho_makedisp();
void free_khmemlist();
void free_mem();
KH *kh_followed();
KH *kh_skip();
int meantosjis();
int dic_newlearn();
struct WD *raw_newwd();
int dic_tmptouroku();
void strncpy();
void clear_prevwd();
void kh_learn();
void prev_learn();
void add_prevwd();
int api_funcent();
void free_hchar();
int ask_sjis2jis();
u16 to_zenkaku(u16 code);
int to_hankaku(u8 *out, u16 code);
int can_daku();
int can_handaku();
int to_ucode();
int setmean(u16 *, u16, int);
int dic_getgaku();
void init_univmem();
void init_hchar();
void init_edit0();
int g2jodo();
int getbit(s16);
int is_shift(u16 c);
int close_dic();
void init_page();
void init_temp();
int open_dic();
int read_head();
int read_index();
void set_dicname();
int flush_head();
void flush_temp();
void flush_pages();
int main_snssyn();
int tmp_snssyn();
int main_getsyn();
int tmp_getsyn();
int set_entid_tab();
int set_synref();
int exist_synref();
int get_entid_tab();
u8 *load_page();
u8 *load_temp();
void get1wd();
void getallwd();
u8 *ins_wds();
int getkbuflen();
void getkbuf();
void clear_allrtime();
void clear_rtime();
int get_maxtime();
void shift_temp();
void update_nowtmp();
void update_nowpage();
int update_entid_rtime();
int max_rtime();
u8 *end_page();
void shiftpage();
int newwdlen();
int updwdlen();
void set_record();
void upd_record();
void set_entry2();
void init_entid_tab();
int srch_page();
int ask_strncmp();
int calc_pulen();
int page_fix();
int prefix();
int free_entid_tab();
int chk_entry2();
int delwd();
extern int henkan_mode, ikkatsu_mode;
int FAskRom_Open();
int FAskRom_Close();
void init_page_tab();
int write_page();
int read_page();
int write_temp();
int read_temp();
void reset_temp();
void init_node_tab();
void init_hash_tab();
void page_gc();
int hashfunc();
void setkbuf();
int setkbuflen();
int iskanji();
void clear_hchar();
void free_hchar_one();
void free_chmemlist();
void free_bsmemlist();
BS *alloc_bsmem();
int bs_check();
int ch_check();
int is_num();
int is_alpha();
int is_alphanum();
int is_paren();
int is_jisknj();
int is_jiskig();
int is_kanji();
CH *make_chmem();
void hchar_addchmem();
int dic_snssyn();
int dic_getsyn();
int dic_freeentid();
int is_kata();
int muhenkan();
void *srch_pword();
PWM *pword_list(int pos, int end, int cls, int form);
int not_bhead();
int is_kuten();
PWM *alloc_pwmem();
void free_pwmemlist();
CH *alloc_chmem();
KH *alloc_khmem();
KL *alloc_klmem();
void free_klmemlist();
BS *make_bsmem();
void hchar_addbsmem();
int dic_get1num();
int dic_getallnum();
int dic_get1wd();
int dic_getallwd();
u16 kh_priority();
KH *null_kouho();
KH *get_kouholist();
void free_kouholists();
void all_kouho();
int inc_gun();
int kstrncpy();
void kh_mergesort();
KH *raw_kouho();
KH *kh_endof();
void kh_append_init();
int kh_merge_getone();
int exist_kouho();
int kh_length();
int kh_count();
KH *take_kouho();
void kouho_set_num();
int jiritu_makedisp();
int next_gun();
int back_gun();
int is_jis(u16 c);
int shiftlen(u16 x);
int sstrtom();
void *alloc_mem();
int bs_point();
void bs_ctd();
int calc_point();
int ignore_syn();
int setu_point();
void bs_prefix();
int setu_match();
int to_roman();
int ToUpper();
u8 *getrda1();
u8 *getrda2();
int add_kana_buf();
int bytesin_kana_buf();
int count_byte_kana_buf();
int get_kouhostr();
int syn_2to3();
void wd_learn();
u8 *select_tostr();
u8 *select_subtostr();
void init_kouho();
extern int roman_japan;
extern CH null_chmem;
u8 pluswd[243] = {
    0x00, 0x01, 0x02, 0xC3, 0x02, 0xE9, 0x02, 0xEA, 0x02, 0xEB, 0x02, 0xEC, 0x02, 0xED, 0x02, 0xAB,
    0x02, 0xAD, 0x02, 0xAF, 0x02, 0xB1, 0x02, 0xB3, 0x02, 0xC3, 0x02, 0xE8, 0x02, 0xA4, 0x03, 0xB7,
    0xE9, 0x02, 0xC3, 0x02, 0xC3, 0x03, 0xE9, 0xA4, 0x02, 0xC9, 0x03, 0xEC, 0xC9, 0x04, 0xEC, 0xC9,
    0xE2, 0x02, 0xBD, 0x02, 0xC8, 0x02, 0xA8, 0x02, 0xB5, 0x02, 0xB7, 0x02, 0xB9, 0x02, 0xBB, 0x03,
    0xBB, 0xE8, 0x03, 0xBB, 0xEB, 0x03, 0xBB, 0xEC, 0x03, 0xBB, 0xED, 0x02, 0xAE, 0x03, 0xAE, 0xE8,
    0x03, 0xAE, 0xEB, 0x03, 0xAE, 0xEC, 0x03, 0xAE, 0xED, 0x02, 0xA6, 0x03, 0xA6, 0xC0, 0x04, 0xA6,
    0xC0, 0xC3, 0x04, 0xA6, 0xC0, 0xED, 0x03, 0xA6, 0xC7, 0x04, 0xA6, 0xC7, 0xB7, 0x05, 0xA6, 0xC7,
    0xB7, 0xE7, 0x04, 0xA6, 0xC7, 0xB9, 0x03, 0xA6, 0xCA, 0x04, 0xA6, 0xCA, 0xE9, 0x03, 0xA6, 0xCB,
    0x03, 0xAB, 0xC3, 0x03, 0xAB, 0xED, 0x03, 0xB1, 0xEC, 0x02, 0xE1, 0x02, 0xC3, 0x02, 0xC3, 0x02,
    0xDD, 0x03, 0xDD, 0xA4, 0x04, 0xDD, 0xAB, 0xC3, 0x04, 0xDD, 0xAB, 0xED, 0x03, 0xDD, 0xAF, 0x04,
    0xDD, 0xB1, 0xEC, 0x02, 0xC4, 0x02, 0xE2, 0x03, 0xB7, 0xE7, 0x03, 0xB3, 0xED, 0x02, 0xA2, 0x03,
    0xAC, 0xE9, 0x03, 0xB5, 0xA4, 0x03, 0xB5, 0xC3, 0x03, 0xB5, 0xE9, 0x03, 0xB5, 0xEA, 0x03, 0xB5,
    0xEB, 0x03, 0xB5, 0xEC, 0x02, 0xC3, 0x02, 0xC7, 0x02, 0xCB, 0x02, 0xDF, 0x03, 0xAB, 0xEA, 0x03,
    0xAB, 0xE9, 0x03, 0xB9, 0xEC, 0x03, 0xB7, 0xA4, 0x04, 0xB7, 0xAB, 0xC3, 0x04, 0xB7, 0xAB, 0xED,
    0x03, 0xB7, 0xAF, 0x04, 0xB7, 0xB1, 0xEC, 0x03, 0xEC, 0xE8, 0x03, 0xEC, 0xEB, 0x03, 0xEC, 0xEC,
    0x03, 0xEC, 0xED,
};
int bs_prefer();
void unify_bsmem();
void first_kouho();
NODE **srch_node();
NODE *alloc_node();
void free_node();
u8 *alloc_record();
void clear_entid_tmp();
void clear_entid_tmpall();
int tmpoffset();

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

extern NODE *hash_tab[80];
extern int temp_page;

#define ELEN(p) (((p)[0] + ((p)[1] << 8)) & 0xFFFF)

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

extern SYNR entbuf;     /* the entry the dictionary lookups fill */

typedef struct SRCH {
    s16 page;       /* 0x00 */
    s16 off;        /* 0x02 */
    s16 x04;
    s16 x06;
    s32 x08;
    u8 *ent;        /* 0x0C */
} SRCH;

u8 *select_tostr(void);

u8 *select_subtostr(int arg0, int n);

void kh_learn(int pos, int len, KH *kh, BS *list);

void prev_learn(KH *kh);

void wd_learn(int pos, int end);

void clear_prevwd(void);

void add_prevwd(int pos, int len, KH *kh, int cont);

WD *raw_newwd(int pos, int len, KH *kh);

void init_edit0(void);

void trans_roman(u8 *out, int start, int cnt, int mode);

int roman_makedisp(int pos, int n, u16 *buf, int flag);

int FAskRom_Open(void);

int FAskRom_Close(void);

u16 to_zenkaku_spec(int c);

int ext_jis(int c, u16 hi);

int can_daku(int c);

int can_handaku(int c);

int getbit(s16 n);

int g2jodo(int c);

int goku_connect(int a, int b, int c);

int setu_end(int a0, int flag);

int main_snssyn(u8 *key, int len0, SRCH *r);

int set_synref(u8 *ent, SYN *out, int n, int *maxv);

int exist_synref(SYN *p, SYN *e);

int main_getsyn(u8 *key, int len0, SRCH *r);

int dic_get1wd(s64 id, int a, int b, u8 *out);

void get1wd(u8 *ent, int a, int b, int *best, int out, int tag);

int dic_getallwd(s64 id, int a, int b, int buf, int *out);

void getallwd(u8 *ent, int a, int b, int *cnt, int *pos, int buf, int tag);

u8 *ins_wds(u8 *p, u8 *rt, int len, int total);

int dic_learn(u64 id, u16 code, u64 *list, int n);

void clear_rtime(u8 *ent);

void clear_allrtime(u64 *list, int n);

int max_rtime(u8 *ent);

int dic_touroku(WD *w);

u8 *end_page(u8 *p);

void shiftpage(u8 *from, u8 *end, int d);

int delwd(u8 *ent, WD *w);

int dic_tmptouroku(WD *w);

int dic_newlearn(WD *w, u64 *list, int n);

int dic_getgaku(void);

int dic_get1num(u8 *s, int len, u8 *out);

int dic_getallnum(u8 *s, int len, u8 *out, int *cnt);

int ask_strncmp(u8 *a, u8 *b, int n);

void set_dicname(u8 *name);

int open_dic(void);

int close_dic(void);

void init_page(void);

int read_head(void);

int flush_head(void);

int read_index(void);

int chk_entry2(u8 *key, int len);

void set_entry2(u8 *key, int len);

int srch_page(u8 *key);

int page_fix(int page, u8 *key);

int calc_pulen(int page, u8 *key);

int prefix(u8 *a, u8 *b, int n);

void init_page_tab(void);

int write_page(PAGE *p);

int read_page(PAGE *p);

u8 *load_page(int id);

void update_nowpage(void);

void flush_pages(void);

void init_entid_tab(void);

int set_entid_tab(int a, int b, int c, int rt);

int get_entid_tab(unsigned long id, int *b, int *c, int *rt);

int get_maxtime(int *ids, int n);

int update_entid_rtime(int *ids, int n, int rt);

int free_entid_tab(unsigned int id);

void clear_entid_tmpall(int pg);

void clear_entid_tmp(int v);

void init_temp(void);

void flush_temp(void);

void init_node_tab(void);

void init_hash_tab(void);

void reset_temp(void);

int hashfunc(u8 *key);

NODE *alloc_node(void);

void free_node(NODE *n);

u8 *alloc_record(int len);

void page_gc(void);

int tmpoffset(u8 *p);

u8 *load_temp(int off);

int read_temp(void);

int write_temp(void);

int newwdlen(WD *w);

int updwdlen(WD *w);

void set_record(u8 *r, int len, WD *w, int rt);

void upd_record(u8 *r, int add, WD *w, int rt);

int tmp_snssyn();

s16 D_005E8170[96] = {
    1, 1, 1, 8, 8, 28, 28, 32, 32, 34, 34, 43, 49, 59, 62, 63, 69, 72, 78, 81, 86, 87, 107, 108, 115, 118, 132, 137,
    148, 151, 164, 165, 182, 194, 195, 195, 205, 208, 208, 212, 221, 227, 227, 261, 265, 269, 274, 280, 281, 284, 284,
    284, 285, 285, 285, 287, 287, 288, 295, 295, 296, 297, 297, 309, 318, 320, 323, 325, 325, 327, 327, 327, 327, 343,
    358, 359, 363, 373, 375, 375, 377, 377, 377, 378, 383, 383, 383, 383, 383, 383, 383, 383, 383, 383, 383, 383,
};

CH D_005E8230 = {
    0, 0x19, 0, 0, 0xFFFFFFFFFFFFFFFF, 0, 0, 0,
};

// src: MH1 0x00243E80
int tmp_getsyn(u8 *key, int len, SRCH *r) {
    NODE *n;
    u8 *e;
    s16 klen;
    int c;

    e = 0;
    n = hash_tab[hashfunc(key)];
    while (n != 0) {
        e = n->rec;
        klen = e[2];
        c = ask_strncmp(e + 3, key, klen);
        if (c == 0) {
            if (klen == (s16)len) {
                break;
            }
        } else if (c > 0) {
            r->off = -1;
            return 0;
        }
        n = n->next;
    }
    if (n == 0) {
        r->off = -1;
        return 0;
    }
    r->page = 0;
    r->off = tmpoffset(e);
    r->ent = e;
    return 1;
}

void shift_temp(int off);

void update_nowtmp(void);

int setkbuflen(u8 *p);

void setkbuf(u8 *src, u8 *dst);

int getkbuflen(u8 *p, u8 *end);

void getkbuf(u8 *dst, u8 *src, u8 *end);

int iskanji(int c);

void init_hchar(void);

void clear_hchar(HCHAR *h);

void free_hchar(int from, int to, int keep);

void free_hchar_one(HCHAR *h, int keep);

void henkan(int start, int end, int mode, int pref);

int muhenkan(int pos, int end);

int ch_check(int pos, int end);

CH *make_chmem(int pos, SYNR *r);

void add_dummy_chmem(int pos, int len, u8 kind);

int bs_check(int pos, int end);

BS *make_bsmem(int pos, int end, CH *ch);

void hchar_addbsmem(int pos, BS *list);

void unify_bsmem(int pos, int len);


u8 D_005E7B70[1536] = {
    0xA6, 0x05, 0x02, 0x00, 0xA6, 0x01, 0x04, 0x00, 0xA6, 0x04, 0x06, 0x00, 0xA6, 0x07, 0x08, 0x00,
    0xA6, 0x08, 0x08, 0x01, 0xA6, 0x09, 0x0A, 0x00, 0xA6, 0x0A, 0x0A, 0x01, 0xA6, 0x02, 0x0C, 0x00,
    0x80, 0x05, 0x01, 0x00, 0x81, 0x06, 0x01, 0x01, 0x88, 0x04, 0x01, 0x01, 0x8D, 0x07, 0x01, 0x01,
    0x8D, 0x08, 0x01, 0x01, 0xA7, 0x01, 0x01, 0x01, 0xA7, 0x04, 0x01, 0x01, 0xAA, 0x01, 0x0E, 0x01,
    0xAA, 0x04, 0x10, 0x02, 0xAA, 0x07, 0x12, 0x03, 0xAA, 0x08, 0x12, 0x01, 0xAA, 0x09, 0x14, 0x05,
    0xAA, 0x0A, 0x14, 0x01, 0xAA, 0x02, 0x16, 0x07, 0xAA, 0x05, 0x18, 0x08, 0xA7, 0x0B, 0x1A, 0x09,
    0xA7, 0x07, 0x08, 0x0A, 0xA7, 0x08, 0x08, 0x01, 0xA7, 0x09, 0x0A, 0x0C, 0xA7, 0x0A, 0x0C, 0x0D,
    0x88, 0x07, 0x01, 0x00, 0x88, 0x08, 0x01, 0x01, 0x8F, 0x07, 0x01, 0x01, 0x8F, 0x08, 0x01, 0x01,
    0x88, 0x09, 0x01, 0x00, 0x88, 0x0A, 0x01, 0x01, 0x88, 0x02, 0x01, 0x00, 0xA9, 0x05, 0x1C, 0x01,
    0xA9, 0x01, 0x0E, 0x02, 0xA9, 0x04, 0x10, 0x03, 0xA9, 0x07, 0x12, 0x04, 0xA9, 0x08, 0x12, 0x01,
    0xA9, 0x09, 0x14, 0x06, 0xA9, 0x0A, 0x14, 0x01, 0xA9, 0x02, 0x16, 0x08, 0x80, 0x01, 0x01, 0x00,
    0xE9, 0x00, 0x01, 0x01, 0xEA, 0x00, 0x1E, 0x01, 0x8D, 0x04, 0x21, 0x02, 0xC0, 0x00, 0x04, 0x03,
    0x8D, 0x01, 0x0C, 0x04, 0x81, 0x01, 0x01, 0x00, 0xC1, 0x00, 0x01, 0x01, 0xAC, 0x05, 0x23, 0x01,
    0xAC, 0x01, 0x04, 0x02, 0xAC, 0x04, 0x06, 0x03, 0xAC, 0x07, 0x08, 0x04, 0xAC, 0x08, 0x08, 0x01,
    0xAC, 0x09, 0x0A, 0x06, 0xAC, 0x0A, 0x0A, 0x01, 0xAC, 0x02, 0x0C, 0x08, 0x80, 0x04, 0x01, 0x00,
    0x8B, 0x04, 0x01, 0x01, 0xFA, 0x00, 0x01, 0x01, 0x81, 0x04, 0x01, 0x00, 0x80, 0x07, 0x01, 0x00,
    0x80, 0x08, 0x01, 0x01, 0x8D, 0x05, 0x01, 0x01, 0x8B, 0x07, 0x08, 0x01, 0x8B, 0x08, 0x08, 0x01,
    0x8B, 0x09, 0x0A, 0x03, 0x81, 0x07, 0x01, 0x00, 0x81, 0x08, 0x01, 0x01, 0xDA, 0x00, 0x25, 0x01,
    0x80, 0x09, 0x01, 0x00, 0x80, 0x0A, 0x01, 0x01, 0xCC, 0x00, 0x28, 0x01, 0x8D, 0x09, 0x0A, 0x02,
    0xCA, 0x00, 0x2A, 0x01, 0xCB, 0x00, 0x2D, 0x01, 0x81, 0x09, 0x01, 0x00, 0x81, 0x0A, 0x01, 0x01,
    0xF7, 0x00, 0x01, 0x01, 0x80, 0x02, 0x01, 0x00, 0x8B, 0x01, 0x01, 0x01, 0x8B, 0x0A, 0x1C, 0x01,
    0xDB, 0x00, 0x31, 0x02, 0xF5, 0x00, 0x33, 0x03, 0x81, 0x02, 0x01, 0x00, 0x82, 0x01, 0x01, 0x00,
    0x89, 0x03, 0x01, 0x01, 0xEB, 0x00, 0x01, 0x01, 0xFB, 0x00, 0x01, 0x01, 0xDC, 0x00, 0x35, 0x01,
    0xB2, 0x01, 0x37, 0x02, 0xB2, 0x04, 0x39, 0x03, 0xB2, 0x05, 0x39, 0x01, 0xB2, 0x07, 0x3B, 0x05,
    0xB2, 0x08, 0x3B, 0x01, 0x90, 0x01, 0x3D, 0x07, 0x90, 0x04, 0x3D, 0x01, 0xB2, 0x09, 0x3D, 0x01,
    0xB2, 0x0A, 0x3D, 0x01, 0x90, 0x0B, 0x3F, 0x01, 0x90, 0x07, 0x42, 0x02, 0x90, 0x08, 0x42, 0x01,
    0x90, 0x09, 0x45, 0x04, 0x90, 0x0A, 0x48, 0x05, 0xB2, 0x02, 0x31, 0x10, 0x8A, 0x03, 0x01, 0x00,
    0x82, 0x04, 0x01, 0x00, 0x82, 0x05, 0x01, 0x01, 0x89, 0x01, 0x01, 0x01, 0x89, 0x04, 0x01, 0x01,
    0xCD, 0x00, 0x01, 0x01, 0xDD, 0x00, 0x0E, 0x01, 0x89, 0x0A, 0x0C, 0x02, 0x8A, 0x01, 0x01, 0x00,
    0x8A, 0x04, 0x01, 0x01, 0x8A, 0x0A, 0x0C, 0x01, 0x82, 0x07, 0x01, 0x00, 0x82, 0x08, 0x01, 0x01,
    0x89, 0x06, 0x01, 0x01, 0xAB, 0x01, 0x4B, 0x01, 0xAB, 0x04, 0x4B, 0x01, 0xAB, 0x0A, 0x4D, 0x01,
    0xAB, 0x07, 0x50, 0x02, 0xAB, 0x08, 0x50, 0x01, 0xAB, 0x09, 0x53, 0x04, 0xAB, 0x0B, 0x56, 0x05,
    0xE7, 0x00, 0x04, 0x08, 0x89, 0x07, 0x08, 0x09, 0x89, 0x08, 0x08, 0x01, 0x89, 0x09, 0x0A, 0x0B,
    0x8A, 0x06, 0x01, 0x00, 0x9C, 0x04, 0x01, 0x01, 0x8A, 0x07, 0x08, 0x01, 0x8A, 0x08, 0x08, 0x01,
    0x8A, 0x09, 0x0A, 0x03, 0x82, 0x09, 0x01, 0x00, 0x82, 0x0A, 0x01, 0x01, 0x89, 0x02, 0x01, 0x01,
    0x91, 0x01, 0x01, 0x01, 0x91, 0x04, 0x01, 0x01, 0x89, 0x0B, 0x1A, 0x01, 0x91, 0x0B, 0x1A, 0x01,
    0x91, 0x07, 0x08, 0x03, 0x91, 0x08, 0x08, 0x01, 0x91, 0x09, 0x0A, 0x05, 0x91, 0x0A, 0x0C, 0x06,
    0x8A, 0x02, 0x01, 0x00, 0xEC, 0x00, 0x01, 0x01, 0x8A, 0x0B, 0x1A, 0x01, 0x82, 0x02, 0x01, 0x00,
    0x92, 0x0A, 0x59, 0x01, 0x92, 0x07, 0x5B, 0x01, 0x92, 0x04, 0x5E, 0x01, 0x92, 0x01, 0x62, 0x02,
    0x92, 0x05, 0x66, 0x04, 0x93, 0x04, 0x69, 0x01, 0x93, 0x01, 0x6D, 0x01, 0x93, 0x07, 0x72, 0x03,
    0x93, 0x08, 0x72, 0x01, 0x92, 0x08, 0x76, 0x09, 0x92, 0x09, 0x79, 0x01, 0x92, 0x06, 0x7D, 0x0B,
    0xED, 0x00, 0x01, 0x00, 0x83, 0x01, 0x01, 0x00, 0x94, 0x07, 0x01, 0x01, 0x94, 0x08, 0x01, 0x01,
    0x96, 0x03, 0x01, 0x01, 0x96, 0x07, 0x1C, 0x01, 0x96, 0x08, 0x1C, 0x01, 0x96, 0x04, 0x80, 0x03,
    0x96, 0x01, 0x83, 0x04, 0x96, 0x05, 0x12, 0x05, 0x96, 0x09, 0x86, 0x06, 0xF6, 0x00, 0x89, 0x07,
    0x94, 0x09, 0x04, 0x08, 0xCE, 0x00, 0x06, 0x09, 0xAF, 0x08, 0x08, 0x0A, 0xAF, 0x09, 0x0A, 0x0B,
    0xAF, 0x0A, 0x0A, 0x01, 0x94, 0x01, 0x0C, 0x0D, 0x8E, 0x07, 0x01, 0x00, 0x95, 0x07, 0x01, 0x01,
    0x95, 0x08, 0x01, 0x01, 0x97, 0x07, 0x01, 0x01, 0xDE, 0x00, 0x14, 0x01, 0x8E, 0x04, 0x8B, 0x02,
    0x97, 0x04, 0x8D, 0x01, 0x95, 0x09, 0x04, 0x04, 0xCF, 0x00, 0x06, 0x05, 0x8E, 0x01, 0x0C, 0x06,
    0x95, 0x01, 0x0C, 0x01, 0x98, 0x01, 0x0C, 0x01, 0x83, 0x04, 0x01, 0x00, 0x83, 0x05, 0x01, 0x00,
    0x87, 0x05, 0x01, 0x01, 0x88, 0x05, 0x01, 0x01, 0xB1, 0x03, 0x8F, 0x01, 0xB1, 0x07, 0x91, 0x01,
    0xB1, 0x08, 0x91, 0x01, 0xB1, 0x04, 0x94, 0x03, 0xB1, 0x01, 0x98, 0x04, 0xB1, 0x05, 0x9C, 0x05,
    0xB1, 0x09, 0x9F, 0x06, 0x83, 0x07, 0x01, 0x00, 0x83, 0x08, 0x01, 0x01, 0xD5, 0x00, 0xA3, 0x01,
    0x83, 0x09, 0x01, 0x00, 0x83, 0x0A, 0x01, 0x01, 0xD0, 0x00, 0x01, 0x01, 0xD2, 0x00, 0xA5, 0x01,
    0x8E, 0x05, 0x01, 0x00, 0x97, 0x05, 0x01, 0x01, 0xC3, 0x00, 0x01, 0x01, 0xD1, 0x00, 0x01, 0x01,
    0x99, 0x04, 0x39, 0x01, 0x9A, 0x01, 0xA7, 0x01, 0x99, 0x07, 0x3B, 0x03, 0x99, 0x08, 0x3B, 0x01,
    0xD3, 0x00, 0xA5, 0x05, 0x83, 0x02, 0x01, 0x00, 0xAF, 0x04, 0x01, 0x01, 0xC2, 0x00, 0x01, 0x01,
    0xFC, 0x00, 0x01, 0x01, 0xD9, 0x00, 0xAA, 0x01, 0xEE, 0x00, 0xA5, 0x02, 0x84, 0x01, 0x01, 0x00,
    0x8E, 0x08, 0x01, 0x01, 0x97, 0x08, 0x01, 0x01, 0x9B, 0x03, 0x01, 0x01, 0xEF, 0x00, 0x01, 0x01,
    0xF0, 0x00, 0xAD, 0x01, 0x9B, 0x07, 0x1C, 0x02, 0x9B, 0x08, 0x1C, 0x01, 0x9B, 0x04, 0x80, 0x04,
    0x9B, 0x01, 0x83, 0x05, 0xD4, 0x00, 0xAF, 0x06, 0x9B, 0x05, 0x12, 0x07, 0x9B, 0x09, 0x86, 0x08,
    0x9B, 0x06, 0x37, 0x09, 0xAD, 0x0B, 0xB2, 0x01, 0xAD, 0x05, 0xB5, 0x02, 0xAD, 0x01, 0xB8, 0x03,
    0xAD, 0x04, 0xBB, 0x04, 0xAD, 0x07, 0xBE, 0x05, 0xAD, 0x08, 0xBE, 0x01, 0xAD, 0x09, 0xC1, 0x07,
    0xAD, 0x0A, 0xC1, 0x01, 0xB0, 0x05, 0xC4, 0x12, 0xDF, 0x00, 0x28, 0x13, 0x8E, 0x09, 0x04, 0x14,
    0x98, 0x09, 0x04, 0x01, 0xB0, 0x01, 0x04, 0x01, 0xB0, 0x04, 0x06, 0x17, 0xE0, 0x00, 0x06, 0x01,
    0xB0, 0x07, 0x08, 0x19, 0xB0, 0x08, 0x08, 0x01, 0xB0, 0x09, 0x0A, 0x1B, 0xB0, 0x0A, 0x0A, 0x01,
    0xB0, 0x02, 0x0C, 0x1D, 0x84, 0x04, 0x01, 0x00, 0x8E, 0x06, 0x01, 0x01, 0xC4, 0x00, 0x01, 0x01,
    0xFD, 0x00, 0x01, 0x01, 0x84, 0x07, 0x01, 0x00, 0x84, 0x08, 0x01, 0x01, 0x9C, 0x07, 0x01, 0x01,
    0x9C, 0x08, 0x01, 0x01, 0x84, 0x09, 0x01, 0x00, 0x84, 0x0A, 0x01, 0x01, 0x9C, 0x09, 0x01, 0x01,
    0xF1, 0x00, 0x01, 0x01, 0xF2, 0x00, 0x35, 0x01, 0x84, 0x02, 0x01, 0x00, 0xC8, 0x00, 0x01, 0x01,
    0xFE, 0x00, 0x01, 0x01, 0xD6, 0x00, 0xC6, 0x01, 0xD7, 0x00, 0xC8, 0x02, 0xE8, 0x00, 0xCA, 0x03,
    0xE1, 0x00, 0x01, 0x00, 0x85, 0x01, 0x01, 0x00, 0xD8, 0x00, 0x01, 0x01, 0xE2, 0x00, 0xCC, 0x01,
    0x85, 0x04, 0x01, 0x00, 0x85, 0x07, 0x01, 0x00, 0x85, 0x08, 0x01, 0x01, 0xC5, 0x00, 0x01, 0x00,
    0x85, 0x09, 0x01, 0x00, 0x85, 0x0A, 0x01, 0x01, 0xAE, 0x01, 0xCF, 0x01, 0xAE, 0x08, 0x10, 0x02,
    0xAE, 0x04, 0x12, 0x03, 0xAE, 0x09, 0x86, 0x04, 0xAE, 0x07, 0x39, 0x05, 0xE3, 0x00, 0x28, 0x00,
    0x85, 0x02, 0x01, 0x00, 0x86, 0x01, 0x01, 0x00, 0x9D, 0x07, 0x1C, 0x01, 0x9D, 0x08, 0x1C, 0x01,
    0x9E, 0x04, 0x39, 0x03, 0x9E, 0x0B, 0x39, 0x01, 0x9E, 0x02, 0xA7, 0x01, 0x9E, 0x07, 0x3B, 0x06,
    0x9E, 0x08, 0x3B, 0x01, 0x9E, 0x09, 0xD2, 0x01, 0x9E, 0x01, 0x3D, 0x09, 0x9E, 0x0A, 0x3D, 0x01,
    0xE4, 0x00, 0xC6, 0x0B, 0x86, 0x04, 0x01, 0x00, 0xA8, 0x01, 0x01, 0x01, 0xA8, 0x04, 0x01, 0x01,
    0xF8, 0x00, 0x01, 0x01, 0xA8, 0x0B, 0x1A, 0x01, 0xA8, 0x07, 0x08, 0x02, 0xA8, 0x08, 0x08, 0x01,
    0xA8, 0x09, 0x0A, 0x04, 0xA8, 0x0A, 0x0C, 0x05, 0x86, 0x07, 0x01, 0x00, 0x86, 0x08, 0x01, 0x01,
    0x86, 0x09, 0x01, 0x00, 0x86, 0x0A, 0x01, 0x01, 0xF9, 0x00, 0x01, 0x01, 0x86, 0x02, 0x01, 0x00,
    0xE5, 0x00, 0x01, 0x01, 0xC9, 0x00, 0x01, 0x00, 0xE6, 0x00, 0x04, 0x01, 0x8C, 0x0B, 0x01, 0x00,
    0xF3, 0x00, 0x01, 0x01, 0x9F, 0x07, 0x59, 0x01, 0x9F, 0x08, 0x59, 0x01, 0xA0, 0x07, 0x5B, 0x01,
    0xA0, 0x04, 0x5E, 0x01, 0xA0, 0x01, 0x62, 0x02, 0xA0, 0x05, 0x66, 0x04, 0xA1, 0x04, 0x69, 0x01,
    0xA1, 0x01, 0x6D, 0x01, 0xA1, 0x07, 0x72, 0x03, 0xA1, 0x08, 0x72, 0x01, 0xA0, 0x08, 0x76, 0x09,
    0xA0, 0x09, 0x79, 0x01, 0xA0, 0x06, 0x7D, 0x0B, 0xC6, 0x00, 0x06, 0x0E, 0x87, 0x01, 0x01, 0x00,
    0xA2, 0x03, 0x39, 0x01, 0xA2, 0x07, 0xD5, 0x01, 0xA2, 0x08, 0xD5, 0x01, 0xA2, 0x04, 0xD8, 0x03,
    0xA2, 0x01, 0xDC, 0x04, 0xA2, 0x05, 0xE0, 0x05, 0xA2, 0x09, 0xE3, 0x06, 0xA3, 0x01, 0x0A, 0x08,
    0xA3, 0x04, 0x0A, 0x01, 0xA3, 0x0B, 0xE7, 0x01, 0xA3, 0x07, 0xEA, 0x02, 0xA3, 0x08, 0xEA, 0x01,
    0xA3, 0x09, 0xED, 0x04, 0xA3, 0x0A, 0xF0, 0x05, 0x87, 0x04, 0x01, 0x00, 0x87, 0x07, 0x01, 0x00,
    0x87, 0x08, 0x01, 0x01, 0x8C, 0x07, 0x01, 0x01, 0x8C, 0x08, 0x01, 0x01, 0x87, 0x09, 0x01, 0x00,
    0x87, 0x0A, 0x01, 0x01, 0x8C, 0x09, 0x01, 0x01, 0xA4, 0x01, 0x01, 0x01, 0xA4, 0x04, 0x01, 0x01,
    0xA4, 0x0B, 0x1A, 0x01, 0xA4, 0x07, 0x08, 0x02, 0xA4, 0x08, 0x08, 0x01, 0xA4, 0x09, 0x0A, 0x04,
    0xA4, 0x0A, 0x0C, 0x05, 0x87, 0x02, 0x01, 0x00, 0x8C, 0x0A, 0x01, 0x01, 0x88, 0x01, 0x01, 0x00,
    0xF4, 0x00, 0x01, 0x01, 0xC7, 0x00, 0x01, 0x00, 0x84, 0x06, 0x01, 0x00, 0x85, 0x06, 0x01, 0x01,
    0x86, 0x06, 0x01, 0x01, 0xA5, 0x07, 0x01, 0x01, 0xA5, 0x08, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00,
};
extern s16 D_005E8170[];       /* per first kana: its first and last entry */
extern s16 D_005E8172[];
void *srch_pword(u8 *key, int n, int *hit);
/* Finds the word of the prefix table that the typed kana start with, searching the entries for the first kana from the
   last; *hit gets the longest part that matched. Returns the entry, or 0; -1 when the kana end mid-word while
   converting in the modes from 3 up. */
void *srch_pword(u8 *key, int n, int *hit) {
    int best = 1;
    u8 *p;
    u8 *pat;
    u8 *s;
    int m;
    int left;
    u8 *lo;
    int len;
    int c = *key;
    u8 idx;

    if (c < 0xA0) {
        *hit = 1;
        return 0;
    }
    idx = (c & 0xFF) - 0xA0;
    p = D_005E7B70 + D_005E8172[idx] * 4 - 4;
    lo = D_005E7B70 + D_005E8170[idx] * 4;
    for (; p >= lo; p -= 4) {
        s = key + 1;
        left = n - 1;
        pat = D_005E7A70 + p[2];
        len = 1;

        m = *pat++ - 1;

        for (;;) {
            if (m == 0) {
                if (best < len) {
                    best = len;
                }
                *hit = best;
                return p;
            }
            if (left == 0) {
                if (henkan_mode >= 3) {
                    return (u8 *)-1;
                }
                break;
            }
            len++;
            if (*pat != *s) {
                if (best < len) {
                    best = len;
                }
                break;
            }
            s++;
            pat++;
            left--;
            m--;
        }
    }
    *hit = best;
    return 0;
}

PWM *pword_list(int pos, int end, int a2, int a3);

int not_bhead(int c);

int is_kuten(int c);

void first_kouho(int pos, int len);

void init_kouho(int idx, int flag);

void all_kouho(void);

KH *get_kouholist(BS *b);

void free_kouholists(KL *l);

KH *null_kouho(int len);

int kstrncpy(u8 *dst, u8 *src, int n);

KH *raw_kouho(int pos, int len, int mode);

void kh_mergesort(int pos, KL *list);

int kh_merge_getone(KL *list);

void kh_append_init(int pos, KH *k);

int exist_kouho(u8 *s, int n);

KH *kh_skip(KH *k);

KH *kh_followed(KH *k);

KH *kh_endof(KH *k);

int kh_count(KH *k);

int kh_length(KH *k);

KH *take_kouho(KH *k, int n);

void kouho_set_num(int n, u8 *out);

int kouho_makedisp(int pos, int len, KH *k, u16 *buf);

int jiritu_makedisp(KH *k, u16 *buf);

int inc_gun(KH *k);

int next_gun(int disp, int wrap);

int back_gun(int disp, int wrap);

int is_kanji(int c);

void change_kind(u16 *p, int n, int kind);

int sstrtom(u16 *out, u8 *s, int kind);

int to_ucode(int x);

int is_jisknj(int c);

int is_jiskig(int x);

int meantosjis(u16 *src, u8 *dst, int n);

int ask_sjis2jis(int c);

void init_univmem(void);

void *alloc_mem(void);

void free_mem(void *p);

CH *alloc_chmem(void);

BS *alloc_bsmem(void);

PWM *alloc_pwmem(void);

KH *alloc_khmem(void);

KL *alloc_klmem(void);

void free_pwmemlist(PWM *p);

void free_chmemlist(CH *c);

void free_bsmemlist(BS *b);

void free_khmemlist(KH *k);

void free_klmemlist(KL *l);

int bs_prefer(int pos, int end, int len);

int calc_point(int pos, BS *b, BS *next);

int bs_point(BS *b, int pos, int end);

void bs_prefix(int pos);

void bs_ctd(BS *b, int pos, int end);

int ignore_syn(BS *b);

int setu_point(BS *b, BS *n);

u16 kh_priority(BS *b, int v);

int is_alphanum(int c);

int is_num(int c);

int is_alpha(int c);

int is_paren(int c);

int to_roman(u16 *src, int n, u16 *out, int *cnt);

int ToUpper(int c);

u8 *getrda2(u16 *a, u16 *b);

u8 *getrda1(u16 *a, u16 *b);

int add_kana_buf(u8 *s);

int bytesin_kana_buf(KANA *a, KANA *b);

int count_byte_kana_buf(int a, int n);

int api_funcent(int *req);

int get_kouhostr(u8 *a, u8 *b);

int syn_2to3(int n);

static BS *insert_extended_by_length(BS *list, BS *n)
{
    BS *cur;
    BS *prev;
    int len;

    len = n->len;
    if (list == 0 || list->len < len) {
        n->next = list;
        return n;
    }
    cur = list->next;
    prev = list;
    while (cur != 0) {
        if (cur->len < len) {
            break;
        }
        prev = cur;
        cur = cur->next;
    }
    prev->next = n;
    n->next = cur;
    return list;
}

int func_0059FBE0(int pos, int end)
{
    int n;
    HCHAR *h;
    int c;

    c = 0;
    h = &hchar[pos];
    n = 0;
    while (pos < end) {
        c = h->x15;
        if (c == 0) {
            return -1;
        }
        if (h->bs != 0 && h->bs != (BS *)-1 && h->bs->x02 != 0x28) {
            break;
        }
        n += c;
        pos += c;
        h += c;
    }
    if (n == 0 || pos >= end) {
        return n;
    }
    return n + c;
}

void func_0059FD00(int pos, int end)
{
    void *found;
    int hit;
    HCHAR *h;
    int n;
    u8 *p;

    n = end - pos;
    h = &hchar[pos];
    p = kana_ustr + pos;
    while (n > 0) {
        if (h->x00 == -1) {
            found = srch_pword(p, n, &hit);
            if (found == (void *)-1) {
                return;
            }
            h->x18 = hit;
            h->x00 = (int)found;
        }
        p++;
        n--;
        h++;
    }
}

/* Finds the words that can start at character pos of the reading (up to end): a run of digits or letters, a bracket
   or a half-width character is a word of its own class; plain kana or katakana runs, kanji and symbols are words
   not in the dictionary; else the dictionary gives every word from the longest reading down. 1 when words were
   added, 0 when nothing was (or the run reaches end in the third mode).
   match: the first byte is kept in a plain `char` (c) and read once more as unsigned for the 0xA0 test; kind and the
   class handed to add_dummy_chmem are bytes, as that function takes one; the dictionary answers 0 to -3 are named
   beside default (the original's switch has a table from -3 to 2); the kanji run's last character is read as
   kana_buf[i - 1].ch at both tests; the counts are n (unsigned, the digit and letter runs), i (the kana runs) and e
   (the reading's length, then the loop down). */
// src: MH1 main/ime/ime_nm.c ch_check
int ch_check(int pos, int end) {
    HCHAR *h;
    u32 len;
    char *p;
    u8 kind;
    u32 n;
    u32 e;
    s32 i;
    char c;
    u8 cls;
    char *q;

    len = end - pos;
    if (len == 0) {
        return 0;
    }
    p = (char *)kana_ustr + pos;
    h = &hchar[pos];
    kind = 0;
    if (is_num((u8)*p)) {
        kind = 0x1F;
        for (n = 1; n < len; n++) {
            if (!is_num((u8)p[n])) {
                break;
            }
        }
        if (henkan_mode >= 3 && n >= len) {
            return 0;
        }
        goto dic;
    }
    if (is_alpha((u8)*p)) {
        kind = 0x19;
        for (n = 1; n < len; n++) {
            if (!is_alphanum((u8)p[n])) {
                break;
            }
        }
        if (henkan_mode >= 3 && n >= len) {
            return 0;
        }
        goto dic;
    }
    if (is_paren((u8)*p)) {
        if (henkan_mode >= 3 && len < 2) {
            return 0;
        }
        e = 1;
        n = 1;
        kind = 0x19;
        goto loop;
    }
    c = *p;
    if (c && *(u8 *)p < 0xA0) {
        if (henkan_mode >= 3 && len < 2) {
            return 0;
        }
        e = 1;
        n = 1;
        kind = 0x29;
        goto loop;
    }
    if (c == 0 && (kana_buf[pos].ch & 0xFF00) == 0) {
        for (i = pos + 1; i < end; i++) {
            if (kana_buf[i].ch & 0xFF00) {
                break;
            }
        }
        cls = 0x19;
        goto dummy;
    }
    if (c == 0 && is_kata(kana_buf[pos].ch, 0)) {
        for (i = pos + 1; i < end; i++) {
            if (!is_kata(kana_buf[i].ch, 1)) {
                break;
            }
        }
        cls = 0x19;
    dummy:
        if (henkan_mode >= 3 && i == end) {
            return 0;
        }
        add_dummy_chmem(pos, i - pos, cls);
        return 1;
    }
    if (*p == 0) {
        i = pos + 1;
        p++;
        for (; i < end; i++, p++) {
            if (*p != 0) {
                break;
            }
        }
        if (is_jisknj(kana_buf[i - 1].ch)) {
            cls = 0x28;
        } else if (is_jiskig(kana_buf[i - 1].ch)) {
            cls = 0x29;
        } else {
            cls = 0x19;
        }
        goto dummy;
    }
    n = 1;
dic:
    q = p;
    for (e = 0; e < len; e++) {
        if (*q++ == 0) {
            break;
        }
    }
    switch (dic_snssyn((u8 *)p, (s16)e, &entbuf)) {
    case 2:
        if (henkan_mode < 3) {
            goto loop;
        }
        return 0;
    case 1:
        if (kind && entbuf.x00 <= (s32)n) {
            dic_freeentid(entbuf.id);
            e = n;
            h->x17 = entbuf.x10;
            goto loop;
        }
        hchar_addchmem(pos, make_chmem(pos, &entbuf));
        h->x17 = entbuf.x10;
        e = entbuf.x00 - 1;
        goto loop;
    case 0:
    case -1:
    case -2:
    case -3:
    default:
        if (kind) {
            e = n;
            goto loop;
        }
        h->ch = (void *)-1;
        return -1;
    }
loop:
    while (e >= n) {
        if (kind && e == n) {
            add_dummy_chmem(pos, n, kind);
        }
        if (dic_getsyn((u8 *)p, (s16)e, &entbuf) == 1) {
            if (h->x17 == -1) {
                h->x17 = entbuf.x10;
            }
            hchar_addchmem(pos, make_chmem(pos, &entbuf));
        }
        e--;
    }
    return 1;
}


typedef struct { BS *head; u8 unk_0x4[0x18]; } BSBUCKET;
extern BSBUCKET D_00694668[];

/* Inserts every node of list n into bucket i's list, longest first (insert_extended_by_length). */
void merge_extended_chain(s32 i, BS *n) {
    BS *head = D_00694668[i].head;

    while (n != 0) {
        BS *next = n->next;

        head = insert_extended_by_length(head, n);
        n = next;
    }
    D_00694668[i].head = head;
}

int func_0059FC90(int pos, int end);

/* Builds the segment list for a position from each of its readings, then from the unconverted text. */
// src: MH1 main/ime/ime_nm.c bs_check
int bs_check(int pos, int end)
{
    HCHAR *h;
    CH *c;
    BS *r;
    BS *r2;
    BS *b;

    h = &hchar[pos];
    c = h->ch;
    if (c != (CH *)-1) {
        while (c != 0) {
            r = make_bsmem(pos, end, c);
            if (r == (BS *)-1) {
                if (h->bs != 0) {
                    free_bsmemlist(h->bs);
                    h->bs = 0;
                }
                return 0;
            }
            if (r != 0) {
                merge_extended_chain(pos, r);
            }
            c = c->next;
        }
    }
    r2 = make_bsmem(pos, end, &null_chmem);
    if (r2 == (BS *)-1) {
        if (h->bs != 0) {
            free_bsmemlist(h->bs);
            h->bs = 0;
        }
        return 0;
    }
    if (r2 != 0) {
        merge_extended_chain(pos, r2);
    }
    if (h->bs == 0) {
        if ((b = alloc_bsmem()) == 0) {
            return -1;
        }
        b->len = func_0059FC90(pos, end);
        b->x02 = 0x28;
        b->x03 = 0;
        b->pw = 0;
        b->x08 = 0;
        b->x0A = 0;
        b->next = 0;
        h->bs = b;
        return 1;
    }
    return 1;
}

/* MH1's setu_match: a rank bonus (0, 0xF or 0x14) chosen by the value a (nine cases) and the byte b, added to base and extra. */
// src: MH1 main/ime/ime_nm.c setu_match
int setu_match(a, b, c, base, extra)
int a;
u8 b;
u8 c;
int base;
int extra;
{
    int r;

    r = 0;
    switch (a & 0xFF) {
    case 0:
        if ((b >= 0x14 && b <= 0x19) || b == 0x32) {
            r = 0xF;
        }
        break;
    case 1:
        if (b == 0x1A) {
            r = 0xF;
        }
        break;
    case 2:
        if (b == 0x1B || b == 0x1C) {
            r = 0x14;
        }
        break;
    case 3:
        if (b == 0x1F || b == 0x38) {
            r = 0x14;
        }
        break;
    case 4:
        if (b == 0x16) {
            r = 0x14;
        }
        break;
    case 5:
        if (c == 0xFF) {
            if (b > 0 && b < 0xE) {
                r = 0xF;
            }
        } else if ((b >= 0x80 && b < 0x8C && c == 4) || (b == 0xD && c == 0)) {
            r = 0xF;
        }
        break;
    case 6:
        if (b >= 0x14 && b < 0x1A) {
            r = 0xF;
        } else if (b == 0x1F || b == 0x38) {
            r = 0x14;
        }
        break;
    case 7:
        if (b == 0x1D) {
            r = 0xF;
        }
        break;
    case 8:
        if ((b >= 0x14 && b <= 0x19) || (b > 0 && b < 0xE)) {
            r = 0x14;
        }
        break;
    }
    if (r == 0) {
        return base;
    }
    return extra + (base + r);
}

/* Adds a word to the main dictionary, or updates its entry when the reading is already there. */
// src: MH1 main/ime/ime_nm.c dic_touroku
int dic_touroku(WD *w)
{
    u8 *base;
    s16 klen;
    u8 *e;
    int c;
    u8 *end;
    u8 buf[0x50];
    int isnew;
    int need;

    isnew = 1;
    if (dic_fd == -1) {
        return -3;
    }
    if (dic_rw == 0x8000) {
        return -6;
    }
    strncpy(buf, w->yomi, w->len);
    buf[w->len] = 0;
    base = load_page(srch_page(buf));
    end = end_page(base);
    e = base;
    while (e < end) {
        klen = e[2];
        c = ask_strncmp(e + 3, buf, klen);
        if (c == 0) {
            if (klen == w->len) {
                isnew = 0;
                break;
            }
        } else if (c > 0) {
            break;
        }
        e += ELEN(e);
    }
    if (isnew != 0) {
        need = newwdlen(w);
    } else {
        need = updwdlen(w);
    }
    if ((u32)(base + 0x3FE - need) < (u32)end) {
        return -5;
    }
    if (isnew != 0) {
        shiftpage(e, end + 2, need);
        set_record(e, need, w, 0);
        if (w->len < 3) {
            set_entry2(buf, w->len);
        }
    } else {
        shiftpage(e + ELEN(e), end + 2, need);
        upd_record(e, need, w, max_rtime(e) + 1);
    }
    init_entid_tab();
    update_nowpage();
    return 3;
}

/* Packs the character c and its kind (the high four bits) into one or two 16-bit words at out; returns how many. */
int setmean(u16 *out, u16 c, int kind) {
    u16 k;

    k = (kind & 0xFFFF) << 12;
    if (is_shift(c) != 0) {
        if (shiftlen(c) == 1) {
            k |= 0x300;
        } else {
            k |= 0x700;
        }
    } else if (is_jis(c) != 0) {
        k |= 0x500;
        if (c == 0x2474) {
            c = 0x2574;
        }
        if (c == 0x2475) {
            c = 0x2575;
        }
        if (c == 0x2476) {
            c = 0x2576;
        }
    } else {
        out[0] = k | (c & 0xFF);
        return 1;
    }
    out[0] = k | (c >> 8);
    out[1] = (k + 0x100) | (c & 0xFF);
    return 2;
}

/* match: the page number is set inside the first test (`temp_page != (pg = ...)`), so temp_page is read before
   the shift, as the original (v1 / a1); as two statements 4 words differ. pg is an int with the 16-bit narrowing
   written at both assignments, src comes from load_temp with old as its copy, and the locals are in the order pg,
   len, src, dst, old, nd. */
/* Moves a record out of the temporary page that is being replaced into the new page's free space. */
// src: MH1 main/ime/ime_nm.c shift_temp
void shift_temp(s32 off)
{
    int pg;
    s32 len;
    u8 *src;
    u8 *dst;
    u8 *old;
    NODE *nd;
    u8 key[0x50];

    if (temp_page != (pg = (s16)(off >> 12))) {
        old = src = load_temp(off);
        len = ELEN(src);
        dst = alloc_record(len);
        if (pg != temp_page) {
            pg = (s16)src[2];
            strncpy(key, src + 3, pg);
            key[(s16)pg] = 0;
            srch_node(key, pg, &nd);
            if (nd->rec == src) {
                nd->rec = dst;
                while (len-- != 0) {
                    *dst++ = *src++;
                }
                old[2] = 0;
                clear_entid_tmp(off);
            }
        }
    }
}

/* Row and cell of a JIS X 0208 code (0x2121 to 0x7E7E) turned into the Shift-JIS code, 0 when out of range. */
int row_cell_to_two_byte_code(u16 c);
int row_cell_to_two_byte_code(u16 c)
{
    int w;
    int lo;
    u32 hi;
    u8 a;
    u8 b;

    w = (u16)c;
    lo = (u8)c;
    hi = (u8)(w >> 8);
    if (w < 0x2121 || w > 0x7E7E) {
        return 0;
    }
    a = c;
    if (a < 0x21 || a >= 0x7F) {
        return 0;
    }
    a = lo + 0x1F;
    /* match: the second (u8) keeps the original's re-masking of the row before the odd test */
    if ((u8)hi & 1) {
        b = hi >> 1;
    } else {
        b = hi >> 1;
        a += 0x5E;
        b--;
    }
    if (a >= 0x7F) {
        a++;
    }
    if (b < 0x2F) {
        b += 0x71;
    } else {
        b += 0xB1;
    }
    return (u16)(b << 8 | a);
}

/* Teaches the dictionary the clause just converted: the candidate words of list (or the one of kh) go to the learning record. */
// src: MH1 main/ime/ime_nm.c kh_learn
void kh_learn(int pos, int len, KH *kh, BS *list)
{
    u64 first;
    PW *pw;
    u64 last;
    u64 *out;
    int n;

    if (kh->x0C == -1) {
        pw = 0;
    } else {
        pw = kh->pw;
        if (pw == 0) {
            return;
        }
    }
    out = wdsbuf;
    if (list == 0 || list == (BS *)-1) {
        if (pw != 0) {
            *out++ = pw->id;
        }
    } else {
        first = -1;
        do {
            if (list->pw != 0) {
                last = list->pw->id;
                if (last != -1 && last != first) {
                    *out = last;
                    first = last;
                    out++;
                }
            }
            list = list->next;
        } while (list != 0);
    }
    if (pw == 0) {
        dic_newlearn(raw_newwd(pos, len, kh), wdsbuf, out - wdsbuf);
        return;
    }
    dic_learn(pw->id, kh->x0C, wdsbuf, out - wdsbuf);
}

/* Looks a reading up in the words learned this session. */
// src: MH1 main/ime/ime_nm.c tmp_snssyn
/* match: len is an s16 parameter of a K&R definition, so the original does not sign-extend it at entry. */
int tmp_snssyn(key, len, r)
u8 *key;
s16 len;
SRCH *r;
{
    int c;
    NODE *n;
    u8 *e;
    u8 *hit;
    s16 pre;
    s16 best;
    s16 maxp;
    s16 klen;

    hit = 0;
    maxp = best = 0;
    r->x06 = 0;
    r->x04 = 0;
    n = hash_tab[hashfunc(key)];
    while (n != 0) {
        e = n->rec;
        klen = e[2];
        pre = prefix(e + 3, key, klen);
        if (pre >= maxp) {
            maxp = pre + 1;
        }
        c = ask_strncmp(e + 3, key, klen);
        if (c == 0) {
            best = klen;
            if (best == len) {
                return 2;
            }
            hit = e;
        } else if (c > 0) {
            if (ask_strncmp(e + 3, key, len) == 0) {
                return 2;
            }
            break;
        }
        n = n->next;
    }
    if (best == 0) {
        r->off = -1;
        return 0;
    }
    r->page = 0;
    r->off = tmpoffset(hit);
    r->x04 = best;
    r->x06 = maxp;
    r->ent = hit;
    return 1;
}

/* Writes the kana being typed as text: cnt of them from start. Modes 1 and 2 give hiragana or katakana, 3 half width,
   4 full width, 5 and 6 the roman letters that were typed, full or half width. */
// src: MH1 main/ime/ime_nm.c trans_roman
void trans_roman(u8 *out, int start, int cnt, int mode) {
    KANA *kana;
    int i;
    int from;
    int to;
    u16 *raw;
    u16 code;
    KANA *last;
    int prev;
    int sjis;

    if (mode >= 5) {
        kana = kana_buf;
        from = 0;
        for (i = 0; i < start; i++) {
            from += kana->n;
            kana++;
        }
        to = from;
        for (i = 0; i < cnt; i++) {
            to += kana->n;
            kana++;
        }
        raw = inpc_buf + from;
        for (; from < to; from++) {
            if (mode == 5) {
                code = *raw | 0x100;
                raw++;
                sjis = ask_jis2sjis(to_zenkaku(code)) & 0xFFFF;
                out[0] = sjis >> 8;
                out[1] = sjis;
                out += 2;
            } else if (mode == 6) {
                out[0] = *raw;
                raw++;
                out++;
            }
        }
        *out = 0;
        return;
    }
    kana = kana_buf + start;
    last = kana + cnt;
    prev = 0;
    for (; kana < last; kana++) {
        code = kana->ch;
        if (mode == 1) {
            if ((code & 0xFF00) == 0) {
                if (code == 0xDE && can_daku(prev)) {
                    out -= 2;
                    if ((prev & 0xFFFF) == 0x2426) {
                        code = 0x2474;
                    } else {
                        code = (prev & 0xFFFF) + 1;
                    }
                } else if (code == 0xDF && can_handaku(prev)) {
                    out -= 2;
                    code = (prev & 0xFFFF) + 2;
                } else {
                    code = to_zenkaku(code);
                }
            }
            if ((code & 0xFF00) == 0x2500) {
                code &= 0x24FF;
            }
        } else if (mode == 2) {
            if ((code & 0xFF00) == 0) {
                if (code == 0xDE && can_daku(prev)) {
                    out -= 2;
                    if ((prev & 0xFFFF) == 0x2526) {
                        code = 0x2574;
                    } else {
                        code = (prev & 0xFFFF) + 1;
                    }
                } else if (code == 0xDF && can_handaku(prev)) {
                    out -= 2;
                    code = (prev & 0xFFFF) + 2;
                } else {
                    code = to_zenkaku(code | 0x100);
                }
            }
            if ((code & 0xFF00) == 0x2400) {
                code |= 0x2500;
            }
        } else if (mode == 3) {
            out += to_hankaku(out, code);
            continue;
        } else if (mode == 4) {
            if ((code & 0xFF00) == 0) {
                code = to_zenkaku(code | 0x100);
            }
        }
        prev = code;
        if (prev & 0xFF00) {
            code = ask_jis2sjis(code);
            *out = code >> 8;
            out++;
        }
        *out = code;
        out++;
    }
    *out = 0;
}

// src: MH1 main/ime/ime_nm.c roman_makedisp
int roman_makedisp(int pos, int n, u16 *buf, int flag)
{
    KANA *p;
    u16 *o;
    int k;
    KANA *end;
    u16 c;
    int first;
    u16 *ip;
    u16 d;

    first = 0;
    o = buf;
    p = kana_buf + pos;
    end = kana_buf + (pos + n);
    while (p < end) {
        if (p == pkana_buf) {
            for (ip = qinpc_buf; ip < pinpc_buf; ip++) {
                c = *ip;
                if (c & 0x4000) {
                    d = to_zenkaku(c);
                } else {
                    d = c & 0xFF;
                }
                if (flag != 0 && ip == cinpc_buf) {
                    k = setmean(o, d, 8);
                    flag = 0;
                } else {
                    k = setmean(o, d, 4);
                }
                o += k;
            }
            first = 1;
        }
        if (p >= ekana_buf) {
            break;
        }
        if (flag != 0 && first != 0) {
            k = setmean(o, p->ch, 8);
            flag = 0;
        } else {
            k = setmean(o, p->ch, 4);
        }
        o += k;
        first = 0;
        p++;
    }
    if (flag != 0) {
        o += setmean(o, 0x20, 8);
    }
    return o - buf;
}

/* Neither game's symbol lists name MH1's roman_japan, rmtab or getrda1 yet. */
#define roman_japan D_0023B7B4
extern int D_0023B7B4;
extern u8 D_005E6C91[];         /* rmtab + 1 */
u8 *func_005A3EC0(u16 *a, u16 *b);      /* getrda1 */

/* Turns the romaji at the start of src into kana (one or two characters in out, their number in *cnt); returns how
   many characters were used, -1 or -2 when more are needed or none matches. */
// src: MH1 main/ime/ime_nm.c to_roman
int func_005A3A40(u16 *src, int n, u16 *out, int *cnt)
{
    u16 *p;
    u16 w;
    int step;
    int kind;
    u8 *r;
    int c;
    u16 v;
    u8 *e;

    step = 1;
    kind = rmtype[src[0] & 0xFF] & 0xF;
    *cnt = 1;
    if (kind < 0xA) {
        if (kind < 6) {
            p = src;
            e = D_005E6C91;
            goto got;
        }
        if (kind <= 8 || roman_japan == 0) {
            out[0] = to_zenkaku(src[0]);
        } else {
            out[0] = to_zenkaku_spec(src[0]);
        }
        return 1;
    }
    v = 0;
    if (kind < 0xD) {
        if (kind == 0xC) {
            out[0] = ext_jis(0x73, src[0]);
            v = 1;
        } else {
            out[0] = to_zenkaku(src[0]);
            v = 3;
            if (kind == 0xA) {
                v = 2;
            }
        }
    }
    if (n == 1) {
        return -(v != 0);
    }
    w = src[1];
    c = w & 0xFF;
    p = src + 1;
    if ((src[0] & 0xFF) == c) {
        if (kind == 0xC) {
            return 2;
        }
        if (kind >= 0xD) {
            out[0] = ext_jis(0x43, w);
            return 1;
        }
    }
    if (v == 1 && c == 0x27) {
        return 2;
    }
    kind = rmtype[c & 0xFF] & 0xF;
    if (kind == 7 && v == 3) {
        out[0] = out[0] + 2;
        return 2;
    }
    if (kind == 6 && v >= 2) {
        out[0] = out[0] + 1;
        if ((src[0] & 0xFF) == 0xB3) {
            out[0] = ext_jis(0x74, *p);
        }
        return 2;
    }
    if (v >= 2 || (kind > 5 && kind < 0xF && v == 1)) {
        return 1;
    }
    step = 2;
    for (;;) {
        if (kind < 6) {
            r = getrda2(src, p + 1);
            e = r;
            if (r == 0) {
                r = func_005A3EC0(src, p);
                e = r;
                if (r == 0) {
                    return -2;
                }
got:
                e = e + (kind - 1) * 2;
            }
            out[0] = ext_jis(*e++, *p);
            if (*e != 0) {
                out[1] = ext_jis(*e, *p);
                *cnt = 2;
            }
            return step;
        }
        if (step++ < n) {
            p++;
            kind = rmtype[*p & 0xFF] & 0xF;
            if ((kind >= 6 && kind <= 0xC) || step > 4) {
                return -2;
            }
        } else {
            return 0;
        }
    }
}

/* Finds the longest stored reading that starts the key, retrying with shorter keys; 1 = found (hit in r), 0 = none, 2 = stop (page unusable or the whole key matched). */
/* match: K&R definition with an s16 len (not extended at entry); the found block follows the retry block. */
// src: MH1 main/ime/ime_nm.c main_snssyn
int main_snssyn(key, len, r)
u8 *key;
s16 len;
SRCH *r;
{
    s16 plen;
    s16 pre;
    s16 klen;
    u8 *base;
    int page;
    int c;
    s16 best;
    s16 maxp;
    u8 *e;
    int more;
    u8 *hit;

    more = 1;
    r->x06 = 0;
    r->x04 = 0;
    hit = 0;
    page = srch_page(key);
    if (page_fix(page, key) == 0) {
        return 2;
    }
    maxp = 0;
    for (;;) {
        e = base = load_page(page);
        plen = calc_pulen(page, key);
        best = 0;
        while (ELEN(e) != 0) {
            klen = e[2];
            pre = prefix(e + 3, key, klen);
            if (pre >= maxp) {
                maxp = pre + 1;
            }
            c = ask_strncmp(e + 3, key, klen);
            if (c == 0) {
                if (klen == len && more != 0) {
                    return 2;
                }
                best = klen;
                hit = e;
            } else if (c > 0) {
                if (ask_strncmp(e + 3, key, len) == 0 && more != 0) {
                    return 2;
                }
                break;
            }
            e += ELEN(e);
        }
        if (best <= 0) {
            if (plen < 2) {
                r->off = -1;
                return 0;
            }
            len = plen - 1;
            key[len] = 0;
            page = srch_page(key);
            more = 0;
            continue;
        }
        r->page = page;
        r->off = hit - base;
        r->x04 = best;
        r->x06 = maxp;
        r->ent = hit;
        return 1;
    }
}

/* The suffix chains that can follow a word ending in class cls and form at pos, before end, as a list of their lengths
   and last classes. Returns -1 when the text is too long for the current conversion mode. */
// src: MH1 main/ime/ime_nm.c pword_list
PWM *pword_list(int pos, int end, int cls, int form) {
    PWM *n;
    PWM *rest;
    PWM *t;
    u8 *e;
    PWM *list;
    u8 *src;
    HCHAR *h;
    int len;

    list = 0;
    if (pos >= end) {
        if (henkan_mode < 3) {
            return 0;
        }
        return (PWM *)-1;
    }
    h = &hchar[pos];
    e = (u8 *)h->x00;
    if (e == (u8 *)-1) {
        return (PWM *)-1;
    }
    if (e == 0 && is_kuten(kana_ustr[pos]) != 0) {
        if ((cls & 0xFF) == 0 || setu_end(cls, form) != 0) {
            n = alloc_pwmem();
            if (n != 0) {
                n->len = 1;
                n->x04 = 0xFF;
                n->x02 = 0xFF;
                n->x05 = 0;
                n->x03 = 0;
                n->next = 0;
            }
            return n;
        }
    }
    while (e != 0) {
        if (setu_end(e[0], e[1]) != 0) {
            if ((cls & 0xFF) == 0 || goku_connect(cls, form, e[0]) != 0) {
                len = pluswd[e[2]];
                if (pos + len >= end || not_bhead(kana_ustr[pos + len]) == 0) {
                    n = alloc_pwmem();
                    if (n != 0) {
                        n->len = len;
                        n->x02 = n->x04 = e[0];
                        n->x03 = n->x05 = e[1];
                        n->next = list;
                        list = n;
                    }
                }
            }
        }
        if ((s8)e[3] == 0) {
            break;
        }
        e -= (s8)e[3] * 4;
    }
    e = (u8 *)h->x00;
    while (e != 0) {
        if ((cls & 0xFF) == 0 || goku_connect(cls, form, e[0]) != 0) {
            len = pluswd[e[2]];
            rest = pword_list(pos + len, end, e[0], e[1]);
            if (rest == (PWM *)-1) {
                free_pwmemlist(list);
                return (PWM *)-1;
            }
            if (rest != 0) {
                t = rest;
                for (;;) {
                    t->len = t->len + len;
                    t->x02 = e[0];
                    t->x03 = e[1];
                    if (t->next == 0) {
                        break;
                    }
                    t = t->next;
                }
                t->next = list;
                list = rest;
            }
        }
        if ((s8)e[3] == 0) {
            break;
        }
        e -= (s8)e[3] * 4;
    }
    return list;
}

/* Converts the typed characters from start to end to words: cuts them into clauses, then joins clauses into phrases.
   Mode 1 and 2 take the first clause's length from pref. */
// src: MH1 main/ime/ime_nm.c henkan
void henkan(int start, int end, int mode, int pref) {
    int pos;
    int found;
    int own;
    int second;
    int p;
    HCHAR *first;
    BS *b;
    HCHAR *h;
    int len;
    s8 *mark;

    henkan_mode = mode;
    fl_check(start, end);
    if (henkan_mode != 3 || ikkatsu_mode == 0) {
        mark = &hchar[start].x14;
        pos = start;
        second = start + pref;
        while (pos < end) {
            h = &hchar[pos];
            if (h->x15 > 0) {
                pos += h->x15;
                continue;
            }
            if (h->ch == 0 && ch_check(pos, end) == 0) {
                break;
            }
            if (h->bs == 0 && bs_check(pos, end) == 0) {
                break;
            }
            for (b = h->bs; b != 0; b = b->next) {
                p = pos + b->len;
                if (p >= end) {
                    if (henkan_mode >= 3) {
                        if (b->x02 != 0xFF) {
                            break;
                        }
                        henkan_mode = 0;
                    }
                    continue;
                }
                if (hchar[p].ch == 0 && ch_check(p, end) == 0) {
                    break;
                }
                if (hchar[p].bs == 0 && bs_check(p, end) == 0) {
                    break;
                }
            }
            if (pos == start) {
                if (henkan_mode == 1) {
                    bs_prefer(pos, end, pref);
                    len = pref;
                    *mark = 1;
                } else if (henkan_mode == 2) {
                    *mark = 1;
                    len = pref;
                } else {
                    goto prefer;
                }
            } else {
                if (pos == second && henkan_mode == 2) {
                    bs_prefix(pos);
                }
prefer:
                len = found = bs_prefer(pos, end, -1);
                if (found == -1) {
                    break;
                }
            }
            unify_bsmem(pos, len);
            first_kouho(pos, len);
            h->x15 = len;
            pos += len;
        }
        pos = start;
        while (pos < end) {
            first = &hchar[pos];
            h = first;
            own = first->x15;
            if (first->x14 != 0) {
                len = own;
            } else {
                if ((found = concat_bslen(pos, end)) < 0) {
                    break;
                }
                len = found;
                if (len == 0) {
                    len = own;
                }
                if (len == own) {
                    first->x14 = 1;
                } else {
                    while (own < len) {
                        if (h->bs != (BS *)-1) {
                            free_bsmemlist(h->bs);
                        }
                        h->bs = 0;
                        h->x15 = 0;
                        free_khmemlist(h->kh);
                        h->kh = 0;
                        h = &hchar[pos + own];
                        own += h->x15;
                    }
                    if (h->bs != (BS *)-1) {
                        free_bsmemlist(h->bs);
                    }
                    h->bs = 0;
                    h->x15 = 0;
                    free_khmemlist(h->kh);
                    h->kh = 0;
                    first->x15 = len;
                    b = alloc_bsmem();
                    if (b != 0) {
                        b->len = len;
                        b->x02 = 0x28;
                        b->x03 = 0;
                        b->pw = 0;
                        b->x08 = 0;
                        b->x0A = 0;
                        b->next = 0;
                        first->bs = b;
                        first->x14 = 1;
                        first_kouho(pos, len);
                    }
                }
            }
            pos += len;
        }
    }
}
