/* FILE 2 ONLY | engine > not sorted yet > helpers_own1_f2.c */
/* File 2's copies of File 1 functions of this overlay, whose bytes differ, and the functions only File 2 has. A
   function whose role is unknown keeps its address name. */
#include "common.h"
#include "boot_info.h"
#include "world_state.h"
#include "model.h"
#include "object.h"
#include "syssave.h"
#include "game.h"
#include "recordlog.h"

typedef struct {
    s16 a, b, c, d;
} Angles4;

/* A name and its value; by stage, a list of them (f2_D_00359CD0, -1 ends). */
typedef struct {
    char *name;
    u8 value;
} NameValue;

typedef struct {
    s32 stage;
    NameValue *list;
} StageNames;

extern StageNames f2_D_00359CD0[];
extern u16 gOptionsScenario[];
char D_0035F820[] = "demo\\s062600a.adx";
char D_0035F840[] = "%ss062500%s.adx";
extern char D_0035F850[];
extern u8 gSuspendedGame[];
void *memset(void *p, s32 c, u32 n);
char *strcpy(char *d, const char *s);
s32 strcmp(const char *a, const char *b);
s32 sprintf(char *s, const char *fmt, ...);
void prepare_stream_channel_afs_start(s32 a, s32 b, char *name, s32 c);
void start_timed_text(s32 n);
void Geom_PitchAndHeadingTo(s16 *ang, const f32 *from, const f32 *to);

extern s32 D_0024B044;
void clear_frame_callbacks(void);
s32 register_unique_render_callback_up(s32 *);
s32 start_message_queue();
extern s32 draw_message_screen[];
extern s32 func_00344CB0[];
void Camera_SetDefaults(void);
void clear_shadow_queue(void);
s32 func_003478F0();
void play_movie_sound(s32 n);
s32 play_ending_movie(s32);
s32 func_1D30E0();

void func_00344AE0(void);
void func_00344BC0(void);
void func_00344C40(void);
void func_0034DC50(s32 arg0);

extern u8 D_00389696[];
extern u8 D_00308076[];

/* The value of name in the stage's list, -1 when it isn't there.
   File 2 only. */
s32 get_stage_list_value(char *name) {
    char buf[0x100];
    StageNames *s;
    NameValue *e;

    for (s = f2_D_00359CD0, e = NULL; s->stage >= 0; s++) {
        if (s->stage == gOptionsScenario[0]) {
            e = s->list;
            break;
        }
    }
    if (e == NULL) {
        return -1;
    }
    for (; e->name != NULL; e++) {
        strcpy(buf, e->name);
        if (strcmp(buf, name) == 0) {
            return e->value;
        }
    }
    return -1;
}

/* Runs func_1D30E0, an empty function in File 2's main code (File 2's copy of func_003419D0).
   File 2 only. */
void func_00344AE0(void) {
    func_1D30E0();
}

/* File 2's copy of AdxDelete__Fv (the start of in-game drawing): clears the effect work and shadow queue, registers
   File 2's frame callback and resets the interface and camera.
   File 2 only. */
void func_00344BC0(void) {
    clear_frame_callbacks();
    clear_shadow_queue();
    func_003478F0();
    register_unique_render_callback_up(func_00344CB0);
    start_message_queue();
    Camera_SetDefaults();
}

/* File 2's start of the message screen's drawing: clears the effect work and shadow queue, registers
   draw_message_screen and resets the interface.
   File 2 only. */
void func_00344C40(void) {
    clear_frame_callbacks();
    clear_shadow_queue();
    func_003478F0();
    register_unique_render_callback_up(draw_message_screen);
    start_message_queue();
}

/* The angles from a to b (while both are active).
   File 2 only. */
void get_angles_between_actors(DrawObjFull *a, DrawObjFull *b, s16 *ang) {
    Angles4 out;

    if (a != NULL && b != NULL && a->active != 0 && b->active != 0) {
        Geom_PitchAndHeadingTo((s16 *)&out, a->pos, b->pos);
        *(Angles4 *)ang = out;
    }
}

extern u8 D_003137B2[];
extern s32 D_0024B000;
extern f32 D_003134D0[3];
void compute_shadow_normals(void *obj);

/* An object queued with the position it was queued at. */
typedef struct {
    void *obj;
    f32 pos[3];
} QueuedObj;

extern QueuedObj D_00541470[0x10];

/* Remakes obj's drop shadow normals and queues it at D_003134D0's position; 0 when off or the queue is full.
   File 2 only. */
s32 queue_drop_shadow(void *obj) {
    if (D_003137B2[0] != 0) {
        return 0;
    }
    if (gGame.state == 4) {
        if (gGame.step == 0 || gGame.step == 1) {
            return 0;
        }
    }
    compute_shadow_normals(obj);
    if ((u32)D_0024B000 < 0x10) {
        D_00541470[D_0024B000].obj = obj;
        D_00541470[D_0024B000].pos[0] = D_003134D0[0];
        D_00541470[D_0024B000].pos[1] = D_003134D0[1];
        D_00541470[D_0024B000].pos[2] = D_003134D0[2];
        D_0024B000++;
        return 1;
    }
    return 0;
}

/* Plays movie n's sound (n 8 while D_0024B044 is set): D_0035F820's name for 8, else one from its letter.
   File 2 only. */
void play_movie_sound(s32 n) {
    char letter[8];
    char name[0x100];
    char *path;

    if (D_0024B044 != 0) {
        n = 8;
    }
    if (n == 8) {
        strcpy(name, D_0035F820);
        path = name;
    } else {
        letter[0] = n + 'a';
        letter[1] = 0;
        sprintf(name, D_0035F840, D_0035F850, letter);
        path = name;
    }
    prepare_stream_channel_afs_start(0, 0, path, 0);
    start_timed_text(n);
}

/* Plays ending movie arg0 (0: the default) after starting its sound, and remembers whether it was 9.
   File 2 only. */
void func_0034DC50(s32 arg0) {
    if (arg0 == 9) {
        D_0024B044 = 1;
    } else {
        D_0024B044 = 0;
    }
    if (arg0 != 0) {
        play_movie_sound(arg0 - 1);
    }
    play_ending_movie(arg0);
}

/* Whether n is one of 0x15, 0x16, 0x17, 0x1B, 0x1D and 0x1E.
   File 2 only. */
s32 func_0034E530(s32 n) {
    return n == 0x15 ? 1 : n == 0x16 ? 1 : n == 0x17 ? 1 : n == 0x1B ? 1 : n == 0x1D ? 1 : n == 0x1E;
}

/* Whether o is the character id names: model (id & 0xFFF) - 1, or without one the kind (id >> 12). */
extern SavedRecord D_00866EC0[];
extern DrawObjFull gPlayers[];
extern s32 D_0024B544;
s32 does_object_match_char_id(DrawObjFull *o, u16 id);

/* File 2's record log copy: as File 1's copy_record_log, but a character's id 0xC entry is kept only
   once, and of the id 0xD or else the id 0x26 entries (level 2) only the last, put at the end.
   File 2 only. */
