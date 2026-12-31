/*
    This file is not linked into the final DOL.
*/

#include <common.h>
#include <msl/string.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>

#include <spm/system.h>
#include <wii/gx.h>
#include <wii/mtx.h>

extern "C" {

extern const u8 lbl_803CA620[30][2];
EffEntry * fn_800615C4();

typedef struct
{
/* 0x00 */ s32 type;
/* 0x04 */ Vec3 position;
/* 0x10 */ s32 frame;
/* 0x14 */ f32 scale;
/* 0x18 */ f32 scaleX;
/* 0x1C */ f32 scaleY;
/* 0x20 */ u8 unknown_0x20[4];
/* 0x24 */ s32 textureIndex;
/* 0x28 */ s32 nextTextureIndex;
/* 0x2C */ s32 duration;
} PushKemuriWork;
SIZE_ASSERT(PushKemuriWork, 0x30)

EffEntry * fn_800BC1A0(s32 type, f32 x, f32 y, f32 z, f32 scale);
void fn_800BC268(EffEntry * entry);
void fn_800BC410(s32 cameraId, void * param);

EffEntry * fn_800BC1A0(s32 type, f32 x, f32 y, f32 z, f32 scale)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "push_kemuri";
    entry->count = 1;
    PushKemuriWork * work = (PushKemuriWork *) __memAlloc(HEAP_EFFECT, sizeof(PushKemuriWork));
    entry->userWork = work;
    memset(work, 0, sizeof(PushKemuriWork));
    entry->mainFunc = fn_800BC268;
    work->type = type;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->scale = scale;
    work->frame = 0;
    work->duration = 64;
    return entry;
}

void fn_800BC268(EffEntry * entry)
{
    PushKemuriWork * work = (PushKemuriWork *) entry->userWork;
    Vec3 pos;
    pos = work->position;
    work->textureIndex = (s32) (16.0f * work->frame / work->duration);
    work->nextTextureIndex = (s32) (16.0f * (work->frame + 1) / work->duration);
    if (work->nextTextureIndex > 15)
        work->nextTextureIndex = 15;

    if ((u32) work->frame < 30)
    {
        work->scaleX = lbl_803CA620[work->frame][0] / 128.0f;
        work->scaleY = lbl_803CA620[work->frame][1] / 128.0f;
    }
    else
    {
        work->scaleX = 2.0f;
        work->scaleY = 1.2f;
    }

    work->frame++;
    if (work->frame > work->duration)
    {
        effDelete(entry);
        return;
    }
    dispEntry(CAM_ID_3D, 10, dispCalcZ(&pos), fn_800BC410, entry);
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

// Draws a shadow and the smoke itself. Two pictures in a row are mixed half and half.
void fn_800BC410(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    PushKemuriWork * work = (PushKemuriWork *) entry->userWork;
    CamEntry * cam = camGetPtr(cameraId);
    Mtx34 mtx, temp, view, tex, shift;
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), temp, 'y');
    PSMTXConcat(mtx, temp, mtx);
    PSMTXScale(temp, work->scale, work->scale, 1.0f);
    PSMTXConcat(mtx, temp, mtx);
    PSMTXConcat(cam->viewMtx, mtx, mtx);
    PSMTXTrans(temp, 0.0f, 0.0f, 5.0f);
    PSMTXConcat(mtx, temp, view);
    PSMTXScale(temp, work->scaleX, work->scaleY, 1.0f);
    PSMTXConcat(view, temp, view);

    GXTexObj texture;
    effGetTexObj(15, &texture);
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

    // The texture contains 16 pictures side by side
    PSMTXScale(tex, 1.0f / 16.0f, 1.0f, 1.0f);
    PSMTXTrans(shift, (f32) work->textureIndex, -0.2f, 0.0f);
    PSMTXConcat(tex, shift, tex);
    GXLoadTexMtxImm(tex, GX_TEXMTX0, GX_MTX_2x4);
    PSMTXScale(tex, 1.0f / 16.0f, 1.0f, 1.0f);
    PSMTXTrans(shift, (f32) work->nextTextureIndex, -0.2f, 0.0f);
    PSMTXConcat(tex, shift, tex);
    GXLoadTexMtxImm(tex, GX_TEXMTX1, GX_MTX_2x4);
    GXLoadPosMtxImm(view, GX_PNMTX0);

    GXSetChanMatColor(GX_COLOR0A0, (GXColor) {0, 0, 0, 96});
    drawKemuriQuad(-9.0f, 19.0f, 11.0f, -1.0f);
    GXSetChanMatColor(GX_COLOR0A0, (GXColor) {255, 255, 255, 255});
    drawKemuriQuad(-10.0f, 20.0f, 10.0f, 0.0f);
}


}