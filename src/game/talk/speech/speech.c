// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > talk > speech > speech.c */
/* GAME.BIN: the characters' ad-libs (the R2 "talk" commands): who wants to talk this frame, which
   talk entry is picked, and the speech that follows. */

#include "common.h"
#include "ver.h"
#include "game.h"
#include "object.h"
#include "ctrl.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"

/* The character's talk entries (Talk_GetEntry: id, then kind); gTalkWork seen from here. */
typedef struct {
    s16 id;             /* 0x0: (negative: none) */
    s8 kind;            /* 0x2 */
    s8 unk3;            /* 0x3: 0 once only, 1 once to each player */
    u8 unk4[4];         /* 0x4: (talk) four conditions of 8 bytes from here (TalkCond_Check) */
    s16 unk8;           /* 0x8 */
    s16 unkA;           /* 0xA */
    u16 replies[4];     /* 0xC: (as a reply set) the entries that answer it */
    u8 unk14[0x24 - 0x14];
    s8 ops[3];          /* 0x24: how each condition joins the ones before (0 and, 1 or, -1 not at all) */
    u8 unk27;
    s8 res[4];          /* 0x28: the conditions' results */
    s32 unk2C;          /* 0x2C: (unk3 1) the players it was said to */
} TalkEntry;

typedef struct {
    u8 unk0[0xA8];
    u16 unkA8;          /* 0xA8: (the speech playing on channel 0) its unk60 */
    u16 unkAA;          /* 0xAA: (channel 1) */
    u8 unkAC[0xB4 - 0xAC];
    DrawObjFull *unkB4; /* 0xB4: the last to talk to us */
    DrawObjFull *unkB8; /* 0xB8 */
    u8 unkBC[0xC4 - 0xBC];
    s32 unkC4[8];       /* 0xC4: per kind */
    s32 unkE4[0x20];    /* 0xE4 */
    u8 unk164[4];
    u32 said[0x10];     /* 0x168: a bit per talk entry: said this frame */
    s32 since[0x200];   /* 0x1A8: per talk entry, frames it has been said for */
} TalkWork;

/* The speeches being said (16 of 0x98 bytes, D_00718B40), and per channel which are heard
   (D_00718AC0: [0] the one playing). */
typedef struct {
    s16 active;         /* 0x00 */
    s16 unk2;           /* 0x02 */
    s16 unk4;           /* 0x04 */
    s16 unk6;           /* 0x06 */
    s16 timer;          /* 0x08 */
    s8 fade;            /* 0x0A: steps left of the fade in/out */
    s8 wait;            /* 0x0B: frames to the next letter */
    u8 alpha;           /* 0x0C */
    s8 unkD;            /* 0x0D: our own player's */
    s16 shown;          /* 0x0E: bytes of the line shown */
    s16 len;            /* 0x10: bytes of the line */
    u8 unk12[2];
    u8 *text;           /* 0x14 */
    u8 buf[0x40];       /* 0x18: what's drawn (name, then the line) */
    s16 unk58;          /* 0x58 */
    s16 x;              /* 0x5A */
    DrawObjFull *who;   /* 0x5C */
    u16 unk60;          /* 0x60: the talk entry */
    s16 chars;          /* 0x62: letters of the line */
    u8 unk64;
    s8 unk65;           /* 0x65: letters garbled */
    s8 at;              /* 0x66: the letter being shown */
    s8 unk67;           /* 0x67: shown whole, not garbled */
    s8 line;            /* 0x68 */
    s8 lines;           /* 0x69 */
    char name[8];       /* 0x6A */
    s8 garbled[0x20];   /* 0x72 */
    s8 unk92;           /* 0x92: the speaker's colour */
    u8 unk93[0x98 - 0x93];
} Speech;

typedef struct {
    s16 a;
    s16 b;
} Pair16;

extern DrawObjFull gPlayers[];
extern u32 D_0023BE14;          /* players */
extern Npc *gNpcList;
extern s16 D_006EF7B0[];
extern Ctrl gMenuPad;
extern u8 D_0023AFA8[8];
extern u8 D_0023AFB0[8];
extern DrawObjFull *D_00719578[];   /* the player talking */
extern DrawObjFull *D_00719574[];   /* the NPC talking */
extern TalkWork gTalkWork;
extern s32 *D_00719EB8[5];      /* per speech slot: its entries' offsets */
extern s32 *D_00719ECC[5];      /* the same, the other set */
extern u8 D_00719EF4[];         /* per character: its speech slot */
extern s16 D_0071956A[];        /* (1-based) a talk entry asked for */
extern s8 D_0048BF88[];
extern s16 D_0023BF7A;
extern s16 D_0023BF78;
extern Speech *D_00718AC0[2][0x10];
extern Speech D_00718B40[0x10];
extern char D_0070BF08[];
extern char D_0070BF10[];
extern f32 D_00239CF0;          /* 0.3 */
extern u8 *D_0023AFB8;          /* the letter shown for a garbled one (two bytes) */
extern Pair16 D_00717B20[0x3E8];

s32 Talk_CheckInput(DrawObjFull *p);
void Talk_RunKind3(void);
void Talk_UpdateChar(DrawObjFull *p);
void Talk_SayPicked(DrawObjFull *p);
void Speech_UpdateAll(void);
void Talk_CountSaid(void);
static TalkEntry *Talk_GetEntry(s32 who, s32 i, s32 alt);
s8 TalkCond_Check(u8 *cond, DrawObjFull *p);
void choose_speech_history_key(s32 a);

s16 func_00346C50(const f32 *from, const f32 *to);

