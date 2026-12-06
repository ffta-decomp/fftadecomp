#define ADDRESS_02008FF4 0x02008FF4

/* Byte-identical upstream C import: c9e042201cbff2afeb0108cda849e8eb036ee382.
 * Linkage aliases only; no emitted instructions or helper implementations. */

#define func_0800A61C SceneRegisteredRoot_0000A61C
void func_08011614(void);
void func_0800C70C(void);
void func_0800C2FC(void);
void func_0800718C(void *owner);

void func_0800A61C(void)
{
    func_08011614();
    func_0800C70C();
    func_0800C2FC();
    func_0800718C(*(void **)ADDRESS_02008FF4);
    *(void **)ADDRESS_02008FF4 = 0;
}
