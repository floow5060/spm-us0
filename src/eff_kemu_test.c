/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/spmario.h>
#include <wii/gx.h>
#include <wii/mtx.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/system.h>

extern "C" {

s32 fn_80061DA0(EffTargetUnion * target, s32 mode, f32 * x, f32 * y, f32 * z,
                Vec3 * offset, f32 * scaleX, f32 * scaleY, f32 * scaleZ,
                f32 * angleY, f32 * angleZ, f32 dx, f32 dy);
void fn_80063080(EffTargetUnion * target);
void fn_80063094(EffTargetUnion * target);

void fn_800C91B0(s32 cameraId, void * param);
void fn_800C9978(EffEntry * entry, s32 cameraId);
void fn_800C9984(EffEntry * entry);
void fn_800C9994(EffEntry * entry);
void fn_800C9A5C(EffEntry * entry, f32 angleY, f32 angleZ, bool flipX);

// Element zero holds the effect settings. The remaining elements are particles.
typedef struct
{
/* 0x00 */ s32 type;
/* 0x04 */ Vec3 position;
/* 0x10 */ Vec3 velocity;
/* 0x1C */ s32 cameraId;
/* 0x20 */ s16 textureIndex;
/* 0x22 */ s16 nextTextureIndex;
/* 0x24 */ s16 age;
/* 0x26 */ u8 unknown_0x26[2];
/* 0x28 */ s16 duration;
/* 0x2A */ s16 delay;
/* 0x2C */ u8 unknown_0x2c[0x3c - 0x2c];
/* 0x3C */ f32 scale;
/* 0x40 */ s32 useRotation;
/* 0x44 */ f32 angleY;
/* 0x48 */ f32 angleZ;
/* 0x4C */ u8 flipX;
/* 0x4D */ u8 red;
/* 0x4E */ u8 green;
/* 0x4F */ u8 blue;
} KemuWork;
SIZE_ASSERT(KemuWork, 0x50)

// NOT_DECOMPILED fn_800C7B40
// NOT_DECOMPILED fn_800C88A4

static inline void loadParticleMtx(Mtx34 mtx, Mtx34 move, Mtx34 scale, KemuWork * work)
{
    PSMTXScale(scale, work->scale, work->scale, work->scale);
    PSMTXConcat(mtx, move, move);
    PSMTXConcat(move, scale, move);
    GXLoadPosMtxImm(move, GX_PNMTX0);
}

static inline void drawKemuriQuad(f32 left, f32 top, f32 right, f32 bottom)
{
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(left, top, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(right, top, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(right, bottom, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(left, bottom, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXEnd();
}

void fn_800C91B0(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    KemuWork * work = (KemuWork *) entry->userWork;
    s32 i;
    CamEntry * cam = camGetPtr(cameraId);
    s32 type = work->type;
    s32 firstPass = 0;
    u8 alpha = 255;
    Mtx34 mtx, temp, move, scale;

    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    if (!work->useRotation)
    {
        PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), temp, 'y');
        PSMTXConcat(mtx, temp, mtx);
    }
    else
    {
        if (work->angleZ)
        {
            PSMTXRotRad(DEG_TO_RAD(work->angleZ), temp, 'z');
            PSMTXConcat(mtx, temp, mtx);
        }
        if (work->angleY)
        {
            PSMTXRotRad(DEG_TO_RAD(work->angleY), temp, 'y');
            PSMTXConcat(mtx, temp, mtx);
        }
        if (work->flipX)
        {
            PSMTXScale(temp, -1.0f, 1.0f, 1.0f);
            PSMTXConcat(mtx, temp, mtx);
        }
    }
    if (type == 12 && gp->mapName[0] == 'l')
    {
        PSMTXTrans(temp, 0.0f, 0.0f, 5.0f);
        PSMTXConcat(mtx, temp, mtx);
    }
    if (work->scale != 1.0f)
    {
        PSMTXScale(temp, work->scale, work->scale, 1.0f);
        PSMTXConcat(mtx, temp, mtx);
    }
    PSMTXConcat(cam->viewMtx, mtx, mtx);

    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZCompLoc(true);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZMode(true, GX_LEQUAL, false);
    GXTexObj texture;
    effGetTexObj(16, &texture);
    GXLoadTexObj(&texture, GX_TEXMAP0);

    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, false, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE,
                  GX_AF_NONE);
    GXSetNumTexGens(2);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0);
    GXSetTexCoordGen(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX1);
    GXSetNumTevStages(3);

    // The current picture
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
    // Mixed with the next picture
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_CPREV, GX_CC_TEXC, GX_CC_C0, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_APREV, GX_CA_TEXA, GX_CA_A0, GX_CA_ZERO);
    GXSetTevColor(GX_TEVREG0, (GXColor) {128, 128, 128, 128});
    // Multiplied by the color of the quad
    GXSetTevOrder(GX_TEVSTAGE2, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevColorOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE2, GX_CC_ZERO, GX_CC_CPREV, GX_CC_RASC, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE2, GX_CA_ZERO, GX_CA_APREV, GX_CA_RASA, GX_CA_ZERO);

    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);

    switch (type)
    {
        case 1:
            firstPass = 1;
            alpha = 64;
            break;
        case 3:
            alpha = 200;
            break;
        case 10:
        case 12:
            firstPass = 1;
            alpha = 200;
            break;
    }

    work++;
    for (i = 1; i < entry->count; i++, work++)
    {
        if (work->delay != 0 || work->textureIndex > 15)
            continue;

        PSMTXTrans(move, work->textureIndex * (1.0f / 16.0f), 0.0f, 0.0f);
        PSMTXScale(scale, 1.0f / 16.0f, 1.0f, 1.0f);
        PSMTXConcat(move, scale, move);
        GXLoadTexMtxImm(move, GX_TEXMTX0, GX_MTX_2x4);
        PSMTXTrans(move, work->nextTextureIndex * (1.0f / 16.0f), 0.0f, 0.0f);
        PSMTXScale(scale, 1.0f / 16.0f, 1.0f, 1.0f);
        PSMTXConcat(move, scale, move);
        GXLoadTexMtxImm(move, GX_TEXMTX1, GX_MTX_2x4);

        for (s32 pass = firstPass; pass < 2; pass++)
        {
            if (pass == 0)
            {
                GXSetChanMatColor(GX_COLOR0A0, (GXColor) {0, 0, 0, 96});
                PSMTXTrans(move, 2.0f + work->position.x, work->position.y - 2.0f, work->position.z);
                loadParticleMtx(mtx, move, scale, work);
            }
            else
            {
                GXSetChanMatColor(GX_COLOR0A0, (GXColor) {work->red, work->green, work->blue, alpha});
                PSMTXTrans(move, work->position.x, work->position.y, work->position.z);
                loadParticleMtx(mtx, move, scale, work);
            }
            drawKemuriQuad(-16.0f, 16.0f, 16.0f, -16.0f);
        }
    }
}

