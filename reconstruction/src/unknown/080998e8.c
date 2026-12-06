/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: b787571731c1d91846a29da77a5dae50e217db45
 * Original file: src/080998E8.c
 * Original SHA-256: e88807713c18c0b27cae40ba015242eebc203a2dc357999c37a7360764509406
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 */
#include "abi/interfaces/08001fec_bindings.h"

typedef struct {
    u32 first;
    u32 second;
} Pair080998E8;

typedef u32 (*Callback080998E8)(u32 value, u32 argument);

typedef struct {
    u32 argument;
    Callback080998E8 callback;
} CallbackRequest080998E8;

typedef struct Tree080998E8 Tree080998E8;

typedef struct {
    u8 unknown_00[0x10];
    Tree080998E8 *tree;
} Owner080998E8;

extern u32 func_0809AC00(const Pair080998E8 *, CallbackRequest080998E8 *);
extern void func_080C7D70(Tree080998E8 *,
                         u32 (*)(const Pair080998E8 *, CallbackRequest080998E8 *),
                         CallbackRequest080998E8 *);

/* Complete [0x080998E8, 0x08099904): 28 bytes. */
void func_080998E8(Owner080998E8 *owner, Callback080998E8 callback, u32 argument)
{
    CallbackRequest080998E8 request;

    request.argument = argument;
    request.callback = callback;
    func_080C7D70(owner->tree, func_0809AC00, &request);
}
