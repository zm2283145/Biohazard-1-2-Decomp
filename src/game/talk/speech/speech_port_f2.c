// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 2 ONLY | game > talk > speech > speech_port_f2.c */
#define UPSTREAM_F2_PORT 1
/* GAME.BIN: the characters' ad-libs (spoken lines, the "talk" commands): who wants to talk this frame, which talk
   entry (line) is picked, and the speech you then see on screen letter by letter. Talk_Update runs it all every
   frame; a line's "kind" sorts the lines (0 to 2 a character's own lines, 3 idle lines, 4
   answers, 6 replies).
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "game.h"
#include "object.h"
#include "ctrl.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "collection_f2.h"
#include "npc_script_f1.h"
#include "player_movement.h"
#include "caterpillar_init_f1.h"
#include "room_change_decls.h"
#include "engine_text_decls.h"
#include "game_talk_speech_types.h"
#include "speech_types.h"
#include "game_setup.h"
#include "hurt_terminal_step.h"
#include "shared_decls.h"
#include "game_talk_speech_decls.h"
#include "enums/actor_type.h"
#ifdef VERSION_F2
#include "speech_f2_names.h"
#endif

extern Npc *gNpcList;
extern TalkWork gTalkWork;
extern s32 *D_00719EB8[5];      /* per speech slot: its entries' offsets */
extern s32 *D_00719ECC[5];      /* the same, the other set */
extern u8 D_00719EF4[];         /* per character: its speech slot */
extern s16 D_0023BF78;
extern Speech *D_00718AC0[2][0x10];
extern Speech D_00718B40[0x10];
extern Pair16 D_00717B20[0x3E8];

s32 Talk_CheckInput(DrawObjFull *p);
void Talk_RunKind3(void);
void Talk_UpdateChar(DrawObjFull *p);
void Talk_SayPicked(DrawObjFull *p);
void Speech_UpdateAll(void);
void Talk_CountSaid(void);
#ifndef VERSION_F2
static TalkEntry *Talk_GetEntry(s32 who, s32 i, s32 alt);
#endif


s32 read_selected_active_spk_metadata(DrawObjFull *p);
s32 Talk_ChooseSpeech(DrawObjFull *p);
s32 Talk_StartSpeech(DrawObjFull *p);

/* Answers 1 when our player p asks for an ad-lib (a spoken line, "talk" command) this frame, and notes which. It
   reads the menu pad (gMenuPad): the button with the value 0x2000 gives the fifth one; a push of the left stick (the
   four values from 0x100000 to 0x800000) one of four by its direction (the stick angle in quarter turns, 0x10000 a
   turn). Holding the button with the value 0x80 picks the second set of five calls (the table D_0023AFB0, else the
   first, D_0023AFA8); offline, the first set's command 0x82 is not allowed. Which physical buttons these are
   depends on the button map. Answers 0 while a menu page is open.
   Talk_Update calls it every frame.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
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

/* Every frame of play (Game_UpdateFrame): runs the ad-libs. First who asks to talk: online our own player from the
   pad; offline every human player, and each computer partner from the call its brain asked for (a number the
   partner keeps at 0x1098, turned into a talk command by the table D_006EF7B0). Then the automatic kind-3 lines,
   every character's and NPC's choice of what to say (Talk_UpdateChar) and saying it (Talk_SayPicked), the speeches
   on screen (Speech_UpdateAll) and how long each line has run (Talk_CountSaid). While the game's flag word (at 0xC0
   of gGame) holds the value 0x100, a player who pressed nothing still "talks" with no command, so their automatic
   lines can play; what sets that value has not been checked.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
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
#endif

/* Answers which of the two characters speaking now is talking to listener model. which picks whom to look at: the
   value 1 the speaker of channel 1 (the others' line, kept in D_00719578), the value 2 the speaker of channel 0 (our
   own player's, D_00719574). a 1 looks for one talking to a non-player character, a 0 for one talking to a player.
   NULL when neither is. The NPC conversation steps ask it (tick_actor_related_record_retry_sequence_candidate).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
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
#endif

/* Gives back the number it is handed. Talk_GetEntry adds the entry's offset through it so the sum is made last, as
   the original does.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese.
   File 2 only. */
