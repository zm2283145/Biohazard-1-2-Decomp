/* BOTH GAMES | include > sdk > pad2_socket_param.h */
/* The one record the game fills in to open a controller connection (scePad2SocketParam). It sits in its own small
   header, in plain C types, so every header that needs it can include it: include/libpad2.h, include/capcom/padio.h
   and include/capcom/libpad2_2.h each used to keep their own copy.
   Games: Both games. Versions: Japanese. */
#ifndef SDK_PAD2_SOCKET_PARAM_H
#define SDK_PAD2_SOCKET_PARAM_H

/* What scePad2CreateSocket is given: which controller to open a connection to. 32 bytes. scePad2CreateSocket copies
   all of it into the controller-port layer's own record (DbcSocketParam, include/sdk/libdbc/libdbc_rpc.h).
   Name: from Sony's library, as Viewtiful Joe's debug type list (ps2-lib-matches/data/symbols) records it with
   these members. The game's code calls the first member `flag`; Sony's name for it is `option`. */
typedef struct scePad2SocketParam {
    unsigned int flag;      /* 0x00: the caller's options; the game sets 2 (what each option does is not known yet) */
    int port;               /* 0x04: the controller port, 0 or 1 */
    int slot;               /* 0x08: the multitap place on that port */
    int number;             /* 0x0C: not known yet; the game sets 0 */
    unsigned char name[16]; /* 0x10: the connection's name, 16 letters; the game leaves it unset */
} scePad2SocketParam;

#endif
