#pragma once

#include <common.h>
#include <rel/arcade.h>

typedef struct
{
/* 0x00 */ s32 id;
/* 0x04 */ Vec3 position;
/* 0x10 */ u8 unknown_0x10[0x34 - 0x10];
/* 0x34 */ s32 face;
/* 0x38 */ u8 unknown_0x38[8];
/* 0x40 */ f32 angle;
/* 0x44 */ u8 unknown_0x44[4];
/* 0x48 */ Vec3 offset;
/* 0x54 */ u32 flags;
/* 0x58 */ u8 unknown_0x58[0x64 - 0x58];
} PanelCard;
SIZE_ASSERT(PanelCard, 0x64)

typedef struct
{
/* 0x00 */ u8 unknown_0x00[4];
/* 0x04 */ s32 type;
/* 0x08 */ u8 unknown_0x08[4];
/* 0x0C */ Vec3 position;
/* 0x18 */ u8 unknown_0x18[4];
/* 0x1C */ f32 angle;
/* 0x20 */ u8 unknown_0x20[0x30 - 0x20];
/* 0x30 */ Vec3 offset;
/* 0x3C */ u8 unknown_0x3C[4];
/* 0x40 */ u32 flags;
/* 0x44 */ u8 unknown_0x44[4];
/* 0x48 */ Vec3 start;
/* 0x54 */ Vec3 target;
} PanelBonus;
SIZE_ASSERT(PanelBonus, 0x60)

typedef struct
{
/* 0x0000 */ u8 unknown_0x0[0x28];
/* 0x0028 */ f32 delta;
/* 0x002C */ u8 unknown_0x2C[0x48 - 0x2C];
/* 0x0048 */ s32 cardCount;
/* 0x004C */ u8 unknown_0x4C[8];
/* 0x0054 */ PanelCard cards[20];
/* 0x0824 */ PanelBonus bonuses[2];
/* 0x08E4 */ Vec3 cursor;
/* 0x08F0 */ s32 poseId;
/* 0x08F4 */ u8 unknown_0x8F4[8];
/* 0x08FC */ s32 selected;
/* 0x0900 */ u8 unknown_0x900[0x10];
/* 0x0910 */ ArcadeLives lives;
/* 0x0B34 */ u8 unknown_0xB34[4];
/* 0x0B38 */ s32 score;
/* 0x0B3C */ s32 resultState;
/* 0x0B40 */ u8 unknown_0xB40[0xB54 - 0xB40];
/* 0x0B54 */ f32 resultX;
/* 0x0B58 */ f32 resultTime;
/* 0x0B5C */ u8 unknown_0xB5C[0xC34 - 0xB5C];
/* 0x0C34 */ ArcadeScore counter;
/* 0x0C50 */ u8 unknown_0xC50[0x10];
/* 0x0C60 */ ArcadeEffects effects;
/* 0x1430 */ u8 unknown_0x1430[0x144C - 0x1430];
/* 0x144C */ ArcadeMenu menu;
/* 0x1488 */ u8 unknown_0x1488[0x1498 - 0x1488];
/* 0x1498 */ s32 stageCounts[30];
/* 0x1510 */ u8 unknown_0x1510[4];
/* 0x1514 */ s32 unknown_0x1514;
/* 0x1518 */ u8 unknown_0x1518[0x1530 - 0x1518];
} PanelWork;
SIZE_ASSERT(PanelWork, 0x1530)
OFFSET_ASSERT(PanelWork, bonuses, 0x824)
OFFSET_ASSERT(PanelWork, cursor, 0x8E4)
OFFSET_ASSERT(PanelWork, effects, 0xC60)

extern "C" PanelWork * lbl_1_bss_E8C;
extern "C" const f32 lbl_1_rodata_48BB8[];
extern "C" const char lbl_1_rodata_48920[];
extern "C" void fn_1_60F14(ArcadeEffects * work, Vec3 position, s32 value);

enum
{
    PANEL_SECOND = 3, PANEL_ZERO, PANEL_TICKS = 7, PANEL_HALF_TURN = 13,
    PANEL_END = 19, PANEL_HEIGHT = 27, PANEL_RADIANS = 37,
    PANEL_ARC = 62, PANEL_SCORE_OFFSET = 64
};
