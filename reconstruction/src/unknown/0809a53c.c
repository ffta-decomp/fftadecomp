struct SequenceObject;
struct Actor {unsigned char unknown0[68];struct SequenceObject *sequence;};
int QueryIndex(struct SequenceObject *) __asm__("ThumbCall_08021e3c");
int sub_0809A53C(struct Actor *actor)
{
    return QueryIndex(actor->sequence);
}
