#pragma once

#include <common.h>
#include <spm/effdrv.h>
#include <wii/mtx.h>
#include <wii/gx.h>

CPP_WRAPPER(spm::eff_gonbaba)

USING(spm::effdrv::EffEntry)
USING(wii::mtx::Vec3)

// ...

typedef struct
{
/* 0x00 */ s32 type;
/* 0x04 */ Vec3 position;
/* 0x10 */ f32 velocityX;
/* 0x14 */ f32 velocityY;
/* 0x18 */ u8 unknown_0x18[4];
/* 0x1C */ s32 duration;
/* 0x20 */ s32 red;
/* 0x24 */ s32 green;
/* 0x28 */ s32 blue;
/* 0x2C */ s32 targetRed;
/* 0x30 */ s32 targetGreen;
/* 0x34 */ s32 targetBlue;
/* 0x38 */ s32 alpha;
/* 0x3C */ f32 scale;
/* 0x40 */ s16 delay;
/* 0x42 */ s16 unknown_0x42;
/* 0x44 */ f32 direction;
/* 0x48 */ f32 rotationZ;
/* 0x4C */ EffEntry * secondEffect;
/* 0x50 */ f32 angle;
/* 0x54 */ f32 angularVelocity;
} EffGonbabaBreath;
SIZE_ASSERT(EffGonbabaBreath, 0x58)
OFFSET_ASSERT(EffGonbabaBreath, secondEffect, 0x4c)

EffEntry * effGonbabaBreathEntry(f32 x, f32 y, f32 z, f32 scale, s32 type, s32 duration);

// ...

CPP_WRAPPER_END()
