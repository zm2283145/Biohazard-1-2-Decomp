#ifdef UPSTREAM_F2_PORT
/* The online packet queue's nodes and lists (Monster Hunter's AQ names: aqcmd in mh1-xbox). */
#ifndef CAPCOM_AQCMD_H
#define CAPCOM_AQCMD_H

#include "capcom/types_4.h"

/* One queued packet: a node in a doubly linked list, sorted by time. */
typedef struct AQNODE {
    struct AQNODE *prev;    /* 0x00 */
    struct AQNODE *next;    /* 0x04 */
    u32 time;               /* 0x08 packet time (sort key) */
    u8 x0C[3];              /* 0x0C the command's id and x0A */
    u8 flag;                /* 0x0F the command's flags; bit 0x20: node in use */
} AQNODE;

/* A list of nodes taken from a fixed pool. */
typedef struct AQLIST {
    AQNODE *head;           /* 0x00 */
    AQNODE *tail;           /* 0x04 */
    u8 count;               /* 0x08 */
    u8 max;                 /* 0x09 nodes in the pool */
    u8 esize;               /* 0x0A node size minus 8 */
    u8 dirty;               /* 0x0B list needs sorting */
    u8 *base;               /* 0x0C node pool */
} AQLIST;

/* A command as it travels: a 12-byte head, then its data (up to 244 bytes). A queued node holds a copy of it
   from its time on. */
#define AQPKT_HEAD_SIZE 12
typedef struct AQPKT {
    u16 pl;                 /* 0x00 MH1's name; 0: no command */
    u8 kind;                /* 0x02 */
    u8 len;                 /* 0x03 data bytes (the head's 12 are added once it is queued to send) */
    u32 time;               /* 0x04 */
    u16 id;                 /* 0x08 0: no command */
    u8 x0A;                 /* 0x0A */
    u8 flags;               /* 0x0B top 3 bits: flags (0x20 in use); low 5 bits: the sender's connect id */
    u8 data[0xF4];          /* 0x0C */
} AQPKT;

/* One sender's two command lists. */
typedef struct AQUNIT {
    u8 x00[8];
    AQLIST a;               /* 0x08 */
    AQLIST b;               /* 0x18 */
} AQUNIT;

#endif

#else
/* The online packet queue's nodes and lists (Monster Hunter's AQ names: aqcmd in mh1-xbox). */
#ifndef CAPCOM_AQCMD_H
#define CAPCOM_AQCMD_H

#include "capcom/types_4.h"

/* One queued packet: a node in a doubly linked list, sorted by time. */
typedef struct AQNODE {
    struct AQNODE *prev;    /* 0x00 */
    struct AQNODE *next;    /* 0x04 */
    u32 time;               /* 0x08 packet time (sort key) */
    u8 x0C[3];              /* 0x0C the command's id and x0A */
    u8 flag;                /* 0x0F the command's flags; bit 0x20: node in use */
} AQNODE;

/* A list of nodes taken from a fixed pool. */
typedef struct AQLIST {
    AQNODE *head;           /* 0x00 */
    AQNODE *tail;           /* 0x04 */
    u8 count;               /* 0x08 */
    u8 max;                 /* 0x09 nodes in the pool */
    u8 esize;               /* 0x0A node size minus 8 */
    u8 dirty;               /* 0x0B list needs sorting */
    u8 *base;               /* 0x0C node pool */
} AQLIST;

/* A command as it travels: a 12-byte head, then its data (up to 244 bytes). A queued node holds a copy of it
   from its time on. */
#define AQPKT_HEAD_SIZE 12
typedef struct AQPKT {
    u16 pl;                 /* 0x00 MH1's name; 0 means no command */
    u8 kind;                /* 0x02 */
    u8 len;                 /* 0x03 data bytes (the head's 12 are added once it is queued to send) */
    u32 time;               /* 0x04 */
    u16 id;                 /* 0x08 0 means no command */
    u8 x0A;                 /* 0x0A */
    u8 flags;               /* 0x0B top 3 bits: flags (0x20 in use); low 5 bits: the sender's connect id */
    u8 data[0xF4];          /* 0x0C */
} AQPKT;

/* One sender's two command lists. */
typedef struct AQUNIT {
    u8 x00[8];
    AQLIST a;               /* 0x08 */
    AQLIST b;               /* 0x18 */
} AQUNIT;

#endif

#endif
