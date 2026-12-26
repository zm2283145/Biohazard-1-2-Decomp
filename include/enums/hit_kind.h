/* BOTH GAMES | include > enums > hit_kind.h */
/* Made by tools/enums.py from config/enums/hit_kind.tsv:
   change that file and run the tool, not this header. */
#ifndef ENUMS_HIT_KIND_H
#define ENUMS_HIT_KIND_H

/* What an actor is registered as for the frame's pushing (HitEntry.kind). The actors' own update code registers
   them: Actor_QueueTagged for characters and NPCs, enqueue_work_pointer_with_tags2_7 for enemies. */
enum HitKind {
    HIT_KIND_CHARACTER = 1, /* include/hit_shapes.h: characters and NPCs register as 1 (Actor_QueueTagged) */
    HIT_KIND_ENEMY = 2 /* include/hit_shapes.h: enemies register as 2 (enqueue_work_pointer_with_tags2_7) */
};

#endif
