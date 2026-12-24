/* BOTH GAMES | include > online_lobby_web_pages_pictures_decls.h */
#ifndef ONLINE_LOBBY_WEB_PAGES_PICTURES_DECLS_H
#define ONLINE_LOBBY_WEB_PAGES_PICTURES_DECLS_H

#include "common.h"

void Img_InitHeap(void);
s32 load_bmp_texture(u8 *bmp, s32 mode, u16 *w, u16 *h);
void load_browser_static_graphics(s32 mode);
void pool_free(s32 a0, s32 id);
void release_page_textures(void);
void request_page_images(void);

#endif