void fn_800C9978(EffEntry * entry, s32 cameraId)
{
    KemuWork * work = (KemuWork *) entry->userWork;
    work->cameraId = cameraId;
}

void fn_800C9984(EffEntry * entry)
{
    KemuWork * work = (KemuWork *) entry->userWork;
    work->useRotation = 1;
}

void fn_800C9994(EffEntry * entry)
{
    KemuWork * work = (KemuWork *) entry->userWork;
    EffTargetUnion target;
    f32 x, y, z, scaleX, scaleY;
    work->useRotation = 1;
    work->flipX = false;
    fn_80063080(&target);
    fn_80063094(&target);
    fn_80061DA0(&target, 0, &x, &y, &z, NULL, &scaleX, &scaleY, NULL,
                &work->angleY, &work->angleZ, 0.0f, 0.0f);
    if ((work->angleZ == -90.0f || work->angleZ == 180.0f) && !camCheck3d(CAM_ID_3D))
        work->flipX ^= 1;
}

void fn_800C9A5C(EffEntry * entry, f32 angleY, f32 angleZ, bool flipX)
{
    KemuWork * work = (KemuWork *) entry->userWork;
    work->useRotation = 1;
    work->angleY = (s16) angleY;
    work->angleZ = (s16) angleZ;
    work->flipX = flipX;
}

}
