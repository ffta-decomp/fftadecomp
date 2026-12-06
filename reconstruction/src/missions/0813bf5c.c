/* Method-local interface declarations from the frozen build. */
typedef unsigned char u8;
extern u8 gPhase;
extern u8 gLocalFlag;
extern u8 gTask[];
extern u8 gTaskData[];
extern u8 gTaskWork[];
extern void CallbackA(void);
extern void CallbackB(void);
extern void Setup(void);
extern void InitTask(void *,void *,void *,int);
extern void SetTaskCallback(void *,int,void (*)(void));
extern void PollTask(void *,int);
extern u8 GetGameFlag(int);
extern void TriggerEvent(int);
extern void ContinueEvent(void);
extern void Teardown(void);
extern u8 CheckCompletion(void);
extern void FinishMode(void);
extern void ChangeMode(int);

void AdvancePairedTaskSceneMode(void *unused,u8 *state)
{
    switch (*state) {
    case 0:
        gLocalFlag = 0;
        Setup();
        InitTask(gTask,gTaskData,gTaskWork,1);
        SetTaskCallback(gTask,0,CallbackA);
        gPhase = *state = 1;
        break;
    case 1:
        PollTask(gTask,1);
        *state = gPhase;
        if (GetGameFlag(68) && *state == 2) {
            TriggerEvent(5);
            ContinueEvent();
            *state = 255;
        }
        break;
    case 2:
        InitTask(gTask,gTaskData,gTaskWork,1);
        SetTaskCallback(gTask,0,CallbackB);
        gPhase = *state = 3;
        break;
    case 3:
        PollTask(gTask,1);
        *state = gPhase;
        break;
    case 255:
        Teardown();
        if (CheckCompletion()) FinishMode();
        else ChangeMode(5);
        break;
    }
}
