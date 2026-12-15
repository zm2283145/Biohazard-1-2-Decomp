// cc: ee-gcc2.9-991111 -O2
/* FILE 1 ONLY | libraries > sony > libdma > func_00102678_f1.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/sdk/libdma/func_00102678.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00102748 classify_VU0_status_bits_in_priority_two_four_eight_one_candidate
#define func_00102788 write_low16_VU0_micro_address_and_issue_vcallmsr_candidate
#define func_00102798 read_low16_VU_control_vi26

int func_00102748(void);
void func_00102788(unsigned short addr);
unsigned short func_00102798(void);

/* Restarts VU0's program from its saved program counter when the VU0 status is 1, 2 or 3; returns whether it did. */
// src: PES6 src/sdk/libdma/func_00102678.c func_00102678
int resume_VU0_from_saved_low16_program_counter_for_status_codes_one_to_three_candidate(void) {
    int resumed = 0;

    switch (func_00102748()) {
    case 1:
    case 2:
    case 3:
        resumed = 1;
        func_00102788(func_00102798());
        break;
    }
    return resumed;
}