void func_00351000(void) {
    RecordNode *n;
    RecordNode *last26;
    RecordNode *lastD;
    SavedRecord *s = D_00866EC0;
    s32 i;
    u8 found26;
    u8 foundD;
    u8 again;
    u8 seen[4];

    memset(s, 0, 0x800);
    D_0024B544 = 0;
    found26 = 0;
    foundD = 0;
    seen[0] = seen[1] = seen[2] = seen[3] = 0;
    if (gRecordFreeCount != 0x80) {
        n = gRecordFirst;
        while (n != NULL) {
            if (n->id == 0x26 && n->used == 2) {
                last26 = n;
                n = n->next;
                found26 = 1;
                continue;
            }
            if (n->id == 0xC) {
                again = 0;
                for (i = 0; i < 4; i++) {
                    if (gPlayers[i].active != 0 && does_object_match_char_id(&gPlayers[i], n->unk12)) {
                        if (seen[i] != 0) {
                            again = 1;
                        } else {
                            seen[i] = 1;
                        }
                        break;
                    }
                }
                if (again) {
                    n = n->next;
                    continue;
                }
            }
            if (n->id == 0xD && n->used == 2) {
                lastD = n;
                n = n->next;
                foundD = 1;
                continue;
            }
            SaveRecordNode(s, n);
            s++;
            n = n->next;
            D_0024B544++;
        }
        if (foundD) {
            SaveRecordNode(s, lastD);
            D_0024B544++;
        } else if (found26) {
            SaveRecordNode(s, last26);
            D_0024B544++;
        }
    }
}

/* Whether o is the character id names: model (id & 0xFFF) - 1, or without one, the kind (id >> 12).
   File 2 only. */
s32 does_object_match_char_id(DrawObjFull *o, u16 id) {
    u8 kind = (id & 0xF000) >> 12;
    s32 n = id & 0xFFF;
    u16 held;

    if (n == 0) {
        if (o->npcModel == 0 && o->character == kind) {
            return 1;
        }
    } else if ((held = o->npcModel) != 0 && held == n) {
        return 1;
    }
    return 0;
}

/* Clears gSuspendedGame's 0x7800 bytes.
   File 2 only. */
void func_00351EF0(void) {
    memset(gSuspendedGame, 0, 0x7800);
}

/* 1 unless D_00389696 is set, stage 5 is chosen and player 1's hits there sum to exactly 1.
   File 2 only. */
s32 func_0034FD70(void) {
    s32 i;
    s32 sum;

    if (D_00389696[0] == 0) {
        return 1;
    }
    if (D_00308076[0] != 5) {
        return 1;
    }
    for (sum = 0, i = 0; i < 4; i++) {
        sum += gSystemSave.player[1].stage[D_00308076[0]].hits[i];
    }
    return sum != 1;
}

/* The item records, as far as File 2's scores read them. */
typedef struct {
    s32 unk0;
    u32 total;
    u32 unk8[4];
    u32 slotTally[8];
    u16 unk38[6];
    u8 unk44;
    u8 unk45;
    u8 unk46;
    u8 unk47;
    s32 found[2];
    u32 points;
    u8 itemKinds;
    u8 unk55;
    u8 unk56;
    u8 unk57;
    u16 unk58;
} ScoreRecords;

extern ScoreRecords gScoreRecords;
extern u32 D_0023BE14;
extern DrawObjFull gPlayers[];
s32 get_session_mode_byte(void);
s32 can_show_player(DrawObjFull *p);
void func_7D6B80(u8 state, u16 code, s8 kind);
s32 func_003501F0(u8 k);
s32 func_0034FDF0(u8 k);
void func_7D4EF0(s32 t);
void func_7D4F10(s32 t);
f32 func_63BD60(void);
void func_00351000(void);
struct EntryRecord;
void unlock_collection_entry(struct EntryRecord *r);

