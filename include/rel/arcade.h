#pragma once

#include <common.h>
#include <spm/effdrv.h>
#include <wii/mtx.h>

typedef struct
{
/* 0x00 */ s32 state;
/* 0x04 */ s32 index;
/* 0x08 */ s32 iconId;
/* 0x0C */ f32 elapsed;
/* 0x10 */ Vec3 position;
/* 0x1C */ Vec3 rotation;
/* 0x28 */ Vec3 scale;
} ArcadeLifeIcon;
SIZE_ASSERT(ArcadeLifeIcon, 0x34)

typedef struct
{
/* 0x000 */ s32 mode;
/* 0x004 */ s32 count;
/* 0x008 */ s32 limit;
/* 0x00C */ ArcadeLifeIcon icons[10];
/* 0x214 */ Vec3 position;
/* 0x220 */ const char * sound;
} ArcadeLives;
SIZE_ASSERT(ArcadeLives, 0x224)

typedef struct
{
/* 0x00 */ s32 score;
/* 0x04 */ s32 displayedScore;
/* 0x08 */ Vec3 position;
/* 0x14 */ s32 mode;
/* 0x18 */ s32 difference;
} ArcadeScore;
SIZE_ASSERT(ArcadeScore, 0x1C)

typedef struct
{
/* 0x00 */ s32 magnitude;
/* 0x04 */ s32 amount;
/* 0x08 */ s32 state;
/* 0x0C */ s32 digits[6];
/* 0x24 */ f32 delay[6];
/* 0x3C */ EffEntry * effects[6];
/* 0x54 */ Vec3 position;
/* 0x60 */ f32 elapsed;
} ArcadeEffectEntry;
SIZE_ASSERT(ArcadeEffectEntry, 0x64)

typedef struct
{
    ArcadeEffectEntry entries[20];
} ArcadeEffects;
SIZE_ASSERT(ArcadeEffects, 0x7D0)

typedef struct
{
/* 0x00 */ s32 game;
/* 0x04 */ s32 unknown_0x04;
/* 0x08 */ s32 unknown_0x08;
/* 0x0C */ u8 unknown_0x0c[0x18 - 0x0C];
/* 0x18 */ s32 enabled;
/* 0x1C */ u8 unknown_0x1c[0x3C - 0x1C];
} ArcadeMenu;
SIZE_ASSERT(ArcadeMenu, 0x3C)

extern "C" {

void fn_1_5DE4C(ArcadeLives * lives);
void fn_1_5DE9C(ArcadeLives * lives);
s32 fn_1_5DEF8(ArcadeLives * lives);
void fn_1_5E144(ArcadeScore * counter, s32 amount);
void fn_1_5E170(ArcadeScore * counter, s32 score);
void fn_1_60C18(s32 tokens);
void fn_1_60E88(ArcadeEffects * work);
void fn_1_622B4(ArcadeMenu * menu);
void fn_1_622C0(ArcadeMenu * menu);

}
