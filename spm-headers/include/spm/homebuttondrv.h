#pragma once

#include <common.h>
#include <spm/memory.h>
#include <wii/tpl.h>

CPP_WRAPPER(spm::homebuttondrv)

USING(wii::tpl::TPLHeader)
USING(spm::memory::SmartAllocation)

#define HOMEBUTTON_FLAG_OPEN 0x10
#define HOMEBUTTON_FLAG_CONTROLLER_DC 0x20
#define HOMEBUTTON_FLAG_FORBIDDEN 0x40

typedef struct
{
/* 0x00 */ s32 state;
/* 0x04 */ u16 flags;
/* 0x06 */ u8 unknown_0x6[0x10 - 0x6];
/* 0x10 */ u8 unknown_0x10;
/* 0x11 */ u8 unknown_0x11;
/* 0x12 */ u8 unknown_0x12[0x90 - 0x12];
/* 0x90 */ TPLHeader * tpl;
/* 0x94 */ SmartAllocation * efbCopy;
/* 0x98 */ u8 unknown_0x98[0xa0 - 0x98];
} HomeButtonWork;
SIZE_ASSERT(HomeButtonWork, 0xa0)

DECOMP_STATIC(HomeButtonWork * homebuttondrv_wp)

void homebuttonInit();
UNKNOWN_FUNCTION(func_802418c8)
bool homebuttonMain();
bool func_80242198();
UNKNOWN_FUNCTION(homebuttonAllowOpen)
UNKNOWN_FUNCTION(homebuttonForbidOpen)
UNKNOWN_FUNCTION(func_802421dc)
UNKNOWN_FUNCTION(func_802421f0)
UNKNOWN_FUNCTION(homebuttonDumpEfb)
UNKNOWN_FUNCTION(homebuttonDisp)

CPP_WRAPPER_END()