f32 Char_GetDistance(DrawObjFull *p, f32 *pos);
s32 read_selected_active_spk_metadata(DrawObjFull *p);
void copy_selected_spk_history_key_into_pending_category_three_candidate(void);
s32 Talk_ChooseSpeech(DrawObjFull *p);
void increment_selected_spk_history_counter(void);
s32 Talk_StartSpeech(DrawObjFull *p);
void serialize_actor_state_message_candidate(DrawObjFull *o, u8 kind);
void Speech_Queue(Speech *s, s32 ch);
void Speech_Update(Speech *s, s32 ch);
s32 sprintf(char *dst, const char *fmt, ...);
s32 request_actor_voice_stream(DrawObjFull *who, s32 a, s32 b);
void deactivate_queued_messages_by_text(u8 *buf);
void create_priority1_text_message_alpha(s32 x, s32 y, s32 timer, s32 size, u8 *text, u8 alpha);

#ifndef VERSION_F2
s16 D_006EF7B0[16] = {
    4, 1, 2, 3, -1, -1, -1, -1, 5, 6, 0, 0, 0, 0, 0, 0,
};
#endif

/* NOT USED BY FILE 2: its own is in game/talk/speech/talk_start_and_choose_f2.c. */
/* Whether our player p asks for an ad-lib this frame (L2 or a right-stick direction), and
   which (the second set while R1 is held; online, not the 0x82 one).
   Both games; File 2 waits while a file page or the map is open, and always asks once a button is pressed.
   File 1 only. */
#ifdef VERSION_F2
s32 get_open_file_page(void);
s32 func_006BBCB0(void);

/* NOT USED BY FILE 2: its own is in game/talk/speech/talk_start_and_choose_f2.c.
   File 1 only. */
s32 Talk_CheckInput(DrawObjFull *p) {
    s32 r;
    u32 dir;

    if (get_open_file_page() != -1 || func_006BBCB0() >= 0) {
        return 0;
    }
    r = 0;
    if (gMenuPad.pressed & 0x2000) {
        dir = 4;
    } else if (gMenuPad.pressed & 0xF00000) {
        dir = (u32)(u16)(gMenuPad.langle + 0x2000) >> 14;
    } else {
        goto end;
    }
    p->talk = 1;
    if (gMenuPad.cur & 0x80) {
        p->talkCmd = D_0023AFB0[dir];
    } else {
        p->talkCmd = D_0023AFA8[dir];
        if (is_session_offline() == 1 && p->talkCmd == 0x82) {
            p->talkCmd = 0;
            *(s32 *)p->unkDD4 = 0;
        }
    }
    r = 1;
end:
    return r;
}
#else
s32 Talk_CheckInput(DrawObjFull *p) {
    s32 r;
    u32 dir;

    if (func_006AC490() != 0) {
        return 0;
    }
    r = 0;
    if (gMenuPad.pressed & 0x2000) {
        r = 1;
        dir = 4;
        p->talk = r;
    } else if (gMenuPad.pressed & 0xF00000) {
        r = 1;
        dir = (u32)(u16)(gMenuPad.langle + 0x2000) >> 14;
        p->talk = r;
    }
    if (p->talk != 0) {
        if (gMenuPad.cur & 0x80) {
            p->talkCmd = D_0023AFB0[dir];
        } else {
            p->talkCmd = D_0023AFA8[dir];
            if (is_session_offline() == 1 && p->talkCmd == 0x82) {
                p->talkCmd = 0;
                r = 0;
            }
        }
    }
    return r;
}
#endif

/* NOT USED BY FILE 2: its own is in game/talk/speech/talk_update_f2.c. */
/* Each frame: our player (online: each) asks to talk or not (a computer partner by its unk1098),
   then the kind-3 entries, every character's talking, and the speeches.
   File 1 only. */
void Talk_Update(void) {
    DrawObjFull *p;
    Npc *n;
    u32 i;
    s8 v;

    if (is_session_offline() == 0) {
        p = &gPlayers[gGame.playerNo];
        if (Talk_CheckInput(p) == 0 && (FIELD(&gGame, u32, 0xC0) & 0x100)) {
            gPlayers[gGame.playerNo].talk = 1;
            gPlayers[gGame.playerNo].talkCmd = 0;
        }
    } else {
        for (i = 0, p = gPlayers; i < D_0023BE14; i++, p++) {
            if (p->kind == 0) {
                if (Talk_CheckInput(p) == 0 && (FIELD(&gGame, u32, 0xC0) & 0x100)) {
                    p->talk = 1;
                    p->talkCmd = 0;
                }
            } else if (p->unk1098 != 0) {
                p->talk = 1;
                v = D_006EF7B0[p->unk1098 - 1];
                p->talkCmd = v;
                if (v < 0) {
                    p->talk = 0;
                    p->talkCmd = 0;
                }
                p->unk1098 = 0;
            }
        }
    }
    Talk_RunKind3();
    if (is_session_offline() == 1) {
        for (i = 0, p = gPlayers; i < D_0023BE14; i++, p++) {
            Talk_UpdateChar(p);
            Talk_SayPicked(p);
        }
    } else {
        Talk_UpdateChar(&gPlayers[gGame.playerNo]);
        for (i = 0, p = gPlayers; i < D_0023BE14; i++, p++) {
            Talk_SayPicked(p);
        }
    }
    for (n = gNpcList; n != NULL; n = n->next) {
        Talk_UpdateChar((DrawObjFull *)n);
        Talk_SayPicked((DrawObjFull *)n);
    }
    Speech_UpdateAll();
    Talk_CountSaid();
}

/* The one talking (which: 1 the player, 2 the NPC) as model, when its 0xDC7 >= 0 is a.
   Both games. */
void *Talk_FindTalker(s32 a, s32 model, s32 which) {
    DrawObjFull *o;

    if (which & 1) {
        o = D_00719578[0];
        if (o != NULL && (o->listenerPlayer >= 0) == a && o->listener == model) {
            return o;
        }
    }
    if (which & 2) {
        o = D_00719574[0];
        if (o != NULL && (o->listenerPlayer >= 0) == a && o->listener == model) {
            return o;
        }
    }
    return NULL;
}

/* Read through a call so the value is added last.
   File 1 only. */
static inline s32 S32Val(s32 v) {
    return v;
}

