/* Method-local interface declarations from the frozen build. */
typedef unsigned char u8;
typedef unsigned short u16;
struct MenuContext { u8 prefix[16]; u16 selected; u8 gap[10]; const void *unit; };
extern struct MenuContext *ChoiceMenuContext_0200F438;
extern u8 ReadUnitCounterE6(const void *unit);
extern void CoreFrontier_000C9208(u16 index, u8 *choices);
extern u8 ReadJobRelatedValue(u8 code);

u8 DecodeSelectedUnitChoice(void)
{
    u8 choices[3];
    u8 selected_slot;
    u8 ordinal;
    u8 slot;
    CoreFrontier_000C9208(ReadUnitCounterE6(ChoiceMenuContext_0200F438->unit) + 202, choices);
    selected_slot = 0;
    ordinal = 0;
    for (slot = 0; slot <= 2; slot++) {
        if (choices[slot]) {
            if (ordinal == ChoiceMenuContext_0200F438->selected) {
                selected_slot = slot;
                break;
            }
            ordinal++;
        }
    }
    return ReadJobRelatedValue(choices[selected_slot]);
}
