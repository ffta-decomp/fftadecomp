/* Original full span0803D094..0803D290,508B. Neutral types follow native widths/strides. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef struct Entry3D094 {
    u16 ordinal; u16 enabled; u16 source_index; u16 pad06;
    const u8 *text; u16 reserved; u8 kind; u8 flag15;
    u8 value; u8 flag17; u8 flag18; u8 flag19;
} Entry3D094;
typedef struct List3D094 {
    u32 count; u8 header04[20]; Entry3D094 *entries;
    u8 pad1C[532]; Entry3D094 storage[1];
} List3D094;
typedef struct Node3D094 {
    u8 pad00[28]; u8 mode; u8 selector; u8 pad1E[6]; u32 flags[16];
} Node3D094;
typedef struct ContextRecord3D094 {u8 flags; u8 pad01[2];u8 index;u8 pad04[48];} ContextRecord3D094;
typedef struct Context3D094 {
    u32 unknown00; Node3D094 *node; u8 pad08[1968]; ContextRecord3D094 records[8];
} Context3D094;
typedef struct Table12_3D094 {u8 pad00[6];u8 row;u8 pad07[5];} Table12_3D094;
typedef struct __attribute__((packed)) Table27_3D094 {u8 text_index;u8 pad01[26];} Table27_3D094;
typedef char SizeEntry3D094[sizeof(Entry3D094)==20?1:-1];
typedef char SizeTable27_3D094[sizeof(Table27_3D094)==27?1:-1];
extern Context3D094 *data_03002810;
extern const u8 data_083918C4[];
extern u8 data_02000000[];
extern const Table12_3D094 data_08563A70[];
extern const Table27_3D094 data_08564670[];
extern const u8 *const data_08565F14[];
extern void RetailCall_080d1218(u32 *,u32,u8);
extern void RetailCall_0814186c(const void *,void *,u32);
extern void RetailCall_0803cdac(u32 *,u32,Entry3D094 *);
extern u32 RetailCall_0803cef8(u32 *,u32,Entry3D094 *,u32);
u32 CoreRegion_0003D094(List3D094 *list,u8 *changed)
{
    u32 count;
    u32 initial_zero;
    const u8 *list_template;
    Entry3D094 *entries;
    s32 index;
    u8 *cursor;
    Node3D094 *node;
    u32 mode;
    index=0;
    do {
        data_03002810->node->flags[index]=0;
        index++;
    } while(index<=15);
    node=data_03002810->node;
    RetailCall_080d1218(node->flags,16,node->selector);
    list_template=data_083918C4;
    initial_zero=0;
    RetailCall_0814186c(list_template,list,14);
    entries=list->storage;
    list->entries=entries;
    count=initial_zero;
    *changed=(u8)initial_zero;
    index=0;
    cursor=data_02000000;
    do {
        u32 selector=((u32)cursor[0x2E34]<<29)>>29;
        if(selector!=0) {
            u8 flags=cursor[0x2E36];
            if(((u32)flags<<27)!=0 && (s32)((u32)flags<<26)>=0) {
                u32 zero=cursor[0x2E35]>>7;
                if(zero==0) {
                    Context3D094 *context=data_03002810;
                    u8 *record=(u8 *)context+52u*selector;
                    if((u32)record[0x7BB]+1==context->node->mode) {
                        u32 record_flags=record[0x7B8];
                        if((record_flags<<31)!=0 && (s32)(record_flags<<29)<0) {
                            const Table27_3D094 *text_record;
                            Entry3D094 *entry;
                            u32 value;
                            u32 flag_high=flags>>7;
                            u32 table_low=cursor[0x2E37];
                            u32 table_index=((table_low&127)<<1)|flag_high;
                            u32 table_offset=table_index*12u;
                            const Table12_3D094 *table_record=(const Table12_3D094 *)(table_offset+(u32)data_08563A70);
                            text_record=&data_08564670[table_record->row];
                            {
                            u32 entry_offset=count*20u;
                            entry=(Entry3D094 *)(entry_offset+(u32)entries);
                            }
                            entry->ordinal=(u16)count;
                            entry->enabled=1;
                            entry->source_index=(u16)index;
                            entry->text=data_08565F14[text_record->text_index];
                            entry->reserved=(u16)zero;
                            {
                            u32 parameter_low=cursor[0x2E38];
                            u8 parameter_high=cursor[0x2E39];
                            parameter_high&=1;
                            if((((u32)parameter_high<<8)|parameter_low)!=0)
                                entry->kind=1;
                            else entry->kind=2;
                            }
                            entries[count].flag18=0;
                            entries[count].flag19=0;
                            entries[count].flag15=0;
                            value=cursor[0x2E39]>>1;
                            if(value>99) value=255;
                            entries[count].value=(u8)value;
                            entries[count].flag17=0;
                            count++;
                            *changed=1;
                        }
                    }
                }
            }
        }
        cursor+=6;
        index++;
    } while(index<=4);
    mode=data_03002810->node->selector;
    if(mode!=0) {
        if(mode-2<=4u) RetailCall_0803cdac(&count,mode,entries);
        *changed+=RetailCall_0803cef8(&count,mode,entries,1);
    }
    list->count=count;
    return count;
}