/* NOT USED BY FILE 2: its own is not finished yet. */
/* Talk entry i of character who (8: the room's own, slot 4), from the room's speech data.
   (Static: its caller keeps a value in a register it does not touch.)
   File 1 only. */
static TalkEntry *Talk_GetEntry(s32 who, s32 i, s32 alt) {
    s32 *tbl;
    TalkEntry *r;

    if (who == 8) {
        if (alt != 0) {
            tbl = D_00719ECC[4];
        } else {
            tbl = D_00719EB8[4];
        }
        if (tbl == NULL) {
            r = NULL;
        } else if ((who = tbl[i]) == 0) {
            r = NULL;
        } else {
            r = (TalkEntry *)((s32)gOptions.speech + 0x50000 + who);
        }
    } else {
        who = D_00719EF4[who];
        if (alt != 0) {
            tbl = D_00719ECC[who];
        } else {
            tbl = D_00719EB8[who];
        }
        if (tbl == NULL) {
            r = NULL;
        } else if ((i = tbl[i]) == 0) {
            r = NULL;
        } else {
            r = (TalkEntry *)((s32)gOptions.speech + 0x6000 + who * 0x12800 + S32Val(i));
        }
    }
    return r;
}

/* Whether talk entry e may be said by p: its conditions (anded or ored as e->ops say), not
   blocked by its entry for p's character, and (unk3 2) not said to this player before; the
   kind's slot gets e->id + 1 then, else 0.
   File 1 only. */
void Talk_CheckEntry(DrawObjFull *p, TalkEntry *e) {
    TalkEntry *c;
    s32 i;
    s32 ok;
    s32 op;

    for (i = 0; i < 4; i++) {
        e->res[i] = TalkCond_Check(e->unk4 + i * 8, p);
    }
    ok = e->res[0];
    for (i = 0; i < 3; i++) {
        op = e->ops[i];
        if (op == 0) {
            ok &= e->res[i + 1];
        } else if ((s8)op > 0) {
            ok |= e->res[i + 1];
        }
    }
    if (p->type == 0) {
        c = Talk_GetEntry(p->character, e->id, 1);
    } else {
        c = Talk_GetEntry(8, e->id, 1);
    }
    if (c != NULL) {
        if (c->unk8 != 0) {
            ok = 0;
        }
        if (read_selected_active_spk_metadata(p) <= c->unkA) {
            ok = 0;
        }
    }
    if (e->unk3 == 2 && p->listenerPlayer < 0 && p->listener >= 0 && (e->unk2C & (1 << p->listener))) {
        ok = 0;
    }
    if (ok == 0) {
        gTalkWork.unkC4[e->kind] = 0;
    } else {
        gTalkWork.unkC4[e->kind] = e->id + 1;
    }
}

/* Runs our character's kind-3 talk entries.
   File 1 only. */
void Talk_RunKind3(void) {
    TalkEntry *e;
    s32 i;

    gTalkWork.unkE4[0] = -1;
    for (i = 0; i < 5000; i++) {
        e = Talk_GetEntry(gPlayers[gGame.playerNo].character, i, 0);
        if (e != NULL && e->id >= 0 && e->kind == 3) {
            Talk_CheckEntry(&gPlayers[gGame.playerNo], e);
            if (gTalkWork.unkC4[e->kind] != 0) {
                choose_speech_history_key(gTalkWork.unkC4[e->kind]);
            }
        }
    }
}

/* NOT USED BY FILE 2: its own is in game/talk/speech/speech_port_f2.c. */
/* Who p talks to: the nearest shown character or NPC in front of it (within a quarter turn
   each way) in its game, unless the last one (unkDC5) is still within 300.
   File 1 only. */
void Talk_FindListener(DrawObjFull *p) {
    s16 n;
    DrawObjFull *o;
    s16 i;
    f32 best;
    u16 who;
    u16 pl;
    DrawObjFull *q;
    DrawObjFull *list[20];

    for (i = 0, n = 0; i < 8; i++) {
        o = &gPlayers[i];
        if (o->active != 0 && o->visible != 0) {
            list[n++] = o;
        }
    }
    for (o = (DrawObjFull *)gNpcList; o != NULL; o = o->next) {
        if (o->active != 0 && o->visible != 0) {
            list[n++] = o;
        }
    }
    best = 100.0f;
    who = 0xFFFF;
    pl = who;
    for (i = 0; i < n; i++) {
        q = list[i];
        if (q->active == 0) {
            continue;
        }
        if (q->type == 0 && q->kind == p->kind) {
            continue;
        }
        if (q->room != p->room) {
            continue;
        }
        if (flAbs((s16)(func_00346C50(p->pos, q->pos) - p->unk92)) < 24576.0f) {
            f32 d = Char_GetDistance(p, q->pos);

            if (!(best <= d)) {
                best = d;
                if (q->type == 0) {
                    who = q->character;
                    pl = 0xFFFF;
                } else {
                    who = q->npcModel;
                    pl = p->kind;
                }
            }
        }
    }
    if (p->keepListener != 0) {
        if (p->listenerPlayer < 0) {
            if (p->listener >= 0 && Char_GetDistance(p, gPlayers[p->listener].pos) < 300.0f) {
                return;
            }
        } else {
            for (o = (DrawObjFull *)gNpcList; o != NULL; o = o->next) {
                if (o->active != 0 && o->npcModel == p->listener && Char_GetDistance(p, o->pos) < 300.0f) {
                    return;
                }
            }
        }
    }
    p->keepListener = 0;
    if (who < 0) {
        p->listener = -1;
        p->listenerPlayer = -1;
    } else {
        p->listener = who;
        p->listenerPlayer = pl;
    }
    if (p->type != 0) {
        p->listener = -1;
        p->listenerPlayer = -1;
    }
}

