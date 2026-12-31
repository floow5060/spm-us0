/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <msl/string.h>
#include <wii/gx.h>
#include <wii/mtx.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/system.h>

extern "C" {

extern const u8 lbl_803CA5E0[30][2]; // two values for each frame, 128 stands for 1.0

EffEntry * fn_800615C4();
s32 fn_80061DA0(EffTargetUnion * target, s32 mode, f32 * x, f32 * y, f32 * z,
                Vec3 * offset, f32 * scaleX, f32 * scaleY, f32 * scaleZ,
                f32 * angleY, f32 * angleZ, f32 dx, f32 dy);
void fn_80063080(EffTargetUnion * target);
void fn_80063094(EffTargetUnion * target);
void fn_800630A0(EffTargetUnion * target, s32 evtId, const char * name);

typedef struct
{
/* 0x00 */ s32 type;
/* 0x04 */ Vec3 position;
/* 0x10 */ f32 offsetX;
/* 0x14 */ f32 offsetY;
/* 0x18 */ f32 speedX;
/* 0x1C */ s32 frame;
/* 0x20 */ f32 scale;
/* 0x24 */ f32 scaleX;
/* 0x28 */ f32 scaleY;
/* 0x2C */ u8 unknown_0x2c[4];
/* 0x30 */ s32 textureIndex;
/* 0x34 */ s32 nextTextureIndex;
/* 0x38 */ s32 duration; // in frames
/* 0x3C */ bool flip;
/* 0x3D */ u8 unknown_0x3d[3];
/* 0x40 */ f32 angleY; // in degrees, like angleZ
/* 0x44 */ f32 angleZ;
} LandKemuriWork;
SIZE_ASSERT(LandKemuriWork, 0x48)

EffEntry * fn_800BB5EC(s32 type, f32 x, f32 y, f32 z, f32 scale);
void fn_800BB71C(EffEntry * entry);
void fn_800BB7F4(EffEntry * entry, s32 evtId, const char * name);
void fn_800BB8EC(EffEntry * entry, f32 scale);
void fn_800BB8F8(EffEntry * entry);
void fn_800BBABC(s32 cameraId, void * param);

EffEntry * fn_800BB5EC(s32 type, f32 x, f32 y, f32 z, f32 scale)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "land_kemuri";
    entry->count = 1;
    LandKemuriWork * work = (LandKemuriWork *) __memAlloc(HEAP_EFFECT, sizeof(LandKemuriWork));
    entry->userWork = work;
    memset(work, 0, sizeof(LandKemuriWork));
    entry->mainFunc = fn_800BB8F8;
    work->type = type;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->scale = scale;
    work->offsetX = 0.0f;
    work->offsetY = 0.0f;
    work->speedX = 3.0f;
    work->flip = false;
    work->angleZ = 0.0f;
    work->angleY = 0.0f;
    work->frame = 0;
    work->duration = 32;
    if (type == 2)
        work->scale *= 1.5f;
    return entry;
}

// Align the smoke with Mario on walls and ceilings.
void fn_800BB71C(EffEntry * entry)
{
    LandKemuriWork * work = (LandKemuriWork *) entry->userWork;
    work->flip = false;
    EffTargetUnion target;
    fn_80063080(&target);
    fn_80063094(&target);
    f32 scaleX, scaleY;
    fn_80061DA0(&target, 0, &work->position.x, &work->position.y, &work->position.z, NULL,
                &scaleX, &scaleY, NULL, &work->angleY, &work->angleZ, 0.0f, 0.0f);
    if ((work->angleZ == -90.0f || work->angleZ == 180.0f) && !camCheck3d(CAM_ID_3D))
        work->flip ^= 1;
    work->offsetX = 0.0f;
    work->offsetY = 0.0f;
}

