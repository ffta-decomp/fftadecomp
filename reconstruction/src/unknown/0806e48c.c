typedef unsigned char u8;
typedef signed short s16;
extern u8 *gMenuBoundaryContext;
extern unsigned QueryMenuBoundaryMode(void *);
extern void BindMenuTransition(void *,void *,void (*)(void),unsigned);
extern void MenuTransitionCallback(void);
extern void UpdateMenuPastLastRow(void *);

void HandleMenuPastLastRow(u8 *context) {
 if(context[67]-1 < *(s16 *)(context+68)) {
  if((u8)QueryMenuBoundaryMode(gMenuBoundaryContext+0x1a88)==4) {
   BindMenuTransition(context+96,context+44,MenuTransitionCallback,0);
   UpdateMenuPastLastRow(context);
  }
 }
}
