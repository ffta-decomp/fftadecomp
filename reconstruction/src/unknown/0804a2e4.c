#include "ffta/unsigned_types.h"
extern u8 NativeHeadingScratch[];
extern const u8 NativeHeadingPrefix[];
extern const u8 NativeHeadingMiddle[];
extern const u8 NativeHeadingSeparator[];
extern const u8 *NativeHeadingNames[];
extern const u8 *NativeHeadingTextBank[];
extern u8 *NativeHeadingRoot;
extern u8 NativeHeadingSurface[];
extern void FormatNativeHeadingParts(u8*,const u8*,const u8*,const u8*,const u8*,const u8*) asm("RetailCall_08038d80");
extern u32 MeasureNativeHeadingTiles(const u8*) asm("RetailCall_080161bc");
extern u32 ResolveNativeHeadingPosition(u32,u32,u32,u32) asm("RetailCall_0808b92c");
extern u32 RenderNativeHeadingTokens(void*,u32,const u8*,u32,u32) asm("RetailCall_08015110");
#define HEADING_POINTER(base,offset) (*(u8 **)((base)+(offset)))
#define HEADING_HALFWORD(base,offset) (*(u16 *)((base)+(offset)))
void RenderNativeHeadingLines(void) asm("CoreRegion_0004A2E4");
void RenderNativeHeadingLines(void)
{
    u8 *formatted=NativeHeadingScratch;
    const u8 *prefix=NativeHeadingPrefix;
    register const u8 **names asm("r8")=NativeHeadingNames;
    register const u8 **bank asm("r9");
    u8 *initial_owner;
    const u8 *initial_name;
    asm("" : "+r"(names));
    initial_owner=NativeHeadingRoot;
    initial_name=names[HEADING_HALFWORD(HEADING_POINTER(initial_owner,4),32)];
    FormatNativeHeadingParts(formatted,prefix,initial_name,NativeHeadingMiddle,NativeHeadingSeparator,
        ({
            register const u8 **initial_bank asm("r5")=NativeHeadingTextBank;
            bank=initial_bank;
            /* The actual sixth argument produces and reads this address. */
            asm("" : "+r"(bank) : "r"(initial_bank));
            initial_bank[26];
        }));
    if((u16)MeasureNativeHeadingTiles(formatted)<=25) {
        register u32 position asm("r1")=ResolveNativeHeadingPosition(4,(u32)NativeHeadingSurface,0,0);
        asm("" : "+r"(position));
        RenderNativeHeadingTokens(NativeHeadingRoot+3148,position,formatted,0,1);
    } else {
        u8 *surface=NativeHeadingSurface;
        u8 *name_owner;
        register u32 position asm("r1")=ResolveNativeHeadingPosition(4,(u32)surface,0,0);
        asm("" : "+r"(position));
        name_owner=NativeHeadingRoot;
        RenderNativeHeadingTokens(name_owner+3148,position,
            names[HEADING_HALFWORD(HEADING_POINTER(name_owner,4),32)],0,1);
        position=ResolveNativeHeadingPosition(4,(u32)surface,0,2);
        asm("" : "+r"(position));
        RenderNativeHeadingTokens(NativeHeadingRoot+3148,position,
            ({
                register const u8 **last_bank asm("r3")=bank;
                asm("" : "+r"(last_bank));
                last_bank[26];
            }),0,1);
    }
}
asm("\n\n\n\n\n\n\n.global NativeHeadingSurface\n.set NativeHeadingSurface,0x06009960\n\n\n\n");
