/* FILE 2 ONLY | game > player > struggle > struggle_f2.c */
/* Breaking free of a grab (button mashing). */

#include "common.h"
#include "actor_f2.h"
#include "effect.h"
#include "job.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
#include "model.h"

#define ENTER_ACTION_ONE(o, kind) \
    (o)->act[0] = 1; \
    (o)->act[1] = (kind); \
    (o)->act[2] = 0; \
    (o)->act[3] = 0
extern s8 D_006E7840[];
extern s8 D_00728FF8[];
extern u8 gOptionsHalfRate[];
extern s8 D_00729018[];
extern s8 D_00729028[];
extern s8 D_00729058[];

void Char_SaveStart(DrawObjFull *o);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
void Char_RunAction(DrawObjFull *o);
s8 reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(DrawObjFull *o);
extern s8 D_00729008[];

s8 D_00729000[16] = {
    30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30,
};

s8 D_00729010[16] = {
    30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30,
};

s8 D_00729020[16] = {
    30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30,
};

s8 D_00729030[16] = {
    30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30,
};

s8 D_00729040[16] = {
    30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30,
};

s8 D_00729050[32] = {
    30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30,
    30, 30, 30, 30, 30, 30, 30, 30, 0,  0,  0,  0,  0,  0,  0,  0,
};

/* Returns 0.
   File 2 only. */
s32 func_00567830(void) {
    return 0;
}

/* Returns 0.
   File 2 only. */
s32 func_00568030(void) {
    return 0;
}

/* Steps the gauge unkCDD of a struggling actor: set from a table by character at step 0, counted down at steps 2 to 4
   (at 4, with the gauge empty and health above 1, on to step 5 and returns 1), and at step 7 back to the
   standing action once both end bits of unkCE2 are set (returns 1).
   File 2 only. */
s32 func_00568080(DrawObjFull *o) {
    u8 flags;

    switch (o->act[2]) {
    case 0:
        o->flags &= ~0x800000;
        o->unkCDD = D_006E7840[o->character];
        if (o->hp == 1) {
            o->flags |= 0x200;
        } else {
            o->flags &= ~0x200;
        }
        break;
    case 2:
    case 3:
        reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o);
        break;
    case 4:
        if (!(o->flags & 0x200)) {
            if (reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o) <= 0) {
                if (o->hp > 1) {
                    o->act[2] = 5;
                    serialize_actor_state_message_candidate(o, 1);
                    return 1;
                }
            }
        }
        break;
    case 7:
        flags = o->motionPassed;
        if ((flags & 0x80) && (flags & 0x40)) {
            o->unk31[1] = gOptionsHalfRate[0] ? 0x1E : 0x3C;
            o->motionPassed |= 0x20;
            ENTER_ACTION_ONE(o, 0);
            Char_SaveStart(o);
            Char_RunAction(o);
            return 1;
        }
        break;
    }
    return 0;
}

/* Steps the gauge unkCDD of a struggling actor: set from a table by character at step 0, counted down at steps 2 to 4
   (at 4, with the gauge empty and health above 1, on to step 5 and returns 1), and at step 8 back to the
   standing action once both end bits of unkCE2 are set (returns 1).
   File 2 only. */
s32 func_00568830(DrawObjFull *o) {
    u8 flags;

    switch (o->act[2]) {
    case 0:
        o->flags &= ~0x800000;
        o->unkCDD = D_00728FF8[o->character];
        if (o->hp == 1) {
            o->flags |= 0x200;
        } else {
            o->flags &= ~0x200;
        }
        break;
    case 2:
    case 3:
        reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o);
        break;
    case 4:
        if (!(o->flags & 0x200)) {
            if (reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o) <= 0) {
                if (o->hp > 1) {
                    o->act[2] = 5;
                    serialize_actor_state_message_candidate(o, 1);
                    return 1;
                }
            }
        }
        break;
    case 8:
        flags = o->motionPassed;
        if ((flags & 0x80) && (flags & 0x40)) {
            o->unk31[1] = gOptionsHalfRate[0] ? 0x1E : 0x3C;
            o->motionPassed |= 0x20;
            ENTER_ACTION_ONE(o, 0);
            Char_SaveStart(o);
            Char_RunAction(o);
            return 1;
        }
        break;
    }
    return 0;
}

/* Steps the gauge unkCDD of a struggling actor: set from a table by character at step 0, counted down at steps 2 to 4
   (at 4, with the gauge empty and health above 1, on to step 5 and returns 1), and at step 7 back to the
   standing action once both end bits of unkCE2 are set (returns 1).
   File 2 only. */
