// cc: mwcps2-3.0b52-030722 -O3 -str readonly
/* FILE 2 ONLY | libraries > sony > netgui > copy in main > func_006288B0_f2.c */
/* Motion data: freeing all of it.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission):
   src/overlays/memorycard/func_006288B0.c. */

void func_001B1A60(void);
void release_extra_motion_stores(void);
void release_motion_store_pairs(void);
void release_scene_motion_resources(void);

/* Frees the characters' motions, the extra stores, the pairs of stores and the scene motions. */
// src: PES6 src/overlays/memorycard/func_006288B0.c func_006288B0
void release_all_motion_resources(void) {
    func_001B1A60();
    release_extra_motion_stores();
    release_motion_store_pairs();
    release_scene_motion_resources();
}
