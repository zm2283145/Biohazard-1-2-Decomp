/* FILE 2 ONLY | online > connection > network_wrapper_short_f2.c */
/* SUBMAIN.BIN, File 2: one short function. Its place in the network wrapper comes from its address only: it waits
   for the DMA and clears video memory lists, and nothing in the code ties it to the network. */
int flPS2DmaWait();
void Frame_RunSystemFrames();
int flPS2DeleteAllVramList();

/* flush_dma_and_frames: flush DMA copy and frames.
   Waits for the DMA to end, runs Frame_RunSystemFrames(1) and empties the list of textures in video memory.
   File 2 only. */
void flush_dma_and_frames(void) {
    flPS2DmaWait();
    Frame_RunSystemFrames(1);
    flPS2DeleteAllVramList();
}
