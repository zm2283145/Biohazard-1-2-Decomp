// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > sony > not identified > thread_f2.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/thread.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define iRotateThreadReadyQueue enqueue_deferred_ready_queue_rotation_for_priority_below_128

typedef unsigned int u_int;

typedef unsigned char u_char;

extern struct topArg {
	int requestOut;
	int requestIn;
	struct {
		u_char mode;		 
		u_char data;
	} request[512];
};

extern int iSignalSema(int);

extern int topId;

extern int topSema;

extern struct topArg topArg;

/* Rotates the ready queue of a priority from an interrupt handler, by leaving a request to the library's top
   thread; returns the priority, or -1 when it is out of range or there is no such thread. */
// src: SOCOM2 src/lib/sdk/thread.c iRotateThreadReadyQueue
int iRotateThreadReadyQueue(int prio)  {
	int i;

	if ((u_int)prio >= 128 || topId == 0)
		return -1;
	i = topArg.requestIn & 0x1FF;
	topArg.requestIn = i + 1;
	topArg.request[i].mode = 1;
	topArg.request[i].data = prio;
	iSignalSema(topSema);
	return prio;
}
