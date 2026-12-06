/* The task descriptor layout and callback roles remain unknown. */
extern void ConfigureTaskGroup(void *group, void *storage, void *state, unsigned int count);
extern void AttachTaskCallback(void *group, unsigned int index, void *callback);

void InitializeTaskDescriptors(void)
{
#define ADDRESS_03000880 0x03000880
#define ADDRESS_03002860 0x03002860
#define ADDRESS_03000EB8 0x03000eb8
#define ADDRESS_030027E0 0x030027e0
#define ADDRESS_03000E4C 0x03000e4c
#define ADDRESS_030009A8 0x030009a8
#define ADDRESS_03000E10 0x03000e10
#define ADDRESS_03002800 0x03002800
#define ADDRESS_030027D0 0x030027d0
#define ADDRESS_08003661 0x08003661
    ConfigureTaskGroup((void *)ADDRESS_03000880, (void *)ADDRESS_03002860, (void *)ADDRESS_03000EB8, 4);
    ConfigureTaskGroup((void *)ADDRESS_030027E0, (void *)ADDRESS_03000E4C, (void *)ADDRESS_030009A8, 1);
    ConfigureTaskGroup((void *)ADDRESS_03000E10, (void *)ADDRESS_03002800, (void *)ADDRESS_030027D0, 3);
    AttachTaskCallback((void *)ADDRESS_03000E10, 0, (void *)ADDRESS_08003661);
}
