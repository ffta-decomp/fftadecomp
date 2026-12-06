/* The original hook returns within Thumb using MOV PC,LR, not BX LR.
 * LR is a real incoming control-flow value set by its BL callers.
 * Model that ABI register and same-mode transfer in GNU C. */
typedef void (*ThumbContinuation)(void);
register ThumbContinuation incoming_thumb_lr __asm__("lr");
void DivideByZeroHook(void)
{
    goto *(void *)incoming_thumb_lr;
}
