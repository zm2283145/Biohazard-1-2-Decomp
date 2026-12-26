#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > demopages.h */
#ifndef DEMOPAGES_H
#define DEMOPAGES_H

#include "common.h"

/* DEMO.BIN's page screens: HddInstall_RunPage's work (gInstallPages in File 1). */
typedef struct {
    s8 page;            /* 0x00: the page number; 100 ends */
    s8 unk1;
    u8 unk2[2];
    s16 wait;           /* 0x04: frames before the job's result is read */
    u8 unk6[2];
    u16 pressed;        /* 0x08: the frame's buttons */
    u8 unkA[0x10 - 0xA];
    s32 start;          /* 0x10: ps2_v_counter when the job started */
    s32 last;           /* 0x14: ps2_v_counter at the last step */
    s32 elapsed;        /* 0x18: frames the job has made progress for */
    u8 unk1C[0x24 - 0x1C];
    s32 choice;         /* 0x24: the picked answer (0 or 1) */
    s32 result;         /* 0x28: which closing message */
    f32 percent;        /* 0x2C: the job's progress (below 0: none) */
} DemoPages;            /* 0x30 */

/* Runs the page p shows for the frame; task is the title's task work. */
void HddInstall_RunPage(DemoPages *p, void *task);

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > demopages.h */
#ifndef DEMOPAGES_H
#define DEMOPAGES_H

#include "common.h"

/* DEMO.BIN's page screens: HddInstall_RunPage's work (gInstallPages in File 1). */
typedef struct {
    s8 page;            /* 0x00: the page number; 100 ends */
    s8 unk1;
    u8 unk2[2];
    s16 wait;           /* 0x04: frames before the job's result is read */
    u8 unk6[2];
    u16 pressed;        /* 0x08: the frame's buttons */
    u8 unkA[0x10 - 0xA];
    s32 start;          /* 0x10: ps2_v_counter when the job started */
    s32 last;           /* 0x14: ps2_v_counter at the last step */
    s32 elapsed;        /* 0x18: frames the job has made progress for */
    u8 unk1C[0x24 - 0x1C];
    s32 choice;         /* 0x24: the picked answer (0 or 1) */
    s32 result;         /* 0x28: which closing message */
    f32 percent;        /* 0x2C: the job's progress (below 0: none) */
} DemoPages;            /* 0x30 */

/* Runs the page p shows for the frame; task is the title's task work. */
void HddInstall_RunPage(DemoPages *p, void *task);

#endif

#else
#ifndef DEMOPAGES_H
#define DEMOPAGES_H

#include "common.h"

/* DEMO.BIN's page screens: func_0054C370's work (D_0023BE44 in File 1). */
typedef struct {
    s8 page;            /* 0x00: the page number; 100 ends */
    s8 unk1;
    u8 unk2[2];
    s16 wait;           /* 0x04: frames before the job's result is read */
    u8 unk6[2];
    u16 pressed;        /* 0x08: the frame's buttons */
    u8 unkA[0x10 - 0xA];
    s32 start;          /* 0x10: ps2_v_counter when the job started */
    s32 last;           /* 0x14: ps2_v_counter at the last step */
    s32 elapsed;        /* 0x18: frames the job has made progress for */
    u8 unk1C[0x24 - 0x1C];
    s32 choice;         /* 0x24: the picked answer (0 or 1) */
    s32 result;         /* 0x28: which closing message */
    f32 percent;        /* 0x2C: the job's progress (below 0: none) */
} DemoPages;            /* 0x30 */

/* Runs the page p shows for the frame; task is the title's task work. */
void func_0054C370(DemoPages *p, void *task);

#endif

#endif
