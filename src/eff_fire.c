/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <msl/string.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/eff/eff_fire.h>
#include <spm/mapdrv.h>
#include <spm/mario.h>
#include <spm/memory.h>
#include <spm/offscreendrv.h>
#include <spm/spmario.h>
#include <spm/system.h>
#include <wii/gx/GXFrameBuf.h>

extern "C" {

typedef struct
{
    s32 frame;
    f32 value;
} FireKey;
SIZE_ASSERT(FireKey, 8)

extern FireKey lbl_803CA700[13];

EffEntry * fn_800615C4();
s32 fn_800632E4();
EffEntry * fn_800C2B8C(f32 x, f32 y, f32 z, f32 scale, s32 type, s32 duration);
void fn_800C2DA0(EffEntry * entry);
void fn_800C316C(s32 cameraId, void * param);
void fn_800C3B34(s32 cameraId, void * param);

EffEntry * fn_800C2B8C(f32 x, f32 y, f32 z, f32 scale, s32 type, s32 duration)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "Fire";
    entry->count = 1;
    EffFire * work = (EffFire *) __memAlloc(HEAP_EFFECT, sizeof(EffFire));
    entry->userWork = work;
    entry->mainFunc = fn_800C2DA0;
    entry->flags |= 2;
    if (duration <= 0)
        duration = 10000;
    if (type == 1)
        work->fixedFacing = 1;
    else
        work->fixedFacing = 0;
    work->type = type;
    work->alpha = 255;
    work->pos = (Vec3) {x, y, z};
    work->scale = scale;
    work->duration = duration;
    work->frame = 0;
    work->scaleX = 1.0f;
    work->scaleY = 1.0f;
    work->textureIndex = 0;
    work->nextTextureIndex = 0;
    work->textureCount = 12;
    work->frameCount = 24;
    // US0 replaces the initial opacity and frame before starting the animation.
    work->alpha = 204;
    work->frame = rand() % work->frameCount;
    work->key = 0;
    work->elapsed = 0;
    work->pulse = 0.0f;
    if (strcmp(gp->mapName, "mac_09") == 0)
        work->pane = 0;
    else if (strcmp(gp->mapName, "mac_19") == 0)
        work->pane = 2;
    else if (strcmp(gp->mapName, "mac_01") == 0 || strcmp(gp->mapName, "mac_11") == 0)
        work->pane = -2;
    else
        work->pane = -1;
    return entry;
}

void fn_800C2DA0(EffEntry * entry)
{
    EffFire * work = (EffFire *) entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        work->duration = 16;
    }
    if (!marioKeyOffChk() && !marioCtrlOffChk() && work->duration < 10000)
        work->duration--;
    if (work->duration < 16)
        work->alpha = (u8) (work->duration * 16);
    if (work->duration < 0)
    {
        effDelete(entry);
        return;
    }

    work->textureIndex = (s32) ((f32) work->textureCount * work->frame / work->frameCount);
    work->nextTextureIndex =
        (s32) ((f32) work->textureCount * (work->frame + 1) / work->frameCount);
    if (work->textureIndex >= work->textureCount)
        work->textureIndex = 0;
    if (work->nextTextureIndex >= work->textureCount)
        work->nextTextureIndex = 0;
    work->blend = 128;
    if (++work->frame > work->frameCount)
        work->frame = 0;

    // Key zero starts at frame zero, so the first interval always ends at key one.
    const FireKey * keys = lbl_803CA700;
    while (true)
    {
        if (work->elapsed < keys[work->key].frame)
            break;
        work->key++;
        if (work->key >= 13)
        {
            work->key = 0;
            work->elapsed = 0;
        }
    }
    s32 previousKey = work->key - 1;
    f32 t = (f32) (keys[work->key].frame - work->elapsed) /
            (keys[work->key].frame - keys[previousKey].frame);
    work->pulse = (1.0f - t) * keys[work->key].value + t * keys[previousKey].value;
    work->pulse *= 1.4f;
    work->pulse *= 1.2f;
    work->elapsed++;

    MarioWork * mp = marioGetPtr();
    if (camGetPtr(CAM_ID_3D)->projectionType == GX_ORTHOGRAPHIC)
    {
        if (work->pane >= 0)
        {
            if (mp->pane == work->pane)
                return;
        }
        else if (work->pane == -2)
        {
            Vec3 pos = work->pos;
            pos.z += 5.0f;
            if (mp->pane != marioGetPaneForPos(&pos))
                return;
        }
        else if (mp->pane != marioGetPaneForPos(&work->pos))
            return;
    }
    else if (strcmp(gp->mapName, "mac_02") == 0 || strcmp(gp->mapName, "mac_12") == 0)
    {
        if (camGetPtr(CAM_ID_3D)->unknown_0xe8 <= 0.5f &&
            mp->pane != marioGetPaneForPos(&work->pos))
            return;
    }

    dispEntry(CAM_ID_3D, 10, dispCalcZ(&work->pos), fn_800C316C, entry);
    if (fn_800632E4() >= 0)
        dispEntry(CAM_ID_1, 10, dispCalcZ(&work->pos), fn_800C3B34, entry);
}

