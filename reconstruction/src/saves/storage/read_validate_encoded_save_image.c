#include "ffta/types.h"

enum {
    SAVE_STANDARD_IMAGE_BYTES = 0x2fc4,
    SAVE_EXTENDED_IMAGE_BYTES = 0x3ca8,
    SAVE_SECTOR_BYTES = 0x1000,
    SAVE_SECTOR_BYTE_MASK = 0xfff,
    SAVE_SIGNATURE_BYTES = 8,
    SAVE_READ_LAST_RETRY = 2,
};

struct SaveSlotSectorList { u16 count; u8 sectors[16]; };
struct EncodedSaveHeaderView {
    u8 signature[8];
    u32 sequence,checksum;
    u8 slot,flags;
    u8 sectors[4];
    u8 unknown22;
};
typedef char SaveSlotSectorListSize[sizeof(struct SaveSlotSectorList)==20?1:-1];
extern const void *SaveStorageDevice;
extern const u8 SaveSignature[8];
extern u8 LastReadSaveSlot;
extern u32 GetSlotSectors(u8,struct SaveSlotSectorList *);
extern void ReadFlashSector(u16,u32,void *,u32);
extern int MemDiff(const void *,const void *,u32);
extern u32 CalculateSaveImageChecksum(const u8 *,u32,u32);
u32 ReadValidateEncodedSaveImage(u8 slot,u8 *image)
{
    struct SaveSlotSectorList sectors;
    u32 length = SAVE_EXTENDED_IMAGE_BYTES;
    struct EncodedSaveHeaderView *header;
    u32 last_sector_bytes;
    u16 attempt;
    if (slot <= 1)
        length = SAVE_STANDARD_IMAGE_BYTES;
    header = (struct EncodedSaveHeaderView *)image;
    if (SaveStorageDevice == 0)
        return 0;
    if ((u8)GetSlotSectors(slot,&sectors) != 4)
        return 0;
    last_sector_bytes = length - ((((length + SAVE_SECTOR_BYTE_MASK) >> 12) - 1) << 12);
    attempt = 0;
    do {
        u16 sector_index;
        for (sector_index = 0; sector_index < sectors.count; ++sector_index) {
            u8 sector = sectors.sectors[sector_index];
            if (sector_index < sectors.count - 1)
                ReadFlashSector(sector,0,image + sector_index * SAVE_SECTOR_BYTES,SAVE_SECTOR_BYTES);
            else
                ReadFlashSector(sector,0,image + sector_index * SAVE_SECTOR_BYTES,last_sector_bytes);
        }
        if (MemDiff(image,SaveSignature,SAVE_SIGNATURE_BYTES) == 0) {
            u32 expected_checksum = header->checksum;
            header->checksum = 0;
            header->sectors[0] = 0;
            header->sectors[1] = 0;
            header->sectors[2] = 0;
            header->sectors[3] = 0;
            header->unknown22 = 0;
            if (CalculateSaveImageChecksum(image,length,0) == expected_checksum) {
                header->checksum = expected_checksum;
                goto verified;
            }
        }
        ++attempt;
    } while (attempt <= SAVE_READ_LAST_RETRY);
    {
        register u32 failed_status asm("r0") = 0;
        /* Preserve the native numeric failed-validation result before its test. */
        asm("" : "+r" (failed_status));
        if (failed_status == 0)
            goto failed;
    }
verified:
    if (slot <= 1)
        LastReadSaveSlot = slot;
    return 1;
failed:
    return 0;
}
