// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libdma > func_00102678_4_f2.c */
/* Sony's device library (libdev): letting VU1 go on.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission):
   src/sdk/libdma/func_00102678.c. */
#define Vu1_GetStat classify_VU1_status_bits_in_priority_200_400_800_100_candidate
#define Vu1_Start write_low16_VU_control_vi31_candidate
#define Vu1_GetPc read_low16_resume_address_from_VU_window_selector_43A_candidate

int Vu1_GetStat(void);
void Vu1_Start(unsigned short addr);
unsigned short Vu1_GetPc(void);

/* Restarts VU1's program from its saved program counter when the VU1 status is 1, 2 or 3; returns whether it did. */
// src: PES6 src/sdk/libdma/func_00102678.c func_00102678
int func_001023E8(void) {
    int resumed = 0;

    switch (Vu1_GetStat()) {
    case 1:
    case 2:
    case 3:
        resumed = 1;
        Vu1_Start(Vu1_GetPc());
        break;
    }
    return resumed;
}
