/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/animdrv.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/system.h>
#include <spm/offscreendrv.h>
#include <spm/imgdrv.h>
#include <spm/mapdrv.h>
#include <spm/memory.h>
#include <spm/spmario.h>
#include <msl/string.h>
#include <wii/os/OSCache.h>

extern "C" {

GXRenderModeObj * fn_801A8898();

void fn_80075A28(CamEntry * dst, const CamEntry * src);

void fn_80086DDC(s32 count, s32 mode, u32 flag0, u32 flag4, Mtx34 mtx, AnimPose * pose);

double tan(double angle);
extern u8 lbl_803C9880[128];
f32 fn_80075418(f32 angle);
void fn_80075178();

void fn_8007543C(s32 cameraId, void * param);
void fn_80076234(s32 cameraId, void * param);
void fn_80077128(s32 cameraId, void * param);
s32 fn_80037640();
s32 fn_80037740();
void fn_80076508(u16 x, u16 y, u16 width, u16 height, GXTexObj * texture,
                 SmartAllocation ** buffer, s32 mode, s32 clear, GXTexFmt copyFmt, GXTexFmt texFmt);
void fn_80076A9C(s32 releaseType);
void fn_80077004(ImgEntry * img, s32 index);
void fn_80076D88();
void fn_80074F74(ImgEntry * img, s32 index, Mtx34 mtx, GXTexObj ** texture, SmartAllocation ** buffer);

void fn_80076638(ImgEntry * img, s32 index);

typedef struct
{
    s32 entryCount;
    ImgEntry * entries;
} ImgWork;
SIZE_ASSERT(ImgWork, 8)

static ImgWork work;
static ImgWork * wp = &work;

void fn_800769A4(s32 id, void * param);
void fn_80076A58();
void fn_80077060(ImgEntry * img);

void fn_80074F74(ImgEntry * img, s32 index, Mtx34 mtx, GXTexObj ** texture, SmartAllocation ** buffer)
{
    ImgCapture * capture = &img->captures[index];
    if (!(capture->flags & 4))
    {
        *texture = NULL;
        *buffer = NULL;
        return;
    }
    if (capture->flags & 0x10)
    {
        *texture = NULL;
        *buffer = NULL;
        return;
    }

    f32 x, y, width, height;
    if (img->flags & 4)
    {
        x = capture->captureX;
        y = capture->captureY;
        width = capture->captureWidth;
        height = capture->captureHeight;
    }
    else
    {
        x = capture->x;
        y = capture->y;
        width = img->width;
        height = img->height;
    }

    Mtx34 trans, scale;
    PSMTXTrans(trans, -(capture->captureX - x) / capture->captureWidth,
               -(capture->captureY - y) / capture->captureHeight, 0.0f);
    PSMTXScale(scale, width / capture->captureWidth, height / capture->captureHeight, 1.0f);
    PSMTXConcat(trans, scale, mtx);
    *texture = &capture->texture;
    *buffer = capture->buffer;
}

void fn_80075178()
{
    CamEntry * cam = camGetCurPtr();
    f32 top, bottom, left, right, depth;
    top = (cam->near + cam->far) / 2.0f;
    depth = -1000.0f;
    top *= fn_80075418(0.5f * DEG_TO_RAD(cam->fovY));
    bottom = -top;
    right = top * cam->aspect;
    left = -right;

    GXTexObj texture;
    GXInitTexObj(&texture, lbl_803C9880, 4, 4, GX_TF_Z8, GX_REPEAT, GX_REPEAT, false);
    GXLoadTexObj(&texture, GX_TEXMAP0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, false, GX_PTIDENTITY);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetZTexture(GX_ZT_REPLACE, GX_TF_Z8, 0);
    GXSetNumChans(0);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    GXSetZCompLoc(true);
    GXSetBlendMode(GX_BM_LOGIC, GX_BL_ONE, GX_BL_ZERO, GX_LO_COPY);
    GXSetZMode(true, GX_ALWAYS, true);
    GXSetColorUpdate(false);
    GXSetAlphaUpdate(false);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_U8, 0);
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);

    // US0 initializes an identity matrix here, then loads the camera view.
    Mtx34 identity;
    PSMTXIdentity(identity);
    GXLoadPosMtxImm(cam->viewMtx, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(left, top, depth);
    GXTexCoord2u8(0, 0);
    GXPosition3f32(right, top, depth);
    GXTexCoord2u8(1, 0);
    GXPosition3f32(right, bottom, depth);
    GXTexCoord2u8(1, 1);
    GXPosition3f32(left, bottom, depth);
    GXTexCoord2u8(0, 1);
    GXEnd();

    GXSetZTexture(GX_ZT_DISABLE, GX_TF_Z8, 0);
    GXSetColorUpdate(true);
}

