#pragma once

#include <common.h>
#include <wii/mtx.h>

CPP_WRAPPER(spm::extdrv)

typedef struct
{
    const char * group;
    const char * anim;
    f32 unknown_0x8;
} ExtPoseDef;
SIZE_ASSERT(ExtPoseDef, 0xc)

typedef struct
{
/* 0x00 */ u32 flags; // 1 visible, 2 turns towards the camera
/* 0x04 */ f32 angle;
/* 0x08 */ u8 unknown_0x8[0xc - 0x8];
/* 0x0C */ Mtx34 * matrix;
/* 0x10 */ s32 textureId;
/* 0x14 */ f32 dispAngle; // moves to targetAngle
/* 0x18 */ u8 unknown_0x18[0x1c - 0x18];
/* 0x1C */ f32 targetAngle;
} ExtPose;
SIZE_ASSERT(ExtPose, 0x20)

typedef void (ExtCallback)();

void fn_80064A58(s32 count, ExtPoseDef * defs, ExtCallback * init, ExtCallback * update,
                 ExtCallback * display);
void fn_80065200();
ExtPose * fn_80065724();

void extInit();
UNKNOWN_FUNCTION(extInit)
UNKNOWN_FUNCTION(extEntry)
UNKNOWN_FUNCTION(extMakeTexture)
UNKNOWN_FUNCTION(extReset)
void extMain();
UNKNOWN_FUNCTION(compare)
UNKNOWN_FUNCTION(extGetPosePtr)
UNKNOWN_FUNCTION(func_80065848)
UNKNOWN_FUNCTION(extDraw)
UNKNOWN_FUNCTION(extLoadRenderMode)
UNKNOWN_FUNCTION(extLoadVertex)
UNKNOWN_FUNCTION(extLoadTexture)
UNKNOWN_FUNCTION(extLoadTextureExit)
UNKNOWN_FUNCTION(extLoadTev)

CPP_WRAPPER_END()
