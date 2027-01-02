#pragma once

#include <common.h>
#include <spm/filemgr.h>
#include <wii/os/OSTime.h>

typedef struct
{
/* 0x00 */ u8 unknown_0x0[0x18];
/* 0x18 */ FileEntry * imageFile;
/* 0x1C */ s32 imageState;
/* 0x20 */ u32 imageIndex;
/* 0x28 */ OSTime imageStart;
/* 0x30 */ s32 alpha;
/* 0x34 */ bool changedLanguage;
/* 0x35 */ u8 unknown_0x35[0x40 - 0x35];
} CreditsWork;
SIZE_ASSERT(CreditsWork, 0x40)
OFFSET_ASSERT(CreditsWork, imageStart, 0x28)
OFFSET_ASSERT(CreditsWork, changedLanguage, 0x34)

extern "C" CreditsWork * lbl_1_bss_B40;
