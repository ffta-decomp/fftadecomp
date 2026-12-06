typedef unsigned char u8;
extern unsigned QueryReleaseReady(unsigned);
extern void ReleaseTask(void *);

unsigned TryReleaseMenuChildren(u8 *context) {
 if((u8)QueryReleaseReady(context[9])) {
  void **second=(void **)(context+156);
  if(*second) {ReleaseTask(*second);*second=0;}
  {
   void **first=(void **)(context+152);
   if(*first) {ReleaseTask(*first);*first=0;}
  }
  return 1;
 }
 return 0;
}
