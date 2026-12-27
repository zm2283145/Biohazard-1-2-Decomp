// cc: mwcps2-3.0b38-030307 -O4,s -str readonly
/* BOTH GAMES | game > scripts > scripts_4.c */
/* GAME.BIN: the room script (r%03d.evb): its header is 0x20 offsets, made pointers when it is
   loaded; entries 0x10-0x17 are tables of offsets ending with 0. */

#include "common.h"
#include "options.h"
#include "script.h"
#include "game.h"
#include "gamedecl.h"

/* The scene's tables from the script: header entries 8-11 (lists ending with 0xFF; 10 and 11 start
   with an enemy type each) and 14-15 (lists ending with 0xFFFF). */
typedef struct {
    u8 unk0[0x9A0];
    u16 lists[4][0x80];     /* 0x9A0 */
    u16 emType[2];          /* 0xDA0 */
    u16 unkDA4[2];          /* 0xDA4 */
    u8 unkDA8[8];
    u16 lists2[2][0x80];    /* 0xDB0 */
    u8 unkFB0[0x1254 - 0xFB0];
} SceneData;

/* The interpreter: runs thread t until an instruction yields (0x0A, 0x0D) or it sleeps. Each
   instruction is a word: the opcode in the low 24 bits, log2 of its length in words above. */
typedef s32 (*ScriptOp)(u32 *args);

/* Without a script: the interpreter runs an empty one. */
extern u8 D_0023AD18[];

extern SceneData D_0048AC10;
extern u8 D_0048A010[0x800];
extern ScriptOp D_006E3870[];

/* 1 when the instruction opens an if-block (the opcodes in D_006E3640, ending with -1). */
extern s32 D_006E3640[];

/* Threads 1-3 and 5 start on the built-in idle scripts. */

void initialize_128_room_shared_counter_rows(void);
void Script_LoadSceneTables(u32 *script);
void func_006CCEE0(s8 t);
void EvFlag_PutAsOurs(s32 id, s32 arg);
void PlayerFlag_Put(s32 id, s32 arg, s32 arg2);

void clear_active_byte_in_sixteen_interaction_records(void);

void clear_auxiliary_work_bits(void);
void *memcpy(void *d, const void *s, u32 n);

u32 D_006E34F0[8] = {
    0x00000012u, 0x01000020u, 0x00000000u, 0x00000021u, 0x00000025u, 0x00000001u, 0x0000000Au, 0x00000000u,
};

#ifdef VERSION_F2
s32 D_006E3640[40] = {
    230, 8,  227, 52, 233, 234, 236, 237, 239, 20,  275, 336, 337, 338, 339, 341, 342, 346, 194, 195,
    238, 54, 376, 71, 72,  73,  77,  183, 184, 344, 384, 345, 23,  426, 428, 5,   291, -1,  0,   0,
};

s32 D_007251A0[8] = {
    0x83D60, 0x4F1A0, 0x1A5E0, 54000, 27000, 18000, 9000, 0,
};
#else
s32 D_006E3640[36] = {
    230, 8,  227, 52, 233, 234, 236, 237, 20,  275, 336, 337, 338, 339, 341, 342, 194, 195,
    238, 54, 71,  72, 73,  77,  183, 184, 344, 384, 345, 23,  426, 428, -1,  0,   0,   0,
};
#endif

/* Starts the room script: resets the threads' waits and queues, turns the header's offsets (and
   those of the tables 0x10-0x17) into pointers, and points threads 0 and 4 at their routines. */

/* likely: Script_SetUpRoom (high; resets the script threads and relocates the room script; not applied: the main
   executable calls it)
   File 1 only. */
