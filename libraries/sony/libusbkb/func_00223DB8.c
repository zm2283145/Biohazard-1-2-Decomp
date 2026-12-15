// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libusbkb > func_00223DB8.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/usbkb/func_00223DB8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_004A4E50 Keycode_table_101
#define D_004A5250 Keycode_table_106
#define D_004A5650 Keycode_table_106_KANA
extern const unsigned short D_004A4E50[2][256],D_004A5250[2][256],D_004A5650[2][256];
extern int scePrintf(const char *,...);
extern unsigned short cnv_keypad(unsigned char,unsigned char);

extern char D_00238ED0[];
// src: SYPHON src/lib/usbkb/func_00223DB8.c sceUsbKbCnvRawCode
unsigned short sceUsbKbCnvRawCode(int type,int mods,int locks,unsigned short key) {
 int shift;
 const unsigned short *table=0,v;
 shift=(mods&0x22)!=0;
 switch(type){
 case 0:table=D_004A4E50[shift];break;
 case 1:table=D_004A5250[shift];break;
 case 2:table=D_004A5650[shift];break;
 default:scePrintf(D_00238ED0 /* "Arrangement error!\n" */);break;
 }
 if(!key)return 0;
 if(key>=256)return key;
 v=table[key];
 if(v==0x4000)v=cnv_keypad(locks,key);
 if(v==0x8000)v=key|0x8000;
 if((unsigned short)(v-'a')<26 && (locks&2))v-=32;
 if((unsigned short)(v-'A')<26 && (locks&2) && shift)v+=32;
 return v;
}

extern const unsigned short D_004A4E50[2][256];
extern const unsigned short D_004A5250[2][256];
extern const unsigned short D_004A5650[2][256];
