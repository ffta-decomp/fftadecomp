typedef unsigned char u8;
typedef unsigned int u32;
struct SharedRecordByte2 { u8 unknown00[2]; u8 field2; };
struct SharedContextRoot { u8 unknown00[48]; struct SharedRecordByte2 *record; };
extern struct SharedContextRoot gSharedContextRoot;


/* Physical pointer/byte roles are established; broader meaning is tentative. */
u32 ReadSharedContextByte2(void)
{
    return gSharedContextRoot.record->field2;
}
