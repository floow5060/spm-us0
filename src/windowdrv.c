/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/camdrv.h>
#include <spm/effdrv.h>
#include <spm/gxsub.h>
#include <spm/memory.h>
#include <spm/spmario.h>
#include <spm/sptexture.h>
#include <spm/system.h>
#include <spm/windowdrv.h>
#include <wii/gx.h>
#include <wii/mtx.h>
#include <msl/string.h>

extern "C" {

// .sbss
static WindowEntry * wp;
static f32 messageScroll;
static f32 systemScroll;
static u32 lastScrollFrame;

void windowInit()
{
    WindowEntry * entries = (WindowEntry *) __memAlloc(HEAP_MAIN, sizeof(WindowEntry[WINDOW_MAX]));
    wp = entries;
    for (s32 i = 0; i < WINDOW_MAX; i++)
    {
        entries[i].flags = 0;
        entries[i].speakerSp = 0;
    }
}

void windowReInit()
{
    WindowEntry * entries = wp;
    for (s32 i = 0; i < WINDOW_MAX; i++)
    {
        entries[i].flags = 0;
        entries[i].speakerSp = 0;
    }
}

s32 windowEntry(s16 pri)
{
    WindowEntry * entry = wp;
    for (s32 i = 0; i < WINDOW_MAX; i++, entry++)
    {
        if ((entry->flags & 1) == 0)
        {
            memset(entry, 0, sizeof(*entry));
            entry->flags = 1;
            entry->priority = pri;
            return i;
        }
    }
    return -1;
}

bool windowDelete(WindowEntry * entry)
{
    if (entry->deleteFunc != NULL)
        entry->deleteFunc(entry);

    entry->flags = 0;
    entry->speakerSp = 0;

    return true;
}

bool windowDeleteID(s32 id)
{
    WindowEntry * entry = &wp[id];
    if ((entry->flags & 1) == 0)
        return false;
    else
        return windowDelete(entry);
}

void windowMain()
{
    WindowEntry * entry = wp;
    for (s32 i = 0; i < WINDOW_MAX; i++, entry++)
    {
        if ((entry->flags & 1) && (entry->mainFunc != NULL))
            entry->mainFunc(entry);
    }
}

void fn_800389EC();
void fn_80038BA4();
void fn_80038E9C(u32 textureId, f32 x, f32 y, f32 width, f32 height);

// Sets up the drawing of one window texture tinted by the first colour register.
void fn_800389EC()
{
    GXSetCullMode(GX_CULL_NONE);
    GXSetZCompLoc(true);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_OR);
    GXSetZMode(true, GX_ALWAYS, false);
    GXSetFog(GX_FOG_NONE, (GXColor) {255, 255, 255, 255}, 0.0f, 0.0f, 0.0f, 0.0f);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, false, GX_PTIDENTITY);
    GXSetNumChans(0);
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_C0, GX_CC_TEXC, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_A0, GX_CA_TEXA, GX_CA_ZERO);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetCurrentMtx(GX_PNMTX0);
}

void fn_80038BA4()
{
    GXSetCullMode(GX_CULL_NONE);
    GXSetZCompLoc(true);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_OR);
    GXSetZMode(true, GX_ALWAYS, false);
    GXSetFog(GX_FOG_NONE, (GXColor) {255, 255, 255, 255}, 0.0f, 0.0f, 0.0f, 0.0f);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, false, GX_PTIDENTITY);
    GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_POS, GX_TEXMTX1, false, GX_PTIDENTITY);
    GXSetNumChans(0);
    GXSetNumTexGens(2);
    GXSetNumTevStages(2);

    messageScroll += 0.005f;
    if (messageScroll > 1.0f)
        messageScroll -= 1.0f;

    Mtx34 rotation, light;
    C_MTXLightOrtho(light, 0.0f, 512.0f, 0.0f, 512.0f, 0.5f, 0.5f, -messageScroll, -messageScroll);
    PSMTXRotRad(DEG_TO_RAD(45.0f), rotation, 'z');
    PSMTXConcat(light, rotation, rotation);
    GXLoadTexMtxImm(rotation, GX_TEXMTX1, GX_MTX_2x4);

    GXTexObj texture;
    effGetTexObj(34, &texture);
    GXLoadTexObj(&texture, GX_TEXMAP1);

    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_C0, GX_CC_TEXC, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_A0, GX_CA_TEXA, GX_CA_ZERO);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP1, GX_COLOR_NULL);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
    GXSetTevSwapMode(GX_TEVSTAGE1, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetCurrentMtx(GX_PNMTX0);
}

