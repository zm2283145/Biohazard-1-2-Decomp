/* BOTH GAMES | game > talk > conditions > conditions_3.c */
/* GAME.BIN: first-half functions that behave like the original but do not match yet. Each is guarded by NON_MATCHING with what
   differs; the original assembly still builds. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "item.h"
#include "thing.h"
#include "options.h"
#include "game.h"

/* Reads a value through a call so the original's load order comes out (see the match notes).
   Both games. */
static inline s32 S32Val(s32 v) { return v; }

/* Adds the health step to a code: none below 2 percent, then 3, 6 or 9 up to 20, 50 and above.
   match: the early returns give the original's branch layout.
   File 1 only. */
static inline s32 AddHealthBand(s32 code, s32 pct) {
    if (pct < 2) {
        return code;
    }
    if (pct < 20) {
        return code + 3;
    }
    if (pct < 50) {
        return code + 6;
    }
    return code + 9;
}

/* Packs the actor's health band and a few flags into one code.
   File 1 only. */
s32 pack_actor_health_d14_and_hundred(DrawObjFull *o) {
    s32 code;
    s32 pct;

    pct = 100.0f * ((f32)o->hp / (f32)o->maxHp);
    if (FIELD(o, u16, CHR(0xD14)) < 400) {
        code = 0x100;
    } else if (FIELD(o, u16, CHR(0xD14)) < 600) {
        code = 0x101;
    } else {
        code = 0x102;
    }
    code = AddHealthBand(code, pct);
    if (o->status & 1) {
        code |= 0x10;
    } else if (o->status & 2) {
        code |= 0x20;
    }
    return code;
}

/* Packs the actor's health band and a few flags into one code (second variant).
   File 1 only. */
s32 pack_actor_health_d14_hundred(DrawObjFull *o) {
    s32 code;
    s32 pct;

    pct = 100.0f * ((f32)o->hp / (f32)o->maxHp);
    if (FIELD(o, u16, CHR(0xD14)) < 200) {
        code = 0x200;
    } else if (FIELD(o, u16, CHR(0xD14)) < 800) {
        code = 0x201;
    } else {
        code = 0x202;
    }
    code = AddHealthBand(code, pct);
    if (o->status & 1) {
        code |= 0x10;
    } else if (o->status & 2) {
        code |= 0x20;
    }
    return code;
}

/* Packs the actor's health band and a few flags into one code (third variant).
   File 1 only. */
s32 pack_actor_health_hundred(DrawObjFull *o) {
    s32 code;
    s32 pct;

    pct = 100.0f * ((f32)o->hp / (f32)o->maxHp);
    if (FIELD(o, u16, CHR(0xD14)) < 400) {
        code = 0x300;
    } else if (FIELD(o, u16, CHR(0xD14)) < 800) {
        code = 0x301;
    } else {
        code = 0x302;
    }
    code = AddHealthBand(code, pct);
    if (o->status & 1) {
        code |= 0x10;
    } else if (o->status & 2) {
        code |= 0x20;
    }
    return code;
}

#include "talkcond.h"
u8 Char_IsOutOfGame(DrawObjFull *p, s32 a);
extern DrawObjFull *gNpcList;

/* match: the second test reads c->not through an identity inline (S32Val): that gives the original's xor against zero and its two exits with filled delay slots.
   Both games. */
s32 func_005C7210(TalkCond *c) {
    DrawObjFull *p;

    for (p = gNpcList; p != NULL; p = p->next) {
        if (p->active != 0 && p->npcModel == c->arg) {
            if (Char_IsOutOfGame(p, 0)) {
                return c->not == 1;
            }
            return S32Val(c->not) == 0;
        }
    }
    return 0;
}
