// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libvib > libvib.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/libvib.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

typedef unsigned char u_char;

typedef unsigned long u_long;

typedef struct {
	u_long size : 14;
	u_long type : 2;
	u_long f16 : 8;
	u_long f24 : 8;
} sceDbcCmd;

extern int sceDbcSendData2(int s, sceDbcCmd cmd, int *size, char *buf);

extern void *memcpy(void *d, const void *s, unsigned int n);

// src: SOCOM2 src/lib/sdk/libvib.c sceVibSetActParam
int sceVibSetActParam(int socket, int profile_size, u_char *profile, int data_size, u_char *data)  {
	sceDbcCmd cmd;
	int buf[12];
	int size;

	size = 40;
	cmd.size = 11;
	cmd.type = 1;
	cmd.f16 = 3;
	cmd.f24 = 1;
	buf[1] = data_size;
	memcpy((char *)&buf[2], data, data_size);
	buf[0] = profile_size;
	memcpy((char *)&buf[2] + data_size, profile, profile_size);
	return sceDbcSendData2(socket, cmd, &size, (char *)buf);
}
