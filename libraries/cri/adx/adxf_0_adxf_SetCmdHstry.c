// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxf_0_adxf_SetCmdHstry.c */
/* CRI ADXF: the record of the last calls.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c. */
#define adxf_log adxf_cmd_hstry
#define adxf_log_cnt adxf_cmd_ncall
#define adxf_log_pos adxf_hstry_no

typedef struct AdxfLogEntry {
    signed char id;
    signed char kind;
    unsigned short count;
    int prm0;
    int prm1;
    int prm2;
} AdxfLogEntry;

extern AdxfLogEntry adxf_log[16];
extern unsigned short adxf_log_cnt[16];
extern int adxf_log_pos;

/* Notes a call in the list of the last 16: the function's number id, kind 0 at its start and 1 at its end, three
   arguments, and how often it has been called. */
// src: DW4 src/cri/adxf.c adxf_SetCmdHstry
void adxf_SetCmdHstry(int id, int kind, int prm0, int prm1, int prm2) {
    AdxfLogEntry *e;
    adxf_log_pos = adxf_log_pos % 16;
    e = &adxf_log[adxf_log_pos];
    if (kind == 0) {
        adxf_log_cnt[id]++;
    }
    e->prm2 = prm2;
    e->prm0 = prm0;
    e->prm1 = prm1;
    e->id = id;
    e->kind = kind;
    adxf_log_pos++;
    e->count = adxf_log_cnt[id];
}
