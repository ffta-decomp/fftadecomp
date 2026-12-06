typedef unsigned int u32;
/* Register-word BIOS boundary. SWI is the actual owned 2-byte island;
 * argument setup and return are C. Caller-memory clobber is declared only
 * for memory/interrupt BIOS services; no body or opcode array is embedded. */
u32 BiosSwi08_08141898(u32 arg0)
{
 register u32 word0 __asm__("r0") = arg0;
 __asm__ volatile ("swi 8" : "+r"(word0) : : "r1", "r2", "r3", "cc");
 return word0;
}
