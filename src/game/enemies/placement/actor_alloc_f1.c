/* FILE 1 ONLY | game > enemies > placement > actor_alloc_f1.c */
/* Allocating an enemy model node and loading its descriptor resources in File 1. */

#include "enemy_placement.h"

/* Allocates an enemy node for a cutscene or scripted prop, loads its textures and model, shows all of its parts, and
   starts the phase-fraction task for kind 0x1B. File 2 has its own copy in actor_alloc_f2.c.
   File 1 only. */
Thing *Enemy_AllocModelNode(u8 slot, u8 kind, s32 def, u8 form) {
    Thing *t;
    s32 i;

    if ((t = Enemy_Alloc(1)) == NULL) {
        return NULL;
    }
    t->active = 0;
    t->visible = 0;
    t->type = 2;
    t->kind = kind;
    t->modelSlot = slot;
    t->def = def & 0xFF;
    t->form = form;
    t->update = ScriptedEnemy_Update;
    t->draw = (void (*)(Enemy *))D_00341EB0;
    t->model = &D_0042A2C0[slot];
    t->moveScale = 1.0f;
    t->scale[0] = t->scale[1] = t->scale[2] = gThingKinds[t->kind].defs[t->form].scale;
    func_001D5100(t->form, t->modelSlot, t->kind, (u8)t->def);
    load_thing_slot_model(t->form, t->modelSlot, t->kind, (u8)t->def, 0);
    for (i = 0; i < t->model->nparts; i++) {
        t->partShown[i] = 1;
    }
    t->color[0] = 0xFF;
    t->color[1] = 0xFF;
    t->color[2] = 0xFF;
    t->color[3] = 0xFF;
    t->unk_CA0 = -1;
    t->unk_CA1 = 0xFF;
    t->model->unk1464 = NULL;
    t->model->unk1460 = NULL;
    if (Character_LoadDataBlock((DrawObjFull *)t, 2, t->kind) != 0) {
        func_00347580(t, t->modelSlot + 4);
    }
    switch (t->kind) {
    case 0x1B:
        create_callback_task(t, Leechman_UpdatePulses);
        break;
    }
    return t;
}