#pragma push
#pragma optimization_level 4
void func_0034F0B0(u8 block) {
    DrawObjFull *p;
    s32 i;
    GameState *g = &gGame;
    SystemSave *save = &gSystemSave;
    ScoreRecords *rec = &gScoreRecords;
    u16 stage;
    s32 k;
    s32 any;
    s32 all;
    s32 bit;
    s32 j;
    StageRecords *r;

    gScoreRecords.unk55 = 0;
    gScoreRecords.unk56 = 0;
    gScoreRecords.unk58 = 0;
    stage = D_00308076[0];
    if (block == 0 && get_session_mode_byte() == 1) {
        for (i = 0; i < D_0023BE14; i++) {
            p = &gPlayers[i];
            func_7D6B80(can_show_player(p) & 0xFF, p->unkBB4, (s8)p->unkB98);
        }
    }
    if (block == 0) {
        rec->total = func_003501F0(stage);
        if (get_session_mode_byte() == 1) {
            func_7D4EF0(rec->total);
        }
    } else {
        rec->total = func_0034FDF0(stage);
    }
    save->player[block].time += g->unkC8;
    save->player[block].time = AT_MOST(save->player[block].time, 0x405F76F8);
    save->player[block].unk4 += rec->unk0;
    save->player[block].unk4 = AT_MOST(save->player[block].unk4, 0x3B9AC99C);
    for (i = 0; i < 8; i++) {
        save->player[block].unk908[i] += rec->slotTally[i];
        save->player[block].unk908[i] = AT_MOST(save->player[block].unk908[i], 0x405F76F8);
    }
    for (i = 0; i < 4; i++) {
        save->player[block].unk92C[i] += rec->unk8[i];
        save->player[block].unk92C[i] = AT_MOST(save->player[block].unk92C[i], 99999999);
    }
    save->player[block].unk928 += (s32)func_63BD60();
    save->player[block].unk928 = AT_MOST(save->player[block].unk928, 999999999);
    save->player[block].unk93C[0] += rec->unk38[0];
    save->player[block].unk93C[0] = FROM_0_TO(save->player[block].unk93C[0], 9999);
    save->player[block].unk93C[1] += rec->unk38[1];
    save->player[block].unk93C[1] = FROM_0_TO(save->player[block].unk93C[1], 9999);
    save->player[block].unk93C[2] += rec->unk38[2];
    save->player[block].unk93C[2] = FROM_0_TO(save->player[block].unk93C[2], 9999);
    save->player[block].unk93C[3] += rec->unk38[3];
    save->player[block].unk93C[3] = FROM_0_TO(save->player[block].unk93C[3], 9999);
    save->player[block].unk93C[4] += rec->unk38[4];
    save->player[block].unk93C[4] = FROM_0_TO(save->player[block].unk93C[4], 9999);
    save->player[block].unk93C[5] += rec->unk38[5];
    save->player[block].unk93C[5] = FROM_0_TO(save->player[block].unk93C[5], 9999);
    if (gPlayers[gGame.playerNo].unkBB4 != 0) {
        save->player[block].unk950[8]++;
        save->player[block].unk950[8] = FROM_0_TO(save->player[block].unk950[8], 9999);
    } else {
        save->player[block].unk950[gPlayers[gGame.playerNo].unkB98]++;
        save->player[block].unk950[gPlayers[gGame.playerNo].unkB98] =
            FROM_0_TO(save->player[block].unk950[gPlayers[gGame.playerNo].unkB98], 9999);
    }
    for (i = 0; i < D_0048AC10.fileCount; i++) {
        u16 id = D_0048AC10.files[i];

        save->facts[id / 32] |= 1 << (id % 32);
    }
    save->itemBits[stage][0] |= rec->found[0];
    save->itemBits[stage][1] |= rec->found[1];
    save->itemCount[stage] = gScoreRecords.itemKinds;
    save->unk4 += rec->total;
    save->unk4 = AT_MOST(save->unk4, 999999999);
    save->unk0 += rec->total;
    save->unk0 = AT_MOST(save->unk0, 999999999);
    r = &save->player[block].stage[stage];
    r->shots[gGame.difficulty % 4]++;
    r->shots[gGame.difficulty % 4] = FROM_0_TO(r->shots[gGame.difficulty % 4], 9999);
    if (block == 0 && get_session_mode_byte() == 1) {
        func_7D4F10(0);
    }
    if (rec->unk46 != 0) {
        r->hits[gGame.difficulty % 4]++;
        r->hits[gGame.difficulty % 4] = FROM_0_TO(r->hits[gGame.difficulty % 4], 9999);
        j = stage;
        bit = 1 << (j & 0x1F);
        save->player[1].cleared[j >> 5] |= bit;
        save->player[0].cleared[j >> 5] |= bit;
        if (j >= 6 && j < 12) {
            bit = 0x20 << (j - 6);
            save->fresh[4][0] |= bit;
            save->got[4][0] |= bit;
        }
        if (!(save->player[1].cleared[0] & 0x20) || !(save->player[0].cleared[0] & 0x20)) {
            all = 1;
            for (j = 1; j < 5; j++) {
                any = 0;
                for (k = 0; k < 4; k++) {
                    any |= save->player[1].stage[j].hits[k] | save->player[0].stage[j].hits[k];
                }
                if (any == 0) {
                    all = 0;
                    j = 5;
                }
            }
            if (all != 0) {
                save->player[1].cleared[0] |= 0x20;
                save->player[0].cleared[0] |= 0x20;
                rec->unk58 |= 0x10;
            }
        }
        if (rec->unk44 == 0) {
            r->unk80[gGame.difficulty % 4]++;
        }
        r->unk80[gGame.difficulty % 4] = FROM_0_TO(r->unk80[gGame.difficulty % 4], 9999);
        if (rec->unk45 == 0) {
            r->unk88[gGame.difficulty % 4]++;
        }
        r->unk88[gGame.difficulty % 4] = FROM_0_TO(r->unk88[gGame.difficulty % 4], 9999);
        if (r->bestTime[gGame.difficulty % 4] != 0) {
            if (g->playFrames < r->bestTime[gGame.difficulty % 4]) {
                r->bestTime[gGame.difficulty % 4] = g->playFrames;
                r->bestTime[gGame.difficulty % 4] = AT_MOST(r->bestTime[gGame.difficulty % 4], 0x405F76F8);
                rec->unk56 = 1;
            }
        } else {
            r->bestTime[gGame.difficulty % 4] = g->playFrames;
            r->bestTime[gGame.difficulty % 4] = AT_MOST(r->bestTime[gGame.difficulty % 4], 0x405F76F8);
            rec->unk56 = 1;
        }
        if (block == 0 && get_session_mode_byte() == 1) {
            func_7D4F10(g->playFrames);
        }
        if (gPlayers[gGame.playerNo].unkBB4 != 0) {
            r->unk70[gGame.difficulty % 4]++;
            r->unk70[gGame.difficulty % 4] = FROM_0_TO(r->unk70[gGame.difficulty % 4], 9999);
        } else {
            r->clearsAs[gPlayers[gGame.playerNo].unkB98][gGame.difficulty % 4]++;
            r->clearsAs[gPlayers[gGame.playerNo].unkB98][gGame.difficulty % 4] =
                FROM_0_TO(r->clearsAs[gPlayers[gGame.playerNo].unkB98][gGame.difficulty % 4], 9999);
        }
    } else {
        rec->unk44 = rec->unk45 = 1;
    }
    if (r->bestScore[gGame.difficulty % 4] < rec->total) {
        r->bestScore[gGame.difficulty % 4] = rec->total;
        rec->unk55 = 1;
    }
    if (block == 0 && get_session_mode_byte() == 1) {
        func_00351000();
    }
    func_003512D0(save);
    if (block == 0 && get_session_mode_byte() == 1 && rec->unk46 != 0) {
        unlock_collection_entry((struct EntryRecord *)save);
    }
}
#pragma pop
extern u32 D_003896A0[];            /* (inside gScoreRecords) the points scored */
extern u8 D_00490109[];             /* facts collected */
extern f32 f2_D_0035B6D0[];         /* per gGame.unkBA % 4 */
extern f32 f2_D_0035B6B0[];         /* per flags: unk44 and unk45 still clear */
extern f32 D_002492C0;
extern u8 D_0049010C[];             /* per player */
extern u8 D_00308095[];             /* a last factor in tenths (0: none) */
f32 flFraction(f32 x);
extern u32 D_00389698[];            /* events done */
f32 func_00350DC0(u8 mode, u8 k);

extern f32 f2_D_0035B6C0[];         /* per gGame.unkBA % 4 */
extern f32 f2_D_0035B6E0[];         /* per players down */
extern f32 f2_D_0035B6A0[];         /* per flags: unk44 and unk45 still clear */
extern u8 D_00308075[];
extern DrawObjFull D_0047CE30[];
extern DrawObjFull D_0047DF30[];
extern f32 D_00249154;
extern f32 D_002492C0;
u32 Char_IsOutOfGame(DrawObjFull *p, s32 a);
s32 func_001B0420(void);

/* File 2's version of func_0034CAD0's score: facts worth 10 each, 100 instead of 500 for k 3 after an
   event, players down counted for its own stages, doubled by gGame.unkC6 bit 3, nothing for k 0,
   and 10 a point of D_0049010C for k 6 to 8.
   File 2 only. */
s32 func_0034FDF0(u8 k) {
    ScoreRecords *rec = &gScoreRecords;
    f32 bonus;
    f32 share;
    f32 group;
    f32 time;
    f32 scale;
    f32 points;
    f32 facts;
    f32 rate;
    f32 extra;
    u8 down;
    u8 flags;
    s32 id;
    f32 total;
    f32 last;
    s32 score;

    points = D_003896A0[0];
    facts = 10.0f * D_00490109[0];
    scale = f2_D_0035B6C0[gGame.difficulty % 4];
    extra = 0.0f;
    flags = 0;
    if (D_00389696[0] != 0) {
        extra = 500.0f;
        id = k;
        if (id == 3 && (D_00389698[0] & 0x80000)) {
            extra = 100.0f;
        }
        if ((id == 9) | (id == 10) | (id == 11) | (id == 7) | (id == 6) | (id == 8)) {
            down = 5;
        } else {
            switch (D_00308075[0]) {
            case 0:
                down = 5;
                break;
            case 1:
                down = 3;
                if (Char_IsOutOfGame(D_0047CE30, 0) != 0) {
                    down++;
                }
                break;
            case 2:
                down = 0;
                if (Char_IsOutOfGame(D_0047CE30, 0) != 0) {
                    down++;
                }
                if (Char_IsOutOfGame(D_0047DF30, 0) != 0) {
                    down++;
                }
                break;
            default:
                down = 6;
                break;
            }
        }
        if (rec->unk44 == 0) {
            flags |= 1;
        }
        if (rec->unk45 == 0) {
            flags |= 2;
        }
    } else {
        down = 6;
    }
    group = f2_D_0035B6E0[down];
    share = f2_D_0035B6A0[flags];
    time = func_00350DC0(1, k);
    rate = (gGame.unkC6 & 1) ? D_00249154 : 1.0f;
    if (gGame.unkC6 & 8) {
        rate *= 2.0f;
    }
    if (k == 0) {
        rate *= 0.0f;
    }
    if ((u32)(k - 6) <= 1 || k == 8) {
        bonus = 10.0f * (f32)(u32)D_0049010C[gGame.playerNo];
    } else {
        bonus = 0.0f;
    }
    last = func_001B0420() != 0 ? D_002492C0 : 1.0f;
    total = last * (rate * (share * (time * (scale * (group * (bonus + (extra + (points + facts))))))));
    score = total;
    if (!(flFraction(total) < 0.5f)) {
        score++;
    }
    return score;
}

