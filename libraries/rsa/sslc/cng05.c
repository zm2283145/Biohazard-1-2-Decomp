/* BOTH GAMES | libraries > rsa > sslc > cng05.c */
/* NETHTTP.BIN: SSL-C's SSL_SESSION_get_session_id, which the game's compiler builds byte for byte like Monster
   Hunter's CngGetSessionInfo (an accessor of the same offset).
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/cng05.c. */

/* a saved session, as far as this reaches it */
typedef struct {
    /* 0x00 */ char unk_00[0x44];
    /* 0x44 */ unsigned int session_id_length;
    /* 0x48 */ unsigned char session_id[32];
} SSL_SESSION;

// src: MH1 0x0022E880
// src: MH1-SYM dnas_net 0x00A4F448
unsigned char *SSL_SESSION_get_session_id(SSL_SESSION *s) {
    return s->session_id;
}
