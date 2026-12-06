#define ADDRESS_02009188 0x02009188

typedef unsigned char u8; typedef signed char s8;
extern void identity(void *,unsigned); extern void set_cursor(void *,unsigned); extern void prepare_row(int); extern void move_list(void *,unsigned,unsigned); extern void mark_row(void *,int,unsigned); extern unsigned row_index(void *,int); extern void refresh(unsigned);
void CoreFrontier_00009394(u8 direction,u8 row,u8 wrap){
 u8 *root=*(u8 **)ADDRESS_02009188; u8 *cursor=root+784; u8 *scroll=root+804; u8 *list=root+752;
 identity(scroll,direction);
 if(!wrap){register unsigned selected __asm__("r1")=row;__asm__("" : "+r"(selected));set_cursor(cursor,selected);} else {prepare_row((s8)row);move_list(list,direction,1);}
 mark_row(list,*(s8 *)(cursor+17),11);
 refresh((u8)row_index(list,*(s8 *)(cursor+17)));
}
