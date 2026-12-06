typedef unsigned int u32;
/* Preserve the retail register-word interface: callers already project the
 * signed LOW16 coordinates; the BIOS leaves the angle result in R0.
 * SWI is the owned 2-byte architectural island. The return is generated C. */
u32 BiosSwi0A_08141860(u32 horizontal, u32 vertical)
{
 register u32 first __asm__("r0") = horizontal;
 register u32 second __asm__("r1") = vertical;
 __asm__ volatile ("swi 10" : "+r"(first), "+r"(second) : : "r2", "r3", "cc");
 return first;
}
