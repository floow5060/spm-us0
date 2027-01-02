#pragma once

#include <common.h>
#include <spm/filemgr.h>
#include <wii/gx.h>

CPP_WRAPPER(spm::eff_sub)

USING(spm::filemgr::FileEntry)
USING(wii::gx::GXColor)
USING(wii::mtx::Mtx34)

// The first entry reserves its first four bytes before the name.
typedef struct
{
    char name[32];
    union
    {
        u32 firstAnim;
        void * body;
    };
    u32 animCount;
    union
    {
        u32 nodeBase;
        u16 textureCount;
    };
} EffdataGroup;
SIZE_ASSERT(EffdataGroup, 0x2c)

typedef struct
{
    char name[16];
    u16 node;
    u16 unknown_0x12;
} EffdataAnim;
SIZE_ASSERT(EffdataAnim, 0x14)

typedef struct
{
    s16 link0;
    s16 link2;
    s16 range;
    u8 unknown_0x06[0xe];
} EffdataNode;
SIZE_ASSERT(EffdataNode, 0x14)

typedef struct
{
    u16 first;
    u16 count;
    u8 unknown_0x04[2];
} EffdataRange;
SIZE_ASSERT(EffdataRange, 6)

typedef struct
{
    u16 index;
    u8 unknown_0x02[6];
} EffdataRef;
SIZE_ASSERT(EffdataRef, 8)

typedef struct
{
    u8 unknown_0x00[0xa];
    u8 unknown_0x0a;
    u8 unknown_0x0b;
    s16 textureIndex;
    u8 unknown_0x0e[2];
} EffdataPart;
SIZE_ASSERT(EffdataPart, 0x10)

typedef struct
{
    s16 index;
    u8 wrap;
    u8 unknown_0x03[0x19];
} EffdataTexture;
SIZE_ASSERT(EffdataTexture, 0x1c)

typedef struct
{
/* 0x00 */ EffdataGroup * groups;
/* 0x04 */ EffdataAnim * anims;
/* 0x08 */ u8 unknown_0x08[8];
/* 0x10 */ EffdataTexture * textures;
/* 0x14 */ EffdataPart * parts;
/* 0x18 */ u8 unknown_0x18[4];
/* 0x1C */ EffdataRange * ranges;
/* 0x20 */ EffdataRef * refs;
/* 0x24 */ EffdataNode * nodes;
/* 0x28 */ u8 unknown_0x28[0x18];
} EffdataHeader;
SIZE_ASSERT(EffdataHeader, 0x40)

#define EFF_SUB_CAPTURE_COUNT 1

typedef void (EffSubCallback)(s32 index, Mtx34 mtx, void * param, f32 time);

typedef struct
{
    void * buffer;
    GXTexObj texture;
    bool copied;
    u8 unknown_0x25[3];
    u32 key;
} EffSubCapture;
SIZE_ASSERT(EffSubCapture, 0x2c)

typedef struct
{
/* 0x000 */ FileEntry * activeTplFile;
/* 0x004 */ FileEntry * activeDatFile;
/* 0x008 */ void * datBody;
/* 0x00C */ FileEntry * effdataTplFile;
/* 0x010 */ FileEntry * effdataDatFile;
/* 0x014 */ u32 textureCount;
/* 0x018 */ const char * loadedName;
/* 0x01C */ const char * requestedName;
/* 0x020 */ FileEntry * extraTplFile;
/* 0x024 */ FileEntry * extraDatFile;
/* 0x028 */ u32 extraTextureCount;
/* 0x02C */ s32 unknown_0x02c;
/* 0x030 */ EffSubCallback * callback;
/* 0x034 */ void * callbackParam;
/* 0x038 */ s32 callbackIndex;
/* 0x03C */ s32 unknown_0x03c;
/* 0x040 */ s32 unknown_0x040;
/* 0x044 */ f32 unknown_0x044;
/* 0x048 */ f32 unknown_0x048;
/* 0x04C */ bool unknown_0x04c;
/* 0x04D */ u8 unknown_0x04d[3];
/* 0x050 */ s32 unknown_0x050;
/* 0x054 */ f32 unknown_0x054;
/* 0x058 */ GXColor unknown_0x058;
/* 0x05C */ GXColor unknown_0x05c;
/* 0x060 */ u8 unknown_0x060[4];
/* 0x064 */ s32 unknown_0x064;
/* 0x068 */ f32 unknown_0x068;
/* 0x06C */ f32 unknown_0x06c;
/* 0x070 */ f32 unknown_0x070;
/* 0x074 */ bool useDispBoundary;
/* 0x075 */ u8 unknown_0x075[3];
/* 0x078 */ f32 dispBoundaryOriginX;
/* 0x07C */ f32 dispBoundaryOriginZ;
/* 0x080 */ f32 dispBoundaryWidthX;
/* 0x084 */ f32 dispBoundaryWidthZ;
/* 0x088 */ GXColor colour1;
/* 0x08C */ GXColor colour2;
/* 0x090 */ s32 unknown_0x090;
/* 0x094 */ s32 textureCursor;
/* 0x098 */ EffSubCapture * capture;
/* 0x09C */ s32 unknown_0x09c;
/* 0x0A0 */ s32 unknown_0x0a0;
/* 0x0A4 */ u32 captureKey;
/* 0x0A8 */ EffSubCapture captures[EFF_SUB_CAPTURE_COUNT];
/* 0x0D4 */ void * captureBuffer;
/* 0x0D8 */ u32 unknown_0x0d8;
/* 0x0DC */ u8 unknown_0x0dc;
/* 0x0DD */ u8 unknown_0x0dd[3];
/* 0x0E0 */ bool overrideEffColor;
/* 0x0E1 */ GXColor overrideEffColMask1;
/* 0x0E5 */ GXColor overrideEffColMask2;
/* 0x0E9 */ u8 unknown_0x0e9;
/* 0x0EA */ u8 unknown_0x0ea[2];
/* 0x0EC */ u32 envSpecular;
/* 0x0F0 */ u32 indTextures[3];
/* 0x0FC */ u32 clipTexture;
} EffSubWork;
OFFSET_ASSERT(EffSubWork, callback, 0x30)
OFFSET_ASSERT(EffSubWork, captures, 0xa8)
SIZE_ASSERT(EffSubWork, 0x100)

DECOMP_STATIC(EffSubWork * effsub_wp)

void fn_8005F714(s32 id, Mtx34 mtx, f32 time);
void fn_8005F998(GXColor colour);
void fn_8005F9C0(GXColor colour);
void fn_8005FA44(s32 value);
void fn_8005FA50(s32 value);
void fn_8005FA5C(s32 value);
void fn_8005FACC(bool enable);
void fn_8005FB24(s32 value);
GXColor fn_800610CC(s32 colourIndex);

void effSubMain();
void func_8005c47c(f32 p1, EffdataHeader * p2, s32 p3, Mtx34 p4, u8 p5, s32 p6);
void effSubDisp(u32 handle, Mtx34 mtx, double time);
void effSubSetColorOverride(bool enable, GXColor col1, GXColor col2);

CPP_WRAPPER_END()
