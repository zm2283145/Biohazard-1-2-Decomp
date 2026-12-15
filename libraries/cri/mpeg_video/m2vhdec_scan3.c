// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > m2vhdec_scan3.c */
/* CRI M2V movie decoder: clearing a handle's header values, and where its user data goes.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/m2vhdec.c. */
#include "cri/m2v_ob.h" /* Outbreak's layout */
#include "cri/string_2.h"
#include "cri/cri_adxt.h"

/* Clears all header values of a handle. */
// src: DW4 src/cri/m2vhdec.c M2VHDEC_InitHn
void M2VHDEC_InitHn(M2vObj *hn) {
    Mpeg2Ext *h = &hn->ext;

    memset(h, 0, 1376);
    h->rsv0 = 0;
    h->rsv1[0] = 0;
    h->rsv1[1] = 0;
    h->rsv1[2] = 0;
    h->rsv1[3] = 0;
    h->header_level = 0;
    h->rsv2 = 0;
    h->field_parity = 0;
}

/* Sets the stream joint that takes the user data of header level idx, and the function called after each piece. */
void set_M2V_user_data_stream_completion_callback_and_userdata_at_unchecked_index_candidate(M2vObj *hn, int idx,
                                                                                            SfdSj *sj, M2vUsrDatFn fn,
                                                                                            void *obj) {
    M2vUsrSj *ent = &hn->usrsj[idx];

    ent->sj = sj;
    ent->fn = fn;
    ent->obj = obj;
}

/* Sets the buffer that takes a copy of each picture's user data. */
void set_M2V_user_data_copy_buffer_capacity_and_clear_length_candidate(M2vObj *hn, char *buf, int size) {
    M2vPicUsr *usr = &hn->picusr;

    usr->buf = buf;
    usr->size = size;
    usr->len = 0;
}

/* Gives the picture user data buffer and how many bytes it holds; either pointer may be 0. */
void copy_optional_M2V_user_data_buffer_pointer_and_copied_length_candidate(M2vObj *hn, char **buf, int *len) {
    M2vPicUsr *usr = &hn->picusr;

    if (buf != 0) {
        *buf = usr->buf;
    }
    if (len != 0) {
        *len = usr->len;
    }
}
