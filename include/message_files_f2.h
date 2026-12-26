/* FILE 2 ONLY | include > message_files_f2.h */
#ifndef MESSAGE_FILES_F2_H
#define MESSAGE_FILES_F2_H

#include "common.h"
#include "inventory_ui_screen.h"
#include "map_view.h"

/* What is read from a map file on top of the map itself: where its three parts are, from its start. */
typedef struct {
    s32 mapSize;        /* 0x00 */
    s32 map;            /* 0x04 */
    s32 seen;           /* 0x08: 0x80 bytes */
    s32 records;        /* 0x0C: 0x200 bytes of position records */
} SavedMapHead;

/* A message on screen, as far as its text. */
typedef struct {
    u8 unk0[0x28];
    char text[1];       /* 0x28 */
} ShownMessage;

extern s8 D_48BF88[];                   /* not 0 while the screen fades */
extern UiScreen *D_0023BFBC;
extern MapView *gMapDefinition;
extern u8 *gMapData[];
extern u8 *D_00767018[];
extern u8 gPositionRecords[];
extern s32 D_0076A710[];                /* where the item pictures go in memory */
extern s32 D_0076A6B8[];                /* not 0 once the file texts are loaded */
extern u8 *D_0024B224;                  /* the file texts: a chain, each file starting with the next one's offset */
extern u8 gMapScreen[];
extern u8 gOpenMenuPage[];
extern u8 D_00723F9E[];                 /* the part of the first page that is open */
extern s32 D_00361820[];                /* the event flag the message is about */
extern u8 gEventFlagOwners[];

s32 start_screen_data_load(s32 mode);
s32 setup_image_packet_buffers(s32 a, s32 buf, s32 count, s32 tbp);
s32 setup_file_image_packet_buffers(s32 a, s32 buf, s32 b, s32 tbp);
void decode_ff_xor_message_string();
void decode_message_text_range();
s32 measure_text_width();
char *strchr(const char *s, s32 c);
char *strcpy(char *d, const char *s);
void *memset(void *p, s32 c, u32 n);

void load_item_message_files(s32 which);
s32 Item_ReservePictureBuffers(void);
void func_006AB0C0();
void set_window_text_en();
s32 Menu_GetOpenPageNumber(void);
s32 FileReader_Open(s32 n);

#endif
