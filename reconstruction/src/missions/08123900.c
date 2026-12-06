/* Method-local interface declarations from the frozen build. */
typedef unsigned char u8;
extern void ApplySceneValue(int) __asm__("BattleActivationCall_080BD11C");
extern void SetIndexedValue(int,int) __asm__("WriteSaveByte");

unsigned int ApplyAndStoreSceneCommandValue(void *unused,u8 *command)
{
    ApplySceneValue(command[1]);
    SetIndexedValue(53,command[1]);
    return 272;
}
