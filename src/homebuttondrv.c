/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/camdrv.h>
#include <spm/homebuttondrv.h>
#include <spm/romfont.h>
#include <spm/memory.h>
#include <spm/spmario.h>
#include <msl/string.h>
#include <wii/cx.h>
#include <wii/gx.h>
#include <wii/tpl.h>

extern "C" {

// Compressed HOME Menu texture palette.
extern const u8 lbl_80346760[];

s32 HBMGetSelectBtnNum();
void HBMSetAdjustFlag(s32 wide);
void HBMDraw();
u8 SCGetLanguage();
const char * fn_801A68B8(s32 id);
void fn_8023FB2C(s32 cameraId, void * param);

void fn_802360A0();
void fn_8023F0F8();
int fn_8023F1B8(int event, int id);
s32 fn_8023FA48();
void fn_8023FA64();
void fn_8023FA78();
void fn_8023FA8C();
void fn_8023FAA0();
void fn_8023FAB4(s32 cameraId, void * param);

// .bss
static HomeButtonWork work;

// .sdata
static HomeButtonWork * wp = &work;

void fn_8023F0F8()
{
    memset(wp, 0, sizeof(*wp));
    size_t size = CXGetUncompressedSize(lbl_80346760);
    wp->tpl = (TPLHeader *) __memAlloc(HEAP_MAIN, size);
    CXUncompressLZ(lbl_80346760, wp->tpl);
    TPLBind(wp->tpl);
    wp->unknown_0x10 = 0;
    wp->unknown_0x11 = 0;
    wp->efbCopy = smartAlloc(GXGetTexBufferSize(gp->framebufferWidth, gp->framebufferHeight,
                                                GX_TF_RGB565, false, 0), SMART_TYPE_0);
    wp->flags |= 0x80;
}

// Sound callback of the Home Menu. Resumes the game's sound when the player returns to the game.
int fn_8023F1B8(int event, int id)
{
    (void) id;
    switch (event)
    {
        case 4:
            if (HBMGetSelectBtnNum() == 0 && !(wp->flags & HOMEBUTTON_FLAG_CONTROLLER_DC))
                fn_802360A0();
            break;
    }
    return 0;
}

// NOT_DECOMPILED fn_8023F204

s32 fn_8023FA48()
{
    return (wp->flags & (HOMEBUTTON_FLAG_OPEN | HOMEBUTTON_FLAG_CONTROLLER_DC)) != 0;
}

void fn_8023FA64()
{
    wp->flags &= ~HOMEBUTTON_FLAG_FORBIDDEN;
}

void fn_8023FA78()
{
    wp->flags |= HOMEBUTTON_FLAG_FORBIDDEN;
}

void fn_8023FA8C()
{
    wp->flags &= ~0x80;
}

void fn_8023FAA0()
{
    wp->flags |= 0x80;
}

// Copies the finished frame.
void fn_8023FAB4(s32 cameraId, void * param)
{
    (void) cameraId;
    (void) param;
    u16 width = gp->framebufferWidth;
    u16 height = gp->framebufferHeight;
    GXSetTexCopySrc(0, 0, width, height);
    GXSetTexCopyDst(width, height, GX_TF_RGB565, false);
    GXCopyTex(wp->efbCopy->data, false);
    GXPixModeSync();
}

void fn_8023FB2C(s32 cameraId, void * param)
{
    (void) cameraId;
    (void) param;
    Mtx44 projection;
    f32 width, height;
    if (camGetPtr(CAM_ID_2D)->flag & CAMFLAG_16_9)
    {
        C_MTXOrtho(projection, 228.0f, -228.0f, -416.0f, 416.0f, 0.0f, 500.0f);
        GXSetProjection(projection, GX_ORTHOGRAPHIC);
        width = 832.0f;
        height = 456.0f;
    }
    else
    {
        C_MTXOrtho(projection, 228.0f, -228.0f, -304.0f, 304.0f, 0.0f, 500.0f);
        GXSetProjection(projection, GX_ORTHOGRAPHIC);
        width = 608.0f;
        height = 456.0f;
    }

    if (wp->unknown_0x10)
    {
        GXColor colour = {255, 255, 255, 0};
        colour.a = wp->unknown_0x11;
        GXClearVtxDesc();
        GXSetVtxAttrFmt(GX_VTXFMT5, GX_VA_POS, GX_POS_XY, GX_S16, 0);
        GXSetVtxAttrFmt(GX_VTXFMT5, GX_VA_TEX0, GX_TEX_ST, GX_S16, 0);
        GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
        GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
        GXSetNumChans(1);
        GXSetChanCtrl(GX_COLOR0A0, false, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE,
                      GX_AF_NONE);
        GXSetNumTexGens(1);
        GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
        GXSetNumTevStages(1);
        GXSetTevColor(GX_TEVREG0, colour);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_A0, GX_CA_TEXA, GX_CA_ZERO);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
        GXSetZMode(false, GX_LEQUAL, false);
        Mtx34 view;
        PSMTXIdentity(view);
        GXLoadPosMtxImm(view, GX_PNMTX0);
        GXSetCurrentMtx(GX_PNMTX0);
        GXTexObj icon;
        TPLGetGXTexObjFromPalette(wp->tpl, &icon, 0);
        GXLoadTexObj(&icon, GX_TEXMAP0);
        GXBegin(GX_QUADS, GX_VTXFMT5, 4);
        GXPosition2s16(-290, 94);
        GXTexCoord2s16(0, 1);
        GXPosition2s16(-290, 150);
        GXTexCoord2s16(0, 0);
        GXPosition2s16(-234, 150);
        GXTexCoord2s16(1, 0);
        GXPosition2s16(-234, 94);
        GXTexCoord2s16(1, 1);
        GXEnd();
    }

    if (wp->flags & (HOMEBUTTON_FLAG_OPEN | HOMEBUTTON_FLAG_CONTROLLER_DC))
    {
        GXSetCullMode(GX_CULL_NONE);
        GXSetFog(GX_FOG_NONE, (GXColor) {255, 255, 255, 255}, 0.0f, 0.0f, 0.0f, 0.0f);
        GXSetNumChans(1);
        GXSetChanCtrl(GX_COLOR0A0, false, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE,
                      GX_AF_NONE);
        if (!(wp->flags & HOMEBUTTON_FLAG_CONTROLLER_DC))
            GXSetChanMatColor(GX_COLOR0A0, (GXColor) {255, 255, 255, 255});
        else
            GXSetChanMatColor(GX_COLOR0A0, (GXColor) {48, 48, 48, 255});
        GXSetNumTevStages(1);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
        GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
        GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
        GXSetNumTexGens(1);
        GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
        GXSetCullMode(GX_CULL_NONE);
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
        GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
        GXSetZCompLoc(true);
        GXSetBlendMode(GX_BM_NONE, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
        GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
        GXSetZMode(true, GX_ALWAYS, true);

        GXTexObj frame;
        GXInitTexObj(&frame, wp->efbCopy->data, gp->framebufferWidth, gp->framebufferHeight,
                     GX_TF_RGB565, GX_CLAMP, GX_CLAMP, false);
        GXLoadTexObj(&frame, GX_TEXMAP0);
        Mtx34 view;
        PSMTXIdentity(view);
        GXLoadPosMtxImm(view, GX_PNMTX0);
        GXSetCurrentMtx(GX_PNMTX0);
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        GXPosition3f32(-width / 2.0f, -height / 2.0f, 0.0f);
        GXTexCoord2f32(0.0f, 1.0f);
        GXPosition3f32(width / 2.0f, -height / 2.0f, 0.0f);
        GXTexCoord2f32(1.0f, 1.0f);
        GXPosition3f32(width / 2.0f, height / 2.0f, 0.0f);
        GXTexCoord2f32(1.0f, 0.0f);
        GXPosition3f32(-width / 2.0f, height / 2.0f, 0.0f);
        GXTexCoord2f32(0.0f, 0.0f);
        GXEnd();

        if (wp->flags & HOMEBUTTON_FLAG_CONTROLLER_DC)
        {
            u8 language = SCGetLanguage();
            s32 messageId = 5;
            if (language == 3) // French
                messageId = 6;
            const char * message = fn_801A68B8(messageId);
            // US0 converts the integer width to float and back before halving it.
            f32 textWidth = romFontGetWidth(message);
            s32 offset = -(s32) textWidth;
            romFontPrintGX(offset / 2.0f, 30.0f, 1.0f, (GXColor) {255, 255, 255, 255},
                           message);
        }
        if (wp->flags & HOMEBUTTON_FLAG_OPEN)
        {
            HBMSetAdjustFlag((camGetPtr(CAM_ID_2D)->flag & CAMFLAG_16_9) != 0);
            HBMDraw();
        }
    }
}

}
