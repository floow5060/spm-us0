#include <common.h>
#include <spm/spmario.h>
#include <spm/camdrv.h>
#include <spm/sptexture.h>
#include <spm/system.h>
#include <spm/dvdmgr.h>
#include <spm/memory.h>
#include <msl/stdio.h>
#include <msl/math.h>
#include <spm/fontmgr.h>

extern "C" {

extern GXColor lbl_803EA978[];
extern GXTexObj lbl_804D43B0;
extern const char * lbl_803EA9A8[8];
void fn_801A1D18();
void fn_801A26D4(u16 code, s16 x, s16 y);
u8 fn_801A2130();
void fn_801A2138(s32 result, DVDFileInfo * fileInfo);
void fn_801A2168(u16 language);
void fn_801A2284();

static GXColor fontColor;
static u8 fontAlpha;
static s32 fontEdge;
static u8 fontReady;
static void * fontData;
static Vec3 fontScale;

void fontmgrInit()
{
    char path[128];
    u16 language = (u16) gp->language;
    fontReady = false;
    sprintf(path, "%s/font/%s.bfn", getSpmarioDVDRoot(), lbl_803EA9A8[language]);
    DVDEntry * file = DVDMgrOpen(path, 2, 0);
    s32 length = (DVDMgrGetLength(file) + 31) & ~31;
    fontData = __memAlloc(HEAP_MAIN, (size_t) length);
    DVDMgrReadAsync(file, fontData, length, 0, fn_801A2138);
}

// NOT_DECOMPILED FontDrawStart
// NOT_DECOMPILED FontDrawStart_alpha

void FontDrawEdge()
{
    fontEdge = true;
}

void FontDrawEdgeOff()
{
    fontEdge = false;
}

void FontDrawRainbowColor()
{
    GXSetNumTevStages(2);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_CPREV, GX_CC_RASC, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_APREV, GX_CA_RASA, GX_CA_ZERO);
}

void FontDrawRainbowColorOff()
{
    GXSetNumTevStages(1);
}

void FontDrawNoise()
{
    GXSetNumTexGens(2);
    GXSetNumTevStages(2);
    GXSetTevKAlphaSel(GX_TEVSTAGE1, GX_TEV_KASEL_1);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP2, GX_COLOR_NULL);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_CPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_APREV, GX_CA_TEXA, GX_CA_ZERO);
    Mtx34 mtx;
    GXTexObj texture;
    sptextureGet(50, &texture);
    GXLoadTexObj(&texture, GX_TEXMAP2);
    PSMTXScale(mtx, 1.0f / 64.0f, 1.0f / 64.0f, 1.0f);
    GXLoadTexMtxImm(mtx, GX_TEXMTX1, GX_MTX_2x4);
    GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX1, GX_TEXMTX1, false, GX_PTIDENTITY);
}

void FontDrawNoiseOff()
{
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
}

void FontDrawColorIDX(u32 idx)
{
    FontDrawColor(lbl_803EA978[idx]);
}

void FontDrawColor(GXColor color)
{
    fontColor = color;
    color.a = (u8) ((color.a * fontAlpha) / 255);
    GXSetTevColor(GX_TEVREG0, color);
}

void FontDrawColor_()
{
    FontDrawColor(fontColor);
}

GXColor FontGetDrawColor()
{
    return fontColor;
}

void FontDrawScale(f32 scale)
{
    fontScale.x = scale;
    fontScale.y = scale;
    fontScale.z = scale;
}

void FontDrawCode(f32 x, f32 y, u16 code)
{
    Mtx34 mtx;
    PSMTXScale(mtx, fontScale.x, fontScale.y, fontScale.z);
    PSMTXTransApply(mtx, mtx, x, y, 0.0f);
    FontDrawCodeMtx(mtx, code);
}

