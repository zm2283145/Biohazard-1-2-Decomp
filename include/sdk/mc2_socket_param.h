/* BOTH GAMES | include > sdk > mc2_socket_param.h */
/* The one record the game fills in to open a memory card connection (sceMc2SocketParam). It sits in its own small
   header, in plain C types, so the game's save code (include/mcjob.h) and Sony's memory card library
   (include/sdk/libmc2.h, which used to call it Mc2SocketParam) share one copy.
   Games: Both games. Versions: Japanese. */
#ifndef SDK_MC2_SOCKET_PARAM_H
#define SDK_MC2_SOCKET_PARAM_H

/* What sceMc2CreateSocket is given: which memory card slot to open. 32 bytes, laid out like the controller record
   (include/sdk/pad2_socket_param.h). libmc2 copies the first four words into the controller-port layer's record
   (DbcSocketParam, include/sdk/libdbc/libdbc_rpc.h) and writes its own name, "MC2SOCKET", in place of `name`.
   Name: from Sony's library, as Viewtiful Joe's debug type list (ps2-lib-matches/data/symbols) records it: as
   SceMc2SocketParam, with a capital S, with these members. The game's code calls the first member `flag`; Sony's
   name for it is `option`. */
typedef struct sceMc2SocketParam {
    unsigned int flag;      /* 0x00: the caller's options; the game sets 2 (what each option does is not known yet) */
    int port;               /* 0x04: the memory card port, 2 or 3 in libmc2's numbering */
    int slot;               /* 0x08: the multitap place; libmc2 allows only 0 */
    int number;             /* 0x0C: not known yet; the game leaves it unset */
    unsigned char name[16]; /* 0x10: not read by libmc2; the game leaves it unset */
} sceMc2SocketParam;

#endif
