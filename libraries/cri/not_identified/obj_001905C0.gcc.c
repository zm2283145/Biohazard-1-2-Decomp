// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_001905C0.gcc.c */
/* CRI Sofdec user output (SFUO): start-up and the server step.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_001905C0.gcc.c. */
#define func_001906D0 SFUO_Init
#define func_001906E0 SFUO_ExecServer
#define func_001907A8 sfuo_IsTerm
#define func_00190838 sfuo_OutputServer

void Sofdec_latch_component_eight_word_four_from_input_flag114C_candidate(void *sfd);
void Sofdec_latch_component_eight_word_zero_from_input_flag1148_candidate(void *sfd);
int func_00190838(void *sfd);

/* Nothing to start: returns 0. */
// src: DMC3 src/lib/cri/misc/obj_001905C0.gcc.c func_001906D0
int func_001906D0() {
    return 0;
}

/* One server step: hands the data out, updating the output's two state flags before and after. */
// src: DMC3 src/lib/cri/misc/obj_001905C0.gcc.c func_001906E0
int func_001906E0(void *sfd) {
    int ret;

    Sofdec_latch_component_eight_word_four_from_input_flag114C_candidate(sfd);
    ret = func_00190838(sfd);
    Sofdec_latch_component_eight_word_zero_from_input_flag1148_candidate(sfd);
    return ret;
}

/* The user output has nothing of its own to finish: always 1. */
// src: DMC3 src/lib/cri/misc/obj_001905C0.gcc.c func_001907A8
int func_001907A8() {
    return 1;
}
