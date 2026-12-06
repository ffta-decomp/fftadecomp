extern void ReleaseManagedTaskWorkBuffer(void *buffer);

void ReleaseNullableManagedWorkBuffer(void **buffer_cell) __asm__("CoreDependency29_000247FC");
void ReleaseNullableManagedWorkBuffer(void **buffer_cell)
{
    if (*buffer_cell != 0) {
        ReleaseManagedTaskWorkBuffer(*buffer_cell);
        *buffer_cell = 0;
    }
}