f32 fn_80075418(f32 angle)
{
    return (f32) tan(angle);
}

// US0 calls the camera copy, texture setup and tangent routines out of line.
#pragma dont_inline on
void fn_8007543C(s32 cameraId, void * param)
{
    (void) cameraId;
    ImgEntry * img = (ImgEntry *) param;
    s32 first = -1;
    CamEntry saved;
    if (img->flags & 0x20000000)
    {
        fn_80075A28(&saved, camGetCurPtr());
        fn_80075A28(camGetCurPtr(), camGetPtr(CAM_ID_8));
        GXSetProjection(camGetCurPtr()->projMtx, camGetCurPtr()->projectionType);
    }

    Mtx34 matrices[3];
    GXTexObj * textures[3];
    SmartAllocation * buffers[3];
    AnimMatrixPtr textureMatrices[3];
    for (s32 i = 0; i < 3; i++)
    {
        fn_80074F74(img, i, matrices[i], &textures[i], &buffers[i]);
        if (textures[i] != NULL)
        {
            textureMatrices[i] = matrices[i];
            if (first == -1)
                first = i;
        }
        else
        {
            textureMatrices[i] = NULL;
        }
    }
    if (first == -1)
    {
        img->flags |= 0x10000000;
        return;
    }

    img->flags &= ~0x10000000;
    animSetPaperTexMtx(textureMatrices[0], textureMatrices[1], textureMatrices[2]);
    animSetPaperTexObj(textures[0], textures[1], textures[2], buffers[0], buffers[1], buffers[2],
                       img->captures[0].offscreenId != -1 ? 1 : 0,
                       img->captures[1].offscreenId != -1 ? 1 : 0);
    if (img->paperAnimName != NULL)
        animPoseSetAnim(img->paperPoseId, img->paperAnimName, false);
    animPoseSetStartTime(img->paperPoseId, img->paperStartTime);
    animPoseMain(img->paperPoseId);
    animPoseSetMaterialLightFlagOn(img->paperPoseId, 1);
    img->paperLoops = animPoseGetLoopTimes(img->paperPoseId);

    f32 scale, z;
    if (img->flags & 8)
    {
        fn_80075178();
        scale = 1.0f;
        z = 0.0f;
    }
    else
    {
        f32 distance = 24.0f / fn_80075418(3.141592f * ((camGetPtr(CAM_ID_3D)->fovY / 2.0f) / 180.0f));
        Vec3 delta;
        PSVECSubtract(&camGetPtr(CAM_ID_3D)->pos, &img->unknown_0xf0, &delta);
        Vec3 direction = *(Vec3 *) camGetPtr(CAM_ID_3D)->viewMtx[2];
        PSVECNormalize(&direction, &direction);
        delta.x *= direction.x;
        delta.y *= direction.y;
        delta.z *= direction.z;
        f32 length = PSVecMag(&delta);
        scale = length / distance;
        z = distance - length;
    }

    f32 x, y, width, height;
    if (img->flags & 4)
    {
        x = img->captures[first].captureX;
        y = img->captures[first].captureY;
        width = img->captures[first].captureWidth;
        height = img->captures[first].captureHeight;
    }
    else
    {
        x = img->captures[first].x;
        y = img->captures[first].y;
        width = img->width;
        height = img->height;
    }

    Mtx34 mtx, transform;
    PSMTXTrans(mtx, 64.0f * ((img->x + x) / fn_801A8898()->fbWidth),
               48.0f * (-(img->y + y) / fn_801A8898()->efbHeight), z);
    PSMTXTrans(transform, -32.0f, 24.0f, 0.0f);
    PSMTXConcat(mtx, transform, mtx);
    PSMTXScale(transform, width / fn_801A8898()->fbWidth, height / fn_801A8898()->efbHeight,
               width / fn_801A8898()->fbWidth);
    PSMTXConcat(mtx, transform, mtx);
    PSMTXTrans(transform, 32.0f, -24.0f, 0.0f);
    PSMTXConcat(mtx, transform, mtx);

    GXSetZScaleOffset(img->unknown_0x158, img->unknown_0x15c);
    PSMTXConcat(img->mtx, mtx, mtx);
    animPoseDrawMtx(img->paperPoseId, mtx, 1, 0.0f, scale);
    animPoseDrawMtx(img->paperPoseId, mtx, 2, 0.0f, scale);
    animPoseDrawMtx(img->paperPoseId, mtx, 3, 0.0f, scale);
    animSetPaperTexMtx(NULL, NULL, NULL);

    ImgEntry * other;
    s32 i;
    for (i = 0, other = wp->entries; i < wp->entryCount; i++, other++)
    {
        if (!(other->flags & 1) || other->paperPoseId == -1 || (other->flags & 2))
            continue;
        if (strcmp(other->name, img->name) == 0)
            continue;
        if (strcmp(animPoseGetAnimBaseDataPtr(other->paperPoseId)->modelName,
                   animPoseGetAnimBaseDataPtr(img->paperPoseId)->modelName) == 0)
            break;
    }
    if (i < wp->entryCount)
        sysWaitDrawSync();
    if (img->flags & 0x20000000)
        fn_80075A28(camGetCurPtr(), &saved);
}
#pragma dont_inline reset

