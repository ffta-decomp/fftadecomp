/* Return-only LR member of the pinned libgcc interworking veneer family.
 * Original: BX LR; unreachable Thumb NOP in the owned four-byte slot.
 * No call, frame, data access or register-valued C input.
 */
void CompilerCallViaR14(void)
{
}
