#pragma once

#include <common.h>
#include <spm/hitdrv.h>
#include <spm/mario.h>
#include <wii/mtx.h>

CPP_WRAPPER(spm::mot_fairy_enemy)

USING(spm::hitdrv::HitObj)
USING(spm::mario::MarioJumpFallPara)
USING(wii::mtx::Vec3)

// Boomer allocates 0xd0 bytes for the bomb in fn_801639BC.
typedef struct
{
/* 0x00 */ u16 flags; // 1: rising, 2: falling, 4: no gravity, 0x800: background
/* 0x02 */ s16 is3d;
/* 0x04 */ f32 unknown_0x4;
/* 0x08 */ s32 unknown_0x8;
/* 0x0C */ s32 poseId;
/* 0x10 */ s32 sfxId;
/* 0x14 */ s32 state;
/* 0x18 */ f32 timer;
/* 0x1C */ f32 scale;
/* 0x20 */ f32 width;
/* 0x24 */ f32 height;
/* 0x28 */ f32 radius;
/* 0x2C */ f32 enemyRadius;
/* 0x30 */ HitObj * hit;
/* 0x34 */ Vec3 position;
/* 0x40 */ f32 speed;
/* 0x44 */ f32 angle;
/* 0x48 */ f32 dispAngle; // of the model, in degrees
/* 0x4C */ MarioJumpFallPara jump;
/* 0x80 */ Vec3 lastBounce;
/* 0x8C */ f32 bounceSpeed;
/* 0x90 */ Vec3 direction;
/* 0x9C */ f32 velocity;
/* 0xA0 */ Vec3 returnOffset; // relative to Mario
/* 0xAC */ Vec3 right; // basis at the start of the return
/* 0xB8 */ Vec3 up;
/* 0xC4 */ Vec3 forward;
} BombWork;
OFFSET_ASSERT(BombWork, position, 0x34)
OFFSET_ASSERT(BombWork, jump, 0x4c)
OFFSET_ASSERT(BombWork, bounceSpeed, 0x8c)
OFFSET_ASSERT(BombWork, forward, 0xc4)
SIZE_ASSERT(BombWork, 0xd0)

void fn_801632F0(BombWork * work);

CPP_WRAPPER_END()
