// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > sound > sound_at_effect_size_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's task that plays a sound by an effect's size. */

#include "common.h"
#include "sound_at_effect_size_f2.h"

/* Plays one of two sounds when an effect grows or shrinks past a size, in one of the three directions;
   Sound_StartEffectTasks starts it.
   Sound_StartEffectTasks hands it on to be run.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Task_SoundAtEffectSize(SizeSoundTask *t) {
    EffectSize *e;
    Vec3 at;

    switch (t->act[0]) {
    case 0:
        t->e = e = (EffectSize *)Effect_FindByKind(t->unk4);
        switch (t->act[3]) {
        case 0:
        case 1:
            t->last = e->x;
            break;
        case 2:
        case 3:
            t->last = e->y;
            break;
        case 4:
        case 5:
            t->last = e->z;
            break;
        }
        t->act[0]++;
    case 1:
        e = t->e;
        flmatGetTrans(&at, e->mtx);
        switch (t->act[3]) {
        case 0:
            if (e->x <= t->edge && !(t->last <= t->edge)) {
                request_bank2_sound_remapped(&at, t->unk5 + ((u16)random_number(1) & 1));
            }
            t->last = e->x;
            break;
        case 1:
            if (!(e->x < t->edge) && t->last < t->edge) {
                request_bank2_sound_remapped(&at, t->unk5 + ((u16)random_number(1) & 1));
            }
            t->last = e->x;
            break;
        case 2:
            if (e->y <= t->edge && !(t->last <= t->edge)) {
                request_bank2_sound_remapped(&at, t->unk5 + ((u16)random_number(1) & 1));
            }
            t->last = e->y;
            break;
        case 3:
            if (!(e->y < t->edge) && t->last < t->edge) {
                request_bank2_sound_remapped(&at, t->unk5 + ((u16)random_number(1) & 1));
            }
            t->last = e->y;
            break;
        case 4:
            if (e->z <= t->edge && !(t->last <= t->edge)) {
                request_bank2_sound_remapped(&at, t->unk5 + ((u16)random_number(1) & 1));
            }
            t->last = e->z;
            break;
        case 5:
            if (!(e->z < t->edge) && t->last < t->edge) {
                request_bank2_sound_remapped(&at, t->unk5 + ((u16)random_number(1) & 1));
            }
            t->last = e->z;
            break;
        }
        break;
    default:
        Task_Free(t);
        break;
    }
}

/* Makes one of two sounds each time one of four sizes of an effect passes an edge, on its way up or down.
   Sound_StartEffectTasks hands it on to be run.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Task_SoundWhenSizePasses(SizeSoundTask *t) {
    Obj250L *e;
    Vec3 at;

    switch (t->act[0]) {
    case 0:
        e = Effect_FindByKind(t->unk4);
        t->e = (EffectSize *)e;
        switch (t->act[3]) {
        case 0:
        case 1:
            t->last = e->unk214;
            break;
        case 2:
        case 3:
            t->last = e->unk_208;
            break;
        case 4:
        case 5:
            t->last = e->unk20C;
            break;
        case 6:
        case 7:
            t->last = e->unk210;
            break;
        }
        t->act[0]++;
    case 1:
        e = (Obj250L *)t->e;
        flmatGetTrans(&at, e->mtx);
        switch (t->act[3]) {
        case 0:
            if (e->unk214 <= t->edge && !(t->last <= t->edge)) {
                request_bank2_sound_remapped(&at, t->unk5 + ((u16)random_number(1) & 1));
            }
            t->last = e->unk214;
            break;
        case 1:
            if (!(e->unk214 < t->edge) && t->last < t->edge) {
                request_bank2_sound_remapped(&at, t->unk5 + ((u16)random_number(1) & 1));
            }
            t->last = e->unk214;
            break;
        case 2:
            if (e->unk_208 <= t->edge && !(t->last <= t->edge)) {
                request_bank2_sound_remapped(&at, t->unk5 + ((u16)random_number(1) & 1));
            }
            t->last = e->unk_208;
            break;
        case 3:
            if (!(e->unk_208 < t->edge) && t->last < t->edge) {
                request_bank2_sound_remapped(&at, t->unk5 + ((u16)random_number(1) & 1));
            }
            t->last = e->unk_208;
            break;
        case 4:
            if (e->unk20C <= t->edge && !(t->last <= t->edge)) {
                request_bank2_sound_remapped(&at, t->unk5 + ((u16)random_number(1) & 1));
            }
            t->last = e->unk20C;
            break;
        case 5:
            if (!(e->unk20C < t->edge) && t->last < t->edge) {
                request_bank2_sound_remapped(&at, t->unk5 + ((u16)random_number(1) & 1));
            }
            t->last = e->unk20C;
            break;
        case 6:
            if (e->unk210 <= t->edge && !(t->last <= t->edge)) {
                request_bank2_sound_remapped(&at, t->unk5 + ((u16)random_number(1) & 1));
            }
            t->last = e->unk210;
            break;
        case 7:
            if (!(e->unk210 < t->edge) && t->last < t->edge) {
                request_bank2_sound_remapped(&at, t->unk5 + ((u16)random_number(1) & 1));
            }
            t->last = e->unk210;
            break;
        }
        break;
    default:
        Task_Free(t);
        break;
    }
}