/* File 2's version of calc_scenario_score's score: facts worth 10 each, 100 instead of 500 for k 3 after
   an event, 10 a point of D_0049010C for k 6 to 8, doubled by gGame.unkC6 bit 3, and
   D_00308095 tenths.
   File 2 only. */
s32 func_003501F0(u8 k) {
    ScoreRecords *rec = &gScoreRecords;
    f32 facts;
    f32 extra;
    f32 scale;
    f32 points;
    u8 flags;
    f32 time;
    f32 share;
    f32 rate;
    f32 bonus;
    f32 tenths;
    f32 total;
    s32 score;

    points = D_003896A0[0];
    facts = 10.0f * D_00490109[0];
    scale = f2_D_0035B6D0[gGame.difficulty % 4];
    extra = 0.0f;
    flags = 0;
    if (D_00389696[0] != 0) {
        extra = 500.0f;
        if (k == 3 && (D_00389698[0] & 0x80000)) {
            extra = 100.0f;
        }
        if (rec->unk44 == 0) {
            flags |= 1;
        }
        if (rec->unk45 == 0) {
            flags |= 2;
        }
    }
    time = func_00350DC0(0, k);
    rate = (gGame.unkC6 & 1) ? D_002492C0 : 1.0f;
    share = f2_D_0035B6B0[flags];
    if (gGame.unkC6 & 8) {
        rate *= 2.0f;
    }
    if ((u32)(k - 6) <= 1 || k == 8) {
        bonus = 10.0f * (f32)(u32)D_0049010C[gGame.playerNo];
    } else {
        bonus = 0.0f;
    }
    tenths = D_00308095[0] != 0 ? (f32)(u32)D_00308095[0] / 10.0f : 1.0f;
    total = tenths * (rate * (share * (time * (scale * (bonus + (extra + (points + facts)))))));
    score = total;
    if (!(flFraction(total) < 0.5f)) {
        score++;
    }
    return score;
}

/* Player's hits per 100 shots over the sixteen stages (0 without shots).
   File 2 only. */
s8 get_hits_per_100_shots(u8 player) {
    s32 shots;
    s8 rate;
    s32 hits;
    s32 i;
    s32 j;

    rate = 0;
    hits = 0;
    shots = 0;
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 4; j++) {
            shots += gSystemSave.player[player].stage[i].shots[j];
            hits += gSystemSave.player[player].stage[i].hits[j];
        }
    }
    if (shots != 0) {
        rate = hits * 100 / shots;
    }
    return rate;
}

/* The player's shots over the sixteen stages, with a halfword counter.
   File 2 only. */
static inline u32 ShotsShort(u8 player) {
    u32 shots = 0;
    s16 i;
    s16 j;

    for (i = 0; i < 16; i++) {
        for (j = 0; j < 4; j++) {
            shots += gSystemSave.player[player].stage[i].shots[j];
        }
    }
    return shots;
}

/* The player's eight unk900 tallies as percentages into out[1..7]; out[0] gets what is left of 100.
   All stay 0 without shots.
   File 2 only. */
void get_shot_tally_percents(u8 player, u8 *out) {
    u32 total;
    s16 rest;
    s16 i;
    SystemSave *save = &gSystemSave;

    memset(out, 0, 8);
    if (ShotsShort(player) != 0) {
        total = 0;
        for (i = 0; i < 8; i++) {
            total += save->player[player].unk908[i];
        }
        rest = 100;
        if (total != 0) {
            for (i = 1; i < 8; i++) {
                out[i] = save->player[player].unk908[i] * 100 / total;
                rest -= out[i];
            }
            rest = PERCENT(rest);
        }
        out[0] = rest;
    }
}

/* The player's nine unk948 counts as percentages of their sum; what the rounding leaves of 100 goes
   to one of them.
   File 2 only. */
void get_count_percents(u8 player, u8 *out) {
    s32 total = 0;
    s32 i;
    SystemSave *save = &gSystemSave;
    u8 rest;
    u8 k;

    for (i = 0; i < 9; i++) {
        total += save->player[player].unk950[i];
    }
    memset(out, 0, 9);
    if (total != 0) {
        rest = 100;
        for (i = 0; i < 9; i++) {
            u8 *p = &out[i];

            *p = save->player[player].unk950[i] * 100 / total;
            *p = PERCENT(*p);
            rest -= *p;
        }
        /* @bug: meant to find the largest share, it keeps the last one larger than its neighbour
           before it. */
        for (k = 0, i = 0; i < 8; i++) {
            if (out[i] < out[i + 1]) {
                k = i + 1;
            }
        }
        out[k] += rest;
    }
}

/* The player's four unk924 tallies as percentages of their sum, the fourth getting what is left of 100.
   File 2 only. */
void func_00350A70(u8 player, u8 *out) {
    u32 total = 0;
    s32 i;
    SystemSave *save = &gSystemSave;
    u8 rest;

    for (i = 0; i < 4; i++) {
        total += save->player[player].unk92C[i];
    }
    memset(out, 0, 4);
    if (total != 0) {
        rest = 100;
        for (i = 0; i < 3; i++) {
            u8 *p = &out[i];

            *p = save->player[player].unk92C[i] * 100 / total;
            *p = PERCENT(*p);
            rest -= *p;
        }
        out[3] = rest;
    }
}

/* The player's shots over the sixteen stages.
   File 2 only. */
static inline u32 Shots(u8 player) {
    u32 shots = 0;
    s32 i;
    s32 j;
    SystemSave *save = &gSystemSave;

    for (i = 0; i < 16; i++) {
        for (j = 0; j < 4; j++) {
            shots += save->player[player].stage[i].shots[j];
        }
    }
    return shots;
}

/* The player's unk920 count per shot, at most 100.
   File 2 only. */
u8 get_count_per_shot(u8 player) {
    u32 shots = Shots(player);
    u8 r = 0;

    if (shots != 0) {
        r = gSystemSave.player[player].unk928 / shots;
        r = PERCENT(r);
    }
    return r;
}

extern u8 D_003896A7[];             /* the time band reached */
extern u8 D_00389696[];
extern u32 D_00389698[];            /* events done */
extern u8 gFilesFromHddOption[];
extern s32 *f2_D_0035BD00[];        /* per gGame.unkBA % 4: rows of six band times (mode 1) */
extern s32 *D_0035C2D0[];           /* (the other modes) */
extern s32 *D_0035C8A0[];           /* (the other modes, while gFilesFromHddOption) */
f32 f2_D_0035B700[8] = { 1.0f, 1.5f, 1.70000005f, 1.79999995f, 2.0f, 2.20000005f, 2.5f, 0.0f };         /* per band, mode 1 */
f32 f2_D_0035B720[8] = { 1.0f, 2.5f, 2.79999995f, 3.0f, 3.5f, 4.5f, 6.0f, 0.0f };

