/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/081101DC.c
 * Original SHA-256: f6504a40d5f500864435b8caad1317be3678ce7771e2755268eb5e21acaa457d
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/control_flags.h"
/* Target bytes: f0b581b0061c0f1c151c3c88012c7ad0012c02dc002c05d075e080204000844254d070e02548311cc3f74afe2860782050210022331ccaf7bffda860204a111c423108783f200870131c433319781870111c443108781f200870093908780c70013908780c70053108780c700139ff200870013908780c70101c3c3001780470111c413108780c70013908780120404208701188c023db01181c0843108009480096012104220023cff782fde8600648311cc4f739fa686025e000007cd9940840090003f82e3a08c8a994082868c3f72dfe2860002816d16868c4f75dfa6860002810d1a868caf7bffda86000280ad107490a8807481040002208804a3108780a7002203880002001b0f0bc02bc084740090003ff9f0000 */
typedef struct { u16 phase; } Command;
typedef struct { void *auxiliary_task; void *palette_task; void *window_task; void *stage_task; } Payload;
extern const u8 gWindowTransitionAuxiliarySequence[] __asm__("data_0894D97C");
extern const u8 gWindowTransitionStageSequence[] __asm__("data_083A2EF8");
extern const u8 gWindowTransitionPaletteSequence[] __asm__("data_0894A9C8");
extern void *CreateDefinitionAuxiliaryTask(const void *, void *) __asm__("func_080D3E9C");
extern void *CreateAuthoredWindowChild(int, int, int, void *) __asm__("func_080DAD94");
extern void *CreateDefinitionStageTask(const void *, int, int, int, void *) __asm__("func_080DFD8C");
extern void *CreateDefinitionPaletteTask(const void *, void *) __asm__("func_080D4704");
extern void *PollAndReleaseDefinitionAuxiliaryTask(void *) __asm__("func_080D3F08");
extern void *PollAndReleaseDefinitionPaletteTask(void *) __asm__("func_080D4774");
extern void *PollAndReleaseAuthoredWindowChild(void *) __asm__("func_080DAE44");
enum WindowedDefinitionTransitionPhase {
    WINDOW_TRANSITION_INITIALIZE = 0,
    WINDOW_TRANSITION_IDLE = 1,
    WINDOW_TRANSITION_WAIT_RELEASES = 0x100,
    WINDOW_TRANSITION_COMPLETE = 2
};

u32 StepWindowedDefinitionTransition(void *task, Command *command, Payload *payload) __asm__("func_081101DC");
u32 StepWindowedDefinitionTransition(void *task, Command *command, Payload *payload)
{
    switch (command->phase) {
    case WINDOW_TRANSITION_INITIALIZE:
        payload->auxiliary_task = CreateDefinitionAuxiliaryTask(gWindowTransitionAuxiliarySequence, task);
        payload->window_task = CreateAuthoredWindowChild(120, 80, 0, task);
        g_control_flags_03000940.winin_lo = 63;
        g_control_flags_03000940.winin_hi = 63;
        g_control_flags_03000940.winout_lo = 31;
        g_control_flags_03000940.win0h_hi = 0;
        g_control_flags_03000940.win0h_lo = 0;
        g_control_flags_03000940.win0v_hi = 0;
        g_control_flags_03000940.win0v_lo = 255;
        g_control_flags_03000940.win1h_hi = 0;
        g_control_flags_03000940.win1h_lo = 0;
        g_control_flags_03000940.win1v_hi = 0;
        g_control_flags_03000940.win1v_lo = 255;
        g_control_flags_03000940.display |= 0x6000;
        payload->stage_task = CreateDefinitionStageTask(gWindowTransitionStageSequence, 1, 4, 0, task);
        payload->palette_task = CreateDefinitionPaletteTask(gWindowTransitionPaletteSequence, task);
        break;
    case WINDOW_TRANSITION_IDLE:
        break;
    case WINDOW_TRANSITION_WAIT_RELEASES:
        payload->auxiliary_task = PollAndReleaseDefinitionAuxiliaryTask(payload->auxiliary_task);
        if (payload->auxiliary_task) break;
        payload->palette_task = PollAndReleaseDefinitionPaletteTask(payload->palette_task);
        if (payload->palette_task) break;
        payload->window_task = PollAndReleaseAuthoredWindowChild(payload->window_task);
        if (payload->window_task) break;
        g_control_flags_03000940.display &= 0x9fff;
        g_control_flags_03000940.bldcnt_lo = 0;
        command->phase = WINDOW_TRANSITION_COMPLETE;
        break;
    }
    return 0;
}
