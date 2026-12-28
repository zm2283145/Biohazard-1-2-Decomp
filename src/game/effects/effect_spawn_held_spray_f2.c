// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > effects > effect_spawn_held_spray_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* The spray of a weapon that is held down in File 2. */

#include "common.h"
#include "effect_spawn_held_spray_f2.h"

EffectPick D_00715B80[8] = {
    {0x13, 0}, {0x13, 1}, {0x13, 2}, {0x0A, 0}, {0x0D, 0}, {0x0D, 1}, {0x0D, 2}, {0x0D, 3},
};

/* Makes the spray of a weapon that is held down. Only one runs for an owner unless the top bit of `opt` is set.
   File 2 only. */
s32 Effect_SpawnHeldSpray(void *owner, Mat44 *m, Vec3 *pos, s32 row, u32 opt) {
    void *def[2];
    void *head;
    void *parts;
    u32 many;
    u32 id;
    u32 step;
    Obj250L *p;

    if (owner == NULL) {
        return;
    }
    many = opt & 0x80000000;
    if (many == 0) {
        p = gRenderWorkHead;
        if (p != NULL) {
            do {
                if (p->kind == 9 && p->unk5 == 0 && p->target == owner) {
                    return;
                }
                p = p->next;
            } while (p != NULL);
        }
    }
    step = opt & 0x7FFFFFFF;
    id = D_00715B80[row + step].id;
    if ((p = Effect_AllocForId(id)) != NULL) {
        p->kind = 9;
        p->unk5 = many != 0;
        Effect_SelectVariant(p, id, D_00715B80[row + step].variant);
        if ((u16)p->unk206 <= 0xFE) {
            Effect_FindDefinition(p, def, (u16)p->unk206);
            head = def[0];
            parts = def[1];
            p->update = Effect_UpdateHeldSpray;
            p->unk4 = row;
            p->draw = Effect_DrawQueuedPart;
            p->timer0 = opt & 0x7FFFFFFF;
            *(Vec3 *)p->ofs = *pos;
            p->mtx = NULL;
            if (m != NULL) {
                flmatCopy(&p->mtxCopy, m);
                p->mtx = &p->mtxCopy;
            }
            p->target = owner;
            p->flags = 0x1A193;
            Effect_InitParts(p, head, parts, gEffectMasks[id]);
        } else {
            Effect_Free(p);
        }
    }
}
