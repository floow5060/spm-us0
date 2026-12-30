#pragma once

#include <common.h>

CPP_WRAPPER(spm::extdrv)

typedef struct
{
    const char * group;
    const char * anim;
    f32 unknown_0x8;
} ExtPoseDef;
SIZE_ASSERT(ExtPoseDef, 0xc)

typedef void (ExtCallback)();

void fn_80064A58(s32 count, ExtPoseDef * defs, ExtCallback * init, ExtCallback * update,
                 ExtCallback * display);
void fn_80065200();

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
