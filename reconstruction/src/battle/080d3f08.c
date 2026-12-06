/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080D3F08.c
 * Original SHA-256: 868cf89865264145cf510deab8f95b9bc5b3dd60aeb2c482fe35b8ec167aed6e
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
typedef unsigned char u8;
typedef unsigned int u32;

extern u32 IsTaskStateTwo(void *object) __asm__("func_08005BB0");
extern void RemoveCurrentGroupTask(void *object) __asm__("func_08005B58");

static inline u8 DefinitionTaskIsStateTwo(void *object)
{
    if (IsTaskStateTwo(object))
        return 1;
    return 0;
}

/* 0x080D3F08..0x080D3F34: 44 bytes. */
void *PollAndReleaseDefinitionTask(void *object) __asm__("func_080D3F08");
void *PollAndReleaseDefinitionTask(void *object)
{
    if (object && DefinitionTaskIsStateTwo(object)) {
        RemoveCurrentGroupTask(object);
        return 0;
    }
    return object;
}
