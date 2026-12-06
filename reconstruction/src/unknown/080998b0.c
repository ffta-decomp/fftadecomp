/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: b787571731c1d91846a29da77a5dae50e217db45
 * Original file: src/080998B0.c
 * Original SHA-256: 0688447c728a92b8028d3db8831493d279af5ab3d1bee647b71d4a04f9318fd6
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 */
#include "abi/interfaces/08001fec_bindings.h"

/* Target 080998B0, 28 bytes: 00b582b000920191406903496a462ef02bfa02b001bc004701ac0908 */
typedef struct Tree Tree;
typedef struct Pair Pair;
typedef u32 (*ValueCallback)(u32 value, u32 argument);

typedef struct {
    u8 unknown_00[0x14];
    Tree *tree;
} TreeOwner;

typedef struct {
    u32 argument;
    ValueCallback callback;
} CallbackContext;

extern u32 func_0809AC00(const Pair *source, CallbackContext *context);
extern void func_080C7D18(Tree *tree,
                        u32 (*callback)(const Pair *source, CallbackContext *context),
                        CallbackContext *context);

void func_080998B0(TreeOwner *owner, ValueCallback callback, u32 argument)
{
    CallbackContext context = { argument, callback };

    func_080C7D18(owner->tree, func_0809AC00, &context);
}
