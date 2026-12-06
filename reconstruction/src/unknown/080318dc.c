extern void SetContextByte(unsigned int value) asm("RetailCall_08031708");
void StoreContextByte254(void) asm("CoreRegion_000318DC");
void StoreContextByte254(void)
{
    SetContextByte(254);
}
