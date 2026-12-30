/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/camdrv.h>
#include <spm/gxsub.h>
#include <msl/math.h>
#include <wii/gx.h>
#include <wii/mtx.h>
#include <wii/tpl.h>

extern "C" {

extern u8 lbl_803EA9E0[32];
static GxsubWork work;
static GxsubWork * wp = &work;

static inline void setTranslucentBlend()
{
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZCompLoc(true);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
}

static inline void setTranslucent()
{
    setTranslucentBlend();
    GXSetZMode(false, GX_ALWAYS, false);
}

static inline void setOpaqueBlend()
{
    GXSetBlendMode(GX_BM_NONE, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZCompLoc(false);
    GXSetAlphaCompare(GX_GEQUAL, 128, GX_AOP_OR, GX_NEVER, 0);
}

static inline void setOpaque()
{
    setOpaqueBlend();
    GXSetZMode(false, GX_ALWAYS, false);
}

static inline void loadMtx(Mtx34 mtx)
{
    Mtx34 view;
    PSMTXConcat(wp->cam->viewMtx, mtx, view);
    GXLoadPosMtxImm(view, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
}

static inline void loadTexture(GXTexObj * obj, u32 texId)
{
    TPLGetGXTexObjFromPalette(wp->tpl, obj, texId);
    if (wp->linearTexFilter)
        GXInitTexObjLOD(obj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, false, false, GX_ANISO_1);
    else
        GXInitTexObjLOD(obj, GX_NEAR, GX_NEAR, 0.0f, 0.0f, 0.0f, false, false, GX_ANISO_1);
    GXLoadTexObj(obj, GX_TEXMAP0);
}

void gxsubInit_Tpl(TPLHeader * tpl)
{
    wp->tpl = tpl;
    wp->cam = camGetPtr(CAM_ID_2D);
    wp->linearTexFilter = false;
    wp->enableTplAlpha = false;

    GXSetCullMode(GX_CULL_NONE);
    GXSetFog(GX_FOG_NONE, (GXColor) {255, 255, 255, 255}, 0.0f, 0.0f, 0.0f, 0.0f);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, false, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL,
                  GX_DF_NONE, GX_AF_NONE);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
}

void gxsubDrawTextureMtx(u32 texId, Mtx34 mtx, GXColor colour)
{
    if (colour.a != 255 || wp->enableTplAlpha)
        setTranslucent();
    else
        setOpaque();

    GXTexObj obj;
    loadTexture(&obj, texId);
    GXSetChanMatColor(GX_COLOR0A0, colour);
    f32 texWidth = GXGetTexObjWidth(&obj);
    f32 texHeight = GXGetTexObjHeight(&obj);
    GXSetNumTexGens(1);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);

    Mtx34 scale, view;
    PSMTXScale(scale, texWidth, texHeight, 1.0f);
    PSMTXConcat(mtx, scale, view);
    PSMTXConcat(wp->cam->viewMtx, view, view);
    GXLoadPosMtxImm(view, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-0.5f, -0.5f, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(0.5f, -0.5f, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(0.5f, 0.5f, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(-0.5f, 0.5f, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXEnd();
    wp->enableTplAlpha = false;
}

void gxsubDrawTexture(u32 texId, f32 x, f32 y, f32 width, f32 height, GXColor colour)
{
    if (width == 0.0f || height == 0.0f)
        return;

    if (colour.a != 255 || wp->enableTplAlpha)
        setTranslucent();
    else
        setOpaque();

    GXTexObj obj;
    loadTexture(&obj, texId);
    GXSetChanMatColor(GX_COLOR0A0, colour);
    f32 texWidth = GXGetTexObjWidth(&obj);
    f32 texHeight = GXGetTexObjHeight(&obj);
    GXSetNumTexGens(1);

    Mtx34 scale;
    PSMTXScale(scale, fabsf(width) / texWidth, fabsf(height) / texHeight, 1.0f);
    GXLoadTexMtxImm(scale, GX_TEXMTX0, GX_MTX_2x4);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0);
    GXLoadPosMtxImm(wp->cam->viewMtx, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(x, y - height, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(x + width, y - height, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(x + width, y, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(x, y, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXEnd();
    wp->enableTplAlpha = false;
}

f32 gxsubGetTexWidth(u32 texId)
{
    GXTexObj obj;
    TPLGetGXTexObjFromPalette(wp->tpl, &obj, texId);
    return GXGetTexObjWidth(&obj);
}

f32 gxsubGetTexHeight(u32 texId)
{
    GXTexObj obj;
    TPLGetGXTexObjFromPalette(wp->tpl, &obj, texId);
    return GXGetTexObjHeight(&obj);
}

void gxsubEnableTexAlpha()
{
    wp->enableTplAlpha = true;
}

void gxsubInit()
{
    wp->tpl = NULL;
    wp->cam = camGetPtr(CAM_ID_2D);

    GXSetCullMode(GX_CULL_NONE);
    GXSetFog(GX_FOG_NONE, (GXColor) {255, 255, 255, 255}, 0.0f, 0.0f, 0.0f, 0.0f);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, false, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL,
                  GX_DF_NONE, GX_AF_NONE);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetNumTexGens(0);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
}

void gxsubInit_Cam(CamEntry * camera)
{
    gxsubInit();
    wp->cam = camera;
}

void gxsubInit_Colour()
{
    wp->tpl = NULL;
    wp->cam = camGetPtr(CAM_ID_2D);

    GXSetCullMode(GX_CULL_NONE);
    GXSetFog(GX_FOG_NONE, (GXColor) {255, 255, 255, 255}, 0.0f, 0.0f, 0.0f, 0.0f);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, false, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL,
                  GX_DF_NONE, GX_AF_NONE);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetNumTexGens(0);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
}

void gxsubDrawQuad(f32 x, f32 y, f32 width, f32 height, GXColor colour)
{
    if (width == 0.0f || height == 0.0f)
        return;

    if (colour.a != 255)
        setTranslucent();
    else
        setOpaque();
    GXSetChanMatColor(GX_COLOR0A0, colour);
    GXLoadPosMtxImm(wp->cam->viewMtx, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(x, y - height, 0.0f);
    GXPosition3f32(x + width, y - height, 0.0f);
    GXPosition3f32(x + width, y, 0.0f);
    GXPosition3f32(x, y, 0.0f);
    GXEnd();
}

void gxsubDrawQuadMtx(Mtx34 mtx, f32 width, f32 height, GXColor colour)
{
    if (width == 0.0f || height == 0.0f)
        return;

    if (colour.a != 255)
        setTranslucent();
    else
        setOpaque();
    GXSetChanMatColor(GX_COLOR0A0, colour);
    loadMtx(mtx);

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-width / 2.0f, -height / 2.0f, 0.0f);
    GXPosition3f32(width / 2.0f, -height / 2.0f, 0.0f);
    GXPosition3f32(width / 2.0f, height / 2.0f, 0.0f);
    GXPosition3f32(-width / 2.0f, height / 2.0f, 0.0f);
    GXEnd();
}

void gxsubDrawQuadGradient(f32 x, f32 y, f32 width, f32 height,
                           GXColor startColour, GXColor endColour)
{
    if (width == 0.0f || height == 0.0f)
        return;

    if (startColour.a != 255 || endColour.a != 255)
        setTranslucent();
    else
        setOpaque();
    GXLoadPosMtxImm(wp->cam->viewMtx, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(x, y - height, 0.0f);
    GXColor4u8(endColour.r, endColour.g, endColour.b, endColour.a);
    GXPosition3f32(x + width, y - height, 0.0f);
    GXColor4u8(endColour.r, endColour.g, endColour.b, endColour.a);
    GXPosition3f32(x + width, y, 0.0f);
    GXColor4u8(startColour.r, startColour.g, startColour.b, startColour.a);
    GXPosition3f32(x, y, 0.0f);
    GXColor4u8(startColour.r, startColour.g, startColour.b, startColour.a);
    GXEnd();
}

void gxsubDrawLineSquare(f32 x, f32 y, f32 width, f32 height, u8 thickness, GXColor colour)
{
    if (width == 0.0f || height == 0.0f)
        return;

    if (colour.a != 255)
        setTranslucent();
    else
        setOpaque();
    GXSetChanMatColor(GX_COLOR0A0, colour);
    GXSetLineWidth(thickness, 0);
    GXLoadPosMtxImm(wp->cam->viewMtx, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);

    GXBegin(GX_LINESTRIP, GX_VTXFMT0, 5);
    GXPosition3f32(x, y - height, 0.0f);
    GXPosition3f32(x + width, y - height, 0.0f);
    GXPosition3f32(x + width, y, 0.0f);
    GXPosition3f32(x, y, 0.0f);
    GXPosition3f32(x, y - height, 0.0f);
    GXEnd();
}

void gxsubDrawLineSquareMtx(Mtx34 mtx, f32 width, f32 height, u8 thickness, GXColor colour)
{
    if (width == 0.0f || height == 0.0f)
        return;

    if (colour.a != 255)
    {
        setTranslucentBlend();
        GXSetZMode(true, GX_LEQUAL, false);
    }
    else
    {
        setOpaqueBlend();
        if (camCheck3d(CAM_ID_3D))
            GXSetZMode(true, GX_LEQUAL, true);
        else
            GXSetZMode(false, GX_ALWAYS, false);
    }
    GXSetChanMatColor(GX_COLOR0A0, colour);
    GXSetLineWidth(thickness, 0);
    loadMtx(mtx);

    GXBegin(GX_LINESTRIP, GX_VTXFMT0, 5);
    GXPosition3f32(-width / 2.0f, -height / 2.0f, 0.0f);
    GXPosition3f32(width / 2.0f, -height / 2.0f, 0.0f);
    GXPosition3f32(width / 2.0f, height / 2.0f, 0.0f);
    GXPosition3f32(-width / 2.0f, height / 2.0f, 0.0f);
    GXPosition3f32(-width / 2.0f, -height / 2.0f, 0.0f);
    GXEnd();
}

static inline void drawDottedEdge(f32 x1, f32 y1, f32 x2, f32 y2)
{
    GXBegin(GX_LINES, GX_VTXFMT0, 2);
    GXPosition3f32(x1, y1, 0.0f);
    GXTexCoord2s16(0, 0);
    GXPosition3f32(x2, y2, 0.0f);
    GXTexCoord2s16(1, 0);
    GXEnd();
}

void gxsubDrawDottedLine(Mtx34 mtx, f32 width, f32 height, u8 thickness, GXColor colour)
{
    GXTexObj texture;
    Mtx34 scale;
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, false, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL,
                  GX_DF_NONE, GX_AF_NONE);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0, false, GX_PTIDENTITY);
    GXSetNumTevStages(1);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXInitTexObj(&texture, lbl_803EA9E0, 8, 8, GX_TF_I4, GX_REPEAT, GX_REPEAT, false);
    GXInitTexObjLOD(&texture, GX_NEAR, GX_NEAR, 0.0f, 0.0f, 0.0f, false, false, GX_ANISO_1);
    GXLoadTexObj(&texture, GX_TEXMAP0);

    if (colour.a != 255)
    {
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_OR);
        GXSetZCompLoc(true);
        GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
        GXSetZMode(true, GX_LEQUAL, false);
    }
    else
    {
        setOpaqueBlend();
        if (camCheck3d(CAM_ID_3D))
            GXSetZMode(true, GX_LEQUAL, true);
        else
            GXSetZMode(false, GX_ALWAYS, false);
    }
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_S16, 0);
    GXSetChanMatColor(GX_COLOR0A0, colour);
    GXSetLineWidth(thickness, 0);
    GXLoadPosMtxImm(wp->cam->viewMtx, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);

    PSMTXScale(scale, width / 8.0f, 1.0f, 0.0f);
    GXLoadTexMtxImm(scale, GX_TEXMTX0, GX_MTX_2x4);
    loadMtx(mtx);
    drawDottedEdge(-width / 2.0f, -height / 2.0f, width / 2.0f, -height / 2.0f);
    drawDottedEdge(width / 2.0f, height / 2.0f, -width / 2.0f, height / 2.0f);

    PSMTXScale(scale, height / 8.0f, 1.0f, 0.0f);
    GXLoadTexMtxImm(scale, GX_TEXMTX0, GX_MTX_2x4);
    drawDottedEdge(width / 2.0f, -height / 2.0f, width / 2.0f, height / 2.0f);
    drawDottedEdge(-width / 2.0f, height / 2.0f, -width / 2.0f, -height / 2.0f);

    CamEntry * cam = wp->cam;
    gxsubInit();
    wp->cam = cam;
}

void gxsubDrawLine(Vec3 * start, Vec3 * end, u8 thickness, GXColor colour)
{
    if (start->x == end->x && start->y == end->y && start->z == end->z)
        return;

    if (colour.a != 255)
        setTranslucent();
    else
        setOpaque();
    GXSetChanMatColor(GX_COLOR0A0, colour);
    GXSetLineWidth(thickness, 0);
    GXLoadPosMtxImm(wp->cam->viewMtx, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);

    GXBegin(GX_LINES, GX_VTXFMT0, 2);
    GXPosition3f32(start->x, start->y, start->z);
    GXPosition3f32(end->x, end->y, end->z);
    GXEnd();
}

void gxsubDrawSphere(Mtx34 mtx, GXColor colour)
{
    if (colour.a != 255)
        setTranslucent();
    else
        setOpaque();
    GXSetCullMode(GX_CULL_BACK);
    GXSetChanMatColor(GX_COLOR0A0, colour);
    loadMtx(mtx);

    GXDrawSphere(16, 16);
}

}
