/* FILE 2 ONLY | game > game flow > room change > room_change_6_f2.c */
/* GAME.BIN, File 2: functions between 0x5C0000 and 0x640000. Those under NON_MATCHING behave like the original but do
   not match yet. */
#include "common.h"
#include "ver.h"
#include "actord.h"
#include "gamedecl.h"
#include "options.h"
#include "gamecond.h"
#include "rwork.h"
extern char D_007526E0[];
extern char D_00752700[];
void prepare_stream_channel_afs_start(s32 n, s32 byId, s32 file, s32 ptid);
s32 sprintf(char *buf, const char *fmt, ...);

/* Starts a stream file for rooms 6, 0xA, 0xF, 0x1A and 0x28: the name is built from the room number with one of two
   formats. */
void func_005D3CE0(void) {
    char name[256];
    u16 room = D_00306590.scenario;

    switch (room) {
    case 6:
    case 0x28:
        sprintf(name, D_007526E0, room);
        break;
    case 0xA:
    case 0xF:
    case 0x1A:
        sprintf(name, D_00752700, room);
        break;
    default:
        goto end; /* match: a plain return here adds a second branch after the last case */
    }
    prepare_stream_channel_afs_start(0, 0, (s32)name, 0);
end:
    ;
}

/* The work area at gp-0x6000: the text table and a decode buffer. */
typedef struct TextWork {
    u8 pad0[0xB4];
    char *strings; /* 0xB4 */
    u8 padB8[0x218 - 0xB8];
    char buf[0x100]; /* 0x218 */
} TextWork;
extern TextWork *D_24B0F0;
u32 strlen(const char *s);

/* Decodes string `n` of the work area's text (each byte xor 0xFF) into the work area's buffer and returns the
   buffer. */
char *decode_scene_message_text(s32 n) {
    TextWork *w;
    char *src;
    char *dst;
    s32 len;
    s32 i;

    if (n < 0 || n > 0x10) {
        return NULL;
    }
    w = D_24B0F0;
    src = w->strings;
    src += n << 8;   /* match: one statement leaves src and dst in the other registers */
    dst = w->buf;
    len = strlen(src);
    for (i = 0; i < len; i++) {
        *dst++ = *src++ ^ 0xFF;
    }
    *dst = 0;
    return D_24B0F0->buf;
}
