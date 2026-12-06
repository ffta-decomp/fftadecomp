typedef unsigned char u8;
typedef unsigned int u32;
extern void RefreshMenuContent(void *);
extern void PublishAssociatedSelection(void *);
void RefreshAssociatedMenu(u8 *menu)
{
 RefreshMenuContent(menu);
 if(*(u32 *)(menu+16)!=0) PublishAssociatedSelection(menu);
}