// Draws a rectangle filled with a repeating texture.
void fn_80038E9C(u32 textureId, f32 x, f32 y, f32 width, f32 height)
{
    GXTexObj texture;
    Mtx34 mtx;
    sptextureGet(textureId, &texture);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0, false, GX_PTIDENTITY);
    f32 scaleY = __fabsf(height) / GXGetTexObjHeight(&texture);
    f32 scaleX = __fabsf(width) / GXGetTexObjWidth(&texture);
    PSMTXScale(mtx, scaleX, scaleY, 1.0f);
    GXLoadTexMtxImm(mtx, GX_TEXMTX0, GX_MTX_2x4);
    GXLoadTexObj(&texture, GX_TEXMAP0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(x, y, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(x + width, y, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(x + width, y - height, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(x, y - height, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXEnd();
}

void windowDispGX_Kanban(s32 type, GXColor colour, f32 x, f32 y, f32 width, f32 height)
{
    CamEntry * cam = camGetCurPtr();
    fn_800389EC();
    GXSetTevColor(GX_TEVREG0, colour);

    Mtx34 trans, scale;
    PSMTXTrans(trans, x, y, 0.0f);
    PSMTXScale(scale, width / 560.0f, height / 176.0f, 1.0f);
    PSMTXConcat(trans, scale, trans);
    PSMTXConcat(cam->viewMtx, trans, trans);
    GXLoadPosMtxImm(trans, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);

    switch (type)
    {
        case 2:
        case 4:
            fn_80038E9C(30, 0.0f, 0.0f, 72.0f, 176.0f);
            fn_80038E9C(32, 72.0f, 0.0f, 416.0f, 136.0f);
            fn_80038E9C(31, 488.0f, 0.0f, 72.0f, 176.0f);
            fn_80038E9C(33, 72.0f, -136.0f, 416.0f, 40.0f);
            break;
        case 9:
            fn_80038E9C(26, 0.0f, 0.0f, 72.0f, 176.0f);
            fn_80038E9C(28, 72.0f, 0.0f, 416.0f, 136.0f);
            fn_80038E9C(27, 488.0f, 0.0f, 72.0f, 176.0f);
            fn_80038E9C(29, 72.0f, -136.0f, 416.0f, 40.0f);
            break;
        case 7:
            fn_80038E9C(7, 0.0f, 0.0f, 560.0f, 176.0f);
            break;
        default:
            __assert(__FILE__, 464, "0");
            break;
    }
}

// Draws one part of a system window: a scrolling base texture blended with two others.
void windowDispGX_System_LoadTex(f32 x, f32 y, f32 width, f32 height, f32 offset, u32 texId1,
                                 u32 texId2)
{
    GXTexObj base, texture1, texture2;
    Mtx34 scale, trans;
    sptextureGet(6, &base);
    sptextureGet(texId1, &texture1);
    sptextureGet(texId2, &texture2);
    GXLoadTexObj(&base, GX_TEXMAP0);
    GXLoadTexObj(&texture1, GX_TEXMAP1);
    GXLoadTexObj(&texture2, GX_TEXMAP2);
    GXSetNumTexGens(2);

    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0, false, GX_PTIDENTITY);
    PSMTXTrans(trans, offset + x / GXGetTexObjWidth(&base),
               -y / GXGetTexObjHeight(&base) - offset, 0.0f);
    f32 scaleY = __fabsf(height) / GXGetTexObjHeight(&base);
    f32 scaleX = __fabsf(width) / GXGetTexObjWidth(&base);
    PSMTXScale(scale, scaleX, scaleY, 1.0f);
    PSMTXConcat(trans, scale, trans);
    GXLoadTexMtxImm(trans, GX_TEXMTX0, GX_MTX_2x4);

    GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX1, false, GX_PTIDENTITY);
    scaleY = __fabsf(height) / GXGetTexObjHeight(&texture1);
    scaleX = __fabsf(width) / GXGetTexObjWidth(&texture1);
    PSMTXScale(scale, scaleX, scaleY, 1.0f);
    GXLoadTexMtxImm(scale, GX_TEXMTX1, GX_MTX_2x4);

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(x, y, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(x + width, y, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(x + width, y - height, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(x, y - height, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXEnd();
}

void windowDispGX_System(s32 type, u8 alpha, f32 x, f32 y, f32 width, f32 height)
{
    CamEntry * cam = camGetCurPtr();
    if (lastScrollFrame != gp->frameCounter)
        systemScroll += 0.005f;
    lastScrollFrame = gp->frameCounter;
    if (systemScroll > 10.0f)
        systemScroll -= 10.0f;

    fn_800389EC();
    GXSetTevColor(GX_TEVREG0, (GXColor) {255, 255, 255, alpha});
    GXSetNumTevStages(4);

    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);

    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP1, GX_COLOR_NULL);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_CPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_APREV, GX_CA_TEXA, GX_CA_ZERO);
    GXSetTevSwapMode(GX_TEVSTAGE1, GX_TEV_SWAP0, GX_TEV_SWAP0);

    GXSetTevOrder(GX_TEVSTAGE2, GX_TEXCOORD1, GX_TEXMAP2, GX_COLOR_NULL);
    GXSetTevColorOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE2, GX_CC_CPREV, GX_CC_TEXC, GX_CC_TEXA, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE2, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
    GXSetTevSwapMode(GX_TEVSTAGE2, GX_TEV_SWAP0, GX_TEV_SWAP0);

    GXSetTevOrder(GX_TEVSTAGE3, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevColorOp(GX_TEVSTAGE3, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE3, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE3, GX_CC_ZERO, GX_CC_CPREV, GX_CC_C0, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE3, GX_CA_ZERO, GX_CA_APREV, GX_CA_A0, GX_CA_ZERO);
    GXSetTevSwapMode(GX_TEVSTAGE3, GX_TEV_SWAP0, GX_TEV_SWAP0);

    Mtx34 trans;
    PSMTXTrans(trans, x, y, 0.0f);
    PSMTXConcat(cam->viewMtx, trans, trans);
    GXLoadPosMtxImm(trans, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);

    if (type != 13)
    {
        windowDispGX_System_LoadTex(0.0f, 0.0f, width - 32.0f, height - 32.0f, systemScroll, 42,
                                    46);
        windowDispGX_System_LoadTex(0.0f, -(height - 32.0f), width - 32.0f, 32.0f, systemScroll,
                                    43, 47);
        windowDispGX_System_LoadTex(width - 32.0f, 0.0f, 32.0f, height - 32.0f, systemScroll, 44,
                                    48);
        windowDispGX_System_LoadTex(width - 32.0f, -(height - 32.0f), 32.0f, 32.0f, systemScroll,
                                    45, 49);
    }
    else
    {
        windowDispGX_System_LoadTex(0.0f, 0.0f, width - 32.0f, height - 32.0f, 0.0f, 62, 66);
        windowDispGX_System_LoadTex(0.0f, -(height - 32.0f), width - 32.0f, 32.0f, 0.0f, 63, 67);
        windowDispGX_System_LoadTex(width - 32.0f, 0.0f, 32.0f, height - 32.0f, 0.0f, 64, 68);
        windowDispGX_System_LoadTex(width - 32.0f, -(height - 32.0f), 32.0f, 32.0f, 0.0f, 65, 69);
    }
}

void fn_80039A64(u8 alpha, f32 x, f32 y, f32 width, f32 height);

// Draws a shaded rectangle with a frame.
void fn_80039A64(u8 alpha, f32 x, f32 y, f32 width, f32 height)
{
    CamEntry * cam = camGetCurPtr();
    gxsubInit_Cam(cam);
    gxsubDrawQuad(x, y, width, height, (GXColor) {61, 0, 137, (u8) (alpha * 60 / 100)});
    fn_800389EC();
    GXSetTevColor(GX_TEVREG0, (GXColor) {255, 255, 255, alpha});
    GXLoadPosMtxImm(cam->viewMtx, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);

    f32 scaleX = width / 560.0f;
    f32 scaleY = height / 176.0f;
    fn_80038E9C(61, x, y, 560.0f * scaleX - 16.0f, 176.0f * scaleY - 16.0f);
    fn_80038E9C(61, 560.0f * scaleX + x, y, -16.0f, 176.0f * scaleY - 16.0f);
    fn_80038E9C(61, x, y - 176.0f * scaleY, 560.0f * scaleX - 16.0f, -16.0f);
    fn_80038E9C(61, 560.0f * scaleX + x, y - 176.0f * scaleY, -16.0f, -16.0f);
}

// NOT_DECOMPILED func_80039d40

void fn_80039C24(s32 type, Unk flags, u8 alpha, f32 x, f32 y, f32 width, f32 height, f32 targetX,
                 f32 targetY, bool firstPass);

void windowDispGX_Message(s32 type, Unk flags, u8 alpha, f32 x, f32 y, f32 width, f32 height,
                          f32 targetX, f32 targetY)
{
    fn_800389EC();
    // US0 has separate paths for type 1 and the default, with the same two passes.
    switch (type)
    {
        case 1:
            fn_80039C24(type, flags, alpha, x, y, width, height, targetX, targetY, true);
            fn_80039C24(type, flags, alpha, x, y, width, height, targetX, targetY, false);
            break;
        case 11:
        case 12:
            fn_80038BA4();
            fn_80039C24(type, flags, alpha, x, y, width, height, targetX, targetY, true);
            fn_800389EC();
            fn_80039C24(type, flags, alpha, x, y, width, height, targetX, targetY, false);
            break;
        default:
            fn_80039C24(type, flags, alpha, x, y, width, height, targetX, targetY, true);
            fn_80039C24(type, flags, alpha, x, y, width, height, targetX, targetY, false);
            break;
    }
}

static inline void drawPanel(f32 left, f32 top, f32 right, f32 bottom, f32 u0, f32 v0, f32 u1,
                             f32 v1)
{
    GXPosition3f32(left, top, 0.0f);
    GXTexCoord2f32(u0, v0);
    GXPosition3f32(right, top, 0.0f);
    GXTexCoord2f32(u1, v0);
    GXPosition3f32(right, bottom, 0.0f);
    GXTexCoord2f32(u1, v1);
    GXPosition3f32(left, bottom, 0.0f);
    GXTexCoord2f32(u0, v1);
}

// Draw nine panels to keep the border width fixed.
static inline void drawBoxPanels(f32 x, f32 y, f32 width, f32 height, f32 border)
{
    GXBegin(GX_QUADS, GX_VTXFMT0, 36);
    f32 innerBottom, innerTop, innerRight, innerLeft;
    innerLeft = x + border;
    innerTop = y - border;
    innerRight = x + width - border;
    innerBottom = y - height + border;
    f32 mid = 0.5f;

    drawPanel(x, y, innerLeft, innerTop, 0.0f, 0.0f, mid, mid);
    drawPanel(innerLeft, y, innerRight, innerTop, mid, 0.0f, mid, mid);
    drawPanel(innerRight, y, x + width, innerTop, mid, 0.0f, 1.0f, mid);

    drawPanel(x, innerTop, innerLeft, innerBottom, 0.0f, mid, mid, mid);
    drawPanel(innerLeft, innerTop, innerRight, innerBottom, mid, mid, mid, mid);
    drawPanel(innerRight, innerTop, x + width, innerBottom, mid, mid, 1.0f, mid);

    drawPanel(x, innerBottom, innerLeft, y - height, 0.0f, mid, mid, 1.0f);
    drawPanel(innerLeft, innerBottom, innerRight, y - height, mid, mid, mid, 1.0f);
    drawPanel(innerRight, innerBottom, x + width, y - height, mid, mid, 1.0f, 1.0f);
    GXEnd();
}

void windowDispGX_ItemBox(Unk type, GXColor colour, f32 x, f32 y, f32 width, f32 height,
                          f32 param)
{
    (void) type;
    (void) param;
    GXTexObj texture;
    Mtx34 model, scale;
    u32 textureId;
    CamEntry * cam = camGetCurPtr();
    f32 border = 8.0f;
    fn_800389EC();
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0, false, GX_PTIDENTITY);
    PSMTXScale(scale, 2.0f, 2.0f, 1.0f);
    GXLoadTexMtxImm(scale, GX_TEXMTX0, GX_MTX_2x4);

    // Grey colours use a texture of their own instead of the tint.
    if (colour.r == colour.g && colour.g == colour.b)
    {
        GXSetTevColor(GX_TEVREG0, (GXColor) {255, 255, 255, colour.a});
        textureId = 51;
    }
    else
    {
        GXSetTevColor(GX_TEVREG0, colour);
        textureId = 52;
    }

    PSMTXIdentity(model);
    PSMTXConcat(cam->viewMtx, model, model);
    GXLoadPosMtxImm(model, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    sptextureGet(textureId, &texture);
    GXLoadTexObj(&texture, GX_TEXMAP0);
    drawBoxPanels(x, y, width, height, border);
}

// NOT_DECOMPILED windowDispGX2_Waku_col

s32 windowCheckID(s32 id)
{
    return wp[id].flags & 2;
}

WindowEntry * windowGetPointer(s32 id)
{
    return &wp[id];
}

bool windowCheckOpen()
{
    WindowEntry * entry = wp;
    for (s32 i = 0; i < WINDOW_MAX; i++, entry++)
    {
        if ((entry->flags & 1) && (entry->type != 1))
            return true;
    }

    return false;
}
}
