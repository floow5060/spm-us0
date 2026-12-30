#pragma once

#include <common.h>
#include <wii/gx.h>
#include <wii/mtx.h>

CPP_WRAPPER(spm::lightdrv)

USING(wii::gx::GXColor)
USING(wii::mtx::Vec3)

typedef struct
{
    u16 flags;
    char name[32];
    u8 unknown_0x22[2];
    Vec3 position;
    Vec3 unknown_0x30;
    u8 unknown_0x3c[0xc];
    GXColor colour;
    f32 unknown_0x4c;
    f32 unknown_0x50;
    u8 unknown_0x54[0xc];
} MapLight;
SIZE_ASSERT(MapLight, 0x60)
OFFSET_ASSERT(MapLight, colour, 0x48)

void lightInit();
void lightReInit();
void lightMain();
UNKNOWN_FUNCTION(lightEntry)
MapLight * lightNameToPtr(const char * name);
s32 fn_8007E774(Vec3 * pos, MapLight ** lights, s32 capacity, u32 mask);
DECOMP_STATIC(UNKNOWN_FUNCTION(lightdrv_sort))
UNKNOWN_FUNCTION(lightGetNearObj)
MapLight * lightGetAmbient();
MapLight * lightGetCharaAmbient();
BOOL lightCheckCharaLight();
MapLight * lightGetPaper();

CPP_WRAPPER_END()