/* The factor of the time played (frames) for mode and k, File 2's way: k picks a row of band times
   (rows 12-14, 0x18 bytes each, instead for k 2, 3 and 5 after some events); the band is the first whose time the frames
   reach.
   File 2 only. */
f32 func_00350DC0(u8 mode, u8 k) {
    s32 *p;

    D_003896A7[0] = 0;
    if (D_00389696[0] != 0) {
        D_003896A7[0]++;
        if (mode == 1) {
            p = f2_D_0035BD00[gGame.difficulty % 4];
        } else if (gFilesFromHddOption[0] != 0) {
            p = D_0035C8A0[gGame.difficulty % 4];
        } else {
            p = D_0035C2D0[gGame.difficulty % 4];
        }
        switch (k) {
        case 2:
            if (D_00389698[0] & 0x800) {
                p += 0x48;
            } else {
                p += k * 6;
            }
            break;
        case 3:
            if (D_00389698[0] & 0x80000) {
                p += 0x4E;
            } else {
                p += k * 6;
            }
            break;
        case 5:
            if ((D_00389698[0] & 0x400000) || (D_00389698[0] & 0x800000)) {
                p += 0x54;
            } else {
                p += k * 6;
            }
            break;
        default:
            p += k * 6;
            break;
        }
        while (gGame.playFrames < *p) {
            p++;
            D_003896A7[0]++;
        }
    }
    return mode == 1 ? f2_D_0035B700[D_003896A7[0]] : f2_D_0035B720[D_003896A7[0]];
}


