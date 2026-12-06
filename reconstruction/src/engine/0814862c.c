/* func_0814862C - 0x0814862C, 16 bytes
 *
 * Sets the byte at +0x1C to the second argument after testing the u16 at
 * +0.  The test does not change what is stored - both sides store the same
 * byte - so none of it reaches the ROM: the 16 bytes are the u16 load, the
 * store, and the u8 narrowing of the parameter (lsls/lsrs at 0x08148630).
 * The frame the test asked for is still there, because agbcc decides the
 * frame before the branch is threaded away, which is why this leaf does
 * push {lr} ... pop {r0} and returns nothing: pop {r0} is the void return
 * path, a function returning a value would pop {r1} here.  (A test of a
 * register value with identical arms keeps the same push {lr} frame and its
 * dead operand too, so the frame comes from the branch, not from the load.)
 *
 * The offsets come from the instructions.  What the members mean is not
 * identified, so they are named unknown_*.  A u32 parameter narrowed into a
 * u8 local compiles the same as the u8 parameter.
 */

#include "abi/upstream/shubshub/headers-abf21d825bd8-a36df498/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit a36df49823c136dff16ff4dca748caa6d83a113d; src/0814862C.c; SHA256 4884d2606b52f8d100e47bf1e6e90e298e9658ab568f2a42e7e7722ae26976e3; original notices retained. */

typedef struct {
    u16 unknown_00;         /* +0x00, loaded by the test, not used */
    u8  unknown_02[0x1a];   /* +0x02 .. +0x1B */
    u8  unknown_1c;         /* +0x1C */
} Struct0814862C;

void func_0814862C(Struct0814862C *p, u8 value)
{
    /* plausible: identical arms whose test the ROM keeps (maintainer ruling
     * on shubshub/fftadecomp-kit#201, 2026-11-25): the u16 load the test
     * reads is still there, dead, at 0x08148634 (ldrh r0, [r2]), and the
     * frame the branch needed (push {lr} at 0x0814862C, pop {r0}; bx r0 at
     * 0x08148638) outlives the arms, which the compiler merged into the one
     * store at 0x08148636. */
    if (p->unknown_00)
        p->unknown_1c = value;
    else
        p->unknown_1c = value;
}
