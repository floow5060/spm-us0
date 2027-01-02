#pragma once

#include <common.h>
#include <spm/hitdrv.h>
#include <spm/npcdrv.h>

typedef struct
{
/* 0x00 */ HitObj * hit;
/* 0x04 */ HitObj * previousHit;
/* 0x08 */ Vec3 previousPosition;
} NpcWork21657CRecord;
SIZE_ASSERT(NpcWork21657CRecord, 0x14)

// Work of an NPC in unitWork[0]
typedef struct
{
/* 0x00 */ s32 unknown_0x0;
/* 0x04 */ s32 unknown_0x4;
/* 0x08 */ s32 unknown_0x8;
/* 0x0C */ s32 unknown_0xc;
/* 0x10 */ f32 gravRotation;
/* 0x14 */ Vec3 unknown_0x14;
/* 0x20 */ Vec3 unknown_0x20;
/* 0x2C */ u8 unknown_0x2c[0x38 - 0x2C];
/* 0x38 */ Vec3 unknown_0x38;
/* 0x44 */ u8 unknown_0x44[0x50 - 0x44];
/* 0x50 */ Vec3 surfaceDelta;
/* 0x5C */ f32 timeRate;
/* 0x60 */ f32 speed;
/* 0x64 */ f32 unknown_0x64;
/* 0x68 */ f32 angle;
/* 0x6C */ Vec3 unknown_0x6c;
/* 0x78 */ s32 axes; // which parts of unknown_0x38 are used, and in which order
/* 0x7C */ HitObj * movementHit;
/* 0x80 */ s32 unknown_0x80;
/* 0x84 */ HitObj * surfaceHit;
/* 0x88 */ HitObj * hit;
/* 0x8C */ NpcWork21657CRecord records[5];
} NpcWork21657C;
SIZE_ASSERT(NpcWork21657C, 0xF0)
OFFSET_ASSERT(NpcWork21657C, surfaceDelta, 0x50)
OFFSET_ASSERT(NpcWork21657C, timeRate, 0x5c)
OFFSET_ASSERT(NpcWork21657C, axes, 0x78)
OFFSET_ASSERT(NpcWork21657C, movementHit, 0x7c)
OFFSET_ASSERT(NpcWork21657C, surfaceHit, 0x84)
OFFSET_ASSERT(NpcWork21657C, hit, 0x88)
OFFSET_ASSERT(NpcWork21657C, records, 0x8c)

#ifdef __cplusplus
extern "C" {
#endif

BOOL fn_802167EC(HitCheckQuery * query, HitObj * hit);

#ifdef __cplusplus
}
#endif
