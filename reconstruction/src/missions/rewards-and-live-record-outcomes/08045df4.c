#ifndef MISSION_REWARD_TRANSACTION_04_INTERFACES_H
#define MISSION_REWARD_TRANSACTION_04_INTERFACES_H

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef signed int s32;

/* Real selected implementations; these declarations do not migrate helpers. */
extern u32 GetGameFlag(u16 flag);
extern void SetGameFlag(u16 flag, u16 value);
extern u8 ReadSaveByte(u16 index);
extern void WriteSaveByte(u16 index, u8 value);
extern void IP03_ApplyMissionProgress(u32 index);
extern void MR04_UpdateRecordOutcome(void *record, u8 outcome);
extern int IT01_QueuePending(u16 id, u8 category, u16 quantity);
extern u32 MR04_SelectRandomReward(void);
extern u16 WriteHalfwordTextWithMode(void *output, u32 value, u32 width);
extern u32 TextRoutine_08015110(void *context, const void *destination,
                              const u8 *text, u32 control, u32 mode);
extern u32 MR04_PanelTileAddress(u32 panel, u32 base, u32 x, u32 y);
extern void MR04_DrawRewardRow(u32 panel, u32 base, u32 x, u32 y,
                              u16 value, const void *text, u32 category,
                              u32 unknown_7, u8 unknown_8);
extern void MR04_FillRewardArea(u32 panel, u16 tile, u8 x, u8 y,
                               u32 width, u8 height);
extern void MR04_CpuSet(const void *source, void *destination, u32 control);

void PrepareMissionRewardRows(const u8 *record, u32 amount, u16 count,
                             const u16 *fallback_rewards);
void ApplyMissionRecordOutcome(volatile u8 *record, u16 outcome);

#endif


struct RewardRecord { u8 preceding[8]; u16 rewards[4]; } __attribute__((packed));
typedef char reward_record_size[(sizeof(struct RewardRecord) == 16) ? 1 : -1];

extern u8 *data_03002810;
#define ACTIVE_CONTEXT data_03002810
#define TEXT_CONTEXT (ACTIVE_CONTEXT + 0xc4cU)
#define PANEL_TILES 0x0600afe0U
#define SYSTEM_WORDS data_085668B0
struct SystemWords { const u8 *unused[10]; const u8 *amount_label; const u8 *unused11[2]; const u8 *count_label; };
extern const struct SystemWords data_085668B0;
#define BATTLE_WORDS battle_words
struct BattleWords { const u8 *unused[732]; const u8 *amount_unit; };
extern const struct BattleWords battle_words;

/* This prepares pending rows, not owned inventory. The existing transaction
 * controller later retries CommitPendingAcquisitions before outcome policy. */
