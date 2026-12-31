#pragma once

#include <common.h>
#include <spm/effdrv.h>
#include <spm/npcdrv.h>

CPP_WRAPPER(spm::eff_mario_balloon)

USING(spm::effdrv::EffEntry)
USING(spm::npcdrv::NPCEntry)
USING(wii::mtx::Vec3)

typedef struct
{
/* 0x00 */ s32 direction;
/* 0x04 */ Vec3 position;
/* 0x10 */ f32 angleY;
/* 0x14 */ f32 baseScale;
/* 0x18 */ f32 scale;
/* 0x1C */ NPCEntry * npc; // NULL for Mario or the guide
/* 0x20 */ s32 cameraId;
/* 0x24 */ s32 timer;
/* 0x28 */ s32 alpha;
} MarioBalloonWork;
SIZE_ASSERT(MarioBalloonWork, 0x2c)

EffEntry * fn_800C9AD4(s32 direction, NPCEntry * npc);

CPP_WRAPPER_END()
