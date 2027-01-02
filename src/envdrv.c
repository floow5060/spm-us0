#include <common.h>
#include <msl/math.h>
#include <msl/string.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/memory.h>
#include <spm/spmario.h>
#include <wii/gx.h>
#include <wii/os.h>
#include <spm/envdrv.h>

extern "C" {

void fn_8006398C();
void fn_80063EFC();
void fn_800632F0();
void fn_80063300();
void fn_80063E08(s32 mode, s32 duration);
s32 fn_80063EEC();
void fn_800645A0();
void fn_80064944(s32 alpha);
void fn_80064950();
void fn_800649E0();

typedef struct
{
/* 0x00 */ u16 flags; // 1 is the mode of fn_80063E08
/* 0x08 */ OSTime startTime;
/* 0x10 */ s32 duration;
} EnvBlur;
SIZE_ASSERT(EnvBlur, 0x18)

typedef struct
{
/* 0x00 */ u32 flags;
/* 0x04 */ SmartAllocation * colour;
/* 0x08 */ SmartAllocation * depth;
/* 0x0C */ GXTexObj colourTexture;
/* 0x2C */ GXTexObj depthTexture;
/* 0x4C */ void * blurBuffer;
/* 0x50 */ GXTexObj blurTexture;
/* 0x70 */ u8 unknown_0x70[0x88 - 0x70];
/* 0x88 */ EnvBlur blur;
/* 0xA0 */ u8 unknown_0xa0[0xe0 - 0xa0];
/* 0xE0 */ SmartAllocation * unknown_0xe0;
/* 0xE4 */ SmartAllocation * unknown_0xe4;
/* 0xE8 */ u8 alpha;
/* 0xEC */ s32 waveAlpha;
} EnvWork;
SIZE_ASSERT(EnvWork, 0xf0)

static EnvWork work;
static EnvWork * wp = &work;

void fn_800632F0()
{
    memset(wp, 0, sizeof(EnvWork));
}

void fn_80063300()
{
    memset(wp, 0, sizeof(EnvWork));
}

void envCapture(s32 cameraId, void * param)
{
    (void) cameraId;
    (void) param;
    u16 height, width;
    width = gp->framebufferWidth;
    height = gp->framebufferHeight;
    u16 halfWidth = (u16) (width / 2);
    u16 halfHeight = (u16) (height / 2);

    if (wp->flags & 1)
    {
        GXSetTexCopySrc(0, 0, width, height);
        GXSetTexCopyDst(halfWidth, halfHeight, GX_TF_RGBA8, true);
        wp->colour = smartAlloc(GXGetTexBufferSize(halfWidth, halfHeight, GX_TF_RGBA8, false, 0),
                                SMART_TYPE_3);
        GXCopyTex(wp->colour->data, false);
        GXPixModeSync();
        GXInitTexObj(&wp->colourTexture, wp->colour->data, halfWidth, halfHeight, GX_TF_RGBA8,
                     GX_CLAMP, GX_CLAMP, false);
        GXInitTexObjLOD(&wp->colourTexture, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, false, false,
                        GX_ANISO_1);
    }
    if (wp->flags & 2)
    {
        GXSetTexCopySrc(0, 0, width, height);
        GXSetTexCopyDst(halfWidth, halfHeight, GX_CTF_Z8M, true);
        wp->depth = smartAlloc(GXGetTexBufferSize(halfWidth, halfHeight, GX_CTF_Z8M, false, 0),
                               SMART_TYPE_3);
        GXCopyTex(wp->depth->data, false);
        GXPixModeSync();
        GXInitTexObj(&wp->depthTexture, wp->depth->data, halfWidth, halfHeight, GX_TF_I8,
                     GX_CLAMP, GX_CLAMP, false);
        GXInitTexObjLOD(&wp->depthTexture, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, false, false,
                        GX_ANISO_1);
    }
}

void envCapture2(s32 cameraId, void * param)
{
    (void) cameraId;
    (void) param;
    u16 height, width;
    width = gp->framebufferWidth;
    height = gp->framebufferHeight;
    u16 halfWidth = (u16) (width / 2);
    u16 halfHeight = (u16) (height / 2);

    if (wp->flags & 4)
    {
        GXSetTexCopySrc(0, 0, width, height);
        GXSetTexCopyDst(halfWidth, halfHeight, GX_TF_RGB565, true);
        GXCopyTex(wp->blurBuffer, false);
        GXPixModeSync();
        DCFlushRange(wp->blurBuffer,
                     GXGetTexBufferSize(halfWidth, halfHeight, GX_TF_RGB565, false, 0));
        GXInitTexObj(&wp->blurTexture, wp->blurBuffer, halfWidth, halfHeight, GX_TF_RGB565,
                     GX_CLAMP, GX_CLAMP, false);
        GXInitTexObjLOD(&wp->blurTexture, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, false, false,
                        GX_ANISO_1);
    }
    if (wp->flags & 0x10000000)
    {
        // In this mode, only the first picture is used.
        if ((wp->blur.flags & 1) && (wp->flags & 8))
            wp->flags &= ~4;
        wp->flags |= 8;
    }
}

void envDisp(s32 cameraId, void * param)
{
    (void) cameraId;
    (void) param;
    f32 viewport[GX_VIEWPORT_SZ];
    f32 projection[GX_PROJECTION_SZ];
    GXGetViewportv(viewport);
    GXGetProjectionv(projection);
    fn_8006398C();
    fn_80063EFC();
    GXSetViewport(viewport[0], viewport[1], viewport[2], viewport[3], viewport[4], viewport[5]);
    GXSetProjectionv(projection);
}

// NOT_DECOMPILED fn_80063694
// NOT_DECOMPILED fn_8006398C

void fn_80063E08(s32 mode, s32 duration)
{
    EnvBlur * blur = &wp->blur;
    wp->flags |= 0x10000000;
    wp->flags |= 4;
    wp->flags &= ~8;
    memset(blur, 0, sizeof(EnvBlur));
    blur->startTime = gp->time;
    blur->duration = duration;
    if (mode)
        blur->flags |= 1;
    wp->blurBuffer = __memAlloc(HEAP_MAP, GXGetTexBufferSize((u16) (gp->framebufferWidth / 2),
                                                             (u16) (gp->framebufferHeight / 2),
                                                             GX_TF_RGB565, false, 0));
}

s32 fn_80063EEC()
{
    return (wp->flags & 0x10000000) != 0;
}

void fn_80063EFC()
{
    if (!(wp->flags & 0x20000000))
        return;

    GXTexObj texture;
    Mtx34 matrix;
    SmartAllocation * frame = smartAlloc(GXGetTexBufferSize(608, 480, GX_TF_RGBA8, false, 0),
                                         SMART_TYPE_4);
    GXSetTexCopySrc(0, 0, 608, 480);
    GXSetTexCopyDst(608, 480, GX_TF_RGBA8, false);
    GXCopyTex(frame->data, false);
    GXPixModeSync();
    GXInitTexObj(&texture, frame->data, 608, 480, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP, false);
    GXLoadTexObj(&texture, GX_TEXMAP0);
    GXSetNumTexGens(2);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, false, GX_PTIDENTITY);
    GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0, false, GX_PTIDENTITY);
    PSMTXScale(matrix, 4.0f, 4.0f, 4.0f);
    GXLoadTexMtxImm(matrix, GX_TEXMTX0, GX_MTX_2x4);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_A0);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetTevKAlphaSel(GX_TEVSTAGE0, GX_TEV_KASEL_1);
    wp->waveAlpha += 3;
    if (wp->waveAlpha > 255)
        wp->waveAlpha = 255;
    GXSetTevColor(GX_TEVREG0, (GXColor) {0, 0, 0, (u8) wp->waveAlpha});

    SmartAllocation * waveTexture =
        smartAlloc(GXGetTexBufferSize(32, 32, GX_TF_IA8, false, 0), SMART_TYPE_4);
    u8 * data = (u8 *) waveTexture->data;
    for (s32 x = 0; x < 32; x++)
    {
        for (s32 y = 0; y < 32; y++)
        {
            s32 tileX = x / 4, tileY = y / 4;
            s32 col = x % 4, row = y % 4;
            f32 dx = x / 32.0f - 0.5f;
            f32 dy = y / 32.0f - 0.5f;
            f32 frequency = 3.0f;
            f32 amplitude = 0.1f;
            f32 distance;
            if (dx != 0.0f || dy != 0.0f)
            {
                distance = sqrtf(dx * dx + dy * dy);
                f32 inv = 1.0f / distance;
                dx *= inv;
                dy *= inv;
            }
            else
                distance = 0.0f;
            f32 wave = sinf(0.1f * gp->frameCounter + distance * frequency);
            dx = amplitude * (dx * wave);
            dy = amplitude * (dy * wave);

            // IA8 tiles contain four rows of four two-byte samples.
            u8 * tile = data + tileX * 32 + tileY * 256;
            s32 offset = (row * 4 + col) * 2;
            tile[offset] = (u8) (127.0f * dx + 128.0f);
            tile[offset + 1] = (u8) (127.0f * dy + 128.0f);
        }
    }
    DCFlushRange(data, 32 * 32 * 2);
    GXInitTexObj(&texture, data, 32, 32, GX_TF_IA8, GX_MIRROR, GX_MIRROR, false);
    GXLoadTexObj(&texture, GX_TEXMAP1);
    static const f32 indMtx[2][3] = {{0.5f, 0.0f, 0.0f}, {0.0f, 0.5f, 0.0f}};
    GXSetIndTexMtx(GX_ITM_0, indMtx, 1);
    GXSetIndTexOrder(GX_INDTEXSTAGE0, GX_TEXCOORD1, GX_TEXMAP1);
    GXSetIndTexCoordScale(GX_INDTEXSTAGE0, GX_ITS_1, GX_ITS_1);
    GXSetTevIndWarp(GX_TEVSTAGE0, GX_INDTEXSTAGE0, true, false, GX_ITM_0);
    GXSetNumIndStages(1);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZCompLoc(true);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZMode(false, GX_ALWAYS, false);
    CamEntry * cam = camGetPtr(CAM_ID_2D);
    GXSetProjection(cam->projMtx, cam->projectionType);
    GXLoadPosMtxImm(cam->viewMtx, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);

    f32 height = gp->framebufferHeight;
    f32 width = height * cam->aspect;
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-width / 2.0f, height / 2.0f, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(-width / 2.0f, -height / 2.0f, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(width / 2.0f, -height / 2.0f, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(width / 2.0f, height / 2.0f, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);
    GXEnd();
    GXSetTevDirect(GX_TEVSTAGE0);
    GXSetNumIndStages(0);
}

void fn_800645A0()
{
    wp->waveAlpha = 0;
    wp->flags |= 0x20000000;
}

typedef struct
{
/* 0x00 */ u32 unknown_0x0[2];
/* 0x08 */ Mtx34 * matrix;
/* 0x0C */ u32 unknown_0xc;
/* 0x10 */ s32 stage;
/* 0x14 */ s32 texMap;
/* 0x18 */ s32 texCoord;
/* 0x1C */ s32 indStage;
} EnvDrawParams;
SIZE_ASSERT(EnvDrawParams, 0x20)

extern const u32 lbl_80325348[10]; // texture matrix IDs
void fn_800645C0(EnvDrawParams * draw);

// Use the wave texture to displace samples from the captured frame.
void fn_800645C0(EnvDrawParams * draw)
{
    GXTevStageID stage = (GXTevStageID) draw->stage;
    GXTexMapID texMap = (GXTexMapID) draw->texMap;
    GXTexCoordID texCoord = (GXTexCoordID) draw->texCoord;
    GXIndTexStageID indStage = (GXIndTexStageID) draw->indStage;
    u32 texMtx;
    CamEntry * cam = camGetCurPtr();
    u16 height, width;
    width = gp->framebufferWidth;
    height = gp->framebufferHeight;
    u16 halfWidth = (u16) (width / 2);
    u16 halfHeight = (u16) (height / 2);

    if ((wp->flags & 0x1000000) && wp->unknown_0xe0 != NULL && wp->unknown_0xe4 != NULL)
    {
        // The picture is only copied once for each request.
        if (wp->flags & 0x2000000)
        {
            wp->flags &= ~0x2000000;
            void * buffer = wp->unknown_0xe0->data;
            GXSetTexCopySrc(0, 0, width, height);
            GXSetTexCopyDst(halfWidth, halfHeight, GX_TF_RGB565, true);
            GXCopyTex(buffer, false);
            GXPixModeSync();
        }

        GXTexObj texture;
        GXInitTexObj(&texture, wp->unknown_0xe0->data, halfWidth, halfHeight, GX_TF_RGB565,
                     GX_CLAMP, GX_CLAMP, false);
        GXInitTexObjLOD(&texture, GX_NEAR, GX_NEAR, 0.0f, 0.0f, 0.0f, false, false, GX_ANISO_1);
        GXLoadTexObj(&texture, texMap);
        GXInitTexObj(&texture, wp->unknown_0xe4->data, 32, 32, GX_TF_IA8, GX_REPEAT, GX_REPEAT,
                     false);
        GXInitTexObjLOD(&texture, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, false, false,
                        GX_ANISO_1);
        GXLoadTexObj(&texture, (GXTexMapID) (texMap + 1));

        // Projects the picture from the camera onto the model.
        Mtx34 mtx;
        if (cam->projectionType == GX_ORTHOGRAPHIC)
        {
            C_MTXLightOrtho(mtx, cam->bottom, cam->top, cam->left, cam->right, 0.5f, 0.5f, 0.5f,
                            0.5f);
            PSMTXConcat(mtx, cam->viewMtx, mtx);
        }
        else
        {
            C_MTXLightPerspective(mtx, cam->fovY, cam->aspect, 0.5f, -0.5f, 0.5f, 0.5f);
            PSMTXConcat(mtx, cam->viewMtx, mtx);
        }
        PSMTXConcat(mtx, *draw->matrix, mtx);
        texMtx = lbl_80325348[texMap];
        GXSetTexCoordGen2(texCoord, GX_TG_MTX3x4, GX_TG_POS, texMtx, false, GX_PTIDENTITY);
        GXLoadTexMtxImm(mtx, texMtx, GX_MTX_3x4);

        GXSetTevOrder(stage, texCoord, texMap, GX_COLOR_NULL);
        GXSetTevColorOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
        GXSetTevAlphaOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
        GXSetTevColorIn(stage, GX_CC_CPREV, GX_CC_TEXC, GX_CC_A0, GX_CC_ZERO);
        GXSetTevAlphaIn(stage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
        GXSetTevColor(GX_TEVREG0, (GXColor) {0, 0, 0, wp->alpha});

        f32 indMtx[2][3];
        indMtx[0][0] = 0.5f;
        indMtx[0][1] = 0.0f;
        indMtx[0][2] = 0.0f;
        indMtx[1][0] = 0.0f;
        indMtx[1][1] = 0.5f;
        indMtx[1][2] = 0.0f;
        GXSetIndTexMtx(GX_ITM_0, indMtx, 0);
        GXSetIndTexOrder(indStage, texCoord, (GXTexMapID) (texMap + 1));
        GXSetIndTexCoordScale(indStage, GX_ITS_1, GX_ITS_1);
        GXSetTevIndWarp(stage, indStage, true, false, GX_ITM_0);

        stage = (GXTevStageID) (stage + 1);
        texCoord = (GXTexCoordID) (texCoord + 1);
        indStage = (GXIndTexStageID) (indStage + 1);
        texMap = (GXTexMapID) (texMap + 2);
        draw->stage = stage;
        draw->texCoord = texCoord;
        draw->indStage = indStage;
        draw->texMap = texMap;
    }
}

void fn_80064940(void * draw);

void fn_80064940(void * draw)
{
    fn_800645C0((EnvDrawParams *) draw);
}

void fn_80064944(s32 alpha)
{
    wp->alpha = (u8) alpha;
}

void fn_80064950()
{
    u16 halfWidth = (u16) (gp->framebufferWidth / 2);
    u16 halfHeight = (u16) (gp->framebufferHeight / 2);
    if (!(wp->flags & 0x1000000))
    {
        wp->flags |= 0x1000000;
        wp->unknown_0xe0 = smartAlloc(
            GXGetTexBufferSize(halfWidth, halfHeight, GX_TF_RGB565, false, 0), SMART_TYPE_1);
        wp->unknown_0xe4 =
            smartAlloc(GXGetTexBufferSize(32, 32, GX_TF_IA8, false, 0), SMART_TYPE_1);
    }
}

void fn_800649E0()
{
    if (wp->flags & 0x1000000)
    {
        wp->flags &= ~0x1000000;
        smartFree(wp->unknown_0xe0);
        smartFree(wp->unknown_0xe4);
        wp->unknown_0xe0 = NULL;
        wp->unknown_0xe4 = NULL;
    }
}

}
