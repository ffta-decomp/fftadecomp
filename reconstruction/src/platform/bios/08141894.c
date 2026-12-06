typedef unsigned int u32;
/* Register-word BIOS boundary. SWI is the actual owned 2-byte island;
 * argument setup and return are C. Caller-memory clobber is declared only
 * for memory/interrupt BIOS services; no body or opcode array is embedded. */
void BiosSwi0F_08141894(u32 arg0, u32 arg1, u32 arg2, u32 arg3)
{
 register u32 word0 __asm__("r0") = arg0;
 register u32 word1 __asm__("r1") = arg1;
 register u32 word2 __asm__("r2") = arg2;
 register u32 word3 __asm__("r3") = arg3;
 __asm__ volatile ("swi 15" : "+r"(word0), "+r"(word1), "+r"(word2), "+r"(word3) : : "cc", "memory");
}
