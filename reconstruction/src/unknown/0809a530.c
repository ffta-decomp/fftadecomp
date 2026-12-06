struct SequenceObject;
struct Actor {unsigned char unknown0[68];struct SequenceObject *sequence;};
void SetCursor(struct SequenceObject *, unsigned int) __asm__("ThumbCall_08021e28");
void sub_0809A530(struct Actor *actor, unsigned int index)
{
    SetCursor(actor->sequence,index);
}