#ifdef VERSION_F2
typedef struct {
    u8 who;
    u8 pad[CHR(0x10FF)];
} TalkWhoView;
extern TalkWhoView D_47BD33[];
TalkEntry *func_00692990(s32 who, s32 i, s32 alt);
TalkEntry *func_00692990(s32 who, s32 i, s32 alt);
#endif
/* For our own player: unkA of the talk entry asked for (D_0071956A), else 0x63.
   Both games. */
s32 read_selected_active_spk_metadata(DrawObjFull *p) {
    TalkEntry *e;
    u8 me;
    s32 n;

    if (p->type == 0) {
        me = gGame.playerNo;
        if (p->kind != me) {
            return 0x63;
        }
    } else {
        return 0x63;
    }
    n = D_0071956A[0];
    if (n == 0) {
        return 0x63;
    }
#ifdef VERSION_F2
    e = func_00692990(D_47BD33[me].who, (s16)n - 1, 1);
#else
    e = Talk_GetEntry(gPlayers[me].character, (s16)n - 1, 1);
#endif
    if (e == NULL) {
        return 0x63;
    }
    return e->unkA;
}

/* Replies (kind 6): the first p's character may give now; 1 if it is to talk.
   File 1 only. */
s32 Talk_PickReply(DrawObjFull *p) {
    TalkEntry *e;
    s32 i;
    s32 r;
    TalkEntry *f;

    r = 0;
    for (i = 0; i < 5000; i++) {
        if (p->type != 0) {
            continue;
        }
        e = Talk_GetEntry(p->character, i, 0);
        if (e == NULL || e->id < 0 || e->kind != 6) {
            continue;
        }
        if (p->type == 0) {
            f = Talk_GetEntry(p->character, e->id, 1);
        } else {
            f = Talk_GetEntry(8, e->id, 1);
        }
        if (f == NULL || read_selected_active_spk_metadata(p) > f->unkA) {
            Talk_CheckEntry(p, e);
            if (gTalkWork.unkC4[6] != 0) {
                p->talkEntry = gTalkWork.unkC4[6];
                gTalkWork.unkC4[6] = 0;
                p->talkPicked = 1;
                p->unkDBE = 0;
                p->talk = 1;
                break;
            }
        }
    }
    if (p->talkCmd != 0) {
        r = 1;
    }
    return r;
}

/* Says the first talk picked (gTalkWork.unkC4, by kind; kind 3 not for NPCs) that is due and
   whose listener can hear; once-only talks are used up. 1 if one was said.
   File 1 only. */