static inline s32 Identity_S32(s32 v) {
    return v;
}


/* Checks whether character p may say talk entry e now: its four conditions (TalkCond_Check), joined by "and" or "or"
   as e->ops say; not blocked by its limit entry; and, for a line with perPlayer 2, not said to this listener before
   (its list of who heard it, saidTo). Notes the answer in the slot for e's kind (e->id + 1, or 0). Every talk choice
   calls it.
   Code note: Talk_ChooseSpeech marks who heard a line only for perPlayer 1 (once to each player), while this test
   reads the list only for perPlayer 2. So in the code we have, a perPlayer 2 line is held back only when the
   room's speech data comes with that list already filled; whether the original game meant 1 here has not been
   checked.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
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
    if (p->type == ACTOR_TYPE_PLAYER) {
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
    if (e->perPlayer == 2 && p->listenerPlayer < 0 && p->listener >= 0 && (e->saidTo & (1 << p->listener))) {
        ok = 0;
    }
    if (ok == 0) {
        gTalkWork.pickedByKind[e->kind] = 0;
    } else {
        gTalkWork.pickedByKind[e->kind] = e->id + 1;
    }
}
#endif

/* Every frame (from Talk_Update), checks our own character's automatic lines (kind 3, up to 5000 entries) and
   records each that may be said now in the line history (choose_speech_history_key).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
void Talk_RunKind3(void) {
    TalkEntry *e;
    s32 i;

    gTalkWork.unkE4[0] = -1;
    for (i = 0; i < 5000; i++) {
        e = Talk_GetEntry(gPlayers[gGame.playerNo].character, i, 0);
        if (e != NULL && e->id >= 0 && e->kind == 3) {
            Talk_CheckEntry(&gPlayers[gGame.playerNo], e);
            if (gTalkWork.pickedByKind[e->kind] != 0) {
                choose_speech_history_key(gTalkWork.pickedByKind[e->kind]);
            }
        }
    }
}
#endif

/* Picks who character p talks to: the nearest shown player or non-player character in its room, less than 100 game
   units away and within 135 degrees each side of where p faces (24576 of 0x10000 a turn). A listener p is keeping
   stays while it is within 300 game units. Non-player characters talk to no one in particular. Talk_UpdateChar calls
   it when p asks to talk.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese.
   File 2 only. */
