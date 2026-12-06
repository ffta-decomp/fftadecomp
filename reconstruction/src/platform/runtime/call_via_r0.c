/* Custom register ABI from pret/agbcc libgcc/lib1thumb.asm, pinned revision
 * da598c1d918402c42c0c0d7128ba14567f3175e9, L_call_via_rX.
 * The provider retains GPL-2.0-or-later notices and the linking exception.
 * BX forwards the inherited LR, arguments and stack to the target. The NOP
 * is an explicit owned instruction. All 4 bytes are inline ASM, not pure C. */
typedef void (*InterworkTarget)(void);
__attribute__((naked)) void CompilerCallViaR0(InterworkTarget target)
{
 register InterworkTarget entry __asm__("r0") = target;
 __asm__ volatile ("bx %0\n\tnop" : : "r"(entry));
}
