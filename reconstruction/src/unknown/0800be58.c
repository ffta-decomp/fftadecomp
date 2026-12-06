/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0800BE58.c
 * Original SHA-256: a35970c341737309d21b248586b6b5f89337b2bccac7be0cafcd06f3e1e6c672
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u16 unknown_00;
    u16 flags;
} Object0800BE58;

/* Complete 0800BE58..0800BE78, 32 bytes. Target:
00b5021c002903d051888020084302e0518802480840508001bc00477fff0000 */
void func_0800BE58(Object0800BE58 *object, s32 enabled)
{
    if (enabled)
        object->flags |= 0x80;
    else
        object->flags &= ~0x80;
}
