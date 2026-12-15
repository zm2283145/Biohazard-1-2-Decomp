// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > not identified > obj_00145A80.gcc_11_f1.c */
/* Memory card library (libmc2): the card's layout.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_00145A80.gcc.c. */
#define func_00145DA8 _sceMcCoreGetCardSpec
#define func_00145E38 func_001865E0

int func_00145DA8(int dev, void *spec);

/* Reads the layout of the card in port dev into spec. */
// src: DMC3 src/lib/cri/adx/obj_00145A80.gcc.c func_00145E38
int func_00145E38(int dev, void *spec) {
    return func_00145DA8(dev, spec);
}
