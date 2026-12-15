// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libpad2 > scePad2GetButtonProfile.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/libpad2.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define data_001E0E58 pad2_info
#define func_001BDBD0 scePad2LinkDriver
#define func_001BDC90 scePad2GetSide2
#define func_001BDD58 scePad2SetButtonOrder

typedef unsigned char u_char;

typedef struct {
	int present;	/* 0x0 */
	int size;	/* 0x4: 1 (a bit, active low) or 8 (a byte, an analog value) */
	int byte;	/* 0x8 */
	int bit;	/* 0xC */
} PAD2BTN;

extern void *memcpy(void *d, const void *s, unsigned int n);

typedef struct {
	u_char b0, b1, b2, b3;	/* 0x00 */
	int f04;		/* 0x04 */
	u_char pad08[0x1C - 0x08];
	u_char f1c[32];		/* 0x1C: 0xFF when clear */
	u_char pad3c[0x7C - 0x3C];
	int count;		/* 0x7C: the frame it holds */
} PAD2BUF;

typedef struct {
	int state;		/* 0x000 */
	int open;		/* 0x004 */
	int f008;		/* 0x008 */
	int dep;		/* 0x00C: the socket, then its device number */
	PAD2BUF *buf;		/* 0x010 */
	u_char btn[40][16];	/* 0x014: PAD2BTN's, the profile's parse (0x1BDD58) */
	u_char pad294[820 - 0x294];
} PAD2PORT;

extern PAD2PORT data_001E0E58[16];

int scePad2GetState(int port);

int func_001BDBD0(int port);

PAD2BUF *func_001BDC90(int port);

int func_001BDD58(u_char *profile, PAD2BTN *btn);

// src: SOCOM2 src/lib/sdk/libpad2.c scePad2GetButtonProfile
int scePad2GetButtonProfile(int port, u_char *profile)  {
	PAD2BUF *b;

	scePad2GetState(port);
	if (data_001E0E58[port].open == 0 && func_001BDBD0(port) < 0)
		return -1;
	b = func_001BDC90(port);
	if (b->b3 && b->f1c) {
		memcpy(profile, b->f1c + b->b2, b->b3);
		func_001BDD58(b->f1c + b->b2, (PAD2BTN *)data_001E0E58[port].btn);
	}
	if (b->f04 == 0)
		return -1;
	return b->b3;
}

int scePad2GetState(int port);

int func_001BDBD0(int port);

PAD2BUF *func_001BDC90(int port);

int func_001BDD58(u_char *profile, PAD2BTN *btn);
