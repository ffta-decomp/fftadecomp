typedef unsigned char u8;
extern void ConfigureTransitionFlags(void *transition,u8 enabled,u8 secondary);
extern void QueueTransition(void *transition);
void ActivateMenuPaletteTransition(void *transition)
{
 ConfigureTransitionFlags(transition,1,0);
 ConfigureTransitionFlags(transition,1,1);
 QueueTransition(transition);
}
asm(".global Registered39_001369EC\n.thumb_set Registered39_001369EC,ActivateMenuPaletteTransition\n\n");