/* The unlock files (D_0035A080, id 999 ends them). */
typedef struct {
    u16 id;
    u8 unk2[0xA];
} UnlockFile;               /* 0xC */
UnlockFile D_0035A080[94] = {
    { 0x0000, { 0x03, 0x03, 0x00, 0x03, 0x04, 0x00, 0xCD, 0xCC, 0x8C, 0x3F } },
    { 0x0001, { 0x04, 0x04, 0x00, 0x01, 0x02, 0x00, 0x3D, 0x0A, 0x97, 0x3F } },
    { 0x0002, { 0x00, 0x02, 0x00, 0x03, 0x03, 0x00, 0x00, 0x00, 0x80, 0x3F } },
    { 0x0003, { 0x00, 0x03, 0x00, 0x04, 0x03, 0x00, 0x66, 0x66, 0xA6, 0x3F } },
    { 0x0004, { 0x00, 0x05, 0x00, 0x04, 0x02, 0x00, 0x66, 0x66, 0xA6, 0x3F } },
    { 0x0005, { 0x00, 0x03, 0x00, 0x03, 0x03, 0x00, 0x66, 0x66, 0x86, 0x3F } },
    { 0x0007, { 0x00, 0x04, 0x00, 0x04, 0x03, 0x00, 0xCD, 0xCC, 0x8C, 0x3F } },
    { 0x0009, { 0x01, 0x05, 0x00, 0x03, 0x01, 0x00, 0xF6, 0x28, 0x9C, 0x3F } },
    { 0x000A, { 0x03, 0x02, 0x00, 0x03, 0x03, 0x00, 0xEC, 0x51, 0x78, 0x3F } },
    { 0x000B, { 0x00, 0x03, 0x00, 0x04, 0x03, 0x00, 0x85, 0xEB, 0x51, 0x3F } },
    { 0x000C, { 0x03, 0x03, 0x01, 0x04, 0x03, 0x00, 0x66, 0x66, 0x66, 0x3F } },
    { 0x0010, { 0x02, 0x03, 0x00, 0x01, 0x02, 0x00, 0x3D, 0x0A, 0x97, 0x3F } },
    { 0x0011, { 0x01, 0x03, 0x00, 0x04, 0x04, 0x00, 0x00, 0x00, 0x80, 0x3F } },
    { 0x0012, { 0x03, 0x02, 0x00, 0x03, 0x03, 0x00, 0x00, 0x00, 0x80, 0x3F } },
    { 0x0013, { 0x02, 0x03, 0x01, 0x03, 0x03, 0x00, 0xE1, 0x7A, 0x54, 0x3F } },
    { 0x0015, { 0x02, 0x04, 0x00, 0x02, 0x02, 0x00, 0x1F, 0x85, 0x6B, 0x3F } },
    { 0x0016, { 0x01, 0x04, 0x01, 0x04, 0x02, 0x00, 0xC3, 0xF5, 0x68, 0x3F } },
    { 0x0018, { 0x03, 0x03, 0x00, 0x03, 0x04, 0x00, 0x00, 0x00, 0x80, 0x3F } },
    { 0x0019, { 0x04, 0x03, 0x00, 0x03, 0x03, 0x00, 0x33, 0x33, 0x73, 0x3F } },
    { 0x001A, { 0x01, 0x03, 0x00, 0x03, 0x03, 0x00, 0xAE, 0x47, 0x61, 0x3F } },
    { 0x001B, { 0x01, 0x04, 0x00, 0x02, 0x04, 0x00, 0xCD, 0xCC, 0x8C, 0x3F } },
    { 0x001C, { 0x00, 0x02, 0x00, 0x04, 0x03, 0x00, 0x00, 0x00, 0x80, 0x3F } },
    { 0x001D, { 0x01, 0x05, 0x01, 0x04, 0x02, 0x00, 0x48, 0xE1, 0x7A, 0x3F } },
    { 0x001F, { 0x04, 0x03, 0x00, 0x02, 0x03, 0x00, 0x29, 0x5C, 0x8F, 0x3F } },
    { 0x0020, { 0x02, 0x04, 0x00, 0x03, 0x04, 0x00, 0x3D, 0x0A, 0x97, 0x3F } },
    { 0x0022, { 0x02, 0x02, 0x00, 0x04, 0x04, 0x00, 0xEC, 0x51, 0x78, 0x3F } },
    { 0x0024, { 0x04, 0x03, 0x00, 0x03, 0x03, 0x00, 0x00, 0x00, 0x80, 0x3F } },
    { 0x0026, { 0x03, 0x03, 0x00, 0x02, 0x02, 0x00, 0x1F, 0x85, 0x6B, 0x3F } },
    { 0x0027, { 0x03, 0x06, 0x00, 0x02, 0x03, 0x00, 0x9A, 0x99, 0x59, 0x3F } },
    { 0x0028, { 0x03, 0x04, 0x00, 0x02, 0x01, 0x00, 0x8F, 0xC2, 0x75, 0x3F } },
    { 0x0029, { 0x03, 0x03, 0x00, 0x03, 0x03, 0x00, 0x00, 0x00, 0x80, 0x3F } },
    { 0x002A, { 0x03, 0x01, 0x00, 0x02, 0x03, 0x00, 0x52, 0xB8, 0x5E, 0x3F } },
    { 0x002B, { 0x03, 0x03, 0x00, 0x01, 0x02, 0x00, 0xA4, 0x70, 0x7D, 0x3F } },
    { 0x002C, { 0x03, 0x04, 0x00, 0x03, 0x03, 0x00, 0x00, 0x00, 0x80, 0x3F } },
    { 0x002E, { 0x02, 0x02, 0x00, 0x03, 0x02, 0x00, 0x7B, 0x14, 0x6E, 0x3F } },
    { 0x002F, { 0x03, 0x03, 0x00, 0x03, 0x03, 0x00, 0x52, 0xB8, 0x5E, 0x3F } },
    { 0x0030, { 0x01, 0x05, 0x00, 0x04, 0x03, 0x00, 0xD7, 0xA3, 0xB0, 0x3F } },
    { 0x0031, { 0x00, 0x02, 0x00, 0x02, 0x03, 0x00, 0x85, 0xEB, 0x91, 0x3F } },
    { 0x0032, { 0x04, 0x03, 0x00, 0x03, 0x03, 0x00, 0xC3, 0xF5, 0x88, 0x3F } },
    { 0x0034, { 0x05, 0x03, 0x00, 0x02, 0x03, 0x00, 0x00, 0x00, 0x80, 0x3F } },
    { 0x0035, { 0x06, 0x03, 0x01, 0x06, 0x03, 0x00, 0x85, 0xEB, 0x51, 0x3F } },
    { 0x0036, { 0x05, 0x02, 0x00, 0x02, 0x03, 0x00, 0x48, 0xE1, 0x7A, 0x3F } },
    { 0x0037, { 0x07, 0x02, 0x00, 0x03, 0x03, 0x00, 0x8F, 0xC2, 0x75, 0x3F } },
    { 0x0038, { 0x05, 0x04, 0x00, 0x02, 0x03, 0x00, 0xD7, 0xA3, 0x90, 0x3F } },
    { 0x003A, { 0x07, 0x03, 0x00, 0x01, 0x02, 0x00, 0xEC, 0x51, 0x78, 0x3F } },
    { 0x003B, { 0x05, 0x03, 0x00, 0x03, 0x03, 0x00, 0x0A, 0xD7, 0x63, 0x3F } },
    { 0x003E, { 0x00, 0x04, 0x00, 0x01, 0x02, 0x00, 0x29, 0x5C, 0x8F, 0x3F } },
    { 0x003F, { 0x00, 0x05, 0x00, 0x03, 0x01, 0x00, 0xE1, 0x7A, 0x94, 0x3F } },
    { 0x0040, { 0x01, 0x02, 0x00, 0x05, 0x03, 0x00, 0x8F, 0xC2, 0x75, 0x3F } },
    { 0x0041, { 0x01, 0x03, 0x00, 0x04, 0x04, 0x00, 0xEC, 0x51, 0x78, 0x3F } },
    { 0x0049, { 0x03, 0x04, 0x00, 0x03, 0x03, 0x00, 0x1F, 0x85, 0x6B, 0x3F } },
    { 0x0050, { 0x03, 0x03, 0x00, 0x04, 0x03, 0x00, 0x00, 0x00, 0x80, 0x3F } },
    { 0x0051, { 0x02, 0x03, 0x01, 0x04, 0x03, 0x00, 0xEC, 0x51, 0x78, 0x3F } },
    { 0x0052, { 0x03, 0x03, 0x01, 0x02, 0x02, 0x00, 0x00, 0x00, 0x80, 0x3F } },
    { 0x0053, { 0x03, 0x03, 0x00, 0x03, 0x03, 0x00, 0x00, 0x00, 0x80, 0x3F } },
    { 0x0056, { 0x07, 0x05, 0x00, 0x04, 0x03, 0x00, 0xE1, 0x7A, 0x54, 0x3F } },
    { 0x005A, { 0x06, 0x04, 0x00, 0x06, 0x02, 0x00, 0xD7, 0xA3, 0x70, 0x3F } },
    { 0x0064, { 0x00, 0x03, 0x00, 0x03, 0x03, 0x00, 0x5C, 0x8F, 0x82, 0x3F } },
    { 0x0065, { 0x03, 0x02, 0x00, 0x02, 0x04, 0x00, 0x00, 0x00, 0x80, 0x3F } },
    { 0x0066, { 0x01, 0x05, 0x00, 0x03, 0x02, 0x00, 0x48, 0xE1, 0x9A, 0x3F } },
    { 0x0067, { 0x03, 0x03, 0x00, 0x02, 0x03, 0x00, 0x66, 0x66, 0x86, 0x3F } },
    { 0x0068, { 0x01, 0x04, 0x00, 0x03, 0x02, 0x00, 0xEC, 0x51, 0x98, 0x3F } },
    { 0x0069, { 0x04, 0x02, 0x00, 0x02, 0x03, 0x00, 0x33, 0x33, 0x93, 0x3F } },
    { 0x006A, { 0x03, 0x02, 0x00, 0x03, 0x01, 0x00, 0x3D, 0x0A, 0x57, 0x3F } },
    { 0x0070, { 0x00, 0x05, 0x00, 0x02, 0x03, 0x00, 0x3D, 0x0A, 0x97, 0x3F } },
    { 0x0071, { 0x00, 0x04, 0x00, 0x03, 0x02, 0x00, 0x48, 0xE1, 0x9A, 0x3F } },
    { 0x0073, { 0x02, 0x03, 0x01, 0x04, 0x03, 0x00, 0x1F, 0x85, 0x8B, 0x3F } },
    { 0x0077, { 0x03, 0x04, 0x00, 0x01, 0x02, 0x00, 0x7B, 0x14, 0x8E, 0x3F } },
    { 0x0078, { 0x03, 0x03, 0x00, 0x02, 0x04, 0x00, 0x8F, 0xC2, 0x75, 0x3F } },
    { 0x0079, { 0x03, 0x05, 0x00, 0x04, 0x01, 0x00, 0x29, 0x5C, 0x8F, 0x3F } },
    { 0x007A, { 0x04, 0x04, 0x00, 0x03, 0x03, 0x00, 0xEC, 0x51, 0x78, 0x3F } },
    { 0x007B, { 0x01, 0x03, 0x00, 0x02, 0x03, 0x00, 0x52, 0xB8, 0x5E, 0x3F } },
    { 0x007C, { 0x02, 0x03, 0x00, 0x03, 0x03, 0x00, 0x00, 0x00, 0x80, 0x3F } },
    { 0x007D, { 0x04, 0x04, 0x00, 0x03, 0x03, 0x00, 0x1F, 0x85, 0x8B, 0x3F } },
    { 0x007E, { 0x02, 0x02, 0x00, 0x02, 0x04, 0x00, 0x00, 0x00, 0x80, 0x3F } },
    { 0x007F, { 0x07, 0x04, 0x00, 0x04, 0x02, 0x00, 0xD7, 0xA3, 0x90, 0x3F } },
    { 0x0080, { 0x05, 0x02, 0x00, 0x02, 0x03, 0x00, 0x00, 0x00, 0x80, 0x3F } },
    { 0x0081, { 0x06, 0x03, 0x00, 0x06, 0x03, 0x00, 0x00, 0x00, 0x80, 0x3F } },
    { 0x0082, { 0x03, 0x02, 0x00, 0x02, 0x02, 0x00, 0xAE, 0x47, 0x61, 0x3F } },
    { 0x0084, { 0x03, 0x03, 0x00, 0x04, 0x03, 0x00, 0x00, 0x00, 0x80, 0x3F } },
    { 0x0086, { 0x03, 0x04, 0x00, 0x01, 0x04, 0x00, 0xD7, 0xA3, 0x90, 0x3F } },
    { 0x0088, { 0x07, 0x02, 0x00, 0x02, 0x03, 0x00, 0xEC, 0x51, 0x78, 0x3F } },
    { 0x008A, { 0x05, 0x04, 0x00, 0x06, 0x03, 0x00, 0x3D, 0x0A, 0x57, 0x3F } },
    { 0x008C, { 0x03, 0x04, 0x01, 0x04, 0x04, 0x00, 0xC3, 0xF5, 0x68, 0x3F } },
    { 0x0096, { 0x00, 0x02, 0x00, 0x03, 0x03, 0x00, 0xD7, 0xA3, 0x70, 0x3F } },
    { 0x006B, { 0x00, 0x00, 0x01, 0x06, 0x00, 0x00, 0x00, 0x00, 0xC0, 0x3F } },
    { 0x006C, { 0x03, 0x00, 0x00, 0x00, 0x04, 0x00, 0xCD, 0xCC, 0x4C, 0x3F } },
    { 0x006D, { 0x02, 0x06, 0x00, 0x06, 0x04, 0x00, 0x00, 0x00, 0x80, 0x3F } },
    { 0x006E, { 0x01, 0x06, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0xC0, 0x3F } },
    { 0x006F, { 0x04, 0x06, 0x01, 0x00, 0x00, 0x00, 0xC3, 0xF5, 0xA8, 0x3F } },
    { 0x0074, { 0x05, 0x00, 0x00, 0x06, 0x04, 0x00, 0xCD, 0xCC, 0xAC, 0x3F } },
    { 0x0075, { 0x06, 0x06, 0x01, 0x00, 0x02, 0x00, 0x00, 0x00, 0x80, 0x3F } },
    { 0x0076, { 0x07, 0x06, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x40, 0x3F } },
    { 0x03E7, { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
};

extern u16 *D_0035DAE0[];
extern BootInfo gBootInfo;
extern u32 **D_0035DA40[];
extern u16 D_0038AE28[];

/* A stage's records from its hits on (0x90 bytes, so the last row runs into the next stage's), as the unlock
   conditions read them: the four hits counts, then rows of four counts from clearsAs on. */
typedef union {
    u16 v[0x48];
    struct {
        u16 unk0[0x14];
        u16 entry[13][4];   /* 0x28: clearsAs[8][4], then unk70 and on */
    } e;
} StageCounts;

/* A player's results block from its first stage's hits on, as the unlock conditions read it. */
typedef struct {
    StageCounts stage[16];
    u8 unk900[0x964 - 0x900];
} PlayerCounts;

/* The system save as the unlock conditions read it (SystemSave's File 2 layout). */
typedef struct {
    u8 unk0[8];
    u8 flags[0x20];         /* 0x0008: bytes of flag bits (unk8 and unk10's bytes) */
    u32 facts[10];          /* 0x0028: a bit per description */
    u32 itemBits[20][2];    /* 0x0050: per scenario, a bit per item found */
    PlayerCounts player0;   /* 0x00F0: player[0]'s stage records from the hits on */
    StageCounts player1[16];    /* 0x0A54: player[1]'s */
    u8 unk1354[0x13A8 - 0x1354];
    u32 fresh[8][5];        /* 0x13A8: per list, a bit per entry unlocked and not yet shown (8 is not proven) */
} UnlockSave;

#define REC(at, member) (save->player1[at].member | save->player0.stage[at].member)

/* Goes through every unlock list's entries (D_0035DA40: a mode word, then a condition per word: kind, a, b in its
   bytes; kind 0xFF ends) and sets the save's fresh bit of each whose conditions hold (mode 0: all of them, else any),
   noting the entry's kind in D_0038AE28 when the bit is new.
   File 2 only.
   match: the registers follow from which values are locals and in what order (read from the compiler's own
   colouring rules, docs/MATCHING_HABITS.md): the lists' address is a local declared first; m, the scenario counter of
   kind 8, is declared between mode and list and first used there; one byte local n does every count and every
   or of counts; j and k are first used in kind 2, so their later uses are new lives.
   match: the player's character is read through `(u32)` (form proven, spelling unknown): only a conversion
   between the address and the read makes the compiler lift the whole address, + 0xBB0 included, out of the
   conditions loop, as the original does; the plain member read keeps the offset in the load.
   File 2 only. */
void func_003512D0(SystemSave *sys) {
    UnlockSave *save = (UnlockSave *)sys;
    u32 ***lists;
    u32 **entries;
    u32 *p;
    s32 mode;
    s32 m;              /* the scenario in kinds 8 and 13 */
    u8 list;
    u8 i;
    u8 all;
    u8 ok;
    u8 kind;
    u8 b;
    s32 j;              /* a scenario, an entry or a group of twenty: the outer or the entries' counter */
    s32 k;              /* a difficulty, or a place in a group of twenty */
    u8 n;               /* a count (kinds 2 and 14), or the or of the counts looked at (the others) */
    u8 a;
    s32 bit;
    u16 *q;
    u32 w;

    lists = D_0035DA40;
    for (list = 0; (entries = lists[list]) != NULL; list++) {
        for (i = 0; (p = entries[i]) != NULL; i++) {
            mode = *p++;
            if (mode == 0) {
                all = 1;
            } else {
                all = 0;
            }
            w = *p;
            kind = w;
            a = w >> 8;
            b = w >> 16;
            while (kind != 0xFF) {
                ok = 0;
                switch (kind) {
                case 0:
                    ok = 1;
                    break;
                case 1:
                    if (save->flags[a] & (1 << b)) {
                        ok = 1;
                    }
                    break;
                case 2:
                    n = 0;
                    for (j = 1; j <= 5; j++) {
                        for (k = 0; k < 4; k++) {
                            if ((save->player0.stage[j].v[k] | save->player1[j].v[k]) != 0) {
                                n++;
                                break;
                            }
                        }
                    }
                    if (n >= a) {
                        ok = 1;
                    }
                    break;
                case 3:
                    if (save->itemBits[a][b >> 5] & (1 << (b & 0x1F))) {
                        ok = 1;
                    }
                    break;
                case 4:
                    n = 0;
                    for (k = 0; k < 4; k++) {
                        n |= REC(a, v[k]);
                    }
                    if (n) {
                        ok = 1;
                    }
                    break;
                case 5:
                    q = D_0035DAE0[a];
                    ok = 1;
                    for (; (bit = *q) != 0xFFFF; q++) {
                        if (!(save->facts[bit >> 5] & (1 << (bit & 0x1F)))) {
                            ok = 0;
                            break;
                        }
                    }
                    break;
                case 6:
                    if (gBootInfo.file == a && (gScoreRecords.found[b >> 5] & (1 << (b & 0x1F)))) {
                        ok = 1;
                    }
                    break;
                case 7:
                    ok = 1;
                    for (k = 0; k < 4; k++) {
                        n = 0;
                        for (j = 0; j < 9; j++) {
                            n |= REC(a, e.entry[j][k]);
                        }
                        if (n == 0) {
                            ok = 0;
                            break;
                        }
                    }
                    break;
                case 8:
                    ok = 1;
                    for (j = 0; j < 8; j++) {
                        for (m = 1; m <= 5; m++) {
                            n = 0;
                            for (k = 0; k < 4; k++) {
                                n |= REC(m, e.entry[j][k]);
                            }
                            if (n == 0) {
                                ok = 0;
                                break;
                            }
                        }
                    }
                    break;
                case 9:
                    n = 0;
                    for (k = 0; k < 4; k++) {
                        n |= REC(b, e.entry[a][k]);
                    }
                    if (n) {
                        ok = 1;
                    }
                    break;
                case 10:
                    n = 0;
                    for (j = 0; j < 9; j++) {
                        n |= REC(a, e.entry[j][b]);
                    }
                    if (n) {
                        ok = 1;
                    }
                    break;
                case 11:
                    ok = 1;
                    for (j = 0; j <= 12; j++) {
                        for (k = 1; k <= 20; k++) {
                            bit = k + j * 20 - 1;
                            if (!(save->facts[bit >> 5] & (1 << (bit & 0x1F)))) {
                                ok = 0;
                                break;
                            }
                        }
                    }
                    break;
                case 12:
                    ok = 1;
                    for (k = 1; k <= 20; k++) {
                        bit = k + a * 20 - 1;
                        if (!(save->facts[bit >> 5] & (1 << (bit & 0x1F)))) {
                            ok = 0;
                            break;
                        }
                    }
                    break;
                case 13:
                    ok = 1;
                    for (m = 1; m <= 5; m++) {
                        n = 0;
                        for (j = 0; j < 9; j++) {
                            n |= REC(m, e.entry[j][a]);
                        }
                        if (n == 0) {
                            ok = 0;
                            break;
                        }
                    }
                    break;
                case 14:
                    n = 0;
                    for (j = 1; j <= 5; j++) {
                        for (k = 0; k < 4; k++) {
                            if ((save->player0.stage[j].e.entry[a][k] | save->player1[j].e.entry[a][k]) != 0) {
                                n++;
                                break;
                            }
                        }
                    }
                    if (n >= b) {
                        ok = 1;
                    }
                    break;
                case 15:
                    ok = 1;
                    for (k = 0; k < 3; k++) {
                        n = 0;
                        for (j = 0; j < 9; j++) {
                            n |= REC(a, e.entry[j][k]);
                        }
                        if (n == 0) {
                            ok = 0;
                            break;
                        }
                    }
                    break;
                case 16:
                    if (a == *(u8 *)(u32)&gPlayers[gGame.playerNo].unkB98 && gScoreRecords.unk46 != 0) {
                        ok = 1;
                    }
                    break;
                case 17:
                    if (gBootInfo.file == a && gScoreRecords.unk46 != 0) {
                        ok = 1;
                    }
                    break;
                case 18:
                    if (a == *(u8 *)(u32)&gPlayers[gGame.playerNo].unkB98 && gBootInfo.file == b &&
                        gScoreRecords.unk46 != 0) {
                        ok = 1;
                    }
                    break;
                }
                if (mode == 0) {
                    all &= ok;
                } else {
                    all |= ok;
                }
                p++;
                w = *p;
                kind = w;
                a = w >> 8;
                b = w >> 16;
            }
            if (all) {
                if (!(save->fresh[list][i >> 5] & (1 << (i & 0x1F)))) {
                    save->fresh[list][i >> 5] |= 1 << (i & 0x1F);
                    D_0038AE28[0] |= 1 << a;
                }
            }
        }
    }
}

/* The record these entries are kept in, as far as they set it. */
typedef struct EntryRecord {
    u8 unk0[0x8];
    u8 unk8[0x23 - 0x8];
    u8 unk23;               /* 0x023 */
    u8 unk24;
    u8 unk25;               /* 0x025 */
    u8 unk26[0xA28 - 0x26];
    u32 unkA28;             /* 0xA28 */
    u8 unkA2C[0x138C - 0xA2C];
    u32 unk138C;            /* 0x138C */
    u8 unk1390[0x13A8 - 0x1390];
    u32 fresh[5][5];        /* 0x13A8: by kind, a bit per entry got and not yet shown */
    u32 got[5][5];          /* 0x140C: by kind, a bit per entry got */
} EntryRecord;

extern u8 D_002493F8[];             /* per kind, its number of entries */
extern u8 D_0035DB00[][2];          /* kind 1's entries below 0x16: the byte of the record from 0x8 on ... */
extern u8 D_0035DB01[][2];          /* ... and its bit (the same table, addressed by its own symbol) */
extern u8 D_0035DB30[][5];          /* and from 0x16 on: up to five unlock files each (0xFF none) */
extern u16 D_0038AE28[];
void func_7D4ED0(s8 *kind, s8 *num);

/* Unlocks the collection entry func_7D4ED0 names (kind and number): sets its got bit and, if new, its fresh bit,
   then the flags that kind 1 (items, with unlock files) and kind 4 give. Does nothing when no entry is named.
   File 2 only. */
void unlock_collection_entry(struct EntryRecord *r) {
    u8 arg;
    s8 kind;
    s8 num;
    s32 m;
    s32 c;
    u32 *p;
    u32 *w2;
    EntryRecord *e;
    u32 w;
    u8 op;
    u32 bit;
    s32 idx;
    s32 off;
    u32 *q;
    u32 i;
    s32 n;
    u8 k;
    u8 file;
    UnlockFile *u;

    func_7D4ED0(&kind, &num);
    if (kind == -1 || num == -1) {
        return;
    }
    c = kind;
    m = num;
    if (c >= 5) {
        return;
    }
    if (m >= D_002493F8[c]) {
        return;
    }
    p = D_0035DA40[c][m];
    p++;
    w = *p;
    op = w & 0xFF;
    arg = (u8)(w >> 8);
    while (op != 0xFF) {
        p++;
        w = *p;
        op = w & 0xFF;
        arg = (u8)(w >> 8);
    }
    /* match: the three partial sums are separate integers (index first), as the original adds them */
    off = c * 0x14;
    idx = (m >> 5) * 4;
    q = (u32 *)(off + (s32)r);
    e = (EntryRecord *)(idx + (s32)q);
    w2 = e->got[0];
    bit = 1 << (m & 0x1F);
    if (!(*w2 & bit)) {
        e->fresh[0][0] |= bit;
        *w2 |= bit;
        D_0038AE28[0] |= (u16)(1 << arg);
    }
    switch (c) {
    case 1:
        if (m < 0x16) {
            r->unk8[D_0035DB00[m][0]] |= (u8)(1 << D_0035DB01[m][0]);
        } else {
            n = m - 0x16;
            for (i = 0; i < 5; i++) {
                file = D_0035DB30[n][i];
                if (file != 0xFF) {
                    for (u = D_0035A080, k = 0; u->id != 999; k++, u++) {
                        if (u->id == (u16)file) {
                            break;
                        }
                    }
                    if (u->id != 999) {
                        gSystemSave.unk10[k >> 5] |= 1 << (k % 32);
                    }
                }
            }
        }
        break;
    case 4:
        switch (m) {
        case 0:
            r->unk25 |= 2;
            break;
        case 1:
            r->unk25 |= 3;
            break;
        case 2:
            r->unk23 |= 4;
            break;
        case 3:
            r->unk23 |= 1;
            break;
        case 4:
            r->unk23 |= 8;
            break;
        case 5:
            r->unk138C |= 0x40;
            r->unkA28 |= 0x40;
            break;
        case 6:
            r->unk138C |= 0x80;
            r->unkA28 |= 0x80;
            break;
        case 7:
            r->unk138C |= 0x100;
            r->unkA28 |= 0x100;
            break;
        case 8:
            r->unk138C |= 0x200;
            r->unkA28 |= 0x200;
            break;
        case 9:
            r->unk138C |= 0x400;
            r->unkA28 |= 0x400;
            break;
        case 10:
            r->unk138C |= 0x800;
            r->unkA28 |= 0x800;
            break;
        }
        break;
    }
}
