/* BOTH GAMES | include > online > cnet_west.h */
#ifndef CNET_WEST_H
#define CNET_WEST_H
#if defined(VERSION_F2) && defined(NETFRONT_REGIONAL)
#define CNET_WEST_F2 1 /* the US and PAL builds of File 2 */
#endif
#if defined(VERSION_F1_US) || defined(CNET_WEST_F2)
#define CNET_WEST 1    /* the builds whose lobby client has the western work area */
#endif
#endif
