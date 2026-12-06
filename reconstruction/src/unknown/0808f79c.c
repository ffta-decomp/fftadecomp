#define ADDRESS_0200F458 0x0200f458
#define ADDRESS_0836D4B8 0x0836d4b8

#include "engine/tasks/task_tree.h"

typedef void (*ClearWorkBufferBytes)(void *, u32);


/* The byte extent is observed; the buffer's wider data model remains unknown. */
void *CreateManagedTaskWorkBuffer(void) __asm__("CoreConsumer_0008F79C");
void *CreateManagedTaskWorkBuffer(void)
{
    void *buffer = Allocate_08007138(*(void **)ADDRESS_0200F458, 364);
    (*(ClearWorkBufferBytes *)ADDRESS_0836D4B8)(buffer, 364);
    return buffer;
}