void PrepareMissionRewardRows(const u8 *record, u32 amount, u16 count_arg,
                             const u16 *fallback_rewards)
{
    u16 glyphs[32];
    s32 index;
    u32 visible_rows;
    u32 reward;
    const u16 *tile_source;
    u32 count;

    {
        register u32 normalized_count __asm__("r6") = count_arg;
        /* Original R2->R6 normalization is the entry producer. Hand its
         * initialized value to the ordinary working count before helpers;
         * the compiler retains the later count/product lifetimes. */
        __asm__("" : : "r"(normalized_count));
        count = normalized_count;
    }
    {
        u32 destination = MR04_PanelTileAddress(5, PANEL_TILES, 0, 0);
        TextRoutine_08015110(TEXT_CONTEXT, (const void *)destination,
                            SYSTEM_WORDS.amount_label, 0, 1);
    }
    WriteHalfwordTextWithMode((u8 *)glyphs, (u16)amount, 5);
    if (amount != 0) {
        for (index = 0; index < 5; ++index) {
            if (glyphs[index] == 0x1881)
                glyphs[index] = 0x7340;
            else
                break;
        }
    } else {
        for (index = 0; index < 4; ++index) {
            if (glyphs[index] == 0x1881)
                glyphs[index] = 0x7340;
        }
    }
    MR04_DrawRewardRow(5, PANEL_TILES, 0, 2, 392, glyphs, 0, 0, 0);
    {
        u32 destination = MR04_PanelTileAddress(5, PANEL_TILES, 7, 2);
        TextRoutine_08015110(TEXT_CONTEXT, (const void *)destination,
                            BATTLE_WORDS.amount_unit, 0, 1);
    }
    if (count > 0) {
        WriteHalfwordTextWithMode((u8 *)glyphs, (u16)(10 * count), 4);
        for (index = 0; index < 5; ++index) {
            if (glyphs[index] == 0x1881)
                glyphs[index] = 0x7340;
            else
                break;
        }
    } else {
        WriteHalfwordTextWithMode((u8 *)glyphs, (u16)(10 * count), 4);
        for (index = 0; index < 3; ++index) {
            if (glyphs[index] == 0x1881)
                glyphs[index] = 0x7340;
            else
                break;
        }
    }

    tile_source = (const u16 *)0x06008a80U;
    {
        u32 destination = MR04_PanelTileAddress(5, PANEL_TILES, 0, 4);
        MR04_CpuSet(tile_source,
                    (void *)(destination + 16), 16);
    }
    tile_source += 16;
    {
        u32 destination = MR04_PanelTileAddress(5, PANEL_TILES, 1, 4);
        MR04_CpuSet(tile_source,
                    (void *)(destination + 16), 16);
    }
    MR04_FillRewardArea(5, 0xd000, 1, 6, 2, 2);
    {
        u32 destination = MR04_PanelTileAddress(5, PANEL_TILES, 2, 4);
        TextRoutine_08015110(TEXT_CONTEXT, (const void *)destination,
                            (const u8 *)glyphs, 0, 1);
    }
    {
        u32 destination = MR04_PanelTileAddress(5, PANEL_TILES, 6, 4);
        TextRoutine_08015110(TEXT_CONTEXT, (const void *)destination,
                            SYSTEM_WORDS.count_label, 0, 1);
    }

    visible_rows = 0;
    if (record != 0)
        reward = ((const struct RewardRecord *)record)->rewards[0];
    else
        reward = fallback_rewards[0];
    if (reward != 0) {
        if (reward > 375) {
            reward = (u16)(reward - 375);
            IT01_QueuePending(reward, 1, 1);
            MR04_DrawRewardRow(5, PANEL_TILES, 12, 2U * visible_rows,
                              reward, 0, 1, 0, 0);
        } else {
            IT01_QueuePending(reward, 0, 1);
            MR04_DrawRewardRow(5, PANEL_TILES, 12, 2U * visible_rows,
                              reward, 0, 0, 0, 0);
        }
        ++visible_rows;
    }
    /* Calls above may mutate the supplied record; read each later field live. */
    if (record != 0)
        reward = ((const struct RewardRecord *)record)->rewards[1];
    else
        reward = fallback_rewards[1];
    if (reward != 0) {
        if (reward > 375) {
            reward = (u16)(reward - 375);
            IT01_QueuePending(reward, 1, 1);
            MR04_DrawRewardRow(5, PANEL_TILES, 12, 2U * visible_rows,
                              reward, 0, 1, 0, 0);
        } else {
            IT01_QueuePending(reward, 0, 1);
            MR04_DrawRewardRow(5, PANEL_TILES, 12, 2U * visible_rows,
                              reward, 0, 0, 0, 0);
        }
        ++visible_rows;
    }
    if ((u8)GetGameFlag(0x207) == 0)
        return;
    if (record != 0)
        reward = ((const struct RewardRecord *)record)->rewards[2];
    else
        reward = fallback_rewards[2];
    if (reward != 0) {
        if (reward > 254)
            reward = (u16)MR04_SelectRandomReward();
        IT01_QueuePending(reward, 2, 1);
        MR04_DrawRewardRow(5, PANEL_TILES, 12, 2U * visible_rows,
                          reward, 0, 2, 0, 0);
        ++visible_rows;
    }
    if (record != 0)
        reward = ((const struct RewardRecord *)record)->rewards[3];
    else
        reward = fallback_rewards[3];
    if (reward != 0) {
        if (reward > 254)
            reward = (u16)MR04_SelectRandomReward();
        IT01_QueuePending(reward, 2, 1);
        MR04_DrawRewardRow(5, PANEL_TILES, 12, 2U * visible_rows,
                          reward, 0, 2, 0, 0);
    }
}