void fn_800C316C(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    EffFire * work = (EffFire *) entry->userWork;
    CamEntry * cam = camGetPtr(cameraId);
    Mtx34 trans, scale, rotation, mtx;
    GXTexObj texture;
    GXColor blend;

    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZCompLoc(true);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZMode(true, GX_LEQUAL, false);
    effGetTexObj(22, &texture);
    GXLoadTexObj(&texture, GX_TEXMAP0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, false, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE,
                  GX_AF_NONE);
    GXSetNumTexGens(2);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0);
    GXSetTexCoordGen(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX1);

    // Sample adjacent frames from the horizontal strip.
    PSMTXScale(scale, 1.0f / work->textureCount, 1.0f, 1.0f);
    PSMTXTrans(trans, (f32) work->textureIndex, 0.0f, 0.0f);
    PSMTXConcat(scale, trans, trans);
    GXLoadTexMtxImm(trans, GX_TEXMTX0, GX_MTX_2x4);
    PSMTXScale(scale, 1.0f / work->textureCount, 1.0f, 1.0f);
    PSMTXTrans(trans, (f32) work->nextTextureIndex, 0.0f, 0.0f);
    PSMTXConcat(scale, trans, trans);
    GXLoadTexMtxImm(trans, GX_TEXMTX1, GX_MTX_2x4);

    PSMTXTrans(trans, work->pos.x, work->pos.y, work->pos.z);
    f32 angle = work->fixedFacing ? 0.0f : -camGetPtr(cameraId)->targetAngle;
    PSMTXRotRad(DEG_TO_RAD(angle), rotation, 'y');
    PSMTXScale(scale, work->scale * work->scaleX, work->scale * work->scaleY, work->scale);
    PSMTXConcat(trans, rotation, mtx);
    PSMTXConcat(mtx, scale, mtx);
    PSMTXConcat(cam->viewMtx, mtx, mtx);
    GXLoadPosMtxImm(mtx, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);

    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);

    // Shade the flame from bottom to top and interpolate the two texture alphas.
    GXSetNumTevStages(3);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_C1, GX_CC_C0, GX_CC_RASC, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
    GXSetTevColor(GX_TEVREG0, (GXColor) {255, 205, 21, 255});
    GXSetTevColor(GX_TEVREG1, (GXColor) {255, 81, 0, 255});
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_CPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_APREV, GX_CA_TEXA, GX_CA_A2, GX_CA_ZERO);
    u8 weight = (u8) work->blend;
    GXSetTevColor(GX_TEVREG2, (GXColor) {weight, weight, weight, weight});
    GXSetTevOrder(GX_TEVSTAGE2, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevColorOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE2, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_CPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE2, GX_CA_ZERO, GX_CA_APREV, GX_CA_KONST, GX_CA_ZERO);
    GXSetTevKAlphaSel(GX_TEVSTAGE2, GX_TEV_KASEL_K0_A);
    GXSetTevKColor(GX_KCOLOR0, (GXColor) {0, 0, 0, work->alpha});

    GXSetTevOrder(GX_TEVSTAGE3, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevColorOp(GX_TEVSTAGE3, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE3, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE3, GX_CC_ZERO, GX_CC_CPREV, GX_CC_KONST, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE3, GX_CA_ZERO, GX_CA_APREV, GX_CA_KONST, GX_CA_ZERO);
    GXSetTevKColorSel(GX_TEVSTAGE3, GX_TEV_KCSEL_K1);
    GXSetTevKAlphaSel(GX_TEVSTAGE3, GX_TEV_KASEL_K1_A);
    mapGetBlend(&blend);
    if (blend.a == 0)
        return;
    GXSetTevKColor(GX_KCOLOR1, blend);
    GXSetNumTevStages(4);
    GXSetCullMode(GX_CULL_NONE);

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    f32 width = 24.0f;
    f32 height = 40.0f;
    GXPosition3f32(-width / 2.0f, height, 0.0f);
    GXColor4u8(255, 255, 255, 255);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(width / 2.0f, height, 0.0f);
    GXColor4u8(255, 255, 255, 255);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(width / 2.0f, 0.0f, 0.0f);
    GXColor4u8(0, 0, 0, 255);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(-width / 2.0f, 0.0f, 0.0f);
    GXColor4u8(0, 0, 0, 255);
    GXTexCoord2f32(0.0f, 1.0f);
    GXEnd();

    // Center the pulsing glow halfway up the flame.
    PSMTXTrans(trans, 0.0f, 20.0f, 0.0f);
    PSMTXScale(scale, work->pulse, work->pulse, work->pulse);
    PSMTXConcat(trans, scale, trans);
    PSMTXConcat(mtx, trans, trans);
    GXLoadPosMtxImm(trans, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, false, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE,
                  GX_AF_NONE);
    blend.r = (u8) (blend.r * 255 / 255);
    blend.g = (u8) (blend.g * 234 / 255);
    blend.b = (u8) (blend.b * 93 / 255);
    blend.a = (u8) (blend.a * (0.3f * work->alpha) / 255.0f);
    GXSetChanMatColor(GX_COLOR0A0, blend);
    GXSetNumTexGens(1);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
    effGetTexObj(23, &texture);
    GXLoadTexObj(&texture, GX_TEXMAP0);

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    f32 size = 32.0f;
    f32 u = 2.0f;
    f32 v = 1.0f;
    GXPosition3f32(-size / 2.0f, size / 2.0f, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(size / 2.0f, size / 2.0f, 0.0f);
    GXTexCoord2f32(u, 0.0f);
    GXPosition3f32(size / 2.0f, -size / 2.0f, 0.0f);
    GXTexCoord2f32(u, v);
    GXPosition3f32(-size / 2.0f, -size / 2.0f, 0.0f);
    GXTexCoord2f32(0.0f, v);
    GXEnd();
}

void fn_800C3B34(s32 cameraId, void * param)
{
    if (fn_800632E4() != -1)
    {
        u16 left, top, right, bottom;
        sysWaitDrawSync();
        GXClearBoundingBox();
        fn_800C316C(cameraId, param);
        sysWaitDrawSync();
        GXReadBoundingBox(&left, &top, &right, &bottom);
        offscreenAddBoundingBox(fn_800632E4(), left, top, right, bottom);
    }
}

}
