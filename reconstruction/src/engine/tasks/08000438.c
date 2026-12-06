/* The task descriptor layout and exact role of each group remain unknown. */
extern void RunTaskGroup(void *group, unsigned int count);

void RunInitialTaskGroups(void)
{
#define ADDRESS_03000880 0x03000880
#define ADDRESS_030027E0 0x030027e0
    RunTaskGroup((void *)ADDRESS_03000880, 4);
    RunTaskGroup((void *)ADDRESS_030027E0, 1);
}
