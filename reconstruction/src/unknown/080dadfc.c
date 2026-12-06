/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 11946243ba373da48154ed04cb3bb31e52dad97b
 * Original file: src/080DADFC.c
 * Original SHA-256: 2bf12702ad7a0f7a251fe76b52e39a40ce7a6f3cac9f4a8409b3ef0defe3de21
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 */
#include "abi/interfaces/08001fec_bindings.h"

/* 0x080DADFC..0x080DAE24: 40 bytes / 15 instructions. */
struct Object0800C614;

struct TaskData080DADFC {
    u32 unknown_00;
    struct Object0800C614 *object;
};

extern void *func_08005BFC(void *task);
extern void *func_0800C614(const struct Object0800C614 *object);
extern void func_0814186C(const void *source, void *destination, u32 control);

void func_080DADFC(void *task)
{
    u16 zero;
    u16 *fill;
    struct TaskData080DADFC *data = func_08005BFC(task);
    void *destination = func_0800C614(data->object);

    fill = &zero;
    *fill = 0;
    func_0814186C(fill, destination, 0x010000A0);
}
