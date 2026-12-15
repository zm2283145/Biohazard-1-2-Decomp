// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libkernl > deci2_f1.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/deci2.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

typedef unsigned int u_int;

extern int Deci2Call(int request, u_int *param);

/* Makes the kernel's DECI2 call -7 for a socket and destination: the send request of the interrupt-side ("Ex")
   interface. */
// src: SOCOM2 src/lib/sdk/deci2.c sceDeci2ExReqSend
int sceDeci2ExReqSend(int s, char dest)  {
	u_int arg[2];

	arg[0] = s;
	arg[1] = dest;
	return Deci2Call(-7, arg);
}