s32 func_005689B0(DrawObjFull *o) {
    u8 flags;

    switch (o->act[2]) {
    case 0:
        o->flags &= ~0x800000;
        o->unkCDD = D_00729000[o->character];
        if (o->hp == 1) {
            o->flags |= 0x200;
        } else {
            o->flags &= ~0x200;
        }
        break;
    case 2:
    case 3:
        reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o);
        break;
    case 4:
        if (!(o->flags & 0x200)) {
            if (reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o) <= 0) {
                if (o->hp > 1) {
                    o->act[2] = 5;
                    serialize_actor_state_message_candidate(o, 1);
                    return 1;
                }
            }
        }
        break;
    case 7:
        flags = o->motionPassed;
        if ((flags & 0x80) && (flags & 0x40)) {
            o->unk31[1] = gOptionsHalfRate[0] ? 0x1E : 0x3C;
            o->motionPassed |= 0x20;
            ENTER_ACTION_ONE(o, 0);
            Char_SaveStart(o);
            Char_RunAction(o);
            return 1;
        }
        break;
    }
    return 0;
}

/* The button mashing of a held character: step 0 sets the count unkCDD from D_00729008 by character and marks one with
   1 health left (flag 0x200), steps 3 and 4 take its presses off, and at 0 step 4 goes on to step 5 unless it has 1
   health left.
   File 2 only. */
s32 func_00568B30(DrawObjFull *t) {
    switch (t->act[2]) {
    case 0:
        t->flags &= 0xFF7FFFFF;
        t->unkCDD = D_00729008[t->character];
        if (t->hp == 1) {
            t->flags |= 0x200;
        } else {
            t->flags &= ~0x200;
        }
        break;
    case 3:
        reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(t);
        break;
    case 4:
        if (!((u32)t->flags & 0x200)) {
            if (reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(t) <= 0) {
                if (t->hp > 1) {
                    t->act[2] = 5;
                    serialize_actor_state_message_candidate(t, 1);
                }
            }
        }
        break;
    }
    return 0;
}

/* The button mashing of a held character: step 0 sets the count unkCDD from D_00729010 by character and marks one with
   1 health left (flag 0x200), steps 3 and 4 take its presses off, and at 0 step 4 goes on to step 5 unless it has 1
   health left.
   File 2 only. */
s32 func_00568C40(DrawObjFull *t) {
    switch (t->act[2]) {
    case 0:
        t->flags &= 0xFF7FFFFF;
        t->unkCDD = D_00729010[t->character];
        if (t->hp == 1) {
            t->flags |= 0x200;
        } else {
            t->flags &= ~0x200;
        }
        break;
    case 3:
        reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(t);
        break;
    case 4:
        if (!((u32)t->flags & 0x200)) {
            if (reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(t) <= 0) {
                if (t->hp > 1) {
                    t->act[2] = 5;
                    serialize_actor_state_message_candidate(t, 1);
                }
            }
        }
        break;
    }
    return 0;
}

/* Steps the gauge unkCDD of a struggling actor: set from a table by character at step 0, counted down at steps 2 to 4
   (at 4, with the gauge empty and health above 1, on to step 5 and returns 1).
   File 2 only. */
s32 func_00568D50(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->flags &= ~0x800000;
        o->unkCDD = D_00729018[o->character];
        if (o->hp == 1) {
            o->flags |= 0x200;
        } else {
            o->flags &= ~0x200;
        }
        break;
    case 2:
    case 3:
        reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o);
        break;
    case 4:
        if (!(o->flags & 0x200)) {
            if (reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o) <= 0) {
                if (o->hp > 1) {
                    o->act[2] = 5;
                    serialize_actor_state_message_candidate(o, 1);
                    return 1;
                }
            }
        }
        break;
    }
    return 0;
}

/* At step 0 sets the actor's gauge unkCDD from a table by character and notes whether its health is 1.
   File 2 only. */
s32 func_00568E70(DrawObjFull *o) {
    /* match: a one-case switch gives the original's beq-over-jump layout; an if gives a short branch. */
    switch (o->act[2]) {
    case 0:
        o->flags &= ~0x800000;
        o->unkCDD = D_00729020[o->character];
        if (o->hp == 1) {
            o->flags |= 0x200;
        } else {
            o->flags &= ~0x200;
        }
        break;
    }
    return 0;
}