void FontDrawCodeMtx(Mtx34 matrix, u16 code)
{
    PSMTXConcat(camGetCurPtr()->viewMtx, matrix, matrix);
    GXLoadPosMtxImm(matrix, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    if (fontEdge)
    {
        GXColor saved = fontColor;
        FontDrawColorIDX(0);
        fn_801A26D4(code, -2, 0);
        fn_801A26D4(code, 2, 0);
        fn_801A26D4(code, 0, -2);
        fn_801A26D4(code, 0, 2);
        FontDrawColor(saved);
    }
    fn_801A26D4(code, 0, 0);
}

// NOT_DECOMPILED FontDrawString
// NOT_DECOMPILED FontDrawStringVecPitch
// NOT_DECOMPILED FontDrawStringMtx
// NOT_DECOMPILED FontDrawStringCenterMtx
// NOT_DECOMPILED FontDrawMessage
// NOT_DECOMPILED FontDrawMessageMtx

u16 hankakuSearch(u8 code)
{
    return JUTFont_CodeToGlyph(code);
}

u16 kanjiSearch(u16 code)
{
    return JUTFont_CodeToGlyph(code);
}

// NOT_DECOMPILED kanjiGetWidth
// NOT_DECOMPILED FontGetMessageWidthLine

u16 FontGetMessageWidth(const char * message)
{
    return FontGetMessageWidthLine(message, NULL);
}

GXColor HSV2RGB(GXColor hsv)
{
    f32 hue = (360.0f * hsv.r) / 256.0f;
    f32 saturation = hsv.g / 255.0f;
    f32 value = hsv.b / 255.0f;
    s32 sector = (s32) (f32) floor(hue / 60.0f);
    f32 fraction = hue / 60.0f - sector;
    if (!(sector & 1))
        fraction = 1.0f - fraction;
    f32 low = value * (1.0f - saturation);
    f32 middle = value * (1.0f - saturation * fraction);
    f32 r, g, b;
    // A byte encodes hue in [0, 360), so the sector is always 0 to 5.
    switch (sector)
    {
        case 0:
            r = value;
            g = middle;
            b = low;
            break;
        case 1:
            r = middle;
            g = value;
            b = low;
            break;
        case 2:
            r = low;
            g = value;
            b = middle;
            break;
        case 3:
            r = low;
            g = middle;
            b = value;
            break;
        case 4:
            r = middle;
            g = low;
            b = value;
            break;
        case 5:
            r = value;
            g = low;
            b = middle;
            break;
    }
    GXColor color;
    color.r = (u8) (255.0f * r);
    color.g = (u8) (255.0f * g);
    color.b = (u8) (255.0f * b);
    color.a = hsv.a;
    return color;
}

// NOT_DECOMPILED fn_801A1D18

u8 fn_801A2130()
{
    return fontReady;
}

void fn_801A2138(s32 result, DVDFileInfo * fileInfo)
{
    (void) result;
    DVDMgrClose((DVDEntry *) fileInfo->commandBlock.userData);
    fn_801A1D18();
    fontReady = true;
}

void fn_801A2168(u16 language)
{
    if (fontData != NULL)
        return;

    char path[128];
    sprintf(path, "%s/font/%s.bfn", getSpmarioDVDRoot(), lbl_803EA9A8[language]);
    DVDEntry * file = DVDMgrOpen(path, 2, 0);
    s32 length = DVDMgrGetLength(file);
    s32 capacity = length;
    for (u32 i = 0; i < sizeof(lbl_803EA9A8) / sizeof(lbl_803EA9A8[0]); i++)
    {
        sprintf(path, "%s/font/%s.bfn", getSpmarioDVDRoot(), lbl_803EA9A8[i]);
        DVDEntry * other = DVDMgrOpen(path, 2, 0);
        if (other != NULL)
        {
            s32 size = DVDMgrGetLength(other);
            if (capacity < size)
                capacity = size;
            DVDMgrClose(other);
        }
    }
    fontData = __memAlloc(HEAP_MAIN, (size_t) ((capacity + 31) & ~31));
    DVDMgrRead(file, fontData, (length + 31) & ~31, 0);
    DVDMgrClose(file);
    fn_801A1D18();
}

void fn_801A2284()
{
    if (fontData != NULL)
    {
        __memFree(HEAP_MAIN, fontData);
        fontData = NULL;
    }
}

// NOT_DECOMPILED JUTFont_CodeToGlyph

void JUTFont_DrawStart(GXColor color)
{
    CamEntry * cam = camGetCurPtr();
    GXSetCullMode(GX_CULL_NONE);
    GXSetZCompLoc(true);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_OR);
    GXSetZMode(true, GX_ALWAYS, false);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX1, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S16, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_U16, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX1, GX_TEX_ST, GX_U8, 0);
    GXSetChanCtrl(GX_COLOR0A0, false, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE,
                  GX_AF_NONE);
    GXSetNumChans(1);
    GXSetNumTexGens(1);
    GXSetTevColor(GX_TEVREG0, color);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_C0, GX_CC_ONE, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_A0, GX_CA_TEXA, GX_CA_ZERO);
    GXLoadTexObj(&lbl_804D43B0, GX_TEXMAP0);
    Mtx34 mtx;
    if (gp->language == 0)
        PSMTXScale(mtx, 1.0f / 512.0f, 1.0f / 1024.0f, 1.0f);
    else
        PSMTXScale(mtx, 1.0f / 512.0f, 1.0f / 256.0f, 1.0f);
    GXLoadTexMtxImm(mtx, GX_TEXMTX0, GX_MTX_2x4);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0, false, GX_PTIDENTITY);
    GXLoadPosMtxImm(cam->viewMtx, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXSetFog(GX_FOG_NONE, (GXColor) {0, 0, 0, 0}, 0.0f, 0.0f, 0.0f, 0.0f);
}

// NOT_DECOMPILED fn_801A26D4

}
