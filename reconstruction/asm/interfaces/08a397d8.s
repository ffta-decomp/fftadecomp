.syntax unified
.thumb
.global SpriteOamActiveBank
.set SpriteOamActiveBank, 0x03000028
.global SpriteOamBanks
.set SpriteOamBanks, 0x03000030
.global SpriteOamUsedCounts
.set SpriteOamUsedCounts, 0x03000020
.global EmitSpriteEntries
.thumb_set EmitSpriteEntries, 0x08a39459
