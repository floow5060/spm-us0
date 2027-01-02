#pragma once

#include <common.h>
#include <rel/arcade.h>

typedef struct
{
/* 0x000 */ u8 unknown_0x0[4];
/* 0x004 */ s32 unknown_0x4;
/* 0x008 */ s32 character;
/* 0x00C */ u8 unknown_0xc[4];
/* 0x010 */ s32 unknown_0x10;
/* 0x014 */ u8 unknown_0x14[0x30 - 0x14];
/* 0x030 */ s32 round;
/* 0x034 */ u8 unknown_0x34[0xB4 - 0x34];
/* 0x0B4 */ s32 unknown_0xb4;
/* 0x0B8 */ u8 unknown_0xb8[8];
/* 0x0C0 */ s32 swapped;
/* 0x0C4 */ u8 unknown_0xc4[8];
/* 0x0CC */ ArcadeLives lives;
/* 0x2F0 */ ArcadeScore score;
/* 0x30C */ u8 unknown_0x30c[0x46C - 0x30C];
/* 0x46C */ ArcadeEffects effects;
/* 0xC3C */ ArcadeMenu menu;
/* 0xC78 */ u8 unknown_0xc78[0xC88 - 0xC78];
/* 0xC88 */ s32 unknown_0xc88;
/* 0xC8C */ u8 unknown_0xc8c[0xCA0 - 0xC8C];
} ShellGameWork;
SIZE_ASSERT(ShellGameWork, 0xCA0)
OFFSET_ASSERT(ShellGameWork, lives, 0xCC)
OFFSET_ASSERT(ShellGameWork, score, 0x2F0)
OFFSET_ASSERT(ShellGameWork, effects, 0x46C)
OFFSET_ASSERT(ShellGameWork, menu, 0xC3C)

extern "C" ShellGameWork * lbl_1_bss_E90;