/* Steps the gauge unkCDD of a struggling actor: set from a table by character at step 0, counted down at steps 2 to 4
   (at 4, with the gauge empty and health above 1, on to step 5 and returns 1).
   File 2 only. */
s32 func_00568EF0(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->flags &= ~0x800000;
        o->unkCDD = D_00729028[o->character];
        if (o->hp == 1) {
            o->flags |= 0x200;
        } else {
            o->flags &= ~0x200;
        }
        break;
    case 2:
    case 3:
        reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o);
        break;
    case 4:
        if (!(o->flags & 0x200)) {
            if (reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o) <= 0) {
                if (o->hp > 1) {
                    o->act[2] = 5;
                    serialize_actor_state_message_candidate(o, 1);
                    return 1;
                }
            }
        }
        break;
    }
    return 0;
}

/* Steps the gauge unkCDD of a struggling actor: set from a table by character at step 0, counted down at steps 2 to 4
   (at 4, with the gauge empty and health above 1, on to step 5 and returns 1).
   File 2 only. */
s32 func_00569010(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->flags &= ~0x800000;
        o->unkCDD = D_00729030[o->character];
        if (o->hp == 1) {
            o->flags |= 0x200;
        } else {
            o->flags &= ~0x200;
        }
        break;
    case 2:
    case 3:
        reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o);
        break;
    case 4:
        if (!(o->flags & 0x200)) {
            if (reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o) <= 0) {
                if (o->hp > 1) {
                    o->act[2] = 5;
                    serialize_actor_state_message_candidate(o, 1);
                    return 1;
                }
            }
        }
        break;
    }
    return 0;
}

/* Steps the gauge unkCDD of a struggling actor: set from a table by character at step 0, counted down at steps 2 to 4
   (at 4, with the gauge empty and health above 1, on to step 5 and returns 1), and at step 6 back to the
   standing action once both end bits of unkCE2 are set (returns 1).
   File 2 only. */
s32 func_00569130(DrawObjFull *o) {
    u8 flags;

    switch (o->act[2]) {
    case 0:
        o->flags &= ~0x800000;
        o->unkCDD = D_00729040[o->character];
        if (o->hp == 1) {
            o->flags |= 0x200;
        } else {
            o->flags &= ~0x200;
        }
        break;
    case 2:
    case 3:
        reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o);
        break;
    case 4:
        if (!(o->flags & 0x200)) {
            if (reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o) <= 0) {
                if (o->hp > 1) {
                    o->act[2] = 5;
                    serialize_actor_state_message_candidate(o, 1);
                    return 1;
                }
            }
        }
        break;
    case 6:
        flags = o->motionPassed;
        if ((flags & 0x80) && (flags & 0x40)) {
            o->unk31[1] = gOptionsHalfRate[0] ? 0x1E : 0x3C;
            o->motionPassed |= 0x20;
            ENTER_ACTION_ONE(o, 0);
            Char_SaveStart(o);
            Char_RunAction(o);
            return 1;
        }
        break;
    }
    return 0;
}

/* The button mashing of a held character: step 0 sets the count unkCDD from D_00729050 by character, steps 2 and 3 take
   its presses off and, at 0, go on to step 0xA when it has more than 1 health left.
   File 2 only. */
s32 func_00569450(DrawObjFull *t) {
    switch (t->act[2]) {
    case 0:
        t->flags &= 0xFF7FFFFF;
        t->unkCDD = D_00729050[t->character];
        break;
    case 2:
    case 3:
        if (reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(t) <= 0) {
            switch (t->act[2]) {
            case 2:
            case 3:
                if (t->hp > 1) {
                    t->act[2] = 0xA;
                    serialize_actor_state_message_candidate(t, 1);
                }
                break;
            }
        }
        break;
    }
    return 0;
}

/* Steps the gauge unkCDD of a struggling actor: set from a table by character at step 0, counted down at steps 2 to 4
   (at 4, with the gauge empty and health above 1, on to step 5 and returns 1).
   File 2 only. */
s32 func_00569530(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->flags &= ~0x800000;
        o->unkCDD = D_00729058[o->character];
        if (o->hp == 1) {
            o->flags |= 0x200;
        } else {
            o->flags &= ~0x200;
        }
        break;
    case 2:
    case 3:
        reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o);
        break;
    case 4:
        if (!(o->flags & 0x200)) {
            if (reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o) <= 0) {
                if (o->hp > 1) {
                    o->act[2] = 5;
                    serialize_actor_state_message_candidate(o, 1);
                    return 1;
                }
            }
        }
        break;
    }
    return 0;
}
