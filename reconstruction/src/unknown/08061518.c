typedef unsigned char u8;
typedef unsigned int u32;
extern u8 gDialogOutput[];
extern u8 gDialogState[];
extern void SetWindowRectangle(u32,u32,u32,u32);
extern void InitializeDialogRecord(void *,u32,u32,void *,void *,u32,u32,u32,u32,u32);
void InitializeBank9MenuRecord(void *record,u32 ordinal)
{
 u8 record_ordinal=ordinal;
 SetWindowRectangle(0,0,0,0);
 InitializeDialogRecord(record,9,record_ordinal,gDialogOutput,gDialogState,2,1,24,16,448);
}
