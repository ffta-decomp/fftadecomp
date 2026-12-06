#ifndef FFTA_LINK_PACKET_SEND_H
#define FFTA_LINK_PACKET_SEND_H

/* Queue the sixteen payload bytes for the GBA serial link. The transport
 * supplies the packet header and checksum. */
extern void func_08004EC8(const void *source);

#endif
