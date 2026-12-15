/* FILE 2 ONLY | online > connection > network_wrapper_short_f2.c */
/* SUBMAIN.BIN, File 2: a short function of the network wrapper (no File 1 twin). */
int flPS2DmaWait();
int func_001B9140();
int flPS2DeleteAllVramList();

/* Waits for the DMA to end, runs func_001B9140(1) and empties the list of textures in video memory. */
void func_0034C200(void) {
    flPS2DmaWait();
    func_001B9140(1);
    flPS2DeleteAllVramList();
}
