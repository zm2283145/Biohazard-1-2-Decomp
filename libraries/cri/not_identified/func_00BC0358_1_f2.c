// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > not identified > func_00BC0358_1_f2.c */
/* CRI M2V movie decoder hooks: making a handle. */

typedef struct M2vObj M2vObj;

extern M2vObj *(*m2vapi_Create)(void);

/* Makes an M2V decoder handle; 0 when the decoder is not installed. */
// src: PES6 src/overlays/https/func_00BC0358.c func_00BC0358
M2vObj *func_0014FF80(void) {
    if (m2vapi_Create) {
        return m2vapi_Create();
    }
    return 0;
}
