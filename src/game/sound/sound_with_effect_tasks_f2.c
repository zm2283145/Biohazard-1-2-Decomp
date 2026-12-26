// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > sound > sound_with_effect_tasks_f2.c */
#define UPSTREAM_F2_PORT 1
/* How File 2 starts the sounds that wait for an effect. */

#include "common.h"
#include "sound_with_effect_tasks_f2.h"

/* Starts a task for each row of a table: a sound at a stage of an effect, or when it drops. A row of kind 0xFF ends it.
   Runs when Task_StartRoomSoundA, Task_StartRoomSoundB, Task_StartRoomSounds and 1 more call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Sound_StartEffectTasks(SoundRow *row) {
    SoundTask *t;

    while (row->kind != 0xFF) {
        switch (row->kind) {
        case 0:
            if ((t = (void *)func_00543600(1)) != NULL) {
                t->active = 1;
                t->type = 5;
                t->draw = NULL;
                t->owner = NULL;
                t->kind = row->kind;
                t->unk4 = row->a;
                t->unk5 = row->b;
                t->at = row->at.f;
                t->update = Task_SoundWhenEffectDrops;
            }
            row++;
            break;
        case 1:
            if ((t = (void *)func_00543600(1)) != NULL) {
                t->active = 1;
                t->type = 5;
                t->draw = NULL;
                t->owner = NULL;
                t->kind = row->kind;
                t->unk4 = row->a;
                t->unk5 = row->b;
                t->unkB = row->c;
                t->at = row->at.f;
                t->update = Task_SoundWhenSwingPasses;
            }
            row++;
            break;
        case 2:
            if ((t = (void *)func_00543600(1)) != NULL) {
                t->active = 1;
                t->type = 5;
                t->draw = NULL;
                t->owner = NULL;
                t->kind = row->kind;
                t->unk4 = row->a;
                t->unk5 = row->b;
                t->unkB = row->c;
                t->at = row->at.f;
                t->update = Task_SoundAtEffectSize;
            }
            row++;
            break;
        case 3:
            if ((t = (void *)func_00543600(1)) != NULL) {
                t->active = 1;
                t->type = 5;
                t->draw = NULL;
                t->owner = NULL;
                t->kind = row->kind;
                t->unk4 = row->a;
                t->unk5 = row->b;
                t->at = row->at.n;
                t->update = Task_SoundAtEffectStage;
            }
            row++;
            break;
        case 4:
            if ((t = (void *)func_00543600(1)) != NULL) {
                t->active = 1;
                t->type = 5;
                t->draw = NULL;
                t->owner = NULL;
                t->kind = row->kind;
                t->unk4 = row->a;
                t->unk5 = row->b;
                t->unkB = row->c;
                t->at = row->at.f;
                t->update = Task_SoundWhenSizePasses;
            }
            row++;
            break;
        }
    }
}