void func_0065A370(void) {
    s32 i;
    s32 j;
    u32 *buf;
    u32 *t;

    gScript.wait[0] = 0;
    gScript.entry[0] = 0;
    gOptions.unk28 = 1;
    gScript.entry[4] = 4;
    gScript.wait[4] = 0;
    for (i = 0; i < 3; i++) {
        gScript.unk90[i][0] = 0;
        gScript.unk90[i][1] = 0;
    }
    gScript.unkC8 = 0;
    gScript.unkCC = 0;
    gScript.unkD0 = 0;
    gScript.unkD4 = 0;
    for (i = 7; i >= 0; i--) {
        gScript.unkA8[i] = -1;
        gScript.unkD8[i] = i;
    }
    buf = (u32 *)gOptions.script;
    for (i = 0; i < 32; i++) {
        if (buf[i] != 0) {
            buf[i] += (u32)buf;
        }
    }
    buf = (u32 *)gOptions.script;
    for (i = 16; i < 24; i++) {
        t = (u32 *)buf[i];
        if (t != NULL) {
            for (j = 0; t[j] != 0; j++) {
                t[j] += (u32)buf;
            }
        }
    }
    gScript.pc[0] = (u32 *)buf[gScript.entry[0]];
    gScript.pc[4] = (u32 *)buf[gScript.entry[4]];
    gScript.base[0] = (u32 **)buf;
    gScript.base[4] = (u32 **)buf;
    initialize_128_room_shared_counter_rows();
    Script_LoadSceneTables(buf);
}

/* The room without a script: threads 0 and 4 run the empty one. */

/* likely: Script_SetUpEmpty (high; points threads 0 and 4 at the empty script; not applied: the main executable
   calls it)
   File 1 only. */
void func_0065A2B0(void) {
    s32 i;

    gScript.wait[0] = 0;
    gScript.wait[4] = 0;
    gScript.pc[0] = (u32 *)D_0023AD18;
    gScript.pc[4] = (u32 *)D_0023AD18;
    for (i = 0; i < 3; i++) {
        gScript.unk90[i][0] = 0;
        gScript.unk90[i][1] = 0;
    }
    gScript.unkC8 = 0;
    gOptions.unk28 = 1;
    gScript.unkCC = 0;
    gScript.unkD0 = 0;
    gScript.unkD4 = 0;
    for (i = 7; i >= 0; i--) {
        gScript.unkA8[i] = -1;
        gScript.unkD8[i] = i;
    }
}

/* NOT USED BY FILE 2: its own is in game/scripts/scripts_port_f2.c. */
/* Copies the lists the script header's entries 8-11 and 14-15 point at into the scene's tables.
   File 1 only. */
void Script_LoadSceneTables(u32 *script) {
    u16 *p;
    s32 j;
    s32 k;

    for (k = 8; k < 12; k++) {
        p = (u16 *)script[k];
        if (k >= 0xA) {
            s32 m = k - 0xA;
            D_0048AC10.emType[m] = p[0];
            D_0048AC10.unkDA4[m] = p[1];
            p += 2;
        }
        {
            s32 i = k - 8;
            for (j = 0; *p != 0xFF; j++) {
                D_0048AC10.lists[i][j] = *p;
                p++;
            }
        }
    }
    for (k = 14; k <= 15; k++) {
        u16 *q = (u16 *)script[k];
        s32 i = k - 0xE;

        for (j = 0; *q != 0xFFFF; j++) {
            D_0048AC10.lists2[i][j] = *q;
            q++;
        }
    }
    memset(D_0048A010, 0xFF, sizeof(D_0048A010));
}

/* Both games. */
void Script_RunThread(s8 t) {
    u32 insn;
    u32 op;
    s32 r;

    op = is_session_offline();
    if (op == 1) {
        func_006CCEE0(t);
        return;
    }
    gScript.cur = t;
    if (gOptions.unk28 == 0) {
        return;
    }
    gScript.ifDepth[(u8)t] = 0;
    for (;;) {
        insn = *gScript.pc[(u8)t];
        if (!((gScript.wait[(u8)t] != 0) ^ 1)) {
            gScript.wait[(u8)t]--;
            return;
        }
        op = insn & 0xFFFFFF;
        r = D_006E3870[op](gScript.pc[(u8)t] + 1);
        if (r == 2) {
            insn = *gScript.pc[(u8)t];
        } else if (op == 0xA) {
            return;
        } else if (op == 0xD) {
            return;
        }
        if (r == 0) {
            gScript.pc[(u8)t] += 1 << ((insn & 0xFF000000) >> 24);
        }
    }
}

