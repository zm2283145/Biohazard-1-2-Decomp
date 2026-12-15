// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libusbkb > usbkb_7.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/usbkb/usbkb_7.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

typedef struct { char pad[0x10]; unsigned short s10; unsigned short buf[4]; char pad2[2]; int wr; int rd; int count; } Q223C00;

typedef struct { int f0; int f4; int f8; int fc; Q223C00 q; } E223C00;

extern E223C00* D_00322784;

// src: SYPHON src/lib/usbkb/usbkb_7.c pop_repbuf
int pop_repbuf(int i, unsigned short* out)  {
    Q223C00* q = &D_00322784[i].q;
    if (q->count <= 0) return -1;
    *out = q->buf[q->rd++];
    if (q->rd >= 4) q->rd = 0;
    q->count--;
    return 0;
}

typedef struct { int a,mode,table; char pad[44]; } Map3C68;

#if 0 /* merge_units */

extern Map3C68 *D_00322784;

#endif /* merge_units */
#define D_00322784 (*(Map3C68 **)&D_00322784) /* merge_units */

extern unsigned short sceUsbKbCnvRawCode(int,unsigned char,unsigned char,unsigned short);

// src: SYPHON src/lib/usbkb/usbkb_7.c cnv_keycode
int cnv_keycode(int map,unsigned char a,unsigned char b,int count,unsigned short *src,unsigned short *dst)
{
 Map3C68 *p=&D_00322784[map];
 int n=0,i;
 switch(p->mode){
 case 0:
  for(i=0;i<count && src[i];i++)dst[i]=src[i];
  n=i;break;
 case 1:
  for(i=0;i<count && src[i];i++)dst[i]=sceUsbKbCnvRawCode(p->table,a,b,src[i]);
  n=i;break;
 }
 return n;
}
#undef D_00322784 /* merge_units */
