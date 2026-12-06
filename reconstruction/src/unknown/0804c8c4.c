#define ADDRESS_03000880 0x03000880
#define ADDRESS_03000E40 0x03000e40
#define ADDRESS_03002710 0x03002710
#define ADDRESS_03002820 0x03002820
#define ADDRESS_03003860 0x03003860
#define ADDRESS_0804CAE5 0x0804cae5
#define ADDRESS_0804D86D 0x0804d86d
#define ADDRESS_0804E05D 0x0804e05d

typedef unsigned short u16;
extern void ClearMenuTask(void *,unsigned);
extern void InitializeMenuPool(void);
extern void *AllocateMenuState(unsigned);
extern void *gMenuState;
extern void (*const ClearMenuMemory)(void *,unsigned);
extern void CopyMenuHalfwords(const void *,void *,unsigned);
extern void ConfigureMenuTasks(void *,void *,void *,unsigned);
extern void AttachMenuTask(void *,unsigned,void *);
void InitializeMenuTaskgroups(void) {
 u16 zero_sources[2];
 u16 *second_source;
 void *previous=(void *)ADDRESS_03000880;
 void *buffer;
 void *group;
 void **state_cell;
 void *state;
 ClearMenuTask(previous,0);
 ClearMenuTask(previous,1);
 InitializeMenuPool();
 state_cell=&gMenuState;
 __asm__("" : "+r"(state_cell));
 state=AllocateMenuState(916);
 *state_cell=state;
 ClearMenuMemory(state,916);
 zero_sources[0]=0;
 buffer=(void *)ADDRESS_03003860;
 __asm__("" : "+r"(buffer));
 CopyMenuHalfwords(&zero_sources[0],buffer,0x01000100);
 second_source=&zero_sources[1];
 __asm__("" : "+r"(second_source));
 *second_source=0;
 buffer=(char *)buffer+512;
 CopyMenuHalfwords(second_source,buffer,0x01000100);
 group=(void *)ADDRESS_03002710;
 __asm__("" : "+r"(group));
 ConfigureMenuTasks(group,(void *)ADDRESS_03002820,(void *)ADDRESS_03000E40,5);
 AttachMenuTask(group,0,(void *)ADDRESS_0804D86D);
 AttachMenuTask(group,1,(void *)ADDRESS_0804CAE5);
 AttachMenuTask(group,2,(void *)ADDRESS_0804E05D);
}