/* Runs routine 0 of the room script on thread 0.
   Both games. */
void Script_RunRoomStart(void) {
    gScript.entry[0] = 0;
    gScript.pc[0] = ((u32 **)gOptions.script)[gScript.entry[0]];
    Script_RunThread(0);
}

/* Runs routine 1 of the room script on thread 0.
   Both games. */
void Script_RunRoomRoutine1(void) {
    gScript.entry[0] = 1;
    gScript.pc[0] = ((u32 **)gOptions.script)[gScript.entry[0]];
    Script_RunThread(0);
}

/* Counts down the script's eight delayed flags and sets each when its time is up (bit 15: a player
   flag, else an event flag).
   Both games. */
#ifdef VERSION_F2
void Script_UpdateDelayedFlags(void) { /* File 2 passes nothing */
#else
void Script_UpdateDelayedFlags(s32 arg) {
#endif
    s32 i;

    for (i = 0; i < 8; i++) {
        if (gScript.unkA8[i] > 0) {
            gScript.unkA8[i]--;
            if (gScript.unkA8[i] == 0) {
                if (gScript.unkB8[i] & 0x8000) {
                    PlayerFlag_Put(gScript.unkB8[i] & 0x7FFF, 1, 0);
                } else {
                    EvFlag_PutAsOurs(gScript.unkB8[i] & 0x7FFF, 1);
                }
            }
        }
    }
}

#ifdef VERSION_F2
/* File 2's play time limits, by time setting. */
extern s32 D_007251A0[];
/* File 2's own name for this. */
#define force_player_terminal_state kill_player_actor
#endif

/* Each frame: the delayed flags, thread 0, clear_active_byte_in_sixteen_interaction_records, thread 1, then the zones of kind 11.
   After 2.5 hours (540000 frames) the game is over. File 2 takes the limit from a table, by the time setting, and
   passes nothing to the delayed flags.
   Both games. */
#ifdef VERSION_F2
void Script_Update(void) {
#else
void Script_Update(s32 arg) {
#endif
#ifdef VERSION_F2
    /* File 2 takes its limit from a table, by the time setting D_002F88D0[5] */
    if (gGame.playFrames >= D_007251A0[D_002F88D0[5]]) {
#else
    if (gGame.playFrames >= 540000) {
#endif
#ifndef VERSION_F2
        arg = 1;
#endif
        if (gGame.unkA7 == 0) {
            force_player_terminal_state(1);
            return;
        }
    }
#ifdef VERSION_F2
    Script_UpdateDelayedFlags();
#else
    Script_UpdateDelayedFlags(arg);
#endif
    Script_RunThread(0);
    clear_active_byte_in_sixteen_interaction_records();
    Script_RunThread(1);
    clear_auxiliary_work_bits();
}

/* Skips n instructions.
   Both games. */
u32 *Script_SkipInstructions(u32 *pc, u32 n) {
    u32 i;

    for (i = 0; i < n; i++) {
        pc += SCRIPT_LEN(*pc);
    }
    return pc;
}

/* Whether insn opens an if-block (its opcode is in D_006E3640's list, ended by -1).
   Both games. */
s32 Script_IsIfInstruction(u32 insn) {
    s32 i;
    s32 v;

    for (i = 0; (v = D_006E3640[i]) != -1; i++) {
        if ((insn & 0xFFFFFF) == v) {
            return 1;
        }
    }
    return 0;
}

/* A false if: skips to the matching else (0xE4, run what follows) or endif (0xE5).
   Both games. */
void Script_SkipFalseIf(void) {
    s32 depth;
    u32 insn;
    u32 op;

    depth = gScript.ifDepth[(u8)gScript.cur];
    for (;;) {
        insn = *gScript.pc[(u8)gScript.cur];
        gScript.pc[(u8)gScript.cur] += SCRIPT_LEN(insn);
        insn = *gScript.pc[(u8)gScript.cur];
        gScript.ifDepth[(u8)gScript.cur] += Script_IsIfInstruction(insn);
        op = insn & 0xFFFFFF;
        if (op == 0xE4) {
            if (depth == gScript.ifDepth[(u8)gScript.cur]) {
                gScript.pc[(u8)gScript.cur] += SCRIPT_LEN(*gScript.pc[(u8)gScript.cur]);
                return;
            }
        }
        if (op == 0xE5) {
            if (depth == gScript.ifDepth[(u8)gScript.cur]) {
                gScript.ifDepth[(u8)gScript.cur]--;
                gScript.pc[(u8)gScript.cur] += SCRIPT_LEN(*gScript.pc[(u8)gScript.cur]);
                return;
            }
            gScript.ifDepth[(u8)gScript.cur]--;
        }
        if (op == 0xA) {
            gScript.ifDepth[(u8)gScript.cur] = 0;
            return;
        }
        if (op == 0xD) {
            gScript.ifDepth[(u8)gScript.cur] = 0;
            return;
        }
    }
}

/* At an else: skips to the matching endif.
   Both games. */
void Script_SkipElse(void) {
    s32 depth;
    u32 insn;
    u32 op;

    depth = gScript.ifDepth[(u8)gScript.cur];
    for (;;) {
        insn = *gScript.pc[(u8)gScript.cur];
        gScript.pc[(u8)gScript.cur] += SCRIPT_LEN(insn);
        insn = *gScript.pc[(u8)gScript.cur];
        gScript.ifDepth[(u8)gScript.cur] += Script_IsIfInstruction(insn);
        op = insn & 0xFFFFFF;
        if (op == 0xE5) {
            if (depth == gScript.ifDepth[(u8)gScript.cur]) {
                gScript.ifDepth[(u8)gScript.cur]--;
                gScript.pc[(u8)gScript.cur] += SCRIPT_LEN(*gScript.pc[(u8)gScript.cur]);
                return;
            }
            gScript.ifDepth[(u8)gScript.cur]--;
        }
        if (op == 0xA) {
            gScript.ifDepth[(u8)gScript.cur] = 0;
            return;
        }
        if (op == 0xD) {
            gScript.ifDepth[(u8)gScript.cur] = 0;
            return;
        }
    }
}

/* Starts threads 1-3 on the built-in idle script and thread 5 on the empty one.
   Both games. */
void Script_StartIdleThreads(void) {
    gScript.wait[1] = 0;
    gScript.wait[2] = 0;
    gScript.pc[1] = D_006E34F0;
    gScript.pc[5] = (u32 *)D_0023AD18;
    gOptions.unk29 = 1;
    gScript.pc[2] = D_006E34F0;
    gScript.pc[3] = D_006E34F0;
    gScript.wait[3] = 0;
    gScript.wait[5] = 0;
}

/* Takes the room script (size bytes) into the script buffer at 0x8000, turns its 16 routine
   offsets into pointers and, online, starts threads 1 and 5 on routines 8 and 12.
   Both games. */
void Script_Load(void *src, u32 size) {
    u32 **tbl;
    s32 i;

    gOptions.unk29 = 1;
    memcpy(gOptions.script + 0x8000, src, size);
    tbl = (u32 **)(gOptions.script + 0x8000);
    for (i = 0; i < 16; i++) {
        if (tbl[i] != NULL) {
            *(u32 *)&tbl[i] += (u32)tbl;
        }
    }
    if (is_session_offline() != 1) {
        gScript.wait[1] = 0;
        gScript.entry[1] = 8;
        gScript.pc[1] = tbl[8];
        gScript.entry[5] = 0xC;
        gScript.base[1] = tbl;
        gScript.wait[5] = 0;
        gScript.pc[5] = tbl[0xC];
        gScript.base[5] = tbl;
    }
}
