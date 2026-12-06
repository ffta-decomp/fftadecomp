#include "ffta/unsigned_types.h"
typedef struct TaskNode TaskNode;
typedef void (*Callback)(TaskNode*,u16*,void*);
extern unsigned blocked(void*);
extern void effect(TaskNode*,u16*,void*);
extern TaskNode *create(Callback,u16,const u32*,TaskNode*);
TaskNode *RemainingBand43_00102B48(void *record,u8 mode,void *argument,TaskNode *parent)
{
 union {u32 words[7];u16 halfwords[14];} event;
 if((u8)blocked(record)) return 0;
 event.halfwords[10]=mode;
 event.words[1]=(u32)record;
 event.words[2]=(u32)argument;
 return create(effect,604,event.words,parent);
}
