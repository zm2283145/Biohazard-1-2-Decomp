// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > talk > speech > speech_update_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* What File 2's characters say, a frame at a time. */

#include "common.h"
#include "speech_update_f2.h"

/* Runs what someone says for a frame: fades a line in, shows its letters one by one, some of them spoilt for one who
   talks badly, and fades it out for the next.
   File 2 only. */
void Speech_Update(SpeechNow *s, s32 ch) {
    SpeakingCharacter *who = s->who;
    s32 off;
    u8 *letter;
    u8 *p;
    s32 left;
    s32 step;
    u8 *t;
    s32 n;
    s32 i;
    u8 *q;
    s32 j;
    s32 r;
    u8 c;

    switch (s->unk2) {
    case 0:
        s->unk2 = 1;
        t = s->text;
        n = 0;
        for (;;) {
            c = *t++;
            if (c == 0) {
                break;
            }
            if (c == 10) {
                n++;
            }
        }
        s->lines = n;
        s->line = 0;
        who->colour = s->colour;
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
        start_object_stream(s->who, ch ^ 1, s->unk58);
        q = s->text;
        s->chars = 0;
        memset(s->garbled, 0, 0x20);
        for (i = 0; i < s->len; s->chars++) {
            if (check_code(*q) == 0) {
                i += 2;
            } else {
                i += 1;
            }
        }
        if (s->chars > 2) {
            who = s->who;
            left = 0;
            if (who != NULL && who->talks != 0) {
                s->unk65 = D_00239CF0 * (f32)s->chars;
                if (s->shownWhole == 0) {
                    left = s->unk65 + (random_number(1) & 1);
                } else {
                    left = s->unk65 = 0;
                }
            }
            while (left != 0) {
                n = s->chars;
                if (n <= 1) {
                    break;
                }
                r = random_number(1) % n;
                if (r != 0 && !(r >= n)) {
                    left--;
                    if (s->garbled[r] == 0) {
                        s->garbled[r] = 1;
                    }
                }
            }
        }
        s->at = 0;
    case 2:
        who->unkFBB = 1;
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
        who->unkFBB = 1;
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
                who->colour = 0;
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
        off = 0;
        if (s->shownWhole != 0) {
            memcpy(s->letters, p, s->shown);
        } else {
            for (j = 0; off < s->shown; j++) {
                letter = s->text + off;
                if (check_code(*letter) == 0) {
                    if (s->garbled[j] != 0) {
                        memcpy(&s->letters[off], D_00249F78, 2);
                    } else {
                        memcpy(&s->letters[off], letter, 2);
                    }
                    off += 2;
                } else {
                    memcpy(&s->letters[off], letter, 1);
                    off += 1;
                }
            }
        }
        p += s->shown;
        if (s->shown < s->len) {
            if (check_code(*p) == 0) {
                if (s->garbled[s->at] != 0) {
                    memcpy(&s->letters[s->shown], D_00249F78, 2);
                } else {
                    memcpy(&s->letters[s->shown], p, 2);
                }
                s->shown += 2;
            } else {
                memcpy(&s->letters[s->shown], p, 1);
                s->shown += 1;
            }
            s->at++;
        }
    }
    switch (Menu_GetOpenPageNumber()) {
    case 0:
    case 3:
    case 4:
        if (ch == 0) {
            create_priority1_text_message_alpha(s->x, 0x140, 1, 0x14, s->buf, s->alpha);
        } else {
            create_priority1_text_message_alpha(s->x, 0x15A, 1, 0x14, s->buf, s->alpha);
        }
        break;
    case 1:
    case 2:
    case 5:
    case 6:
        break;
    }
    if (!(s->unk4 >= 0x1E) && D_0023BF78[ch] > 1) {
        SpeechNow *o = D_0075F0C4[ch][0];

        if (o != NULL && o->active != 0) {
            s->unk4 = 0;
        }
    }
}
