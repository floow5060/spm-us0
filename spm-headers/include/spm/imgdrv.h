#pragma once

#include <common.h>
#include <wii/mtx.h>
#include <wii/os/OSTime.h>

CPP_WRAPPER(spm::imgdrv)

USING(wii::mtx::Mtx34)
USING(wii::os::OSTime)

#define IMG_NAME_LENGTH 16

typedef struct
{
/* 0x00 */ u32 flags;
/* 0x04 */ u16 x;
/* 0x06 */ u16 y;
/* 0x08 */ u8 unknown_0x8[8];
/* 0x10 */ s32 offscreenId;
/* 0x14 */ s32 unknown_0x14;
/* 0x18 */ s32 unknown_0x18;
/* 0x1C */ u8 unknown_0x1c[0x40 - 0x1c];
/* 0x40 */ s32 unknown_0x40;
} ImgCapture;
SIZE_ASSERT(ImgCapture, 0x44)

typedef struct
{
/* 0x000 */ ImgCapture captures[3];
/* 0x0CC */ u32 flags;
/* 0x0D0 */ s32 releaseType;
/* 0x0D4 */ char name[IMG_NAME_LENGTH];
/* 0x0E4 */ u16 width;
/* 0x0E6 */ u16 height;
/* 0x0E8 */ f32 x;
/* 0x0EC */ f32 y;
/* 0x0F0 */ u8 unknown_0xf0[0xfc - 0xf0];
/* 0x0FC */ f32 z;
/* 0x100 */ s32 unknown_0x100;
/* 0x104 */ s32 paperPoseId;
/* 0x108 */ const char * paperAnimName;
/* 0x10C */ u8 unknown_0x10c[4];
/* 0x110 */ OSTime paperStartTime;
/* 0x118 */ f32 paperLoops;
/* 0x11C */ f32 unknown_0x11c;
/* 0x120 */ Mtx34 mtx;
/* 0x150 */ s32 unknown_0x150;
/* 0x154 */ s32 unknown_0x154;
/* 0x158 */ f32 unknown_0x158;
/* 0x15C */ f32 unknown_0x15c;
} ImgEntry;
SIZE_ASSERT(ImgEntry, 0x160)

s32 fn_80076B74(const char * name, s32 releaseType);
ImgEntry * fn_80076F54(const char * name, s32 releaseType);
void fn_80077060(ImgEntry * img);
void fn_80077070(ImgEntry * img, s32 releaseType);

UNKNOWN_FUNCTION(func_8007508c)
UNKNOWN_FUNCTION(func_80075290)
UNKNOWN_FUNCTION(func_80075530)
UNKNOWN_FUNCTION(func_80075554)
UNKNOWN_FUNCTION(func_80075b40)
UNKNOWN_FUNCTION(func_8007634c)
UNKNOWN_FUNCTION(func_80076620)
UNKNOWN_FUNCTION(func_80076750)
UNKNOWN_FUNCTION(func_80076abc)
void imgInit();
UNKNOWN_FUNCTION(func_80076bb4)
UNKNOWN_FUNCTION(func_80076c8c)
void imgMain();
UNKNOWN_FUNCTION(func_8007706c)
UNKNOWN_FUNCTION(func_8007711c)
UNKNOWN_FUNCTION(func_80077178)
UNKNOWN_FUNCTION(func_80077188)
UNKNOWN_FUNCTION(func_80077240)

CPP_WRAPPER_END()
