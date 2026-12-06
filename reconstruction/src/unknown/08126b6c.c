/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08126B6C.c
 * Original SHA-256: e76094311987bdf49fe87a4085e93bf9b324bbd74cdd500b0d703391e02f964b
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u32 unknown_00;
    void *owner;
    u32 unknown_08;
    u32 unknown_0c;
    u32 unknown_10;
    u16 first;
    u16 second;
    u16 third;
    u16 unknown_1a;
} Request08126B6C;

typedef u32 (*TaskCallback08126B6C)(void *, void *, void *);
extern u32 func_081269E4(void *, void *, void *);
extern void *func_08121B8C(TaskCallback08126B6C, u16, void *, void *);

/* Complete body 0x08126B6C..0x08126B9C: 48 bytes including callback literal. */
void func_08126B6C(void *owner, u8 first, u8 second, u8 third)
{
    Request08126B6C request;
    request.owner = owner;
    request.first = first;
    request.second = second;
    request.third = third;
    func_08121B8C(func_081269E4, 52, &request, 0);
}
