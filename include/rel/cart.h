#pragma once

#include <common.h>
#include <wii/mtx.h>

typedef struct
{
/* 0x00 */ u16 flags;
/* 0x02 */ s16 route;
/* 0x04 */ Vec3 axisX;
/* 0x10 */ Vec3 axisY;
/* 0x1C */ Vec3 axisZ;
/* 0x28 */ Vec3 position;
/* 0x34 */ Vec3 origin;
/* 0x40 */ u8 unknown_0x40[8];
/* 0x48 */ Vec3 routeDirection;
/* 0x54 */ u8 unknown_0x54[0x90 - 0x54];
/* 0x90 */ f32 wheelAngle;
/* 0x94 */ f32 phase;
/* 0x98 */ f32 amplitude;
/* 0x9C */ f32 tilt;
/* 0xA0 */ Mtx34 rotation;
} CartWork11;
SIZE_ASSERT(CartWork11, 0xD0)
OFFSET_ASSERT(CartWork11, routeDirection, 0x48)
OFFSET_ASSERT(CartWork11, position, 0x28)
OFFSET_ASSERT(CartWork11, wheelAngle, 0x90)
OFFSET_ASSERT(CartWork11, rotation, 0xA0)

extern "C" CartWork11 * lbl_1_bss_2C8;

typedef struct
{
/* 0x00 */ u16 flags;
/* 0x02 */ s16 route;
/* 0x04 */ Vec3 axisX;
/* 0x10 */ Vec3 axisY;
/* 0x1C */ Vec3 axisZ;
/* 0x28 */ u8 unknown_0x28[0x4C - 0x28];
/* 0x4C */ Vec3 position;
/* 0x58 */ Vec3 origin;
/* 0x64 */ u8 unknown_0x64[8];
/* 0x6C */ Vec3 routeDirection;
/* 0x78 */ u8 unknown_0x78[0xB4 - 0x78];
/* 0xB4 */ f32 wheelAngle;
/* 0xB8 */ u8 unknown_0xB8[0xC4 - 0xB8];
/* 0xC4 */ f32 phase;
/* 0xC8 */ f32 amplitude;
/* 0xCC */ f32 tilt;
/* 0xD0 */ Mtx34 rotation;
} CartWork12;
SIZE_ASSERT(CartWork12, 0x100)
OFFSET_ASSERT(CartWork12, position, 0x4C)
OFFSET_ASSERT(CartWork12, wheelAngle, 0xB4)
OFFSET_ASSERT(CartWork12, rotation, 0xD0)

extern "C" CartWork12 * lbl_1_bss_2D0;

typedef struct
{
/* 0x00 */ u16 flags;
/* 0x02 */ s16 route;
/* 0x04 */ Vec3 axisX;
/* 0x10 */ Vec3 axisY;
/* 0x1C */ Vec3 axisZ;
/* 0x28 */ u8 unknown_0x28[0x4C - 0x28];
/* 0x4C */ Vec3 position;
/* 0x58 */ Vec3 origin;
/* 0x64 */ u8 unknown_0x64[8];
/* 0x6C */ Vec3 routeDirection;
/* 0x78 */ u8 unknown_0x78[0xB0 - 0x78];
/* 0xB0 */ f32 wheelAngle;
/* 0xB4 */ u8 unknown_0xB4[0xC0 - 0xB4];
/* 0xC0 */ f32 phase;
/* 0xC4 */ f32 amplitude;
/* 0xC8 */ f32 tilt;
/* 0xCC */ Mtx34 rotation;
} CartWork13;
SIZE_ASSERT(CartWork13, 0xFC)
OFFSET_ASSERT(CartWork13, position, 0x4C)
OFFSET_ASSERT(CartWork13, wheelAngle, 0xB0)
OFFSET_ASSERT(CartWork13, rotation, 0xCC)

extern "C" CartWork13 * lbl_1_bss_2E0;
