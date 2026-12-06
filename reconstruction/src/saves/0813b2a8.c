/* Native save-sector writer, complete original Thumb span 0813B2A8..0813B47E.
 * The C preserves header construction, sector programming, verification and
 * cleanup retries. Mixed boundaries own 52 instruction bytes: stack reads,
 * actual list/call addresses, indexed element addresses, program-target
 * preparation and caller-save stores. The original local frame is 52 bytes:
 * candidate list at SP0, previous list at SP20, selected sectors at SP40,
 * result word at SP44 and the reused call-save word at SP48. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
struct SlotSectors { u16 count; u8 sectors[16]; };
struct SignatureWords { u32 first,second; };
struct SignaturePrefix { struct SignatureWords words; u16 ending; };
struct SaveHeader {
    struct SignatureWords signature;
    u32 sequence,checksum;
    u8 slot,flags,sectors[4],unknown22,extended,enabled_a,enabled_b;
};
typedef char SectorListSize[sizeof(struct SlotSectors)==20?1:-1];
typedef u16 (*ProgramFlashFn)(u16,const void *);
typedef u16 (*EraseFlashFn)(u16);
struct SaveDevice;
extern struct SaveDevice *SaveStorageDevice;
extern u8 SaveFlashState[];
extern const struct SignaturePrefix SaveSignature;
extern u32 SaveSequence;
extern ProgramFlashFn ProgramFlashTarget;
extern EraseFlashFn EraseFlashTarget;
extern u32 InitializeSaveFlash(u32,void *);
extern u32 CalculateSaveImageChecksum(const u8 *,u32,u32);
extern u8 CollectSaveSectorCandidates(u8,struct SlotSectors *,struct SlotSectors *);
extern u32 VerifyFlashSector(u16,const void *);
extern void RefreshSaveSectorMap(void);
u32 CoreFrontier_0013B2A8(u32 raw_slot,u8 *image)
{
    struct SlotSectors candidates;
    struct SlotSectors previous;
    u8 selected[4];
    u32 result;
    /* One actual SP48 call-save word, reused in nonoverlapping loops. */
    u32 resumed_index;
    u32 extended;
    u32 test_count;
    struct SaveHeader *header;
    u32 length;
    register u32 candidate_index __asm__("r3");
    register u32 block __asm__("r9");
    register u32 slot asm("r4")=(u8)raw_slot;
    register u32 retained_slot asm("r6")=slot;
    /* Word incoming R0, actual low8 normalization is a short R4
     * definition, before the real R6 copy surviving signature clobber. */
    asm("" : "+r"(slot) : "r"(retained_slot));
    length = 0x3ca8;
    if (slot <= 1) {
        register u32 compact_length asm("r1") = 0x2fc4;
        /* Original B2C4/B2C6: the actual compact extent enters R8 via R1. */
        asm("" : "+r"(compact_length));
        length = compact_length;
    }
    result = ({ register u32 initial_result asm("r2")=0; asm("" : "+r"(initial_result)); initial_result; });
    header = (struct SaveHeader *)image;
    if (SaveStorageDevice == 0)
        goto failure;
    if ((u16)InitializeSaveFlash(2,SaveFlashState) != 0) {
        /* The actual error cleanup consumes the initialized result word. */
        __asm__("" : : "m"(result));
        SaveStorageDevice = ({
            register u32 cleared_word asm("r3");
            asm("ldr %0, %1" : "=l"(cleared_word) : "m"(result));
            (struct SaveDevice *)cleared_word;
        });
        goto failure;
    }
    if (SaveStorageDevice == 0)
        goto failure;
    extended = 1;
    if (slot <= 1)
        extended = 0;
    __builtin_memcpy(header, &SaveSignature, 10);
    header->sequence = SaveSequence + 1;
    {
        register u32 cleared_word asm("r4");
        /* Original B320 actual SP44 word observation, used for both stores. */
        asm("ldr %0, %1" : "=l"(cleared_word) : "m"(result));
        header->checksum = cleared_word;
        header->slot = retained_slot;
        header->sectors[0] = cleared_word;
    }
    {
        register u32 byte_value asm("r1");
        /* Actual low-byte memory observation of initialized resultSP44. */
        asm("add %0, sp, #44\n\tldrb %0, [%0]"
            : "=r"(byte_value) : "m"(result));
        header->sectors[1] = byte_value;
    }
    {
        register u32 byte_value asm("r3");
        /* Actual low-byte memory observation of initialized resultSP44. */
        asm("add %0, sp, #44\n\tldrb %0, [%0]"
            : "=r"(byte_value) : "m"(result));
        header->sectors[2] = byte_value;
    }
    {
        register u32 byte_value asm("r4");
        /* Actual low-byte memory observation of initialized resultSP44. */
        asm("add %0, sp, #44\n\tldrb %0, [%0]"
            : "=r"(byte_value) : "m"(result));
        header->sectors[3] = byte_value;
    }
    {
        register u32 byte_value asm("r0");
        /* Actual low-byte memory observation of initialized resultSP44. */
        asm("add %0, sp, #44\n\tldrb %0, [%0]"
            : "=r"(byte_value) : "m"(result));
        header->unknown22 = byte_value;
    }
    header->extended = extended;
    header->enabled_a = 1;
    header->enabled_b = 1;
    header->checksum = CalculateSaveImageChecksum(image,length,0);
    {
        register struct SlotSectors *previous_output asm("r4");
        register u32 slot_argument asm("r0");
        register struct SlotSectors *candidate_argument asm("r1");
        register struct SlotSectors *previous_argument asm("r2");
        /* Real LOW8 ABI consumer, preserving the original fullword slot
         * producer. The canonical callee remains u8; no prototype widening.
         * It writes both actual OUT lists and may observe global sector state. */
        /* Actual OUT address primitive B354; previous is the real SP20
         * object, declared written by the following foreign call. */
        asm("add %0, sp, #20" : "=r"(previous_output));
        slot_argument = retained_slot;
        candidate_argument = &candidates;
        previous_argument = previous_output;
        asm volatile("bl CollectSaveSectorCandidates"
            : "+r"(slot_argument), "+r"(candidate_argument), "+r"(previous_argument),
              "=m"(*candidate_argument), "=m"(*previous_argument)
            : : "r3", "r12", "lr", "cc", "memory");
    }
    test_count = candidates.count;
    if (test_count > 3)
        goto program_blocks;
    goto failure;
