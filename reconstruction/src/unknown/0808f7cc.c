#define ADDRESS_0200F458 0x0200f458
#define ADDRESS_0836D4B8 0x0836d4b8

#include "engine/tasks/task_tree.h"

typedef void (*ClearWorkBufferBytes)(void *, u32);


/* Reload the allocator after the callback, preserving callback-visible effects. */
void ReleaseManagedTaskWorkBuffer(void *buffer) __asm__("CoreConsumer_0008F7CC");
void ReleaseManagedTaskWorkBuffer(void *buffer)
{
    (*(ClearWorkBufferBytes *)ADDRESS_0836D4B8)(buffer, 364);
    Free_08007170(*(void **)ADDRESS_0200F458, buffer);
}
