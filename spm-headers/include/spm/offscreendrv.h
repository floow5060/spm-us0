#pragma once

#include <common.h>
#include <spm/memory.h>
#include <wii/gx/GXTexture.h>

CPP_WRAPPER(spm::offscreendrv)

USING(spm::memory::SmartAllocation)
USING(wii::gx::GXTexFmt)
USING(wii::gx::GXTexObj)

#define OFFSCREEN_NAME_LENGTH 16

typedef struct
{
/* 0x00 */ u32 flags;
/* 0x04 */ char name[OFFSCREEN_NAME_LENGTH];
/* 0x14 */ s32 type;
/* 0x18 */ u16 left;
/* 0x1A */ u16 top;
/* 0x1C */ u16 right;
/* 0x1E */ u16 bottom;
/* 0x20 */ GXTexObj texture;
/* 0x40 */ GXTexFmt copyFormat;
/* 0x44 */ GXTexFmt textureFormat;
/* 0x48 */ SmartAllocation * allocation;
/* 0x4C */ u16 prevLeft;
/* 0x4E */ u16 prevTop;
/* 0x50 */ u16 prevRight;
/* 0x52 */ u16 prevBottom;
} OffscreenEntry;
SIZE_ASSERT(OffscreenEntry, 0x54)

void offscreenInit();
void offscreenReset();
s32 offscreenEntry(const char * name);
void offscreenDisp(s32 cameraId, void * param);
void offscreenMain();
void offscreenAddBoundingBox(s32 id, u16 left, u16 top, u16 right, u16 bottom);
BOOL fn_80034F84(s32 id, u16 * left, u16 * top, u16 * right, u16 * bottom);
void fn_80034FE0(s32 id, GXTexObj ** texture, SmartAllocation ** allocation);
s32 offscreenNameToId(const char * name);
BOOL fn_80035100(const char * name);
const char * fn_80035198(s32 id);
OffscreenEntry * fn_800351B0(const char * name);
void offscreenDelete(const char * name);
BOOL offscreenGetBoundingBox2(s32 id, u16 * left, u16 * top, u16 * right, u16 * bottom);
void offscreenSetEntryType(const char * name, u32 type);

CPP_WRAPPER_END()