write_succeeded:
    result = ({ register u32 committed_word asm("r1")=1; asm("" : "+r"(committed_word)); committed_word; });
    goto refresh_candidates;
program_blocks:
    block = ({ register u32 first_block asm("r2") = 3;
               asm("" : "+r"(first_block)); first_block; });
    /* Real callee-saved ordinal at original first definition, SI carrier. */
    __asm__("" : "+r"(block));
    candidate_index = 0;
    if (candidate_index < test_count) {
        register u8 *selected_base asm("r6")=selected;
        /* Original B380..B384 guards the real SP40 base definition. */
        asm("" : "+r"(selected_base));
        do {
        u8 sector;
        u8 *candidate_address;
        register u32 active_block asm("r1");
        const u8 *chunk;
        EraseFlashFn erase_action;
        u16 erase_argument;
        u32 program_result;
        u32 verification_result;
        /* Owned B386/B388/B38A address primitive. The real candidates
         * object is SP0 and its sector bytes start at +2. Both this identity
         * and all SP44 observations require the verified 52B local frame. */
        asm("mov %0, sp\n\tadd %0, #2\n\tadd %0, %0, %1"
            : "=&l"(candidate_address) : "l"(candidate_index) : "cc");
        sector = *candidate_address;
        /* Real B390 short block observation feeds both indexing and test. */
        active_block = block;
        asm("" : "+r"(active_block));
        selected_base[active_block] = sector;
        if (active_block == 0) {
            register struct SaveHeader *commit_header asm("r2");
            register u32 first_sector asm("r0") = selected_base[0];
            /* Native B39A observes the first byte before B39C copies SL. */
            asm("" : : "r"(first_sector));
            commit_header = header;
            asm("" : "+r"(commit_header) : "r"(first_sector));
            commit_header->sectors[0] = first_sector;
            commit_header->sectors[1] = selected_base[1];
            commit_header->sectors[2] = selected_base[2];
            commit_header->sectors[3] = selected_base[3];
        }
        /* The actual ordinal survives each call in an ordinary saved value;
         * only its live between-call working interval is the original R3. */
        {
            register u32 program_sector asm("r0");
            register const u8 *program_chunk asm("r1");
            register ProgramFlashFn program_action asm("r2");
            ProgramFlashFn *program_cell = &ProgramFlashTarget;
            /* Original B3AE..B3B4: block transport, byte offset, chunk
             * address and actual target-word read. The cell low input is
             * defined before this primitive; the helper call remains C. */
            asm("mov %0, %4\n\tlsl r0, %0, #12\n\tadd %1, %3, r0\n\tldr %0, [%2]"
                : "=&l"(program_action), "=&l"(chunk)
                : "l"(program_cell), "l"(image), "h"(block), "m"(*program_cell)
                : "r0", "cc");
            program_sector = sector;
            program_chunk = chunk;
            /* Actual original B3BA saves the ordinal only after the three
             * real call arguments are prepared. */
            asm("str %1, %0" : "=m"(resumed_index)
                : "l"(candidate_index), "r"(program_sector), "r"(program_chunk), "r"(program_action));
            program_result = (u32)program_action(program_sector,program_chunk) << 16;
        }
        candidate_index = resumed_index;
        __asm__("" : "+r"(candidate_index) : "m"(resumed_index));
        if (program_result != 0) {
            erase_action = EraseFlashTarget;
            erase_argument = sector;
            goto erase_candidate;
        } else {
            {
                register u32 verify_sector asm("r0") = sector;
                register const u8 *verify_chunk asm("r1") = chunk;
                asm("str %1, %0" : "=m"(resumed_index)
                    : "l"(candidate_index), "r"(verify_sector), "r"(verify_chunk));
                verification_result = VerifyFlashSector(verify_sector,verify_chunk);
            }
            candidate_index = resumed_index;
            __asm__("" : "+r"(candidate_index) : "m"(resumed_index));
            if (verification_result != 0) {
                erase_action = EraseFlashTarget;
                erase_argument = sector;
            erase_candidate:
                /* Original shared call follows both failure predecessors and
                 * precedes the successful-block decrement. */
                /* The original program/verify save still dominates this
                 * erase path; no ordinal change occurs before this call. */
                erase_action(erase_argument);
                candidate_index = resumed_index;
                __asm__("" : "+r"(candidate_index) : "m"(resumed_index));
            } else {
                register u32 tested_block asm("r4") = block;
                /* Native B3FC compares a distinct R4 snapshot; B402 then
                 * observes the unchanged R9 word afresh for LOW16 decrement. */
                asm("" : "+r"(tested_block));
                if (tested_block == 0)
                    goto write_succeeded;
                block = (u16)(block - 1);
            }
        }
        candidate_index = (u16)({ register u32 next_index asm("r0")=candidate_index+1; asm("" : "+r"(next_index)); next_index; });
        test_count = candidates.count;
        } while (candidate_index < test_count);
    }
