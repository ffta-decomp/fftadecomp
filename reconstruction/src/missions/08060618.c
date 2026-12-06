#include "missions/interfaces/08060618_bindings.h"

enum NativePanelInputCommand {
    PANEL_COMMAND_CANCEL = 1,
    PANEL_COMMAND_CANCEL_VIA_CURSOR = 2,
    PANEL_COMMAND_ACCEPT = 3,
    PANEL_COMMAND_ACCEPT_VIA_CURSOR = 4,
    PANEL_COMMAND_TOGGLE = 6,
    PANEL_COMMAND_OPEN_RECORD_SCENE = 7,
    PANEL_COMMAND_OPEN_DETAIL = 8
};

enum NativePanelInputBit {
    PANEL_INPUT_CONFIRM = 1,
    PANEL_INPUT_CANCEL = 2,
    PANEL_INPUT_DETAIL = 4,
    PANEL_INPUT_RECORD_SCENE = 256,
    PANEL_INPUT_TOGGLE = 512
};

extern s16 ValidateNativePanelSelection(struct Object *, s16, u8 *)
    __asm__("P_Accept");

u32 PollSelectionPanelInput(struct Object *object) __asm__("CoreRegion30_00060618");
u32 PollSelectionPanelInput(struct Object *object)
{
    u32 detail;
    struct Config *config = &object->config;
    u8 changed = 0, navigation;
    u16 pressed = gKeys.pressed, result;

    if (pressed & PANEL_INPUT_DETAIL) {
        detail = P_Detail(object,
            (s16)C_Index(object->selector, (s8)object->effect.row));
        ((u16 *)gRoot)[15] = detail;
        if ((u16)detail) {
            ((u16 *)gRoot)[15] = detail - 1;
            gRoot->command = PANEL_COMMAND_OPEN_DETAIL;
            return 1;
        }
    }
    if (pressed & PANEL_INPUT_CANCEL) {
        P_ChannelSound(1, 105);
        if (config->flags & 8)
            gRoot->command = PANEL_COMMAND_CANCEL_VIA_CURSOR;
        else
            gRoot->command = PANEL_COMMAND_CANCEL;
        *((u8 *)gRoot + 23) = object->type;
        return 1;
    }
    if (pressed & PANEL_INPUT_CONFIRM) {
        result = ValidateNativePanelSelection(object,
            (s16)C_Index(object->selector, (s8)object->effect.row), &changed);
        if ((s16)result == -2) {
            P_ChannelSound(1, 107);
            return 0;
        }
        if (config->flags & 4)
            gRoot->command = PANEL_COMMAND_ACCEPT_VIA_CURSOR;
        else
            gRoot->command = PANEL_COMMAND_ACCEPT;
        if (changed)
            P_Sound(156);
        else if ((s16)result >= 0)
            P_Sound(100);
        else
            P_ChannelSound(1, 107);
        gRoot->result = result;
        *((u8 *)gRoot + 23) = object->type;
        return 1;
    }
    if ((config->flags & 32) && (pressed & PANEL_INPUT_TOGGLE)) {
        result = P_Toggle(object,
            (s16)C_Index(object->selector, (s8)object->effect.row));
        if ((s16)result == -2 || (s16)result == 2) {
            P_ChannelSound(1, 107);
            return 0;
        }
        if ((s16)result < 2)
            P_Sound(156);
        gRoot->command = PANEL_COMMAND_TOGGLE;
        gRoot->result = result;
        *((u8 *)gRoot + 23) = object->type;
        return 1;
    }
    if ((config->flags & 64) && (pressed & PANEL_INPUT_RECORD_SCENE) && object->script) {
        gRoot->command = PANEL_COMMAND_OPEN_RECORD_SCENE;
        return 1;
    }
    if (config->flags & 1) {
        if (P_Preview(object) && object->script)
            P_Stop(object);
    } else if (config->flags & 2) {
        navigation = P_Navigate(object);
        if (navigation && object->script)
            P_Stop(object);
        return navigation == 2;
    }
    return 0;
}
