#pragma once

#include <common.h>
#include <spm/effdrv.h>
#include <wii/mtx.h>
#include <wii/gx.h>

CPP_WRAPPER(spm::eff_fire)

USING(spm::effdrv::EffEntry)
USING(wii::mtx::Vec3)

// ...

typedef struct
{
/* 0x00 */ s32 type;
/* 0x04 */ Vec3 pos;
/* 0x10 */ u8 alpha;
/* 0x11 */ u8 unknown_0x11[3];
/* 0x14 */ s32 duration;
/* 0x18 */ s32 frame;
/* 0x1C */ f32 scale;
/* 0x20 */ s32 textureIndex;
/* 0x24 */ s32 nextTextureIndex;
/* 0x28 */ s32 frameCount;
/* 0x2C */ s32 textureCount;
/* 0x30 */ s32 blend;
/* 0x34 */ s32 key;
/* 0x38 */ s32 elapsed;
/* 0x3C */ f32 pulse;
/* 0x40 */ f32 scaleX;
/* 0x44 */ f32 scaleY;
/* 0x48 */ s32 fixedFacing;
/* 0x4C */ s32 pane;
} EffFire;
SIZE_ASSERT(EffFire, 0x50)

EffEntry * effFireEntry(f32 x, f32 y, f32 z, f32 scale, s32 type, s32 duration);

// ...

CPP_WRAPPER_END()
