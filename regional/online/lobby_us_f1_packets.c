/* US File 1 lobby client: the packet writers of the Japanese lobby protocol.

   The US disc talks to a different service through a library in the main executable, so nothing is sent with these
   any more. The functions are still there and still called by the code kept from the Japanese game, but each one is
   empty. The Japanese bodies are in src/online/lobby/talking_to_the_server/cnlbsh.c and lobby_net.c. */
#include "common.h"

/* Reads the server's message from the received packet. Japanese game only: does nothing here. */
void __cnet_Recv_ServerMessage(void) {
}

/* Starts a packet. Does nothing here but hand the command back. */
int SetSendCommand(void *w, int cmd) {
    return cmd;
}

/* Starts a packet with a raw command code. Does nothing here. */
void Mcs_SetSendCommand(void *w, int code) {
}

/* Sets the packet's category. Does nothing here. */
void SetSendCategory(void *w, int v) {
}

/* Writes the packet's length into its header. Does nothing here. */
void SetSendCommandLen(void *w) {
}

/* Appends a byte to the packet. Does nothing here. */
void SetSendData8(void *w, int v) {
}

/* Appends a 16-bit value to the packet. Does nothing here. */
void SetSendData16(void *w, int v) {
}

/* Appends a 32-bit value to the packet. Does nothing here. */
void SetSendData32(void *w, u32 v) {
}

/* Appends bytes to the packet. Does nothing here. */
void SetSendStringData(void *w, void *src, int len) {
}

/* Appends an encoded string to the packet. Does nothing here. */
void SetSendStringData2(void *w, char *src, int len) {
}

/* Appends an encoded string to the packet. Does nothing here. */
void SetSendEncodeStringData(void *w, char *src, int len) {
}

/* Sends the packet. Does nothing here. */
void Write_Socket(void *w) {
}
