/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <msl/string.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>

#include <spm/mario.h>
#include <spm/system.h>
#include <wii/gx.h>
#include <wii/mtx.h>

extern "C" {

s32 fn_80061DA0(EffTargetUnion * target, s32 mode, f32 * x, f32 * y, f32 * z,
                Vec3 * offset, f32 * scaleX, f32 * scaleY, f32 * scaleZ,
                f32 * angleY, f32 * angleZ, f32 dx, f32 dy);
void fn_80063080(EffTargetUnion * target);
void fn_80063094(EffTargetUnion * target);

EffEntry * fn_800615C4();

typedef struct
{
/* 0x00 */ s32 type;
/* 0x04 */ Vec3 position;
/* 0x10 */ f32 offsetX;
/* 0x14 */ f32 offsetY;
/* 0x18 */ f32 speedX;
/* 0x1C */ f32 speedY;
/* 0x20 */ s32 frame;
/* 0x24 */ f32 scale;
/* 0x28 */ u8 unknown_0x28[4];
/* 0x2C */ s32 textureIndex;
/* 0x30 */ s32 nextTextureIndex;
/* 0x34 */ s32 duration; // in frames
/* 0x38 */ bool flip;
/* 0x39 */ u8 unknown_0x39[3];
/* 0x3C */ f32 angleY;
/* 0x40 */ f32 angleZ;
} WalkKemuriWork;
SIZE_ASSERT(WalkKemuriWork, 0x44)

EffEntry * fn_800BAA54(s32 type, f32 x, f32 y, f32 z, f32 scale);
void fn_800BABCC(EffEntry * entry);
void fn_800BADF0(EffEntry * entry, f32 scale);
void fn_800BADFC(EffEntry * entry);
void fn_800BAF80(s32 cameraId, void * param);

EffEntry * fn_800BAA54(s32 type, f32 x, f32 y, f32 z, f32 scale)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "walk_kemuri";
    entry->count = 1;
    WalkKemuriWork * work = (WalkKemuriWork *) __memAlloc(HEAP_EFFECT, sizeof(WalkKemuriWork));
    entry->userWork = work;
    memset(work, 0, sizeof(WalkKemuriWork));
    entry->mainFunc = fn_800BADFC;
    work->type = type;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->speedX = 1.0f;
    work->speedY = 0.63f;
    switch (type)
    {
        case 0:
        case 3:
            work->scale = scale;
            work->offsetX = 0.0f;
            break;
        // US0 handles type 1 separately, with the same initial values.
        case 1:
            work->scale = scale;
            work->offsetX = 0.0f;
            break;
        case 2:
            work->scale = 1.5f * scale;
            work->offsetX = 0.0f;
            work->speedX = 0.1f;
            break;
    }
    work->offsetY = 0.0f;
    work->flip = false;
    work->angleZ = 0.0f;
    work->angleY = 0.0f;
    work->frame = 0;
    work->duration = 20;
    return entry;
}

void fn_800BABCC(EffEntry * entry)
{
    WalkKemuriWork * work = (WalkKemuriWork *) entry->userWork;
    work->flip = false;
    EffTargetUnion target;
    fn_80063080(&target);
    fn_80063094(&target);
    f32 scaleX, scaleY;
    fn_80061DA0(&target, 0, &work->position.x, &work->position.y, &work->position.z, NULL,
                &scaleX, &scaleY, NULL, &work->angleY, &work->angleZ, 0.0f, 0.0f);
    if ((work->angleZ == -90.0f || work->angleZ == 180.0f) && !camCheck3d(CAM_ID_3D))
        work->flip ^= 1;
    work->offsetX = 0.2f * marioGetPtr()->hitboxWidth;
    work->offsetY = 1.5f;
}

// NOT_DECOMPILED fn_800BACB4

void fn_800BADF0(EffEntry * entry, f32 scale)
{
    ((WalkKemuriWork *) entry->userWork)->scale = scale;
}

void fn_800BADFC(EffEntry * entry)
{
    s32 i;
    WalkKemuriWork * work = (WalkKemuriWork *) entry->userWork;
    Vec3 pos;
    pos = work->position;
    // Blend adjacent frames of the 14-frame smoke texture.
    work->textureIndex = (s32) (14.0f * work->frame / work->duration);
    work->nextTextureIndex = (s32) (14.0f * (work->frame + 1) / work->duration);
    if (work->nextTextureIndex > 13)
        work->nextTextureIndex = 13;
    work->frame++;
    if (work->frame + 1 > work->duration)
    {
        effDelete(entry);
        return;
    }
    for (i = 0; i < entry->count; i++)
    {
        work[i].offsetX += work[i].speedX;
        work[i].offsetY += work[i].speedY;
        work[i].speedY *= 0.9f;
    }
    dispEntry(CAM_ID_3D, 11, dispCalcZ(&pos), fn_800BAF80, entry);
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
void fn_800BAF80(s32 cameraId, void * param)
{
    static const s32 textureIds[4] = {27, 39, 40, 27}; // one for each type
    EffEntry * entry = (EffEntry *) param;
    WalkKemuriWork * work = (WalkKemuriWork *) entry->userWork;
    CamEntry * cam = camGetPtr(cameraId);
    Mtx34 mtx, temp, view;
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXRotRad(DEG_TO_RAD(work->angleZ), temp, 'z');
    PSMTXConcat(mtx, temp, mtx);
    PSMTXTrans(temp, 0.0f, 0.0f, 5.0f);
    PSMTXConcat(mtx, temp, mtx);
    PSMTXRotRad(DEG_TO_RAD(work->angleY), temp, 'y');
    PSMTXConcat(mtx, temp, mtx);
    if (work->flip)
    {
        PSMTXScale(temp, -1.0f, 1.0f, 1.0f);
        PSMTXConcat(mtx, temp, mtx);
    }
    PSMTXScale(temp, work->scale, work->scale, 1.0f);
    PSMTXConcat(mtx, temp, mtx);
    PSMTXTrans(temp, work->offsetX, work->offsetY, 0.0f);
    PSMTXConcat(mtx, temp, mtx);
    PSMTXConcat(cam->viewMtx, mtx, view);

    GXTexObj texture;
    effGetTexObj(textureIds[work->type], &texture);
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

    // The texture contains 14 pictures side by side
    PSMTXScale(mtx, 1.0f / 14.0f, 1.0f, 1.0f);
    PSMTXTrans(temp, (f32) work->textureIndex, 0.0f, 0.0f);
    PSMTXConcat(mtx, temp, mtx);
    GXLoadTexMtxImm(mtx, GX_TEXMTX0, GX_MTX_2x4);
    PSMTXScale(mtx, 1.0f / 14.0f, 1.0f, 1.0f);
    PSMTXTrans(temp, (f32) work->nextTextureIndex, 0.0f, 0.0f);
    PSMTXConcat(mtx, temp, mtx);
    GXLoadTexMtxImm(mtx, GX_TEXMTX1, GX_MTX_2x4);
    GXLoadPosMtxImm(view, GX_PNMTX0);

    GXSetChanMatColor(GX_COLOR0A0, (GXColor) {0, 0, 0, 96});
    drawKemuriQuad(-6.0f, 6.0f, 10.0f, -10.0f);
    GXSetChanMatColor(GX_COLOR0A0, (GXColor) {255, 255, 255, 255});
    drawKemuriQuad(-8.0f, 8.0f, 8.0f, -8.0f);
}


}