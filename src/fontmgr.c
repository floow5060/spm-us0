#include <common.h>
#include <spm/spmario.h>
#include <spm/msgdrv.h>
#include <spm/camdrv.h>
#include <spm/sptexture.h>
#include <spm/system.h>
#include <spm/dvdmgr.h>
#include <spm/memory.h>
#include <msl/stdio.h>
#include <msl/string.h>
#include <msl/math.h>
#include <spm/fontmgr.h>

extern "C" {

extern GXColor lbl_803EA978[];
extern s32 lbl_803EA988[8]; // extra space after a character, by language
bool _ismbblead(char c);
extern Vec3 lbl_803EA9C8; // default text scale
extern GXTexObj lbl_804D43B0;
extern const char * lbl_803EA9A8[8];
void fn_801A1D18();
void fn_801A26D4(u16 code, s16 x, s16 y);
u8 fn_801A2130();
void fn_801A2138(s32 result, DVDFileInfo * fileInfo);
void fn_801A2168(u16 language);
void fn_801A2284();

typedef struct
{
/* 0x00 */ u8 unknown_0x0[0xc];
/* 0x0C */ u32 blockCount;
/* 0x10 */ u8 unknown_0x10[0x20 - 0x10];
} BfnHeader;
SIZE_ASSERT(BfnHeader, 0x20)

typedef struct
{
/* 0x0 */ s32 tag;
/* 0x4 */ u32 size;
} BfnBlock;
SIZE_ASSERT(BfnBlock, 0x8)

typedef struct
{
/* 0x00 */ BfnBlock block;
/* 0x08 */ u8 unknown_0x8[0x1a - 0x8];
/* 0x1A */ u16 width;
/* 0x1C */ u16 height;
/* 0x1E */ u8 unknown_0x1e[2];
} BfnGlyph;
SIZE_ASSERT(BfnGlyph, 0x20)

typedef struct
{
/* 0x0 */ u8 leftOffset;
/* 0x1 */ u8 width;
} BfnWidth;
SIZE_ASSERT(BfnWidth, 0x2)

typedef struct
{
/* 0x0 */ BfnBlock block;
/* 0x8 */ u16 firstGlyph;
/* 0xA */ u16 lastGlyph;
} BfnWidthBlock;
SIZE_ASSERT(BfnWidthBlock, 0xc)

typedef struct
{
/* 0x00 */ BfnBlock block;
/* 0x08 */ u8 unknown_0x8[0x12 - 0x8];
/* 0x12 */ u16 defaultGlyph;
/* 0x14 */ u8 unknown_0x14[0x20 - 0x14];
} BfnInfo;
SIZE_ASSERT(BfnInfo, 0x20)

static GXColor fontColor;
static u8 fontAlpha;
static s32 fontEdge;
static u8 fontReady;
static BfnHeader * fontData;
static BfnInfo * fontInfo;
static BfnGlyph * fontGlyph;
static Vec3 fontScale;

void fontmgrInit()
{
    char path[128];
    u16 language = (u16) gp->language;
    fontReady = false;
    sprintf(path, "%s/font/%s.bfn", getSpmarioDVDRoot(), lbl_803EA9A8[language]);
    DVDEntry * file = DVDMgrOpen(path, 2, 0);
    s32 length = (DVDMgrGetLength(file) + 31) & ~31;
    fontData = (BfnHeader *) __memAlloc(HEAP_MAIN, (size_t) length);
    DVDMgrReadAsync(file, fontData, length, 0, fn_801A2138);
}

void FontDrawStart()
{
    FontDrawStart_alpha(255);
}

void FontDrawStart_alpha(u8 alpha)
{
    GXColor color = {lbl_803EA978[0].r, lbl_803EA978[0].g,
                     lbl_803EA978[0].b, lbl_803EA978[0].a};
    fontColor = color;
    fontAlpha = alpha;
    color.a = (u8) ((color.a * alpha) / 255);

    Vec3 scale = lbl_803EA9C8;
    fontScale.x = scale.x;
    fontScale.y = scale.y;
    fontScale.z = scale.z;
    fontEdge = false;
    JUTFont_DrawStart(color);
}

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

void FontDrawString(f32 x, f32 y, const char * string)
{
    Vec3 position = {};
    position.x = x;
    position.y = y;
    FontDrawStringVecPitch(&position, -1.0f, string);
}

// Font strings contain big-endian pairs that can start at odd byte offsets.
static inline u16 readKanji(const char * string)
{
    u16 code;
    __memcpy(&code, string, sizeof(code));
    return code;
}

// A negative pitch uses the width of each character. Otherwise every character is centered in a
// space of the given width.
void FontDrawStringVecPitch(const Vec3 * position, f32 pitch, const char * string)
{
    CamEntry * cam = camGetCurPtr();
    f32 x = position->x;
    Mtx34 mtx;
    Mtx34 scale;
    PSMTXScale(scale, fontScale.x, fontScale.y, fontScale.z);

    while (*string != '\0')
    {
        u16 glyph = 0xffff;
        if (_ismbblead(*string))
        {
            glyph = kanjiSearch(readKanji(string));
            string += 2;
        }
        else
        {
            switch (*string)
            {
                case '<':
                {
                    char command[128];
                    char params[128];
                    string = msgGetCommand(string + 1, command, params);
                    break;
                }
                default:
                    glyph = hankakuSearch((u8) *string++);
                    break;
            }
        }
        if (glyph == 0xffff)
            continue;

        u16 width = kanjiGetWidth(glyph);
        PSMTXTransApply(scale, mtx,
                        pitch < 0.0f ? x : x + fontScale.x * (0.5f * (pitch - width)),
                        position->y, position->z);
        PSMTXConcat(cam->viewMtx, mtx, mtx);
        GXLoadPosMtxImm(mtx, GX_PNMTX0);
        if (fontEdge)
        {
            GXColor saved = fontColor;
            FontDrawColorIDX(0);
            fn_801A26D4(glyph, -2, 0);
            fn_801A26D4(glyph, 2, 0);
            fn_801A26D4(glyph, 0, -2);
            fn_801A26D4(glyph, 0, 2);
            FontDrawColor(saved);
        }
        fn_801A26D4(glyph, 0, 0);

        if (pitch < 0.0f)
            x += fontScale.x * (width + lbl_803EA988[gp->language]);
        else
            x += pitch * fontScale.x;
    }
}

// NOT_DECOMPILED FontDrawStringMtx
static inline void drawGlyphEdge(u16 glyph, s32 x, s32 y)
{
    if (fontEdge)
    {
        GXColor saved = fontColor;
        FontDrawColorIDX(0);
        fn_801A26D4(glyph, (s16) (x - 2), (s16) y);
        fn_801A26D4(glyph, (s16) (x + 2), (s16) y);
        fn_801A26D4(glyph, (s16) x, (s16) (y - 2));
        fn_801A26D4(glyph, (s16) x, (s16) (y + 2));
        FontDrawColor(saved);
    }
}

void FontDrawStringCenterMtx(Mtx34 matrix, const char * string)
{
    CamEntry * cam = camGetCurPtr();
    f32 x = 0.5f * -(f32) FontGetMessageWidthLine(string, NULL);
    Mtx34 mtx;
    PSMTXConcat(cam->viewMtx, matrix, mtx);
    GXLoadPosMtxImm(mtx, GX_PNMTX0);
    while (*string != '\0')
    {
        u16 glyph;
        if (_ismbblead(*string))
        {
            glyph = kanjiSearch(readKanji(string));
            string += 2;
        }
        else
            glyph = hankakuSearch((u8) *string++);

        drawGlyphEdge(glyph, (s32) x, 0);
        fn_801A26D4(glyph, (s16) x, 0);
        x += kanjiGetWidth(glyph) + lbl_803EA988[gp->language];
    }
}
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

static inline BfnWidth * findGlyphWidth(u16 glyph)
{
    BfnBlock * block = (BfnBlock *) (fontData + 1);
    for (u32 i = 0; i < fontData->blockCount; i++)
    {
        switch (block->tag)
        {
            case 'WID1':
            {
                BfnWidthBlock * widths = (BfnWidthBlock *) block;
                if (glyph >= widths->firstGlyph && glyph <= widths->lastGlyph)
                    return (BfnWidth *) (widths + 1) + (glyph - widths->firstGlyph);
                break;
            }
        }
        block = (BfnBlock *) ((u8 *) block + block->size);
    }
    return NULL;
}

// The caller passes a glyph from the current font, not a character code.
u16 kanjiGetWidth(u32 glyph)
{
    return findGlyphWidth((u16) glyph)->width;
}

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

// The bundled fonts provide a width record for each glyph adjusted here.
void fn_801A1D18()
{
    BfnBlock * block = (BfnBlock *) (fontData + 1);
    for (u32 i = 0; i < fontData->blockCount; i++)
    {
        switch (block->tag)
        {
            case 'INF1':
                fontInfo = (BfnInfo *) block;
                break;
            case 'GLY1':
                fontGlyph = (BfnGlyph *) block;
                break;
            case 'WID1':
            case 'MAP1':
                break;
        }
        block = (BfnBlock *) ((u8 *) block + block->size);
    }

    GXInitTexObj(&lbl_804D43B0, fontGlyph + 1, fontGlyph->width, fontGlyph->height, GX_TF_I4,
                 GX_CLAMP, GX_CLAMP, false);
    GXInitTexObjLOD(&lbl_804D43B0, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, false, false,
                    GX_ANISO_1);

    findGlyphWidth(JUTFont_CodeToGlyph(0x20))->width = 7;
    findGlyphWidth(JUTFont_CodeToGlyph(0x8140))->width = 9;
    if (gp->language != 0)
    {
        findGlyphWidth(JUTFont_CodeToGlyph(0xbc))->width = 19;
        findGlyphWidth(JUTFont_CodeToGlyph(0xbc))->leftOffset = 3;
        findGlyphWidth(JUTFont_CodeToGlyph(0xbd))->width = 19;
        findGlyphWidth(JUTFont_CodeToGlyph(0xbd))->leftOffset = 3;
    }
}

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
    fontData = (BfnHeader *) __memAlloc(HEAP_MAIN, (size_t) ((capacity + 31) & ~31));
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
