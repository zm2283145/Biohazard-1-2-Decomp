// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libdma > func_00102678_f2.c */
/* Sony's device library (libdev): letting VU0 go on.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission):
   src/sdk/libdma/func_00102678.c. */
#define Vu0_GetStat classify_VU0_status_bits_in_priority_two_four_eight_one_candidate
#define Vu0_Start write_low16_VU0_micro_address_and_issue_vcallmsr_candidate
#define Vu0_GetPc read_low16_VU_control_vi26

int Vu0_GetStat(void);
void Vu0_Start(unsigned short addr);
unsigned short Vu0_GetPc(void);

/* Restarts VU0's program from its saved program counter when the VU0 status is 1, 2 or 3; returns whether it did. */
// src: PES6 src/sdk/libdma/func_00102678.c func_00102678
int func_00101EB0(void) {
    int resumed = 0;

    switch (Vu0_GetStat()) {
    case 1:
    case 2:
    case 3:
        resumed = 1;
        Vu0_Start(Vu0_GetPc());
        break;
    }
    return resumed;
}
