/* Method-local interface declarations from the frozen build. */
#include "ffta/unsigned_types.h"
typedef signed char s8;
typedef signed short s16;
typedef struct { u16 id:10; u16 unknown_id_bits:6; u8 unknown2[2], assignment4, assignment5; } __attribute__((packed)) Mission;
typedef struct { u8 unknown0[22]; u16 mission_id; } Unit;
typedef struct {
    u8 unknown0[0x1199];
    u8 state, continuation, second_continuation, field119c, message;
    u8 unknown119e[2];
    u8 field11a0, field11a1, unknown11a2[2];
    u16 selection11a4, cursor11a6;
    u8 panel_count, unknown11a9[0x11ec - 0x11a9];
    u32 panel_records[(0x1450 - 0x11ec)/4];
    Mission *mission;
    Unit *unit;
} MissionRoot;
typedef struct { u8 unknown0[16]; u8 mode16, mode17; } MissionContext;
typedef struct { u8 unknown0[0x219e]; u16 last_mission; } MissionSave;
typedef struct {u16 held, pressed;} KeyState;
extern MissionRoot *mission_root;
extern MissionContext mission_context;
extern MissionSave mission_save;
extern KeyState keys;
extern u8 mission_display[];
typedef char root_size_check[sizeof(MissionRoot)==0x1458 ? 1 : -1];
extern u16 PollMessage(void);
extern void CloseMessage(void);
extern s8 GetConfirmation(void);
extern void SetMessageRoot(MissionRoot *);
extern void DrawMissionPane(void *, int, void *, s16, s16, u8);
extern void ResetPane(u8, u8, u8, u8);
extern void RememberMission(u16);
extern void ForgetMission(u16);
extern u8 AdvanceSelection(void);
extern void UpdateSelection(void);
extern u8 PollSelection(u8,u8,u8);
extern void HandleSelection(u8);
extern u8 SelectContinuation(void);
extern u8 AdvanceMode5(void);
extern u8 AdvanceMode6(void);
extern void InitializeMissionChoice(void);
extern void AdvanceMissionChoice(void);
extern void AdvanceMissionDetail(void);
extern void AdvanceMissionCommit(void);
extern void SetPanelMode(u8);
extern u16 PollPanel(void);
extern void PopulatePanel(void *,int);
extern u8 GetPanelMode(void);
extern void SetPanelRequest(u8,u8);
extern void ShowRootMessage(MissionRoot *,u8);
extern void ShowMessage(u8);
extern void ShowContextMessage(MissionRoot *,u8);
extern void SetGameFlag(u16,u8);
extern void AssignMission(Mission *,Unit *,u16,u16);
extern void RemoveMission(Mission *);
extern Mission * NextSpecialMission(void);

static inline u16 MissionId(Mission *mission)
{
    return mission->id;
}
u32 AdvanceMissionSelectionPanel(void)
{
    switch (mission_root->state) {
    case 0:
        InitializeMissionChoice();
        mission_root->continuation = 4;
        mission_root->state = 1;
        break;
    case 1:
        if (PollPanel()) mission_root->state = mission_root->continuation;
        break;
    case 2:
        if (PollMessage()) mission_root->state = mission_root->continuation;
        UpdateSelection();
        break;
    case 3: {
        u16 finished = PollMessage();
        PollPanel();
        if (finished) mission_root->state = mission_root->continuation;
        break;
    }
    case 18:
        ShowRootMessage(mission_root, mission_root->message);
        mission_root->continuation = mission_root->second_continuation;
        mission_root->state = 2;
        break;
    case 19:
        ShowContextMessage(mission_root, mission_context.mode16);
        mission_root->continuation = mission_root->second_continuation;
        mission_root->state = 2;
        break;
    case 4:
        if (PollSelection(0, 3, 0)) return AdvanceSelection();
        break;
    case 5:
        HandleSelection(0);
        UpdateSelection();
        break;
    case 6: {
        u8 next = SelectContinuation();
        if (next == 0) mission_root->field11a0 = 1;
        ShowRootMessage(mission_root, mission_root->message);
        mission_root->continuation = next;
        mission_root->state = 2;
        break;
    }
    case 7:
        ResetPane(0,0,0,0);
        SetPanelMode(4);
        PopulatePanel(mission_root->panel_records, mission_root->panel_count);
        mission_root->continuation = 8;
        mission_root->state = 1;
        break;
    case 8:
        AdvanceMissionChoice();
        break;
    case 20:
        CloseMessage();
        if (mission_root->unit) mission_root->unit->mission_id = 0;
        ShowMessage(76);
        mission_root->continuation = 7;
        mission_root->state = 2;
        break;
    case 9:
        AdvanceMissionDetail();
        break;
    case 10: {
        u8 changed = 0;
        switch(GetPanelMode()) {
        case 5: changed = AdvanceMode5(); break;
        case 6: changed = AdvanceMode6(); break;
        }
        if (changed) PollPanel();
        break;
    }
    case 11:
        ResetPane(0,0,0,0);
        SetPanelMode(6);
        SetPanelRequest(6,0);
        mission_root->continuation = 10;
        mission_root->state = 1;
        PollPanel();
        break;
    case 12:
        CloseMessage();
        if (mission_context.mode17 == 4) ShowMessage(86);
        mission_root->second_continuation = 5;
        mission_root->continuation = 19;
        mission_root->state = 2;
        break;
    case 13: {
        u8 choice = GetConfirmation();
        SetMessageRoot(mission_root);
        if ((s8)choice < 0) mission_root->state = 5;
        else if ((s8)choice > 0) {
            CloseMessage();
            mission_root->message = 85;
            mission_root->second_continuation = 15;
            mission_root->continuation = 18;
            mission_root->state = 2;
        } else {
            CloseMessage();
            mission_root->continuation = 14;
            mission_root->state = 2;
        }
        break;
    }
    case 14: {
        MissionRoot *selection = mission_root;
        if (selection->selection11a4 == 0) {
            selection->message = 79;
            mission_root->second_continuation = 17;
            mission_root->state = 18;
        } else {
            selection->cursor11a6 = 0;
            selection->field119c = 0;
            mission_root->message = 78;
            mission_root->second_continuation = 16;
            mission_root->state = 18;
        }
        DrawMissionPane(mission_display,0,0,20,17,1);
        break;
    }
    case 16:
        AdvanceMissionCommit();
        break;
    case 15:
        CloseMessage();
        mission_root->field11a1 = 0;
        mission_root->field11a0 = 1;
        mission_root->continuation = 0;
        mission_root->state = 2;
        break;
    case 17:
        if (keys.pressed & 1) {
            Mission *mission;
            mission_root->field11a1 = 0;
            SetPanelRequest(3,0);
            mission = mission_root->mission;
            AssignMission(mission, mission_root->unit, mission->assignment4, mission->assignment5);
            RememberMission(MissionId(mission_root->mission));
            mission_save.last_mission = mission_root->mission->id;
            if (MissionId(mission_root->mission) == 383) {
                Mission *pending;
                SetGameFlag(54,0);
                while ((pending = NextSpecialMission()) != 0) {
                    ForgetMission(MissionId(pending));
                    RemoveMission(pending);
                }
            }
            mission_root->state = 0;
            return 7;
        }
        break;
    }
    return 4;
}