void fn_80075A28(CamEntry * dst, const CamEntry * src)
{
    *dst = *src;
}

// Draws a transparent rectangle with the map material for images in mode 1 or 2.
void fn_80076234(s32 cameraId, void * param)
{
    (void) cameraId;
    ImgEntry * img = (ImgEntry *) param;
    u32 flags = 0;
    // Only modes 1 and 2 schedule this callback. Mode 0 disables the pass.
    Mtx34 model;
    switch (img->unknown_0x100)
    {
        case 0:
            return;
        case 1:
            flags = 0x20000;
            PSMTXIdentity(model);
            GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
            break;
        case 2:
            flags = 0x40000;
            PSMTXTrans(model, 0.0f, 0.0f, img->unknown_0x11c);
            GXSetBlendMode(GX_BM_SUBTRACT, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
            break;
    }

    Vec3 position = {};
    PSMTXMultVec(model, &position, &position);
    mapSetMaterialLight(0, position);
    mapSetMaterialLastStageBlend(flags, 0, (GXColor) {255, 255, 255, 255},
                                 (GXColor) {255, 255, 255, 255}, 255, 0, 0);
    fn_80086DDC(0, 0, flags, 0, model, NULL);

    Mtx34 modelView;
    PSMTXConcat(camGetCurPtr()->viewMtx, model, modelView);
    GXLoadPosMtxImm(modelView, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXSetAlphaUpdate(true);
    GXSetZMode(false, GX_LEQUAL, false);
    GXSetZCompLoc(true);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetCullMode(GX_CULL_NONE);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-32.0f, 24.0f, 0.0f);
    GXColor4u8(0, 0, 0, 0);
    GXPosition3f32(32.0f, 24.0f, 0.0f);
    GXColor4u8(0, 0, 0, 0);
    GXPosition3f32(32.0f, -24.0f, 0.0f);
    GXColor4u8(0, 0, 0, 0);
    GXPosition3f32(-32.0f, -24.0f, 0.0f);
    GXColor4u8(0, 0, 0, 0);
    GXEnd();
}

void fn_80076508(u16 x, u16 y, u16 width, u16 height, GXTexObj * texture,
                 SmartAllocation ** buffer, s32 mode, s32 clear, GXTexFmt copyFmt, GXTexFmt texFmt)
{
    GXSetTexCopySrc(x, y, width, height);
    GXSetTexCopyDst(width, height, copyFmt, false);
    u32 size = GXGetTexBufferSize(width, height, texFmt, false, 0);
    SmartAllocation * image;
    if (mode == 1)
        image = smartAlloc(size, SMART_TYPE_1);
    else if (mode == 2)
        image = smartAlloc(size, SMART_TYPE_0);
    else
        image = smartAlloc(size, SMART_TYPE_3);

    GXSetZMode(true, GX_LEQUAL, true);
    GXCopyTex(image->data, clear != 0);
    GXPixModeSync();
    GXInitTexObj(texture, image->data, width, height, texFmt, GX_CLAMP, GX_CLAMP, false);
    GXInitTexObjLOD(texture, GX_NEAR, GX_NEAR, 0.0f, 0.0f, 0.0f, false, false, GX_ANISO_1);
    *buffer = image;
    sysWaitDrawSync();
}

static inline void captureScreen(ImgEntry * img, ImgCapture * capture)
{
    capture->captureX = capture->x;
    capture->captureY = capture->y;
    capture->captureWidth = img->width;
    capture->captureHeight = img->height;
    fn_80076508(capture->captureX, capture->captureY, capture->captureWidth,
                capture->captureHeight, &capture->texture, &capture->buffer,
                capture->unknown_0x40, (img->flags & 0x10) != 0,
                (GXTexFmt) capture->unknown_0x14, (GXTexFmt) capture->unknown_0x18);
}

static inline void getCaptureBounds(ImgCapture * capture, s32 id)
{
    fn_80034F84(id, &capture->captureX, &capture->captureY,
                &capture->captureWidth, &capture->captureHeight);
    capture->captureWidth -= capture->captureX;
    capture->captureHeight -= capture->captureY;
}

void fn_80076638(ImgEntry * img, s32 index)
{
    ImgCapture * capture = &img->captures[index];
    if (!(capture->flags & 4))
        return;
    s32 id = capture->offscreenId;
    capture->flags |= 0x10;
    if (id != -1)
    {
        // Offscreen mode zero borrows the texture. Modes 1 and 2 copy it.
        if (capture->unknown_0x40 != 0)
        {
            if (capture->flags & 0x100)
            {
                GXTexObj * texture;
                SmartAllocation * buffer;
                fn_80034FE0(id, &texture, &buffer);
                if (texture != NULL)
                {
                    u16 width = GXGetTexObjWidth(texture);
                    u16 height = GXGetTexObjHeight(texture);
                    GXTexFmt format = GXGetTexObjFmt(texture);
                    u32 size = GXGetTexBufferSize(width, height, format, false, 0);
                    if (capture->unknown_0x40 == 1)
                        capture->buffer = smartAlloc(size, SMART_TYPE_1);
                    else if (capture->unknown_0x40 == 2)
                        capture->buffer = smartAlloc(size, SMART_TYPE_0);
                    memcpy(capture->buffer->data, buffer->data, size);
                    DCFlushRange(capture->buffer->data, size);
                    GXInitTexObj(&capture->texture, capture->buffer->data, width, height,
                                 format, GX_CLAMP, GX_CLAMP, false);
                    GXInitTexObjLOD(&capture->texture, GX_NEAR, GX_NEAR, 0.0f, 0.0f, 0.0f,
                                    false, false, GX_ANISO_1);
                    getCaptureBounds(capture, id);
                    capture->flags &= ~0x100;
                }
            }
            if (!(capture->flags & 0x100))
                capture->flags &= ~0x10;
        }
        else
        {
            GXTexObj * texture;
            SmartAllocation * buffer;
            fn_80034FE0(id, &texture, &buffer);
            if (texture != NULL)
            {
                capture->texture = *texture;
                capture->buffer = buffer;
                getCaptureBounds(capture, id);
                capture->flags &= ~0x10;
            }
        }
    }
    else if (capture->unknown_0x40 != 0)
    {
        if (capture->flags & 0x100)
        {
            captureScreen(img, capture);
            capture->flags &= ~0x100;
        }
        if (!(capture->flags & 0x100))
            capture->flags &= ~0x10;
    }
    else
    {
        captureScreen(img, capture);
        capture->flags &= ~0x10;
    }
}

void fn_800769A4(s32 id, void * param)
{
    (void) param;
    s32 i;
    s32 releaseType = gp->unknown_0xc4 != 0;
    s32 count = wp->entryCount;
    ImgEntry * img = wp->entries;
    for (i = 0; i < count; i++, img++)
    {
        if (!(img->flags & 1) || img->paperPoseId == -1)
            continue;
        if (img->releaseType != 2 && img->releaseType != releaseType)
            continue;
        if (img->unknown_0x154 != id)
            continue;
        for (s32 j = 0; j < 3; j++)
            fn_80076638(img, j);
    }
}

void fn_80076A58()
{
    wp->entryCount = 10;
    wp->entries = (ImgEntry *) __memAlloc(HEAP_MAIN, wp->entryCount * sizeof(ImgEntry));
}

void fn_80076A9C(s32 releaseType)
{
    s32 i;
    s32 count = wp->entryCount;
    ImgEntry * img = wp->entries;
    for (i = 0; i < count; i++, img++)
    {
        if ((img->flags & 1) && img->releaseType == releaseType)
            fn_80077070(img, releaseType);
    }
}

s32 fn_80076B74(const char * name, s32 releaseType)
{
    // The caller supplies a non-null name within IMG_NAME_LENGTH.
    s32 n = wp->entryCount;
    s32 i;
    ImgEntry * img;
    for (i = 0, img = wp->entries; i < n; i++, img++)
    {
        if (!(img->flags & 1) || img->releaseType != releaseType)
            continue;
        if (strcmp(img->name, name) == 0)
            break;
    }
    if (i != n)
        __assert2(__FILE__, 830, "i == n", "名前が重複(img) %s", name != NULL ? name : "no name\n");

    img = wp->entries;
    for (i = 0; i < n; i++, img++)
    {
        if (!(img->flags & 1))
            break;
    }
    if (i >= n)
        __assert2(__FILE__, 836, "i < n", "IMGのエントリ最大数 をこえた");
    if (strlen(name) >= IMG_NAME_LENGTH)
        __assert2(__FILE__, 838, "strlen(name) < IMG_NAME_LENGTH", "IMGの名前長い");

    img->flags = 9;
    img->releaseType = releaseType;
    strcpy(img->name, name);
    img->paperPoseId = -1;
    img->paperAnimName = NULL;
    img->width = 0;
    img->height = 0;
    img->x = 0.0f;
    img->y = 0.0f;
    img->z = 0.0f;
    img->paperLoops = 0.0f;
    img->unknown_0x100 = 0;
    img->unknown_0x11c = 0.0f;
    PSMTXIdentity(img->mtx);
    img->unknown_0x150 = CAM_ID_8;
    img->unknown_0x154 = CAM_ID_3D;
    img->unknown_0x158 = 1.0f;
    img->unknown_0x15c = 0.0f;
    for (s32 j = 0; j < 3; j++)
    {
        ImgCapture * capture = &img->captures[j];
        capture->flags = 0;
        capture->x = 0;
        capture->y = 0;
        capture->offscreenId = -1;
        capture->unknown_0x14 = GX_TF_RGBA8;
        capture->unknown_0x18 = GX_TF_RGBA8;
        capture->unknown_0x40 = 0;
    }
    img->captures[2].unknown_0x14 = GX_CTF_A8;
    img->captures[2].unknown_0x18 = GX_TF_I8;
    return i;
}

void fn_80076D88()
{
    s32 i;
    s32 releaseType = gp->unknown_0xc4 != 0;
    s32 count = wp->entryCount;
    ImgEntry * img = wp->entries;
    for (i = 0; i < count; i++, img++)
    {
        if (!(img->flags & 1) || img->paperPoseId == -1 || (img->flags & 2))
            continue;
        if (img->releaseType != 2 && img->releaseType != releaseType)
            continue;
        s32 j;
        for (j = 0; j < 3; j++)
        {
            if (img->captures[j].flags & 4)
                break;
        }
        if (j == 3)
            continue;

        dispEntry(img->unknown_0x150, 7, img->z, fn_8007543C, img);
        switch (img->unknown_0x100)
        {
            case 0:
                animPoseSetMaterialFlagOff(img->paperPoseId, 0x10000);
                break;
            case 1:
                dispEntry(CAM_ID_2, 7, 0.0f, fn_80077128, img);
                dispEntry(CAM_ID_8, 2, 0.0f, fn_80076234, img);
                break;
            case 2:
                animPoseSetMaterialFlagOn(img->paperPoseId, 0x10000);
                dispEntry(CAM_ID_2, 12, 0.0f, fn_80077128, img);
                dispEntry(CAM_ID_8, 2, 0.0f, fn_80076234, img);
                break;
        }
    }
    for (i = 0; i < 15; i++)
        dispEntry(i, 14, 0.0f, fn_800769A4, NULL);
}

ImgEntry * fn_80076F54(const char * name, s32 releaseType)
{
    s32 i;
    s32 n = wp->entryCount;
    ImgEntry * img = wp->entries;
    for (i = 0; i < n; i++, img++)
    {
        if (!(img->flags & 1) || (img->releaseType != 2 && img->releaseType != releaseType))
            continue;
        if (strcmp(img->name, name) == 0)
            break;
    }
    if (i >= n)
        __assert2(__FILE__, 990, "i < n", "指定された名前のIMGはない\n[ %s ]", name);
    return img;
}

void fn_80077004(ImgEntry * img, s32 index)
{
    ImgCapture * capture = &img->captures[index];
    if (!(capture->flags & 4))
        return;
    // A pending capture has no buffer to free. Mode zero does not own it.
    capture->flags &= ~0x10;
    if (capture->flags & 0x100)
    {
        capture->flags = 0;
        return;
    }
    if (capture->unknown_0x40 == 0)
    {
        capture->flags = 0;
        return;
    }
    capture->flags = 0;
    smartFree(capture->buffer);
}

void fn_80077060(ImgEntry * img)
{
    img->flags |= 8;
}

void fn_80077070(ImgEntry * img, s32 releaseType)
{
    (void) releaseType;
    for (s32 i = 0; i < 3; i++)
        fn_80077004(img, i);
    img->flags = 0;
    memset(img, 0, sizeof(ImgEntry));
}

void fn_80077128(s32 cameraId, void * param)
{
    (void) cameraId;
    ImgEntry * img = (ImgEntry *) param;
    s32 first = -1;
    Mtx34 matrices[3];
    GXTexObj * textures[3];
    SmartAllocation * buffers[3];
    AnimMatrixPtr textureMatrices[3];
    for (s32 i = 0; i < 3; i++)
    {
        fn_80074F74(img, i, matrices[i], &textures[i], &buffers[i]);
        if (textures[i] != NULL)
        {
            textureMatrices[i] = matrices[i];
            if (first == -1)
                first = i;
        }
        else
        {
            textureMatrices[i] = NULL;
        }
    }
    if (first == -1)
    {
        img->flags |= 0x10000000;
        return;
    }

    img->flags &= ~0x10000000;
    animSetPaperTexMtx(textureMatrices[0], textureMatrices[1], textureMatrices[2]);
    animSetPaperTexObj(textures[0], textures[1], textures[2], buffers[0], buffers[1], buffers[2],
                       img->captures[0].offscreenId != -1 ? 1 : 0,
                       img->captures[1].offscreenId != -1 ? 1 : 0);
    if (img->paperAnimName != NULL)
        animPoseSetAnim(img->paperPoseId, img->paperAnimName, false);
    animPoseSetStartTime(img->paperPoseId, img->paperStartTime);
    animPoseMain(img->paperPoseId);
    animPoseSetMaterialLightFlagOn(img->paperPoseId, 1);
    img->paperLoops = animPoseGetLoopTimes(img->paperPoseId);

    f32 x, y, width, height, scale, z;
    // US0 retains the flag test from fn_8007543C but uses fixed scale and depth in both paths.
    if (img->flags & 8)
    {
        scale = 1.0f;
        z = 0.0f;
    }
    else
    {
        scale = 1.0f;
        z = 0.0f;
    }

    if (img->flags & 4)
    {
        x = img->captures[first].captureX;
        y = img->captures[first].captureY;
        width = img->captures[first].captureWidth;
        height = img->captures[first].captureHeight;
    }
    else
    {
        x = img->captures[first].x;
        y = img->captures[first].y;
        width = img->width;
        height = img->height;
    }

    Mtx34 mtx, transform;
    PSMTXTrans(mtx, 64.0f * ((img->x + x) / fn_801A8898()->fbWidth),
               48.0f * (-(img->y + y) / fn_801A8898()->efbHeight), z);
    PSMTXTrans(transform, -32.0f, 24.0f, 0.0f);
    PSMTXConcat(mtx, transform, mtx);
    PSMTXScale(transform, width / fn_801A8898()->fbWidth, height / fn_801A8898()->efbHeight,
               width / fn_801A8898()->fbWidth);
    PSMTXConcat(mtx, transform, mtx);
    PSMTXTrans(transform, 32.0f, -24.0f, 0.0f);
    PSMTXConcat(mtx, transform, mtx);

    animPoseDrawMtx(img->paperPoseId, mtx, 1, 0.0f, scale);
    animPoseDrawMtx(img->paperPoseId, mtx, 2, 0.0f, scale);
    switch (img->unknown_0x100)
    {
        case 1:
            fn_80037740();
            break;
        case 2:
            fn_80037640();
            break;
    }
}

}