// Align the smoke with the target NPC.
void fn_800BB7F4(EffEntry * entry, s32 evtId, const char * name)
{
    LandKemuriWork * work = (LandKemuriWork *) entry->userWork;
    work->flip = false;
    EffTargetUnion target;
    fn_80063080(&target);
    fn_800630A0(&target, evtId, name);
    f32 scaleX, scaleY;
    fn_80061DA0(&target, 0, &work->position.x, &work->position.y, &work->position.z, NULL,
                &scaleX, &scaleY, NULL, &work->angleY, &work->angleZ, 0.0f, 0.0f);
    if ((work->angleZ == -90.0f || work->angleZ == 180.0f) && !camCheck3d(CAM_ID_3D))
        work->flip ^= 1;
    work->offsetX = 0.0f;
    work->offsetY = 0.0f;
}

void fn_800BB8EC(EffEntry * entry, f32 scale)
{
    ((LandKemuriWork *) entry->userWork)->scale = scale;
}

void fn_800BB8F8(EffEntry * entry)
{
    LandKemuriWork * work = (LandKemuriWork *) entry->userWork;
    Vec3 pos;
    pos = work->position;
    // Blend adjacent frames of the 16-frame smoke texture.
    work->textureIndex = (s32) (16.0f * work->frame / work->duration);
    work->nextTextureIndex = (s32) (16.0f * (work->frame + 1) / work->duration);
    if (work->nextTextureIndex > 15)
        work->nextTextureIndex = 15;
    if ((u32) work->frame < 30)
    {
        work->scaleX = lbl_803CA5E0[work->frame][0] / 128.0f;
        work->scaleY = lbl_803CA5E0[work->frame][1] / 128.0f;
    }
    else
    {
        work->scaleX = 1.5f;
        work->scaleY = 0.8f;
    }
    work->speedX *= 0.85f;
    work->offsetX += work->speedX;
    if (++work->frame > work->duration)
    {
        effDelete(entry);
        return;
    }
    dispEntry(CAM_ID_3D, 11, dispCalcZ(&pos), fn_800BBABC, entry);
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

// Draw a cloud and its shadow on either side of the landing point.
void fn_800BBABC(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    LandKemuriWork * work = (LandKemuriWork *) entry->userWork;
    CamEntry * cam = camGetPtr(cameraId);
    Mtx34 views[2];
    Mtx34 mtx, temp, texMtx, shift;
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
    PSMTXConcat(cam->viewMtx, mtx, mtx);

    PSMTXTrans(temp, work->offsetX, work->offsetY, 0.0f);
    PSMTXConcat(mtx, temp, views[0]);
    PSMTXScale(temp, work->scaleX, work->scaleY, 1.0f);
    PSMTXConcat(views[0], temp, views[0]);
    PSMTXTrans(temp, -work->offsetX, work->offsetY, 0.0f);
    PSMTXConcat(mtx, temp, views[1]);
    PSMTXScale(temp, work->scaleX, work->scaleY, 1.0f);
    PSMTXConcat(views[1], temp, views[1]);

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
    PSMTXScale(texMtx, 1.0f / 16.0f, 1.0f, 1.0f);
    PSMTXTrans(shift, (f32) work->textureIndex, -0.2f, 0.0f);
    PSMTXConcat(texMtx, shift, texMtx);
    GXLoadTexMtxImm(texMtx, GX_TEXMTX0, GX_MTX_2x4);
    PSMTXScale(texMtx, 1.0f / 16.0f, 1.0f, 1.0f);
    PSMTXTrans(shift, (f32) work->nextTextureIndex, -0.2f, 0.0f);
    PSMTXConcat(texMtx, shift, texMtx);
    GXLoadTexMtxImm(texMtx, GX_TEXMTX1, GX_MTX_2x4);

    for (s32 i = 0; i < 2; i++)
    {
        GXLoadPosMtxImm(views[i], GX_PNMTX0);
        GXSetChanMatColor(GX_COLOR0A0, (GXColor) {0, 0, 0, 96});
        drawKemuriQuad(-9.0f, 19.0f, 11.0f, -1.0f);
        GXSetChanMatColor(GX_COLOR0A0, (GXColor) {255, 255, 255, 255});
        drawKemuriQuad(-10.0f, 20.0f, 10.0f, 0.0f);
    }
}

}