refresh_candidates:
    RefreshSaveSectorMap();
    if (result == 0)
        goto failure;
    {
        u16 failures = 0;
        register u32 old_index asm("r3") = 0;
        register u16 *old_count_address asm("r4") = &previous.count;
        register u32 first_old_count asm("r1");
        /* Actual B428 count-address R4 survives the complete erase loop,
         * and supplies both B42A/B45E genuine halfword observations. */
        asm("" : "+r"(old_count_address));
        first_old_count = *old_count_address;
        /* Original B42A and B45E are distinct observed count words. */
        asm("" : : "r"(first_old_count));
        if (old_index < first_old_count) {
        register EraseFlashFn *erase_cell asm("r6") = &EraseFlashTarget;
        /* Native B430 defines this real cell address once on the entered
         * edge; B43A reloads its current target after each sector address. */
        asm("" : "+r"(erase_cell));
        do {
            u32 erase_status;
            /* Actual cleanup index dies at BL, resumes from same SP48 word. */
            {
                register u32 erase_sector asm("r0");
                register u8 *erase_address asm("r0");
                register EraseFlashFn cleanup_action asm("r1");
                /* Original B432/B434/B436 computes this actual previous
                 * list element (SP20 + sector offset2 + ordinal) each time. */
                asm("mov %0, sp\n\tadd %0, #22\n\tadd %0, %0, %1"
                    : "=&l"(erase_address) : "l"(old_index) : "cc");
                erase_sector = *erase_address;
                cleanup_action = *erase_cell;
                asm("str %1, %0" : "=m"(resumed_index)
                    : "l"(old_index), "r"(erase_sector), "r"(cleanup_action));
                erase_status = (u32)cleanup_action(erase_sector) << 16;
            }
            old_index = resumed_index;
            asm("" : "+r"(old_index) : "m"(resumed_index));
            if (erase_status != 0) {
                u16 old_failures = failures++;
                if (old_failures <= 3)
                    continue;
            }
            old_index = (u16)({ register u32 next_index asm("r0") = old_index + 1; asm("" : "+r"(next_index)); next_index; });
            failures = 0;
        } while (old_index < ({ register u32 next_old_count asm("r2") = *old_count_address;
                               asm("" : : "r"(next_old_count)); next_old_count; }));
        }
    }
    return 1;
failure:
    return 0;
}
