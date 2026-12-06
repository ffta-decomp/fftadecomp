/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08127B80.c
 * Original SHA-256: f57f8265bce3cc7e83ebc77dccc89c575131ea68febe2411b2ac2fd7848942f2
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

// Complete [0x08127B80, 0x08127BC4): 68 bytes including callback literal.
// The eight-byte argument struct arrives by value in r1/r2.

typedef struct {
    u8 unknown_00[6];
    u8 complete;
    u8 unknown_07;
    void *parent;
} Owner08127B80;

typedef struct {
    u8 first;
    u8 second;
    s16 unknown_02;
    s16 unknown_04;
    u16 third;
} Args08127B80;

typedef struct {
    u32 unknown_00;
    Owner08127B80 *owner;
    s32 unknown_08;
    s32 unknown_0C;
    u32 unknown_10;
    u16 first;
    u16 second;
    u16 third;
    u16 unknown_1A;
} Request08127B80;

typedef u32 (*TaskCallback08127B80)(void *, void *, void *);
extern u32 func_08127228(void *, void *, void *);
extern void *func_08121B8C(TaskCallback08127B80, u16, void *, void *);

void func_08127B80(Owner08127B80 *owner, Args08127B80 args)
{
    Request08127B80 request;

    owner->complete = 0;
    request.owner = owner;
    request.unknown_08 = args.unknown_02;
    request.unknown_0C = args.unknown_04;
    request.first = args.first;
    request.second = args.second;
    request.third = args.third;
    func_08121B8C(func_08127228, 0x140, &request, owner->parent);
}
