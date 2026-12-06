#include "ffta/unsigned_types.h"
typedef signed int s32;
typedef signed short s16;

#define REWARD_RECORDS ((const u8 *)gMissionRewardRows)
#define UNIT_SLOT_COUNT 24
#define UNIT_SLOT_STRIDE 0x108
#define OUTPUT_BYTES 0x108
#define DESCRIPTOR_BYTES 48

extern const u8 gMissionRewardRows[];
extern const u8 gMissionRewardUnitSlots[];
extern const u32 gRewardTemplatePointers[];

extern u8 GetMissionProperty(u16 mission_id, u16 selector);
extern u32 SelectMissionRewardGroupRoot(u32 mission_id);
extern u32 GetMissionRewardWeightBonus(u32 mission_id);
extern u32 NextRandom15(void);
extern s32 SignedModulo(s32 dividend, s32 divisor);
extern u8 GetGameFlag(u16 flag_id);
extern void SetGameFlag(u16 flag_id, u16 value);
extern u32 GetMissionRewardLevelAverage(void);
extern void CreateMissionRewardUnit(u8 *output, const u8 *descriptor,
                                   u32 level);

u32 SelectWeightedMissionReward(u32 mission_id, u8 *output)
{
    u8 descriptor[DESCRIPTOR_BYTES];
    u32 output_index;
    u32 descriptor_index;
    u32 selection_value;
    u32 table_root;
    u32 helper_root;
    u32 reward_bonus;
    const u8 *reward_record;
    u32 previous_weight = 0;
    u32 remaining_weight = 100;
    u32 mission_delta = mission_id - 123;
    u8 dispatch_value;
    u32 active_count;
    u32 slot_index;
    u16 ability_id;
    u32 zero_based_ability_id;
    u32 ability_word_index;
    u32 ability_bit_mask;
    s32 reward_level;

    for (output_index = 0; output_index < OUTPUT_BYTES; ++output_index)
        output[output_index] = 0;

    selection_value = GetMissionProperty((u16)mission_id, 29);
    if (selection_value == 0) {
        selection_value = SelectMissionRewardGroupRoot(mission_id);
        if (selection_value == 0)
            return 0;
    } else if (selection_value == 1) {
        helper_root = SelectMissionRewardGroupRoot(mission_id);
        if (helper_root > 1)
            selection_value = helper_root;
    }

    reward_bonus = GetMissionRewardWeightBonus(mission_id);
    table_root = selection_value == 1 ? 94 : selection_value;
    reward_record = REWARD_RECORDS + table_root * 12;

    for (;;) {
        u32 row_weight;
        s32 random_ticket;

        remaining_weight = (u8)(remaining_weight - previous_weight);
        row_weight = reward_record[0];
        if (mission_delta <= 4 ||
            (mission_id >= 384 && mission_id <= 388))
            row_weight = (u8)((row_weight & 0x7f) << 1);

        random_ticket = (s16)NextRandom15();
        random_ticket = SignedModulo(random_ticket,
                                     (s32)remaining_weight);
        if ((u32)random_ticket >= row_weight + reward_bonus) {
            previous_weight = row_weight;
            reward_record += 12;
            continue;
        }
        break;
    }

    dispatch_value = reward_record[2];
    if (dispatch_value == 0)
        return 0;

    if (dispatch_value >= 150 && dispatch_value <= 158 &&
        (dispatch_value & 1) == 0) {
        u32 special_index = (dispatch_value - 150) >> 1;

        if (GetGameFlag((u16)(600 + special_index)))
            return 0;
        if (mission_id != 384 + special_index &&
            GetGameFlag((u16)(618 + special_index)))
            return 0;

        for (descriptor_index = 0; descriptor_index < DESCRIPTOR_BYTES;
             ++descriptor_index)
            descriptor[descriptor_index] = 0;
        switch (dispatch_value) {
        case 150:
            descriptor[0] = 10;
            descriptor[1] = 84;
            *(u32 *)(descriptor + 20) |= 0x3c0;
            descriptor[40] = 9;
            descriptor[41] = 10;
            *(u16 *)(descriptor + 8) = 151;
            *(u16 *)(descriptor + 10) = 310;
            *(u16 *)(descriptor + 12) = 284;
            descriptor[44] = 10;
            break;
        case 152:
            descriptor[0] = 9;
            descriptor[1] = 83;
            *(u32 *)(descriptor + 20) |= 0x3f;
            descriptor[40] = 5;
            descriptor[41] = 6;
            *(u16 *)(descriptor + 8) = 156;
            *(u16 *)(descriptor + 10) = 258;
            *(u16 *)(descriptor + 12) = 315;
            descriptor[44] = 9;
            break;
        case 154:
            descriptor[0] = 4;
            descriptor[1] = 28;
            *(u32 *)(descriptor + 20) |= 0x6b;
            *(u32 *)(descriptor + 24) |= 0x20000000;
            descriptor[40] = 62;
            *(u16 *)(descriptor + 8) = 104;
            *(u16 *)(descriptor + 10) = 319;
            *(u16 *)(descriptor + 12) = 276;
            descriptor[44] = 4;
            break;
        case 156:
            descriptor[0] = 12;
            descriptor[1] = 35;
            *(u32 *)(descriptor + 28) |= 0x5d000;
            descriptor[40] = 83;
            *(u16 *)(descriptor + 8) = 184;
            *(u16 *)(descriptor + 10) = 320;
            *(u16 *)(descriptor + 12) = 276;
            descriptor[44] = 12;
            break;
        case 158:
            descriptor[0] = 94;
            descriptor[1] = 115;
            *(u32 *)(descriptor + 20) |= 0x1f;
            *(u16 *)(descriptor + 8) = 44;
            *(u16 *)(descriptor + 10) = 293;
            *(u16 *)(descriptor + 12) = 269;
            *(u16 *)(descriptor + 14) = 255;
            *(u16 *)(descriptor + 16) = 351;
            descriptor[44] = 6;
            break;
        }

        for (slot_index = 0; slot_index < UNIT_SLOT_COUNT; ++slot_index) {
            const u8 *unit_slot = gMissionRewardUnitSlots +
                                 slot_index * UNIT_SLOT_STRIDE;
            if (unit_slot[4] != 0 && unit_slot[4] == descriptor[0])
                return 0;
        }
    } else {
        for (descriptor_index = 0; descriptor_index < DESCRIPTOR_BYTES;
             ++descriptor_index)
            descriptor[descriptor_index] = 0;
        descriptor[0] = 1;
        descriptor[1] = reward_record[3];
        ability_id = *(const u16 *)(reward_record + 4);
        if (ability_id != 0) {
            zero_based_ability_id = ability_id - 1;
            ability_word_index = zero_based_ability_id >> 5;
            ability_bit_mask = 1u << (zero_based_ability_id & 31);
            ((u32 *)(descriptor + 20))[ability_word_index] |= ability_bit_mask;
        }
        ability_id = *(const u16 *)(reward_record + 6);
        if (ability_id != 0) {
            zero_based_ability_id = ability_id - 1;
            ability_word_index = zero_based_ability_id >> 5;
            ability_bit_mask = 1u << (zero_based_ability_id & 31);
            ((u32 *)(descriptor + 20))[ability_word_index] |= ability_bit_mask;
        }

        switch (dispatch_value) {
        case 138:
        case 139:
            descriptor[44] = 93;
            break;
        case 140:
            descriptor[44] = 27;
            break;
        case 142:
            descriptor[44] = 94;
            break;
        case 144:
            descriptor[44] = 95;
            break;
        case 146:
            descriptor[44] = 97;
            break;
        case 148:
            descriptor[44] = 96;
            break;
        }

        if (descriptor[44] != 0) {
            for (slot_index = 0; slot_index < UNIT_SLOT_COUNT; ++slot_index) {
                const u8 *unit_slot = gMissionRewardUnitSlots +
                                     slot_index * UNIT_SLOT_STRIDE;
                if (unit_slot[4] != 0 &&
                    *(const u32 *)unit_slot ==
                    gRewardTemplatePointers[descriptor[44]])
                    return 0;
            }
        }
    }

    descriptor[3] = (u8)GetMissionRewardLevelAverage();
    reward_level = descriptor[3] + reward_record[1] - 3;
    if (reward_level <= 0)
        reward_level = 1;
    else if (reward_level > 99)
        reward_level = 99;

    CreateMissionRewardUnit(output, descriptor, (u8)reward_level);

    active_count = 0;
    for (slot_index = 0; slot_index < UNIT_SLOT_COUNT; ++slot_index) {
        const u8 *unit_slot = gMissionRewardUnitSlots +
                             slot_index * UNIT_SLOT_STRIDE;
        if (unit_slot[4] != 0)
            ++active_count;
    }
    SetGameFlag(1447, active_count <= 5);
    return 1;
}
