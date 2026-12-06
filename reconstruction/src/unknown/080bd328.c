struct BattleRequest;
void *Allocate(unsigned int) __asm__("RetailCall_08022840");
void InitializeRequest(struct BattleRequest *) __asm__("RetailCall_080bd14c");
struct BattleRequest *CoreFrontier_000BD328(void)
{
    struct BattleRequest *request=Allocate(76);
    InitializeRequest(request);
    return request;
}
