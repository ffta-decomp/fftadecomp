typedef unsigned char u8;
typedef struct { u8 prefix[52]; u8 readiness; } DefinitionRuntimeState;
extern DefinitionRuntimeState gDefinitionRuntimeState;

u8 CoreFrontier_0001BDB0(void)
{
    return gDefinitionRuntimeState.readiness;
}
