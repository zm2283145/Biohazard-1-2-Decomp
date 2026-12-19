/* FILE 2 ONLY | online > game session > keeping players in step > item_remove_message_f2.c */
/* GAME.BIN, File 2: the network messages of the actors, both ways, and a few effect jobs. */
#include "common.h"
#include "ver.h"
#include "actor_f2.h"
#include "object.h"
#include "gamedecl.h"

/* A job that removes an item: the flag bit number at 0x60, the item at 0x68 and the player at 0x100. */
typedef struct {
    u8 pad00[0x60];
    u32 flagBit; /* 0x60 */
    u8 pad64[4];
    u16 item; /* 0x68 */
    u8 pad6A[0x100 - 0x6A];
    u8 player; /* 0x100 */
} ItemJob;
extern DrawObjFull gPlayers[];
extern u32 D_0048AC10[];
void Job_Clear(void *j);
void destroy_first_matching_inventory_content(DrawObjFull *rec, s32 id);

/* Removes the item the job names from its player's inventory, raises the flag the job's first value names, then ends
   the job.
   File 2 only. */
void func_006E71D0(ItemJob *job) {
    u32 id;

    destroy_first_matching_inventory_content(&gPlayers[job->player], job->item);
    id = job->flagBit;
    D_0048AC10[id >> 5] |= 1 << (id & 0x1F);
    Job_Clear(job);
}