s32 Talk_ChooseSpeech(DrawObjFull *p) {
    TalkEntry *e;
    s32 k;
    s32 r;
    s32 *c;
    TalkEntry *f;
    s32 j;
    u32 m;
    DrawObjFull *o;
    s8 once;

    for (k = 0, r = 0; k < 5; k++) {
        c = &gTalkWork.unkC4[k];
        if (*c <= 0) {
            continue;
        }
        if (p->type == 0) {
            e = Talk_GetEntry(p->character, *c - 1, 0);
            f = Talk_GetEntry(p->character, *c - 1, 1);
        } else {
            if (k == 3) {
                continue;
            }
            e = Talk_GetEntry(8, *c - 1, 0);
            f = Talk_GetEntry(8, *c - 1, 1);
        }
        if (f != NULL && !(read_selected_active_spk_metadata(p) > f->unkA)) {
            continue;
        }
        if (e == NULL) {
            continue;
        }
        if (p->listenerPlayer < 0 && (gPlayers[p->listener].status & 0x20)) {
            continue;
        }
        if (e->kind != 4) {
            once = e->unk3;
            if (!once) {
                e->id = -1;
            } else if (once == 1 && k != 1) {
                if (p->listenerPlayer < 0 && p->listener >= 0) {
                    e->unk2C |= 1 << p->listener;
                }
                for (j = 0, m = 0; j < 8; j++) {
#ifdef VERSION_F1_PAL
    /* SLES_515.89 indexes the players each time, as File 2 does, where the Japanese disc keeps a pointer. */
                    if (gGame.playerNo != gPlayers[j].kind && gPlayers[j].active != 0) {
#else
                    o = &gPlayers[j];
                    if (gGame.playerNo != o->kind && o->active != 0) {
#endif
                        m |= 1 << j;
                    }
                }
                if (m != 0) {
                    m &= ~(1 << gGame.playerNo);
                    if ((e->unk2C ^ m) == 0) {
                        e->id = -1;
                    }
                } else {
                    e->id = -1;
                }
            }
        }
        if (k == 3) {
            increment_selected_spk_history_counter();
        }
        p->talkEntry = gTalkWork.unkC4[k];
        gTalkWork.unkC4[k] = 0;
        r = 1;
        p->talkPicked = r;
        p->unkDBE = 0;
        p->talk = r;
        break;
    }
    return r;
}

/* NOT USED BY FILE 2: its own is in game/talk/speech/speech_port_f2.c. */
/* p answers o when o's last talk was to p (or to everyone): with one of the kind-4 entries
   o's talk lists as its replies.
   File 1 only. */
s32 Talk_Answer(DrawObjFull *p, DrawObjFull *o) {
    s32 r;
    u8 match;
    TalkEntry *f;
    s32 i;
    TalkEntry *e;
    s32 id;

    if (o == NULL) {
        return 0;
    }
    if (o->active == 0) {
        return 0;
    }
    if (o->kind == p->kind) {
        return 0;
    }
    match = 0;
    if (o->listener < 0 && o->listenerPlayer < 0) {
        match = 1;
    } else if (p->type == 0) {
        if (o->listenerPlayer < 0) {
            if (o->listener == p->character) {
                match = 1;
            }
        } else {
            match = 0;
        }
    } else {
        if (o->listenerPlayer < 0) {
            match = 0;
        } else if (o->listener == p->npcModel) {
            match = 1;
        }
    }
    if (match) {
        r = o->talkEntry;
        if (r == 0) {
            return 0;
        }
        if (p->type == 0) {
            if (o->type == 0) {
                f = Talk_GetEntry(o->character, r - 1, 1);
            } else {
                f = Talk_GetEntry(8, r - 1, 1);
            }
        } else {
            if (o->type == 0) {
                f = Talk_GetEntry(o->character, r - 1, 1);
            } else {
                return 0;
            }
        }
        if (f == NULL) {
            return 0;
        }
        for (i = 0; i < 4; i++) {
            id = f->replies[i];
            if (id == 0) {
                continue;
            }
            if (p->type == 0) {
                e = Talk_GetEntry(p->character, id & 0xFFFF, 0);
            } else {
                e = Talk_GetEntry(8, id & 0xFFFF, 0);
            }
            if (e != NULL && e->id >= 0 && e->kind == 4 && gTalkWork.unkC4[e->kind] == 0) {
                Talk_CheckEntry(p, e);
            }
        }
        if (gTalkWork.unkC4[4] != 0) {
            gTalkWork.unkC4[7] = 0;
            gTalkWork.unkC4[6] = 0;
            gTalkWork.unkC4[5] = 0;
            gTalkWork.unkC4[3] = 0;
            gTalkWork.unkC4[2] = 0;
            gTalkWork.unkC4[1] = 0;
            gTalkWork.unkC4[0] = 0;
            if (is_session_offline() == 1) {
                o->talkEntry = 0;
            }
        }
        Talk_ChooseSpeech(p);
        if (p->talkPicked) {
            p->talkPicked = 2;
        }
        return p->talkPicked;
    }
    return 0;
}

#ifdef VERSION_F2
s32 func_00694270(DrawObjFull *p, DrawObjFull *o);
#endif
/* Whether p answers someone who talked to it: our player answers the last talker (others
   answer us); NPCs answer unkB8, then unkB4.
   Both games. */
s32 Talk_AnswerLast(DrawObjFull *p) {
    if (p->type == 0) {
        if (p->kind == gGame.playerNo) {
#ifdef VERSION_F2
            if (func_00694270(p, gTalkWork.unkB4) != 0) {
#else
            if (Talk_Answer(p, gTalkWork.unkB4) != 0) {
#endif
                return 1;
            }
#ifdef VERSION_F2
        } else if (func_00694270(p, &gPlayers[gGame.playerNo]) != 0) {
#else
        } else if (Talk_Answer(p, &gPlayers[gGame.playerNo]) != 0) {
#endif
            return 1;
        }
    } else {
#ifdef VERSION_F2
        if (func_00694270(p, gTalkWork.unkB8) != 0) {
#else
        if (Talk_Answer(p, gTalkWork.unkB8) != 0) {
#endif
            return 1;
        }
#ifdef VERSION_F2
        if (func_00694270(p, gTalkWork.unkB4) != 0) {
#else
        if (Talk_Answer(p, gTalkWork.unkB4) != 0) {
#endif
            return 1;
        }
    }
    return 0;
}

/* NOT USED BY FILE 2: its own is in game/talk/speech/talk_start_and_choose_f2.c. */
/* Each frame, character p's talking: its timers, and when it asks to talk (Talk_CheckInput),
   picks what to say: a reply, a call, or one of its entries.
   File 1 only. */
void Talk_UpdateChar(DrawObjFull *p) {
    s32 i;
    s32 k;
    u32 j;
    s32 n;
    TalkEntry *e;

    if (p->type == 0) {
        if (gGame.playerNo == p->kind) {
            if (gGame.unkA7 != 0) {
                return;
            }
            p->talkWait--;
            if (p->talkWait > 0) {
                p->talk = 0;
                p->talkCmd = 0;
                return;
            }
            p->talkWait = 0;
        }
        for (i = 0; i < 4; i++) {
            p->others[i] = -1;
        }
        for (j = 0, k = 0; j < D_0023BE14; j++) {
            if (p->character != gPlayers[j].character) {
                p->others[k] = gPlayers[j].character;
                k++;
            }
        }
    }
    if (p->active == 0) {
        return;
    }
    if (p->talkTime != 0) {
        p->talkTime--;
        if (p->talkTime == 0) {
            p->talkPicked = 0;
            p->unkDAA = 0;
            p->keepListener = 0;
        }
    }
    if (p->unkDBE != 0) {
        p->unkDBE--;
        if (p->unkDBE == 0) {
            p->unkDC1 = 0;
        }
    }
    if (p->hasTalked != 0) {
        p->sinceTalk++;
    }
    if (p->type == 0 && is_session_offline() == 0 && p->kind != gGame.playerNo) {
        return;
    }
    if (p->talk == 0) {
        return;
    }
    if (func_006AC490() != 0) {
        p->talk = 0;
        p->talkCmd = 0;
        return;
    }
    Talk_FindListener(p);
    gTalkWork.unkC4[7] = 0;
    gTalkWork.unkC4[6] = 0;
    gTalkWork.unkC4[5] = 0;
    gTalkWork.unkC4[4] = 0;
    gTalkWork.unkC4[3] = 0;
    gTalkWork.unkC4[2] = 0;
    gTalkWork.unkC4[1] = 0;
    gTalkWork.unkC4[0] = 0;
    p->talkPicked = 0;
    p->hasTalked = 1;
    p->talkGap = p->sinceTalk;
    p->sinceTalk = 0;
    if (Talk_PickReply(p) == 0) {
        if (p->kind == gGame.playerNo) {
            copy_selected_spk_history_key_into_pending_category_three_candidate();
        }
        if (Talk_AnswerLast(p) == 0) {
            n = p->type == 0 ? 5000 : 6000;
            for (i = 0; i < n; i++) {
                if (p->type == 0) {
                    e = Talk_GetEntry(p->character, i, 0);
                } else {
                    e = Talk_GetEntry(8, i, 0);
                }
                if (e != NULL && e->id >= 0 && e->kind < 3 && gTalkWork.unkC4[e->kind] == 0) {
                    Talk_CheckEntry(p, e);
                }
            }
            Talk_ChooseSpeech(p);
        }
    }
    p->talk = 0;
}

/* Empty (called with 1 or 2 by Talk_SayPicked).
   File 1 only. */
void return_without_actor_spk_trigger_side(DrawObjFull *p, s32 n) {
}

/* Each frame after the talk is picked: says it (Talk_StartSpeech) when one was chosen; our player
   then waits a second (half online) before the next.
   File 1 only. */
void Talk_SayPicked(DrawObjFull *p) {
    s32 r;

    if (p->talkPicked) {
        if (p->talkPicked == 2) {
            p->unkDC1 = 1;
        }
        return_without_actor_spk_trigger_side(p, 2);
        r = Talk_StartSpeech(p);
        if (p->type == 0) {
            if (p->kind == gGame.playerNo && r != 0) {
                p->talkWait = gOptions.halfRate != 0 ? 30 : 60;
                serialize_actor_state_message_candidate(p, 0xB);
            }
        }
        p->unkDAA = 1;
        p->talkPicked = 0;
    } else {
        return_without_actor_spk_trigger_side(p, 1);
    }
}

/* A free speech (marked in use, reset), or NULL.
   Both games. */
Speech *Speech_Alloc(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        if (D_00718B40[i].active == 0) {
            D_00718B40[i].active = 1;
            D_00718B40[i].timer = 0;
            D_00718B40[i].unk2 = 0;
            D_00718B40[i].unkD = 0;
            D_00718B40[i].unk60 = 0;
            return &D_00718B40[i];
        }
    }
    return NULL;
}

/* Applies the eight flag changes text kind lists in the speech data (top bit: set, else
   clear).
   File 1 only. */
static inline void Talk_ApplyFlags(u8 *base, s32 kind) {
    s32 i;
    u16 *ids = (u16 *)(base + *(s32 *)base);

    ids += kind * 8;
    for (i = 0; i < 8; i++, ids++) {
        if (*ids != 0xFFFF) {
            s32 n = *ids & 0x7FFF;

            if (*ids & 0x8000) {
                set_or_clear_auxiliary_spk_bit(n, 1);
            } else {
                set_or_clear_auxiliary_spk_bit(n, 0);
            }
        }
    }
}

/* NOT USED BY FILE 2: its own is in game/talk/speech/talk_start_and_choose_f2.c. */
/* Starts p's chosen talk entry (0xDB4) as a speech: near enough our player (800, a room apart
   only within 200 in height), its text from the room's speech data (players' or NPCs' part),
   its colour and name; 1 unless the text starts with D_0070BF08's mark.
   File 1 only. */
s32 Talk_StartSpeech(DrawObjFull *p) {
    TalkEntry *e;
    Speech *s;
    s32 r;
    u8 *base;
    u8 *t;
    char mark[4];
    s32 *textOfs;
    char *name;

    if (D_0048BF88[0] != 0) {
        return 0;
    }
    if (gGame.unkBD != 0) {
        return 0;
    }
    if (gGame.unkB9 & 4) {
        return 0;
    }
    if (!p->active) {
        return 0;
    }
    if (800.0f < Char_GetDistance(p, gPlayers[gGame.playerNo].pos)) {
        return 0;
    }
    if (p->room != gPlayers[gGame.playerNo].room &&
        !(flAbs(p->pos[1] - gPlayers[gGame.playerNo].pos[1]) <= 200.0f)) {
        return 0;
    }
    if (p->type == 0) {
        e = Talk_GetEntry(p->character, p->talkEntry - 1, 1);
    } else {
        e = Talk_GetEntry(8, p->talkEntry - 1, 1);
    }
    if (e == NULL) {
        return 0;
    }
    if ((s = Speech_Alloc()) == NULL) {
        return 0;
    }
    p->talkTime = *(s16 *)e->unk4;
    s->unk4 = *(s16 *)e->unk4;
    s->unk6 = *(s16 *)e->unk4;
    /* match: textOfs is set in both branches; the casts of t and unkB99 below give the original's
       load signs */
    if (p->type == 0) {
        base = (u8 *)((s32)gOptions.speech + 0x5C000 + p->kind * 0x5C00);
        textOfs = (s32 *)(base + 4);
    } else {
        base = (u8 *)((s32)gOptions.speech + 0x73000);
        textOfs = (s32 *)(base + 4);
    }
    t = base + *(s32 *)(base + textOfs[*(u16 *)&e->kind * 2]);
    if (p->talkCmd != 0) {
        s->timer = 9999;
        if (p->talkCmd & 0x80) {
            s->unk92 = (p->talkCmd & 0x7F) + 9;
        } else {
            s->unk92 = (p->talkCmd & 0x7F) + 1;
        }
    } else {
        s->unk92 = 1;
    }
    s->text = t + 8;
    s->unk60 = p->talkEntry;
    s->unkD = 0;
    if (p->type == 0 && p->kind == gGame.playerNo) {
        s->unkD = 1;
    }
    s->unk58 = -1;
    s->who = p;
    s->unk58 = *(s16 *)(e->unk4 + 2);
    s->unk67 = 0;
    r = 1;
    t = s->text;
    mark[3] = 0;
    mark[2] = 0;
    mark[1] = 0;
    mark[0] = 0;
    sprintf(mark, D_0070BF08);
    if ((char)t[0] == mark[0] && (char)t[1] == mark[1]) {
        r = 0;
        s->unk67 = 1;
    }
    sprintf(s->name, D_0070BF10);
    name = (char *)s->name;
    if (name != NULL) {
        if ((u8)p->motionGroup == 0) {
            name[2] = 0x3B;
        } else {
            name[2] = 0x3C;
        }
        if (p->type == 0 && p->kind == gGame.playerNo) {
            if ((u8)p->motionGroup == 0) {
                name[2] = 0x39;
            } else {
                name[2] = 0x3A;
            }
        }
    }
    Talk_ApplyFlags(base, *(u16 *)&e->kind);
    return r;
}

/* The start of line n of text.
   Both games. */
u8 *Talk_FindLine(u8 *text, s32 n) {
    s32 i = 0;
    u8 c;

loop:
    if (i != n) {
        c = *text++;
        if (c != 0) {
            if (c == '\n') {
                i++;
            }
            goto loop;
        }
    }
    return text;
}

/* The bytes of a line (to its end, '\n' or '\r').
   Both games. */
s32 Talk_GetLineLength(u8 *line) {
    s32 n = 0;
    u8 c;

    while (1) {
        c = *line++;
        if (c == 0 || c == '\n' || c == '\r') {
            break;
        }
        n++;
    }
    return n;
}

/* Whether the letter at p takes two bytes. SLES_515.89 asks the font; the Japanese disc tests the first byte. */
#ifdef VERSION_F1_PAL
#define SPEECH_TWO_BYTES(p) ((classify_font_char_span(p) & 3) > 1)
#else
#define SPEECH_TWO_BYTES(p) (check_code(*(p)) == 0)
#endif

/* 0 for the first byte of a two-byte (Shift-JIS) letter, else 1.
   Both games. */
s32 check_code(u8 c) {
    if (c >= 0x80 && c < 0xA0) {
        return 0;
    }
    if (c >= 0xE0 && c < 0x100) {
        return 0;
    }
    return 1;
}

/* NOT USED BY FILE 2: its own is in game/talk/speech/speech_update_f2.c. */
/* Plays speech s on channel ch (0 ours, 1 the other's): fades in each line of its text, shows it
   letter by letter (some letters garbled when the speaker's unkDB8 is set), holds it, fades it out,
   and goes on to the next line.
   File 1 only. */
void Speech_Update(Speech *s, s32 ch) {
    u8 *p;
    DrawObjFull *who = s->who;
    s32 n;
    s32 j;
    s32 i;
    s32 step;
    s32 r;
    s32 left;
    s32 c;

    switch (s->unk2) {
    case 0:
        s->unk2 = 1;
        n = 0;
        p = s->text;
        for (;;) {
            c = *p++;
            if (c == 0) {
                break;
            }
            if (c == '\n') {
                n++;
            }
        }
        s->lines = n;
        s->line = 0;
        who->unk1075 = s->unk92;
        /* fall through */
    case 1:
        s->fade = 8;
        s->alpha = 0;
        s->unk2 = 2;
        s->wait = 0;
        s->shown = 0;
        s->unk4 = s->unk6;
        memset(s->buf, 0, 0x40);
        s->len = Talk_GetLineLength(Talk_FindLine(s->text, s->line));
        s->x = 0x140 - s->len * 10 / 2;
        if (ch == 1) {
            request_actor_voice_stream(s->who, 0, s->unk58);
        } else if (gTalkWork.unkB8 == NULL) {
            request_actor_voice_stream(s->who, 0, s->unk58);
        } else if (*(s16 *)((u8 *)gTalkWork.unkB8 + 0x58) >= 0) {
            request_actor_voice_stream(s->who, 0, s->unk58);
        }
        p = s->text;
        s->chars = 0;
        memset(s->garbled, 0, 0x20);
        for (i = 0; i < s->len; s->chars++) {
#ifdef VERSION_F1_PAL
            /* SLES_515.89 asks the font how many bytes the letter takes (its text has accented letters), where
               the Japanese disc tests the first byte itself. */
            i += classify_font_char_span(p) & 3;
#else
            if (check_code(*p) == 0) {
                i += 2;
            } else {
                i += 1;
            }
#endif
        }
        if (s->chars > 2) {
            left = 0;
            if (s->who != NULL && *(s32 *)s->who->unkDB8 != 0) {
                s->unk65 = (s32)(D_00239CF0 * (f32)s->chars);
                if (s->unk67 == 0) {
                    left = s->unk65 + (random_number(1) & 1);
                } else {
                    left = s->unk65 = 0;
                }
            }
            while (left != 0) {
                s16 chars = s->chars;
                if (chars <= 1) {
                    break;
                }
                r = (random_number(1) & 0xFFFF) % chars;
                if (r != 0 && r < chars) {
                    left--;
                    if (s->garbled[r] == 0) {
                        s->garbled[r] = 1;
                    }
                }
            }
        }
        s->at = 0;
        /* fall through */
    case 2:
        if (--s->fade < 0) {
            s->unk2 = 3;
            s->fade = 0;
            s->alpha = 0x80;
        } else {
            s->alpha += 0x10;
            if (s->alpha > 0x80) {
                s->alpha = 0x80;
            }
        }
        break;
    case 3:
        if (s->shown >= s->len) {
            if (--s->unk4 < 0) {
                s->fade = 8;
                s->unk2 = 4;
            }
        }
        break;
    case 4:
        if (--s->fade < 0) {
            s->line++;
            if (s->line < s->lines) {
                s->unk2 = 1;
            } else {
                s->active = 0;
                who->unk1075 = 0;
            }
            s->fade = 0;
            s->alpha = 0;
            deactivate_queued_messages_by_text(s->buf);
            return;
        }
        s->alpha -= 0x10;
        if (s->alpha > 0x80) {
            s->alpha = 0;
        }
        break;
    }

    s->wait--;
    step = 0;
    if (s->wait < 0) {
        s->wait = 0;
        step = 1;
    }
    deactivate_queued_messages_by_text(s->buf);
    if (step != 0) {
        memset(s->buf, 0, 0x40);
        p = s->text;
        memcpy(s->buf, s->name, 4);
        j = 0;
        if (s->unk67 != 0) {
            memcpy(s->buf + 4, p, s->shown);
        } else {
            i = 0;
            while (j < s->shown) {
                u8 *q = s->text + j;
                if (SPEECH_TWO_BYTES(q)) {
                    if (s->garbled[i] != 0) {
                        memcpy(s->buf + 4 + j, D_0023AFB8, 2);
                        j += 2;
                    } else {
                        memcpy(s->buf + 4 + j, q, 2);
                        j += 2;
                    }
                    i++;
                } else {
                    memcpy(s->buf + 4 + j, q, 1);
                    j += 1;
                    i++;
                }
            }
        }
        p += s->shown;
        if (s->shown < s->len) {
            if (SPEECH_TWO_BYTES(p)) {
                if (s->garbled[s->at] != 0) {
                    memcpy(s->buf + 4 + s->shown, D_0023AFB8, 2);
                } else {
                    memcpy(s->buf + 4 + s->shown, p, 2);
                }
                s->shown += 2;
            } else {
                memcpy(s->buf + 4 + s->shown, p, 1);
                s->shown += 1;
            }
            s->at++;
        }
    }
    if (func_006AC490() == 0) {
        if (ch == 0) {
            create_priority1_text_message_alpha(s->x, 0x140, 1, 0x14, s->buf, s->alpha);
        } else {
            create_priority1_text_message_alpha(s->x, 0x15A, 1, 0x14, s->buf, s->alpha);
        }
    }
    if (s->unk4 < 0x1E && (&D_0023BF78)[ch] > 1) {
        Speech *t = D_00718AC0[ch][1];
        if (t != NULL && t->active != 0) {
            s->unk4 = 0;
        }
    }
}

/* Queues speech s on channel ch, kept in order of timer (largest first); 16 at most. */
#pragma push

#pragma optimization_level 4

/* Puts a speech entry in a channel's queue of 16, keeping it ordered by timer.
   Both games. */
void Speech_Queue(Speech *s, s32 ch) {
    s16 *n;
    s32 i;
    s32 j;
    Speech *t;
    Speech **q;

    if (s->active != 0) {
        n = &(&D_0023BF78)[ch];
        if (*n < 0x10) {
            q = D_00718AC0[ch];
            q[(*n)++] = s;
            i = *n - 2;
            j = *n - 1;
            if (i >= 0) {
                do {
                    t = q[j - 1];
                    if (!(t->timer < s->timer)) {
                        break;
                    }
                    q[j - 1] = s;
                    q[j] = t;
                    j--;
                    i--;
                } while (i >= 0);
            }
        }
    }
}

/* Each frame (not in a replay of a message): ages the speeches, queues them per channel, keeps the
   one with the highest age on each and plays it, noting who speaks.
   Both games. */
void Speech_UpdateAll(void) {
    s32 i;
    s32 j;
    Speech *s;

    if (D_0048BF88[0] == 0 && gGame.unkBD == 0 && !(gGame.unkB9 & 4)) {
        D_0023BF7A = 0;
        D_0023BF78 = 0;
        for (i = 0; i < 2; i++) {
            for (j = 15; j >= 0; j--) {
                D_00718AC0[i][j] = 0;
            }
        }
        for (i = 0, s = D_00718B40; i < 16; i++, s++) {
            if (s->active != 0) {
                s->timer++;
                Speech_Queue(s, s->unkD);
            }
        }
        for (i = 0; i < 2; i++) {
            for (j = 1; j < 16; j++) {
                Speech *t = D_00718AC0[i][j];
                if (t != NULL) {
                    t->active = 0;
                }
                D_00718AC0[i][j] = NULL;
            }
        }
        gTalkWork.unkB4 = NULL;
        gTalkWork.unkA8 = 0;
        if ((s = D_00718AC0[0][0]) != NULL) {
            Speech_Update(s, 0);
            gTalkWork.unkA8 = s->unk60;
            gTalkWork.unkB4 = s->who;
        }
        gTalkWork.unkB8 = NULL;
        gTalkWork.unkAA = 0;
        if ((s = D_00718AC0[1][0]) != NULL) {
            Speech_Update(s, 1);
            gTalkWork.unkAA = s->unk60;
            gTalkWork.unkB8 = s->who;
        }
    }
}

/* Counts how long each talk entry has been going (0 once it stops).
   Both games. */
void Talk_CountSaid(void) {
    s32 i;

    for (i = 0; i < 512; i++) {
        if (gTalkWork.said[i / 32] & (1 << (i % 32))) {
            gTalkWork.since[i]++;
        } else {
            gTalkWork.since[i] = 0;
        }
    }
}

/* Whether one of the two speaking now (gTalkWork.unkB8, unkB4) is character id (by == 0) or the
   NPC of model id (+ 1).
   Both games. */
s32 Talk_IsSpeaker(s32 by, s32 id) {
    if (by == 0) {
        if (gTalkWork.unkB8 != NULL && gTalkWork.unkB8->character == id) {
            return 1;
        }
        if (gTalkWork.unkB4 != NULL && gTalkWork.unkB4->character == id) {
            return 1;
        }
    } else {
        if (gTalkWork.unkB8 != NULL && gTalkWork.unkB8->npcModel == id) {
            return 1;
        }
        if (gTalkWork.unkB4 != NULL && gTalkWork.unkB4->npcModel == id) {
            return 1;
        }
    }
    return 0;
}

/* Puts id in D_00717B20 unless it is there already: into the first free (negative) entry.
   Returns its entry (NULL when the table is full).
   Both games. */
Pair16 *find_or_claim_first_free_spk_history(s32 id) {
    Pair16 *slot = NULL;
    s32 i;
    Pair16 *p = D_00717B20;

    for (i = 0; i < 1000; i++, p++) {
        if (p->a == id) {
            slot = p;
            break;
        }
        if (slot == NULL && p->a < 0) {
            slot = p;
        }
    }
    if (slot != NULL) {
        slot->a = id;
    }
    return slot;
}

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

#ifndef VERSION_F2
char D_0070BF08[] = "\201i";

char D_0070BF10[32] = {
    60, 99, 55, 62, 0, 0, 0, 0, -127, 99, 0, 0, 0, 0, 0, 0, -126, 96, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0,
};
#endif
