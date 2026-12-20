/* FILE 1 ONLY | game > player > player_33_f1.c */
/* GAME.BIN (File 1 only): NPC script phases that hold one way of moving until a condition is met. */

#include "common.h"
#include "ver.h"
#include "thing.h"

typedef struct {
    u8 pad[CHR(0xFB7)];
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
} RandomView;

u16 random_number(s32 n);
void Npc_FindWantedTarget();
void pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(void *o, u8 kind);
void advance_class64_script_phase(Thing *t);

/* Keeps the place of the character the NPC found, starts way 0xC with one of four variants at random and, when that
   ends, tells the others and moves the script on.
   File 1 only. */
void start_random_motion_c_variant(Thing *t) {
    RandomView *v = (RandomView *)t;
    u8 phase = v->phase;
    switch (phase) {
    case 0:
        Npc_FindWantedTarget(t);
        if (v->other != NULL) {
            v->savedPos = *(Vec3 *)v->other->pos;
        }
        v->pick = (random_number(1) & 3) + 1;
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
        v->phase++;
        v->fcc = 1;
    case 2:
        if (v->fcc == 0) {
            pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(t, 1);
            advance_class64_script_phase(t);
        }
        break;
    }
}

f32 Char_GetDistance(Thing *o, f32 *pos);

/* Waits in way 9 until a character is within 300 units, then starts way 0xC toward it (variant 1) and goes back to
   waiting when that ends.
   File 1 only. */
void repeat_motion_c_variant_one_after_nearby_target_fcc_completion_candidate(Thing *t) {
    RandomView *v = (RandomView *)t;
    Thing *other;
    u8 phase = v->phase;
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
        Npc_FindWantedTarget(t);
        other = v->other;
        if (other != NULL && 300.0f > Char_GetDistance(t, other->pos)) {
            v->savedPos = *(Vec3 *)other->pos;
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
        v->phase++;
        v->fcc = 1;
    case 2:
        if (v->fcc == 0) {
            pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(t, 1);
            v->phase = 0;
        }
        break;
    }
}