void Talk_FindListener(DrawObjFull *p) {
#ifdef VERSION_F2
    s16 i;
#endif
    s16 n;
    DrawObjFull *o;
#ifndef VERSION_F2
    s16 i;
#endif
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
    best = VER(100.0f, 250.0f);
    who = 0xFFFF;
    pl = who;
    for (i = 0; i < n; i++) {
        q = list[i];
        if (q->active == 0) {
            continue;
        }
        if (q->type == ACTOR_TYPE_PLAYER && q->kind == p->kind) {
            continue;
        }
        if (q->room != p->room) {
            continue;
        }
        if (VER_LABEL(flAbs((s16)(func_00346C50(p->pos, q->pos) - p->rot[1])) < 24576.0f, (q->status & 0x40) == 0)) {
            f32 d = Char_GetDistance(p, q->pos);

            if (!(best <= d)) {
                best = d;
                if (q->type == ACTOR_TYPE_PLAYER) {
                    who = VER_LABEL(q->character, q->kind);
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
    if (p->type != ACTOR_TYPE_PLAYER) {
        p->listener = -1;
        p->listenerPlayer = -1;
    }
}

#ifdef VERSION_F2
typedef struct {
    u8 who;
    u8 pad[0x10FF];
} TalkWhoView;
extern TalkWhoView D_47BD33[];
TalkEntry *Talk_GetEntryF2(s32 who, s32 i, s32 alt);
#endif
/* For our own player: the reply limit of the talk entry being answered (the entry whose number D_0071956A holds:
   its number at 0xA); 0x63 (99) for anyone else or when none is being answered. A line whose own limit number is at
   or above this is held back, so a reply can only use lines below a set level. Talk_CheckEntry, Talk_PickReply and
   Talk_ChooseSpeech compare a line's limit with it.
   Name: worked out from what it does.
   How the games differ: File 2 finds the entry through its own copy (Talk_GetEntryF2) and its own character table.
   Games: Both games.
   Versions: Japanese. */
#if 0
s32 read_selected_active_spk_metadata(DrawObjFull *p) {
    TalkEntry *e;
    u8 me;
    s32 n;

    if (p->type == ACTOR_TYPE_PLAYER) {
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
    e = Talk_GetEntryF2(D_47BD33[me].who, (s16)n - 1, 1);
#else
    e = Talk_GetEntry(gPlayers[me].character, (s16)n - 1, 1);
#endif
    if (e == NULL) {
        return 0x63;
    }
    return e->unkA;
}
#endif

/* For a player character: picks the first reply line (kind 6) it may say now and marks it to be said. Answers 1 when
   the player gave a talk command. Talk_UpdateChar calls it first.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
s32 Talk_PickReply(DrawObjFull *p) {
    TalkEntry *e;
    s32 i;
    s32 r;
    TalkEntry *f;

    r = 0;
    for (i = 0; i < 5000; i++) {
        if (p->type != ACTOR_TYPE_PLAYER) {
            continue;
        }
        e = Talk_GetEntry(p->character, i, 0);
        if (e == NULL || e->id < 0 || e->kind != 6) {
            continue;
        }
        if (p->type == ACTOR_TYPE_PLAYER) {
            f = Talk_GetEntry(p->character, e->id, 1);
        } else {
            f = Talk_GetEntry(8, e->id, 1);
        }
        if (f == NULL || read_selected_active_spk_metadata(p) > f->unkA) {
            Talk_CheckEntry(p, e);
            if (gTalkWork.pickedByKind[6] != 0) {
                p->talkEntry = gTalkWork.pickedByKind[6];
                gTalkWork.pickedByKind[6] = 0;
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
#endif

/* Takes the first line picked this frame (kinds 0 to 4; kind 3 not for non-player characters) that is within its
   limit and whose listener can hear (a player listener must not be dead: the value 0x20 in its status), and marks
   it to be said. A once-only line is used up; a once-to-each-player line is used up when every other player has
   heard it. Kind 4 lines (replies) are never used up, and kind 1 lines are not counted towards once to each player.
   Answers 1 when a line was chosen.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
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
        c = &gTalkWork.pickedByKind[k];
        if (*c <= 0) {
            continue;
        }
        if (p->type == ACTOR_TYPE_PLAYER) {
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
            once = e->perPlayer;
            if (!once) {
                e->id = -1;
            } else if (once == 1 && k != 1) {
                if (p->listenerPlayer < 0 && p->listener >= 0) {
                    e->saidTo |= 1 << p->listener;
                }
                for (j = 0, m = 0; j < 8; j++) {
                    o = &gPlayers[j];
                    if (gGame.playerNo != o->kind && o->active != 0) {
                        m |= 1 << j;
                    }
                }
                if (m != 0) {
                    m &= ~(1 << gGame.playerNo);
                    if ((e->saidTo ^ m) == 0) {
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
        p->talkEntry = gTalkWork.pickedByKind[k];
        gTalkWork.pickedByKind[k] = 0;
        r = 1;
        p->talkPicked = r;
        p->unkDBE = 0;
        p->talk = r;
        break;
    }
    return r;
}
#endif

/* Character p answers o when o's last line was to p (or to everyone): checks the kind-4 lines (replies) that o's line
   lists and chooses one. When a reply is found, every other pick of kinds 3, 5, 6 and 7 this frame is dropped, so
   the reply is said. Answers 2 when p answers, else 0.
   Talk_AnswerLast calls it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese.
   File 2 only. */
s32 Talk_Answer(DrawObjFull *p, DrawObjFull *o) {
    s32 r;
    u8 match;
    TalkEntry *f;
    s32 i;
    TalkEntry *e;
    s32 id;
#ifdef VERSION_F2
    u8 kind;
#endif

    if (o == NULL) {
        return 0;
    }
    if (o->active == 0) {
        return 0;
    }
#ifdef VERSION_F2
    kind = o->kind;
#endif
    if (VER_LABEL(o->kind, kind) == p->kind) {
        return 0;
    }
    match = 0;
    if (o->listener < 0 && o->listenerPlayer < 0) {
        match = 1;
    } else if (p->type == ACTOR_TYPE_PLAYER) {
        if (o->listenerPlayer < 0) {
            if (VER_LABEL(o->listener == p->character, gPlayers[o->listener].character == p->character)) {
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
        if (p->type == ACTOR_TYPE_PLAYER) {
            if (o->type == ACTOR_TYPE_PLAYER) {
#ifdef VERSION_F2
                f = VER_LABEL(Talk_GetEntry, Talk_GetEntryF2)(kind, r - 1, 1);
#else
                f = VER_LABEL(Talk_GetEntry, Talk_GetEntryF2)(o->character, r - 1, 1);
#endif
            } else {
                f = VER_LABEL(Talk_GetEntry, Talk_GetEntryF2)(8, r - 1, 1);
            }
        } else {
            if (o->type == ACTOR_TYPE_PLAYER) {
#ifdef VERSION_F2
                f = VER_LABEL(Talk_GetEntry, Talk_GetEntryF2)(kind, r - 1, 1);
#else
                f = VER_LABEL(Talk_GetEntry, Talk_GetEntryF2)(o->character, r - 1, 1);
#endif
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
            if (p->type == ACTOR_TYPE_PLAYER) {
#ifdef VERSION_F2
                e = VER_LABEL(Talk_GetEntry, Talk_GetEntryF2)(p->kind, id & 0xFFFF, 0);
#else
                e = VER_LABEL(Talk_GetEntry, Talk_GetEntryF2)(p->character, id & 0xFFFF, 0);
#endif
            } else {
                e = VER_LABEL(Talk_GetEntry, Talk_GetEntryF2)(8, id & 0xFFFF, 0);
            }
            if (e != NULL && e->id >= 0 && e->kind == 4 && gTalkWork.pickedByKind[e->kind] == 0) {
                VER_LABEL(Talk_CheckEntry, Talk_CheckEntryConditions)(p, e);
            }
        }
        if (gTalkWork.pickedByKind[4] != 0) {
            gTalkWork.pickedByKind[7] = 0;
            gTalkWork.pickedByKind[6] = 0;
            gTalkWork.pickedByKind[5] = 0;
            gTalkWork.pickedByKind[3] = 0;
            gTalkWork.pickedByKind[2] = 0;
            gTalkWork.pickedByKind[1] = 0;
            gTalkWork.pickedByKind[0] = 0;
            if (is_session_offline() == 1) {
                o->talkEntry = 0;
            }
        }
        VER_LABEL(Talk_ChooseSpeech, Talk_ChooseSpeechF2)(p);
        if (p->talkPicked) {
            p->talkPicked = 2;
        }
        return p->talkPicked;
    }
    return 0;
}

/* File 2's Talk_AnswerLast calls its own copy of Talk_Answer. */
#ifdef VERSION_F2
s32 Talk_Answer(DrawObjFull *p, DrawObjFull *o);
#define TALK_ANSWER Talk_Answer
#else
#define TALK_ANSWER Talk_Answer
#endif

/* Answers 1 when character p answers someone who just spoke to it: our own player answers the last speaker, other
   players answer our player, non-player characters answer channel 1's speaker, then channel 0's. Talk_UpdateChar
   calls it when p has no reply to give.
   Name: worked out from what it does.
   How the games differ: File 2 calls its own copy of Talk_Answer (Talk_Answer).
   Games: Both games.
   Versions: Japanese. */
#if 0
s32 Talk_AnswerLast(DrawObjFull *p) {
    if (p->type == ACTOR_TYPE_PLAYER) {
        if (p->kind == gGame.playerNo) {
            if (TALK_ANSWER(p, gTalkWork.lastSpeaker) != 0) {
                return 1;
            }
        } else if (TALK_ANSWER(p, &gPlayers[gGame.playerNo]) != 0) {
            return 1;
        }
    } else {
        if (TALK_ANSWER(p, gTalkWork.unkB8) != 0) {
            return 1;
        }
        if (TALK_ANSWER(p, gTalkWork.lastSpeaker) != 0) {
            return 1;
        }
    }
    return 0;
}
#endif

/* Every frame, for each character and non-player character (from Talk_Update): counts its talk timers down, and when
   it asks to talk picks what to say: a reply (Talk_PickReply), else an answer to whoever spoke to it, else the first
   of its own lines (kinds 0 to 2) that may be said. Our own player must wait out talkWait first (1 second after each
   line, set by Talk_SayPicked). Nothing is picked while a menu page is open.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
void Talk_UpdateChar(DrawObjFull *p) {
    s32 i;
    s32 k;
    u32 j;
    s32 n;
    TalkEntry *e;

    if (p->type == ACTOR_TYPE_PLAYER) {
        if (gGame.playerNo == p->kind) {
            if (gGame.ownCharOut != 0) {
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
    /* Count down the line's time on screen and the answer wait. */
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
    if (p->type == ACTOR_TYPE_PLAYER && is_session_offline() == 0 && p->kind != gGame.playerNo) {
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
    /* Asked to talk: find a listener, clear this frame's picks, then try a reply, an answer, then its own lines. */
    Talk_FindListener(p);
    gTalkWork.pickedByKind[7] = 0;
    gTalkWork.pickedByKind[6] = 0;
    gTalkWork.pickedByKind[5] = 0;
    gTalkWork.pickedByKind[4] = 0;
    gTalkWork.pickedByKind[3] = 0;
    gTalkWork.pickedByKind[2] = 0;
    gTalkWork.pickedByKind[1] = 0;
    gTalkWork.pickedByKind[0] = 0;
    p->talkPicked = 0;
    p->hasTalked = 1;
    p->talkGap = p->sinceTalk;
    p->sinceTalk = 0;
    if (Talk_PickReply(p) == 0) {
        if (p->kind == gGame.playerNo) {
            copy_selected_spk_history_key_into_pending_category_three_candidate();
        }
        if (Talk_AnswerLast(p) == 0) {
            n = p->type == ACTOR_TYPE_PLAYER ? 5000 : 6000;
            for (i = 0; i < n; i++) {
                if (p->type == ACTOR_TYPE_PLAYER) {
                    e = Talk_GetEntry(p->character, i, 0);
                } else {
                    e = Talk_GetEntry(8, i, 0);
                }
                if (e != NULL && e->id >= 0 && e->kind < 3 && gTalkWork.pickedByKind[e->kind] == 0) {
                    Talk_CheckEntry(p, e);
                }
            }
            Talk_ChooseSpeech(p);
        }
    }
    p->talk = 0;
}
#endif

/* Does nothing. Talk_SayPicked calls it with 2 when a line is said and 1 when not: an empty hook.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
#if 0
void return_without_actor_spk_trigger_side(DrawObjFull *p, s32 n) {
}
#endif

/* Every frame after the choice (from Talk_Update): when character p chose a line, starts it as a speech
   (Talk_StartSpeech). When our own player says one, it waits 1 second (30 frames at 30 a second) before the next and
   the other players' machines are told (update 0xB).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
void Talk_SayPicked(DrawObjFull *p) {
    s32 r;

    if (p->talkPicked) {
        if (p->talkPicked == 2) {
            p->unkDC1 = 1;
        }
        return_without_actor_spk_trigger_side(p, 2);
        r = Talk_StartSpeech(p);
        if (p->type == ACTOR_TYPE_PLAYER) {
            if (p->kind == gGame.playerNo && r != 0) {
                p->talkWait = gOptions.halfRate != 0 ? 30 : 60;
                serialize_actor_state_message_candidate(p, 0xB); /* (online) tell the other players' machines (update kind 0xB) */
            }
        }
        p->unkDAA = 1;
        p->talkPicked = 0;
    } else {
        return_without_actor_spk_trigger_side(p, 1);
    }
}
#endif

/* Answers a free speech (of 16) marked in use and reset, or NULL when all are in use. Talk_StartSpeech calls it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
Speech *Speech_Alloc(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        if (D_00718B40[i].active == 0) {
            D_00718B40[i].active = 1;
            D_00718B40[i].timer = 0;
            D_00718B40[i].unk2 = 0;
            D_00718B40[i].unkD = 0;
            D_00718B40[i].talkEntry = 0;
            return &D_00718B40[i];
        }
    }
    return NULL;
}
#endif

/* Sets or clears the eight talk flags that a line (kind) lists in the speech data. Each is a flag number, plus
   0x8000 to set it (without 0x8000: clear it); 0xFFFF is none. The flags are the 512 marks the trigger zones also
   use (set_or_clear_auxiliary_spk_bit), so a line can set off later events and lines. Talk_StartSpeech calls it when
   a line starts.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese.
   File 2 only. */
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

/* Starts character p's chosen line as a speech you see on screen: only when p is within 800 game units of our player
   and, in another room, within 200 game units in height. Takes its text from the room's speech data (players' or
   non-player characters' part), its colour from the talk command and its name mark (ours or another's, by p's motion
   group). Answers 1, or 0 when nothing starts or the text starts with the full-width bracket "（" (the mark
   D_0070BF08; such a text, a thought, is shown whole).
   Talk_SayPicked calls it.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
s32 Talk_StartSpeech(DrawObjFull *p) {
    TalkEntry *e;
    Speech *s;
    s32 r;
    u8 *base;
    u8 *t;
    char mark[4];
    s32 *textOfs;
    char *name;

    /* No speech while a message scene plays or the game holds speeches, or when p is too far from our player. */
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
    if (p->type == ACTOR_TYPE_PLAYER) {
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
    /* Written this way so it rebuilds the original exactly; the game plays the same. match: textOfs is set in both
       branches; the casts of t and unkB99 below give the original's load signs */
    if (p->type == ACTOR_TYPE_PLAYER) {
        base = (u8 *)((s32)gOptions.speech + 0x5C000 + p->kind * 0x5C00);
        textOfs = (s32 *)(base + 4);
    } else {
        base = (u8 *)((s32)gOptions.speech + 0x73000);
        textOfs = (s32 *)(base + 4);
    }
    t = base + *(s32 *)(base + textOfs[*(u16 *)&e->kind * 2]);
    /* A commanded line stays up longest (timer 9999 frames, over 5 minutes at 30 a second, so in practice until it
       ends or is cut) and takes its colour from the command. */
    if (p->talkCmd != 0) {
        s->timer = 9999;
        if (p->talkCmd & 0x80) {
            s->colour = (p->talkCmd & 0x7F) + 9;
        } else {
            s->colour = (p->talkCmd & 0x7F) + 1;
        }
    } else {
        s->colour = 1;
    }
    s->text = t + 8;
    s->talkEntry = p->talkEntry;
    s->unkD = 0;
    if (p->type == ACTOR_TYPE_PLAYER && p->kind == gGame.playerNo) {
        s->unkD = 1;
    }
    s->unk58 = -1;
    s->who = p;
    s->unk58 = *(s16 *)(e->unk4 + 2);
    s->shownWhole = 0;
    r = 1;
    t = s->text;
    mark[3] = 0;
    mark[2] = 0;
    mark[1] = 0;
    mark[0] = 0;
    /* A text that starts with the mark is shown whole, not garbled. */
    sprintf(mark, D_0070BF08);
    if ((char)t[0] == mark[0] && (char)t[1] == mark[1]) {
        r = 0;
        s->shownWhole = 1;
    }
    sprintf(s->name, D_0070BF10);
    name = (char *)s->name;
    if (name != NULL) {
        if ((u8)p->motionGroup == 0) {
            name[2] = 0x3B;
        } else {
            name[2] = 0x3C;
        }
        if (p->type == ACTOR_TYPE_PLAYER && p->kind == gGame.playerNo) {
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
#endif

/* Answers where line n of a speech's text starts (lines end with a new-line byte). Speech_Update calls it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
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
#endif

/* Answers how many bytes a line of text has, up to its end (a 0, new-line or return byte). Speech_Update calls it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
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
#endif

/* Answers 0 when byte c is the first byte of a two-byte Japanese letter (Shift-JIS: 0x80 to 0x9F or 0xE0 to 0xFF),
   else 1. Speech_Update uses it to step through a line letter by letter.
   Name: from Auto Modellista's symbols (another Capcom game; the same code).
   Games: Both games.
   Versions: Japanese. */
#if 0
s32 check_code(u8 c) {
    if (c >= 0x80 && c < 0xA0) {
        return 0;
    }
    if (c >= 0xE0 && c < 0x100) {
        return 0;
    }
    return 1;
}
#endif

/* Every frame (from Speech_UpdateAll), plays speech s on screen on channel ch (0 our own player's; 1 the others',
   one line lower): each line of its text fades in over 8 frames (about a quarter of a second at 30 a second),
   appears letter by letter in the middle of the screen with the speaker's voice, stays for the line's time, fades
   out over 8 frames, then the next line starts. When the speaker's garble number (at 0xDB8; what sets it is not
   known yet) is not 0, some letters are replaced by a garble mark, unless the text is shown whole. A line is cut
   short in its last second when another speech waits behind it on its channel.
   Code note: a draft (written but not yet rebuilding the original exactly): its compiled code is 405 steps where
   the original's is 409, with numbers in other working slots and some steps in another order, so the game uses
   the original's code.
   Steps (s->unk2): 0 count the lines, then on into 1; 1 set up a line (length, centre, voice, garble), then on
   into 2; 2 fade in; 3 hold until all letters show and the time runs out; 4 fade out, then the next line or the end.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#ifdef NON_MATCHING /* registers and scheduling differ throughout (405 vs 409) */
#if 0
void Speech_Update(Speech *s, s32 ch) {
    DrawObjFull *who = s->who;
    u8 *p;
    s8 n;
    s32 i;
    s32 j;
    s32 step;
    s32 r;
    s8 left;
    u8 c;

    switch (s->unk2) {
    case 0:
        s->unk2 = 1;
        n = 0;
        p = s->text;
        while ((c = *p++) != 0) {
            if (c == '\n') {
                n++;
            }
        }
        s->lines = n;
        s->line = 0;
        who->unk1075 = s->colour;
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
        memset(s->garbled, 0, 0x20);
        s->chars = 0;
        for (i = 0; i < s->len; s->chars++) {
            /* (the original tests the first byte every time) */
            if (check_code(*p) == 0) {
                i += 2;
            } else {
                i += 1;
            }
        }
        if (s->chars >= 3) {
            left = 0;
            if (s->who != NULL && *(s32 *)s->who->unkDB8 != 0) {
                s->unk65 = (s32)(D_00239CF0 * (f32)s->chars);
                if (s->shownWhole == 0) {
                    left = s->unk65 + (random_number(1) & 0xFFFF & 1);
                } else {
                    s->unk65 = 0;
                    left = 0;
                }
            }
            while (left != 0) {
                n = s->chars;
                if (n < 2) {
                    break;
                }
                r = (random_number(1) & 0xFFFF) % n;
                if (r != 0 && r < n) {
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
        if (s->shownWhole != 0) {
            memcpy(s->buf + 4, p, s->shown);
        } else {
            for (i = 0; i < s->shown; j++) {
                u8 *q = s->text + i;
                if (check_code(*q) == 0) {
                    if (s->garbled[j] != 0) {
                        memcpy(s->buf + 4 + i, D_0023AFB8, 2);
                    } else {
                        memcpy(s->buf + 4 + i, q, 2);
                    }
                    i += 2;
                } else {
                    memcpy(s->buf + 4 + i, q, 1);
                    i += 1;
                }
            }
        }
        if (s->shown < s->len) {
            p += s->shown;
            if (check_code(*p) == 0) {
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
    if (s->unk4 < 0x1E && (&D_0023BF78)[ch] >= 2) {
        Speech *t = D_00718AC0[ch][1];
        if (t != NULL && t->active != 0) {
            s->unk4 = 0;
        }
    }
}
#endif
#endif

/* Puts a live speech in its channel's queue of 16, kept with the longest-running first (by timer, in frames).
   Speech_UpdateAll calls it every frame.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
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
#endif

/* Every frame (from Talk_Update), unless a message scene is playing (D_0048BF88, cleared by MsgPlay_End) or the game
   holds speeches (gGame.unkBD not 0, or the value 4 in gGame.unkB9; what sets these has not been checked): ages each
   live speech by a frame, queues it on its channel (0
   our own player's, 1 the others'), drops all but the first on each channel, and plays that one (Speech_Update). It
   notes who is speaking on each channel, for the answers.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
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
        gTalkWork.lastSpeaker = NULL;
        gTalkWork.unkA8 = 0;
        if ((s = D_00718AC0[0][0]) != NULL) {
            Speech_Update(s, 0);
            gTalkWork.unkA8 = s->talkEntry;
            gTalkWork.lastSpeaker = s->who;
        }
        gTalkWork.unkB8 = NULL;
        gTalkWork.unkAA = 0;
        if ((s = D_00718AC0[1][0]) != NULL) {
            Speech_Update(s, 1);
            gTalkWork.unkAA = s->talkEntry;
            gTalkWork.unkB8 = s->who;
        }
    }
}
#endif

/* Every frame (from Talk_Update): for each of the 512 talk entries, counts the frames it has been going (30 a
   second); 0 once it stops.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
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
#endif

/* Answers 1 when one of the two speaking now (channel 1's or channel 0's speaker) is character id (by 0) or the
   non-player character with model id (by not 0). The NPC conversation steps ask it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
s32 Talk_IsSpeaker(s32 by, s32 id) {
    if (by == 0) {
        if (gTalkWork.unkB8 != NULL && gTalkWork.unkB8->character == id) {
            return 1;
        }
        if (gTalkWork.lastSpeaker != NULL && gTalkWork.lastSpeaker->character == id) {
            return 1;
        }
    } else {
        if (gTalkWork.unkB8 != NULL && gTalkWork.unkB8->npcModel == id) {
            return 1;
        }
        if (gTalkWork.lastSpeaker != NULL && gTalkWork.lastSpeaker->npcModel == id) {
            return 1;
        }
    }
    return 0;
}
#endif

/* Finds line id in the line history (D_00717B20, 1000 entries), or puts it in the first free (negative) entry.
   Answers its entry, or NULL when the history is full. The idle-line picker and the history counter call it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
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
#endif
