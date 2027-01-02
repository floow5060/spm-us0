#pragma once

#include <common.h>
#include <spm/effdrv.h>

typedef struct
{
/* 0x00 */ s32 score;
/* 0x04 */ s32 digitCount;
/* 0x08 */ s32 state;
/* 0x0C */ f32 elapsed;
/* 0x10 */ s32 digits[7];
/* 0x2C */ s32 display[7];
/* 0x48 */ f32 stopTime[7];
/* 0x64 */ s32 ticks[7];
/* 0x80 */ s32 stopped;
/* 0x84 */ EffEntry * effect;
} ArcadeScoreRoll;
SIZE_ASSERT(ArcadeScoreRoll, 0x88)
OFFSET_ASSERT(ArcadeScoreRoll, stopped, 0x80)

typedef struct
{
/* 0x00 */ s32 score;
/* 0x04 */ s32 tokens;
/* 0x08 */ s32 state;
/* 0x0C */ s32 digitCount;
/* 0x10 */ f32 elapsed;
/* 0x14 */ s32 digits[7];
/* 0x30 */ s32 display[7];
/* 0x4C */ f32 stopTime[7];
/* 0x68 */ s32 ticks[7];
/* 0x84 */ s32 tokenDigits[3];
/* 0x90 */ s32 tokenDisplay[3];
/* 0x9C */ f32 tokenStopTime[3];
/* 0xA8 */ s32 tokenTicks[3];
/* 0xB4 */ s32 stopped;
/* 0xB8 */ EffEntry * effect;
/* 0xBC */ s32 sound;
/* 0xC0 */ s32 remaining;
/* 0xC4 */ s32 pendingPoints;
/* 0xC8 */ s32 step;
/* 0xCC */ s32 awarded;
/* 0xD0 */ s32 pointsPerToken;
/* 0xD4 */ s32 unknown_0xD4;
} ArcadeResult;
SIZE_ASSERT(ArcadeResult, 0xD8)
OFFSET_ASSERT(ArcadeResult, tokenDigits, 0x84)
OFFSET_ASSERT(ArcadeResult, effect, 0xB8)

extern "C" const f32 lbl_1_rodata_4AD24[];
extern "C" const f64 lbl_1_rodata_4AE20[];

enum { ZERO = 1, SHOW_TIME = 27, PAYOUT_INTERVAL = 45, DIGIT_INTERVAL = 46 };
