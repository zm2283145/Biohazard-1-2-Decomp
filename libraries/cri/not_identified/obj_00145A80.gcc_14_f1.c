// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > not identified > obj_00145A80.gcc_14_f1.c */
/* Memory card library (libmc2): reading a cluster.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_00145A80.gcc.c. */
#define func_00145DA8 read_libmc2_cluster_from_bulk_cache_or_scaled_backend
#define func_00145E38 delegate_libmc2_single_cluster_read_through_bulk_cache

int func_00145DA8(int dev, void *dst, int cluster);

/* Reads a cluster of the card in port dev, through the cache. The callers pass a count of 1, which is not used. */
// src: DMC3 src/lib/cri/adx/obj_00145A80.gcc.c func_00145E38
int func_00145E38(int dev, void *dst, int cluster, int count) {
    return func_00145DA8(dev, dst, cluster);
}
