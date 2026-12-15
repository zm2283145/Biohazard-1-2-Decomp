// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > copy in netdnas > T_free.c */
/* netdnas: three wrappers of the C library in the crypto engine's platform layer (free only for a block, strlen,
   strcpy). Syphon Filter's decomp matched the same bytes under names from its own library; those names do not fit
   this code. */

#include "rcom/netdnas_bsafe.h"

extern void func_006C9CE8(void *p);                              /* free */
extern u32 func_00728520(const char *s);                         /* strlen */
extern char *func_007284F0(char *dst, const char *src);          /* strcpy */

// src: SYPHON src/lib/medius/medius_43.c rt_audio_destroy
void T_free(void *p) {
    if (p != 0) {
        func_006C9CE8(p);
    }
}

// src: SYPHON src/lib/medius/medius_43.c rt_audio_enum_channel
u32 T_strlen(const char *s) {
    return func_00728520(s);
}

// src: SYPHON src/lib/medius/medius_43.c rt_audio_enum_players
char *T_strcpy(char *dst, const char *src) {
    return func_007284F0(dst, src);
}
