// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > talk > speech > talk_start_and_choose_f2.c */
#define UPSTREAM_F2_PORT 1
/* How File 2's characters talk: what a player picks with the stick, which line they choose, and how a speech starts. */

#include "common.h"
#include "talk_start_and_choose_f2.h"

u8 D_00730710[32] = {
    0, 0, 0, 0, 0x0A, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

const char D_00753BA8[] = "\201i";

const char D_00753BB0[32] = {
    60, 99, 55, 62, 0, 0, 0, 0, -127, 99, 0, 0, 0, 0, 0, 0, -126, 96, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* Returns its argument unchanged.
   File 2 only. */
static inline s32 Identity_S32(s32 v) {
    return v;
}

/* Sets and clears the talk bits that go with line `kind`, up to eight of them.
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

/* Forgets what the character was about to say.
   File 2 only. */
static inline void Talk_Silence(DrawObjFull *p) {
    p->talk = 0;
    p->talkCmd = 0;
    p->unkDD4 = 0;
}

/* The talk entry for speaker `kind` (8: the room's own) and line `index`, from the second table when `second` is set;
   NULL when there is none.
   File 2 only. */
static TalkRef *Talk_GetEntryF2(s32 kind, s32 index, s32 second) {
    s32 *table;
    TalkRef *r;

    if (kind == 8) {
        if (second != 0) {
            table = D_007604DC[0];
        } else {
            table = D_007604C8[0];
        }
        if (table == NULL) {
            r = NULL;
        } else if ((kind = table[index]) == 0) {
            r = NULL;
        } else {
            r = (TalkRef *)((s32)gOptions.speech + ROOM_TALK_ENTRIES + kind);
        }
    } else {
        kind = D_007604F4[kind];
        if (kind == 0xFF) {
            r = NULL;
        } else {
            if (second != 0) {
                table = D_007604CC[kind];
            } else {
                table = D_007604B8[kind];
            }
            if (table == NULL) {
                r = NULL;
            } else if ((index = table[index]) == 0) {
                r = NULL;
            } else {
                r = (TalkRef *)((s32)gOptions.speech + CHAR_TALK_ENTRIES + kind * CHAR_TALK_SIZE + Identity_S32(index));
            }
        }
    }
    return r;
}

/* Starts the speech that the character has picked, when it is near enough to ours to be heard. Returns 1 when it has a
   voice to play.
   Runs when Talk_AfterLine calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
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
    if (1500 < Char_GetDistance(p, gPlayers[gGame.playerNo].pos)) {
        return 0;
    }
    if (p->room != gPlayers[gGame.playerNo].room && !(flAbs(p->pos[1] - gPlayers[gGame.playerNo].pos[1]) <= 100.0f)) {
        return 0;
    }
    if (p->unkDD4 != 0) {
        e = (TalkEntry *)D_00730710;
    } else if (p->type == ACTOR_TYPE_PLAYER) {
        e = (TalkEntry *)Talk_GetEntryF2(p->kind, p->talkEntry - 1, 1);
    } else {
        e = (TalkEntry *)Talk_GetEntryF2(8, p->talkEntry - 1, 1);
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
    if (p->unkDD4 != 0) {
        s->timer = 9999;
        s->colour = (p->talkCmd & 0x7F) + 9;
        s->text = func_001C18D0((s8)p->talkEntry, (u8)p->unkDC1);
    } else {
        if (p->type == ACTOR_TYPE_PLAYER) {
            base = (u8 *)((s32)gOptions.speech + CHAR_TALK_LINES + p->kind * CHAR_LINES_SIZE);
            textOfs = (s32 *)(base + 4);
        } else {
            base = (u8 *)((s32)gOptions.speech + ROOM_TALK_LINES);
            textOfs = (s32 *)(base + 4);
        }
        t = base + *(s32 *)(base + textOfs[*(u16 *)&e->kind * 2]);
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
    }
    s->talkEntry = p->talkEntry;
    s->unkD = 0;
    if (p->type == ACTOR_TYPE_PLAYER && p->kind == gGame.playerNo) {
        s->unkD = 1;
    }
    s->unk58 = -1;
    s->who = p;
    s->unk58 = ((s16 *)e->unk4)[1];
    s->shownWhole = 0;
    r = 1;
    t = s->text;
    mark[3] = 0;
    mark[2] = 0;
    mark[1] = 0;
    mark[0] = 0;
    sprintf(mark, D_00753BA8);
    if ((char)t[0] == mark[0] && (char)t[1] == mark[1]) {
        r = 0;
        s->shownWhole = 1;
    }
    sprintf(s->name, D_00753BB0);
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
    if (p->unkDD4 == 0) {
        Talk_ApplyFlags(base, *(u16 *)&e->kind);
    } else {
        s->unk58 = Talk_PickReactionSound(p, (u8)p->talkEntry, (u8)p->unkDC1);
    }
    return r;
}

/* Reads the right stick: which of four ways to talk our character is to use. Returns 1 when there is one.
   match: a goto here, as the original jumps the same way.
   Runs when Talk_Update calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Talk_CheckInput(DrawObjFull *p) {
    u32 dir;
    s32 r;

    if (get_open_file_page() != -1 || func_006BBCB0() >= 0) {
        return 0;
    }
    r = 0;
    if (gMenuPad.pressed & 0x2000) {
        dir = 4;
    } else if (gMenuPad.pressed & 0xF00000) {
        dir = (u32)(u16)(gMenuPad.langle + 0x2000) >> 14;
    } else {
        goto out;
    }
    p->talk = 1;
    if (gMenuPad.cur & 0x80) {
        p->talkCmd = D_249F70[dir];
    } else {
        p->talkCmd = D_249F68[dir];
        if (is_session_offline() == 1 && p->talkCmd == 0x82) {
            p->talkCmd = 0;
            p->unkDD4 = 0;
        }
    }
    r = 1;
out:
    return r;
}

/* Runs the talk of one character: its timers, whom it talks to, and an answer, or a line of its own that fits.
   Runs when Talk_Update calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Talk_UpdateChar(DrawObjFull *p) {
    s32 i;
    s32 k;
    s32 n;
    TalkEntry *e;
    DrawObjFull *o;

    if (p->type == ACTOR_TYPE_PLAYER) {
        if (gGame.playerNo == p->kind) {
            if (gGame.ownCharOut != 0) {
                Talk_Silence(p);
                return;
            }
            p->talkWait--;
            if (p->talkWait > 0) {
                Talk_Silence(p);
                return;
            }
            p->talkWait = 0;
        }
        for (i = 0; i < 4; i++) {
            p->others[i] = 0xFF;
            p->othersModel[i] = 0;
        }
        for (i = 0, k = 0; i < D_0023BE14; i++) {
            o = &gPlayers[i];
            if (p->character != o->character || p->npcModel != ((ActorF2 *)o)->unkBC8) {
                if (((ActorF2 *)o)->unkBC8 != 0) {
                    p->others[k] = o->character;
                    p->othersModel[k] = ((ActorF2 *)o)->unkBC8;
                } else {
                    p->others[k] = o->character;
                    p->othersModel[k] = 0;
                }
                k++;
            }
        }
    }
    if (p->active == 0) {
        Talk_Silence(p);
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
    if (p->hasTalked != 0) {
        p->sinceTalk++;
    }
    if (p->type == ACTOR_TYPE_PLAYER && is_session_offline() == 0 && p->kind != gGame.playerNo) {
        Talk_Silence(p);
        return;
    }
    if (p->talk == 0) {
        return;
    }
    if (func_006AC490() != 0 && get_open_file_page() == -1 && func_006BBCB0() < 0) {
        Talk_Silence(p);
        return;
    }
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
    if (Talk_AnswerOrStart(p) == 0) {
        if (p->kind == gGame.playerNo) {
            copy_selected_spk_history_key_into_pending_category_three_candidate();
        }
        if (Talk_AnswerLast(p) == 0) {
            n = p->type == ACTOR_TYPE_PLAYER ? 3000 : 100;
            for (i = 0; i < n; i++) {
                if (p->type == ACTOR_TYPE_PLAYER) {
                    e = (TalkEntry *)Talk_GetEntryF2(p->kind, i, 0);
                } else {
                    e = (TalkEntry *)Talk_GetEntryF2(8, i, 0);
                }
                if (e != NULL && e->id >= 0) {
                    if (p->type == ACTOR_TYPE_PLAYER) {
                        if (e->kind >= 3) {
                            continue;
                        }
                    } else if (e->kind >= 0) {
                        continue;
                    }
                    if (gTalkWork.pickedByKind[e->kind] == 0) {
                        Talk_CheckEntryConditions(p, (TalkConditions *)e);
                    }
                }
            }
            Talk_ChooseSpeechF2(p);
        }
    }
    p->talk = 0;
}

/* Chooses a line of the kinds that were found, the first kind first, and marks it as said. Returns 1 when there is one.
   Runs when Talk_Answer and Talk_UpdateChar call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Talk_ChooseSpeechF2(DrawObjFull *p) {
    TalkLine *e;
    s32 k;
    s32 r;
    s32 *c;
    TalkLine *f;
    s8 once;

    for (k = 0, r = 0; k < 5; k++) {
        c = &gTalkWork.pickedByKind[k];
        if (*c <= 0) {
            continue;
        }
        if (p->type == ACTOR_TYPE_PLAYER) {
            e = (TalkLine *)Talk_GetEntryF2(p->kind, *c - 1, 0);
            f = (TalkLine *)Talk_GetEntryF2(p->kind, *c - 1, 1);
        } else {
            if (k == 3) {
                continue;
            }
            e = (TalkLine *)Talk_GetEntryF2(8, *c - 1, 0);
            f = (TalkLine *)Talk_GetEntryF2(8, *c - 1, 1);
        }
        if (f != NULL && !(read_selected_active_spk_metadata(p) > f->answers)) {
            continue;
        }
        if (e == NULL) {
            continue;
        }
        if (e->kind != 4) {
            once = e->use;
            if (!once) {
                e->id = -1;
            } else if (once == 1) {
                e->count++;
                if (e->count > 99) {
                    e->count = 99;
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
