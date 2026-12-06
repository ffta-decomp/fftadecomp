typedef unsigned short u16;
extern void *GetPayload(void *) __asm__("RetailCall_08005bfc");
void RemainingCore48_00066018(void *object) {
 u16 *payload = GetPayload(object);
 payload[2] = 128;
}
