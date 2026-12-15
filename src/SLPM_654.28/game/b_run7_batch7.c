/* GAME.BIN (File 1 only) */

#include "common.h"
#include "ver.h"
#include "thing.h"

typedef struct {
    u8 pad[0xBA0];
    s32 bits;        /* 0xBA0 */
    u8 padBA4[0xBB4 - 0xBA4];
    u16 unkBB4;
    u8 padBB6[0xFB7 - 0xBB6];
    u8 mode;
    s8 sub;
    u8 padFB9[0xFCC - 0xFB9];
    s8 fcc;
    u8 padFCD[0xFD2 - 0xFCD];
    u8 phase;
    u8 padFD3;
    s16 request;     /* 0xFD4 */
    u8 padFD6[0x1155 - 0xFD6];
    s8 flag1155;
} ScenarioView;

void tick_actor_scenario_1c_repeated_numeric(Thing *t) {
    ScenarioView *v = (ScenarioView *)t;
    u8 phase;

    phase = v->phase;
    switch (phase) {
    case 0:
        v->request = 0x64D;
        v->flag1155 = 1;
        v->fcc = 1;
        v->mode = 0xFF;
        if (!(v->bits & 0x80000)) {
            if (v->mode != 8) {
                t->act[0] = 0;
                t->act[1] = 0;
                t->act[2] = 0;
                t->act[3] = 0;
                v->sub = 0;
            }
            v->mode = 8;
            t->visible = 1;
        }
        v->phase = v->phase + 1;
        break;
    case 1:
        if (*(s32 *)0x48AD94 & 0x80) {
            v->phase = phase + 1;
        }
        if (v->fcc == 0) {
            v->request = 0x64D;
            v->flag1155 = 1;
            v->fcc = 1;
            v->mode = 0xFF;
            if (!(v->bits & 0x80000)) {
                if (v->mode != 8) {
                    t->act[0] = 0;
                    t->act[1] = 0;
                    t->act[2] = 0;
                    t->act[3] = 0;
                    v->sub = 0;
                }
                v->mode = 8;
                t->visible = 1;
            }
        }
        break;
    case 2:
        break;
    }
}

typedef struct {
    u8 pad[0xFB7];
    u8 mode;
    s8 sub;
    u8 padFB9[0xFCC - 0xFB9];
    s8 fcc;
    u8 padFCD[0xFD2 - 0xFCD];
    u8 phase;
    u8 padFD3[0xFDC - 0xFD3];
    Vec3 savedPos;   /* 0xFDC */
    u8 padFE8[0x1024 - 0xFE8];
    Thing *other;    /* 0x1024 */
    u8 pad1028[0x113C - 0x1028];
    s8 pick;         /* 0x113C */
} RandomView;

u16 func_001ADEF0(s32 n);
void func_005F3C90(Thing *t);
void pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(void *o, u8 kind);
void advance_class64_script_phase(Thing *t);

void start_random_motion_c_variant(Thing *t) {
    RandomView *v = (RandomView *)t;
    u8 phase;

    phase = v->phase;
    switch (phase) {
    case 0:
        func_005F3C90(t);
        if (v->other != NULL) {
            v->savedPos = *(Vec3 *)&v->other->pos[0];
        }
        v->pick = (func_001ADEF0(1) & 3) + 1;
        if (v->mode != 0xC) {
            t->act[0] = 2;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            v->sub = 0;
        }
        t->visible = 1;
        v->mode = 0xC;
        v->phase = 2;
        v->fcc = 1;
        break;
    case 1:
        if (v->mode != 0xC) {
            t->act[0] = 2;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            v->sub = 0;
        }
        t->visible = 1;
        v->mode = 0xC;
        v->phase = v->phase + 1;
        v->fcc = 1;
    case 2:
        if (v->fcc == 0) {
            pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(t, 1);
            advance_class64_script_phase(t);
        }
        break;
    }
}

typedef struct {
    u8 pad[0xFB7];
    u8 mode;
    s8 sub;
    u8 padFB9[0xFCC - 0xFB9];
    s8 fcc;
    s8 stage;        /* 0xFCD */
    u8 padFCE[0xFD2 - 0xFCE];
    u8 phase;
    u8 padFD3[0xFDC - 0xFD3];
    Vec3 savedPos;   /* 0xFDC */
    u8 padFE8[0x1024 - 0xFE8];
    Thing *other;    /* 0x1024 */
    u8 pad1028[0x113C - 0x1028];
    s8 pick;         /* 0x113C */
} RepeatView;

f32 Char_GetDistance(Thing *o, f32 *pos);

/* Starts motion 9, then repeats motion 0xC once a target is within 300 units. */
void repeat_motion_c_variant_one_after_nearby_target_fcc_completion_candidate(Thing *t) {
    RepeatView *v = (RepeatView *)t;
    Thing *other;
    u8 phase;

    phase = v->phase;
    switch (phase) {
    case 0:
        if (v->mode != 9) {
            t->act[0] = 2;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            v->sub = 0;
        }
        t->visible = 1;
        v->mode = 9;
        v->stage = 8;
        func_005F3C90(t);
        other = v->other;
        if (other != NULL && 300.0f > Char_GetDistance(t, (f32 *)&other->pos[0])) {
            v->savedPos = *(Vec3 *)&other->pos[0];
            v->pick = 1;
            if (v->mode != 0xC) {
                t->act[0] = 2;
                t->act[1] = 0;
                t->act[2] = 0;
                t->act[3] = 0;
                v->sub = 0;
            }
            t->visible = 1;
            v->mode = 0xC;
            v->phase = 2;
            v->fcc = 1;
        }
        break;
    case 1:
        if (v->mode != 0xC) {
            t->act[0] = 2;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            v->sub = 0;
        }
        t->visible = 1;
        v->mode = 0xC;
        v->phase = v->phase + 1;
        v->fcc = 1;
    case 2:
        if (v->fcc == 0) {
            pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(t, 1);
            v->phase = 0;
        }
        break;
    }
}
