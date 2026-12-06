/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: b787571731c1d91846a29da77a5dae50e217db45
 * Original file: src/08099920.c
 * Original SHA-256: 369b7f3bbd0706fc2da455843fb87087142b1c3934e38aaa4031170f69f6c524
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 */
#include "abi/interfaces/08001fec_bindings.h"

/* Complete target: 0x08099920..0x0809993C, 28 bytes. */
typedef struct TreeNode TreeNode;
typedef struct TreeContext TreeContext;
typedef u32 (*NodeCallback08099920)(u32 value, u32 argument);

typedef struct {
    u32 argument;
    NodeCallback08099920 callback;
} CallbackContext08099920;

typedef struct {
    u8 unknown_00[0x18];
    TreeContext *tree;
} Owner08099920;

extern u32 func_0809AC00(TreeNode *, CallbackContext08099920 *);
extern void func_080C7D70(TreeContext *,
    u32 (*callback)(TreeNode *, CallbackContext08099920 *),
    CallbackContext08099920 *);

/* The callback context is the observed argument/function-pointer pair.
 * Ordinary call transport remains conditional on the supplied actual entries.
 */
void func_08099920(Owner08099920 *owner, NodeCallback08099920 callback,
                   u32 argument)
{
    CallbackContext08099920 context;

    context.argument = argument;
    context.callback = callback;
    func_080C7D70(owner->tree, func_0809AC00, &context);
}
