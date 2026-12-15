// cc: mwcps2-3.0b52-030722 -O3 -str readonly
/* FILE 2 ONLY | libraries > sony > netgui > copy in main > func_006288B0_2_f2.c */
/* Scene data: freeing the models and motions.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission):
   src/overlays/memorycard/func_006288B0.c. */

void func_001CFC50(void);
void release_cached_models(void);
void release_all_motion_resources(void);
void release_all_motion_cache_tokens(void);

/* Frees the entries of the resource table, the cached models, all motions and the motion cache entries. */
// src: PES6 src/overlays/memorycard/func_006288B0.c func_006288B0
void release_scene_model_motion_caches_and_mode3_service_candidate(void) {
    func_001CFC50();
    release_cached_models();
    release_all_motion_resources();
    release_all_motion_cache_tokens();
}
