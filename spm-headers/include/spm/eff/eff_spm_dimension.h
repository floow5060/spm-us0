#pragma once

#include <common.h>
#include <spm/effdrv.h>
#include <wii/mtx.h>

CPP_WRAPPER(spm::eff_spm_dimension)

USING(spm::effdrv::EffEntry)
USING(wii::mtx::Vec3)

typedef struct
{
/* 0x00 */ s32 frame;
/* 0x04 */ s32 state; // number of slits so far
/* 0x08 */ Vec3 position;
/* 0x14 */ f32 angleY;
/* 0x18 */ f32 scale;
/* 0x1C */ s32 animId;
/* 0x20 */ s32 duration; // in frames
/* 0x24 */ EffEntry * child; // the last slit
/* 0x28 */ bool pulsing;
/* 0x29 */ u8 padding_0x29[0x2c - 0x29];
} SpmDimensionWork;
SIZE_ASSERT(SpmDimensionWork, 0x2c)

CPP_WRAPPER_END()
