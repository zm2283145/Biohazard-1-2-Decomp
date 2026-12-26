// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > door_slide_along_z_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* How a door of File 2 slides ahead. */

#include "common.h"
#include "door_slide_along_z_f2.h"

/* Slides a door along its own way ahead by its keys, with its sounds, leaves it where it ends, and frees itself.
   File 2 only. */
void task_slide_door_slot_along_z(DoorSlider *t) {
    DoorSlideCue **sched;
    DoorSlideCue *c;
    DoorSlideKey *k;
    DoorSlideCue *due;
    DoorMatrices *tab = &D_00470090;
    DoorOpener *o = t->owner;
    s32 i;
    s32 n;
    f32 val;

    switch (t->step) {
    case 0:
        t->frame = 0;
        t->key = 0;
        t->cue = 0;
        t->step++;
        *(DoorMatrix *)t->m = tab->start[t->id];
    case 1:
        n = D_003137AC[0] ? 2 : 1;
        sched = D_249F60[D_00472F10[t->id]];
        for (i = 0; i < n; i++) {
            f32 step[3];
            f32 local[3];
            k = &D_249F50[o->group + t->set * 2][t->key];
            val = (k[1].v0 - k[0].v0) * (t->frame - k[0].f0) / (k[1].f0 - k[0].f0);
            val += k[0].v0;
            *(DoorMatrix *)t->m = tab->start[t->id];
            local[1] = 0.0f;
            local[0] = 0.0f;
            local[2] = val;
            flvecApplyMat33(step, local, t->m[0]);
            t->m[3][0] += step[0];
            t->m[3][2] += step[2];
            c = sched[o->group + t->set * 2];
            if (c != 0 && t->cue != -1 && (due = &c[t->cue])->frame < t->frame) {
                request_bank2_sound_remapped(t->m[3], due->snd);
                if (due[1].frame == -1) {
                    t->cue = -1;
                } else {
                    t->cue++;
                }
            }
            t->frame++;
            if (k[1].f0 < t->frame) {
                t->key++;
                if (k[2].f0 == -1) {
                    t->step++;
                    break;
                }
            }
        }
        break;
    case 2:
        if (t->set == 0) {
            tab->rest[t->id] = *(DoorMatrix *)t->m;
        }
        Model_ClearSlotFlag(t->id);
        Task_Free(t);
        break;
    }
}
