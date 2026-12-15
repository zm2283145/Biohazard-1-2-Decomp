// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > not identified > obj_00145A80.gcc_13_f1.c */
/* Memory card library (libmc2): a new card.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_00145A80.gcc.c. */
#define func_00145DA8 _sceMcCoreCheckNewCard
#define func_00145E38 delegate_libmc2_card_device_status_query

int func_00145DA8(int dev);

/* Checks whether the card in port dev is a new one. */
// src: DMC3 src/lib/cri/adx/obj_00145A80.gcc.c func_00145E38
int func_00145E38(int dev) {
    return func_00145DA8(dev);
}
